"""Compare compiled iPad functions with the iPad retail binary, relocation-aware.

    python tools/ipad_check.py object.o [--func NAME]

Each function of the object's ``__text`` is looked up in
``config/versions/ipad/functions.tsv`` by name (the catalogue's symbol, its
Android counterpart's) and compared with the retail bytes at that address:

* every byte outside a relocated field must be equal;
* a call (``BR24``) must reach, in the retail binary, the function or symbol
  stub of the name the object calls, or the same offset inside the function;
* a PC-relative literal (``SECTDIFF`` with its ``PAIR``) must reach the same
  thing: the same string, the same imported pointer, the same function;
* sizes must be equal.

Verdicts: ``EXACT`` (everything above holds), ``REFS`` (bytes equal, but a
reference into data this version has no data catalogue for yet could not be
checked: never counted as matched), ``DIFFERS``, ``UNPLACED`` (the catalogue
has no function of that name).
"""

from __future__ import annotations

if __package__ in (None, ""):
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import struct
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path

from . import versions
from .macho import (ARM_RELOC_BR24, ARM_RELOC_LOCAL_SECTDIFF, ARM_RELOC_PAIR,
                    ARM_RELOC_SECTDIFF, ARM_RELOC_VANILLA, MachOFile)
from .project import read_tsv

INDIRECT_SYMBOL_LOCAL = 0x80000000
ARM_PC_BIAS = 8
POINTER_SECTIONS = ("__nl_symbol_ptr", "__la_symbol_ptr", "__pointers")


@dataclass
class Result:
    name: str
    verdict: str
    detail: str = ""
    size: int = 0
    unchecked: list[str] = field(default_factory=list)


def plain(name: str) -> str:
    """A Mach-O symbol without its leading underscore."""
    return name[1:] if name.startswith("_") else name


class Retail:
    """The iPad binary with the names the catalogue and its tables give."""

    def __init__(self) -> None:
        version = versions.get("ipad")
        self.image = MachOFile.load(str(versions.binary(version)))
        self.by_name: dict[str, int] = {}
        self.sizes: dict[int, int] = {}
        for row in read_tsv(version.functions):
            address = int(row["address"], 16)
            self.sizes[address] = int(row["size"], 16)
            self.by_name.setdefault(row["symbol"], address)
        for symbol in self.image.defined_symbols():
            self.by_name.setdefault(plain(symbol.name), symbol.value & ~1)
        self.stubs = {plain(n): a for a, n in self.image.stubs().items()}
        self.names = {address: name for name, address in self.by_name.items()}
        #: Callee name -> retail addresses that verified callers reach it at.
        self.proposals: dict[str, set[int]] = {}
        self.starts_by_word: dict[int, list[int]] = {}
        for address in self.sizes:
            self.starts_by_word.setdefault(self.image.word(address), []).append(address)
        self.pointers = self._pointers(self.image)

    @staticmethod
    def _pointers(image: MachOFile) -> dict[int, str]:
        """Pointer slot address -> the imported name, or '@<hex>' for a local pointer."""
        slots = {}
        for section in image.sections:
            if section.name not in POINTER_SECTIONS:
                continue
            for index in range(section.size // 4):
                entry = section.reserved1 + index
                symbol = image.indirect[entry] if entry < len(image.indirect) else 0
                address = section.addr + index * 4
                if symbol & INDIRECT_SYMBOL_LOCAL:
                    slots[address] = f"@{image.word(address):x}" if not section.zerofill else "@?"
                elif symbol < len(image.symbols):
                    slots[address] = plain(image.symbols[symbol].name)
        return slots

    def describe(self, address: int) -> tuple[str, str]:
        """What a retail address is: (kind, identity)."""
        image = self.image
        section = image.section_for_address(address)
        if section is None:
            return "none", f"{address:#x}"
        if section.name == "__cstring":
            return "string", image.cstring(address).decode("latin-1")
        if section.name in POINTER_SECTIONS:
            slot = self.pointers.get(address, f"{address:#x}")
            if slot.startswith("@") and slot != "@?":
                # A local pointer: the image defines what it points to.
                held = int(slot[1:], 16)
                slot = self.names.get(held & ~1, slot)
            return "pointer", slot
        if section.name == "__text":
            return "code", f"{address:#x}"
        return "data", f"{section.name}:{address:#x}"


def branch_target(address: int, word: int) -> int:
    imm = word & 0xFFFFFF
    if imm & 0x800000:
        imm -= 1 << 24
    return address + 8 + imm * 4


def indirect_from_assembly(assembly: Path, image: MachOFile) -> tuple[dict[int, str], dict[int, str]]:
    """Stub and pointer slot names, read from the assembly's ``.indirect_symbol`` lines.

    Apple GCC writes each PIC stub followed by its lazy pointer, so the
    entries of the stub and pointer sections interleave in the indirect
    symbol table, which llvm-mc then indexes per section as if they were
    contiguous. The assembly names each slot in order, without ambiguity.
    """
    order: dict[str, list[str]] = {}
    section = None
    kinds = {".lazy_symbol_pointer": "__la_symbol_ptr", ".non_lazy_symbol_pointer": "__nl_symbol_ptr"}
    for line in assembly.read_text(encoding="utf-8").splitlines():
        text = line.strip()
        if text.startswith(".section"):
            parts = [x.strip() for x in text[len(".section"):].split(",")]
            section = parts[1] if len(parts) > 1 else None
        elif text in kinds:
            section = kinds[text]
        elif text.startswith((".text", ".data", ".const", ".cstring")) and " " not in text:
            section = None
        elif text.startswith(".indirect_symbol") and section:
            order.setdefault(section, []).append(plain(text.split()[1]))
    stubs, pointers = {}, {}
    for sect in image.sections:
        names = order.get(sect.name, [])
        size = sect.reserved2 or 4
        target = stubs if "stub" in sect.name else pointers
        for index, name in enumerate(names):
            target[sect.addr + index * size] = name
    return stubs, pointers


class ObjectFile:
    def __init__(self, path: Path, assembly: Path | None = None) -> None:
        self.image = MachOFile.load(str(path))
        self.text = self.image.section("__TEXT", "__text")
        symbols = [s for s in self.image.symbols
                   if s.defined and s.sect == self.text.index and not s.name.startswith("L")]
        self.functions = sorted({(s.value, plain(s.name)) for s in symbols})
        self.pointers = Retail._pointers(self.image)
        # PIC calls to other units go through the object's own symbol stubs.
        self.stubs = {a: plain(n) for a, n in self.image.stubs().items()}
        if assembly is not None and assembly.exists():
            stubs, pointers = indirect_from_assembly(assembly, self.image)
            self.stubs.update(stubs)
            self.pointers.update(pointers)

    def extent(self, index: int) -> tuple[int, int]:
        start = self.functions[index][0]
        end = self.functions[index + 1][0] if index + 1 < len(self.functions) else self.text.end
        return start, end

    def name_at(self, address: int) -> str | None:
        for value, name in self.functions:
            if value == address:
                return name
        return None

    def describe(self, address: int) -> tuple[str, str]:
        section = self.image.section_for_address(address)
        if section is None:
            return "none", f"{address:#x}"
        if section.name == "__cstring":
            return "string", self.image.cstring(address).decode("latin-1")
        if section.name in POINTER_SECTIONS:
            return "pointer", self.pointers.get(address, f"{address:#x}")
        if section.name == "__text":
            return "code", self.name_at(address) or f"{address:#x}"
        return "data", f"{section.name}:{address:#x}"


def check_function(obj: ObjectFile, index: int, retail: Retail,
                   where: int | None = None, exact_size: bool = True) -> Result:
    start, end = obj.extent(index)
    name = obj.functions[index][1]
    size = end - start
    if where is None:
        where = retail.by_name.get(name)
    if where is None:
        return Result(name, "UNPLACED", "no catalogued function of this name", size)
    retail_size = retail.sizes.get(where)
    if exact_size and retail_size is not None and retail_size != size:
        return Result(name, "DIFFERS", f"size {size} against {retail_size}", size)
    ours = obj.image.read(start, size)
    theirs = retail.image.read(where, size)
    masked: set[int] = set()
    unchecked: list[str] = []
    relocations = [r for r in obj.text.relocations]
    k = 0
    while k < len(relocations):
        reloc = relocations[k]
        k += 1
        if not start <= reloc.address < end:
            continue
        offset = reloc.address - start
        if reloc.type == ARM_RELOC_PAIR:
            continue
        ours_word = struct.unpack_from("<I", ours, offset)[0]
        theirs_word = struct.unpack_from("<I", theirs, offset)[0]
        if reloc.type == ARM_RELOC_BR24:
            if ours_word >> 24 != theirs_word >> 24:
                return Result(name, "DIFFERS", f"call kind differs at +{offset:#x}", size)
            target = branch_target(where + offset, theirs_word)
            if reloc.extern:
                callee = plain(obj.image.symbols[reloc.symbolnum].name)
            else:
                local = branch_target(reloc.address, ours_word)
                if start <= local < end:
                    if local - start != target - where:
                        return Result(name, "DIFFERS", f"branch at +{offset:#x}", size)
                    masked.update(range(offset, offset + 3))
                    continue
                callee = obj.name_at(local) or obj.stubs.get(local) or f"{local:#x}"
            expected = retail.by_name.get(callee, retail.stubs.get(callee))
            if expected is None and target in retail.sizes and target not in retail.names:
                # The callee is not located yet: the call cannot be verified,
                # so the function is never credited (REFS), and the call is
                # placement evidence for the callee.
                unchecked.append(f"+{offset:#x}: calls unlocated {callee} -> {target:#x}")
                retail.proposals.setdefault(callee, set()).add(target)
            elif expected != target:
                return Result(name, "DIFFERS",
                              f"+{offset:#x} calls {callee}, retail calls {target:#x}", size)
            masked.update(range(offset, offset + 3))
        elif reloc.type in (ARM_RELOC_SECTDIFF, ARM_RELOC_LOCAL_SECTDIFF) and reloc.scattered:
            pair = relocations[k] if k < len(relocations) else None
            if pair is None or pair.type != ARM_RELOC_PAIR:
                return Result(name, "DIFFERS", f"unpaired difference at +{offset:#x}", size)
            k += 1
            base_ours = pair.value
            if not start <= base_ours < end:
                unchecked.append(f"+{offset:#x}: base outside the function")
                masked.update(range(offset, offset + 4))
                continue
            # ARM reads pc as the instruction's address + 8: the literal holds
            # target - (anchor + 8), where the PAIR names the anchor.
            target_ours = (ours_word + base_ours + ARM_PC_BIAS) & 0xFFFFFFFF
            target_theirs = (theirs_word + where + base_ours - start + ARM_PC_BIAS) & 0xFFFFFFFF
            kind_ours, what_ours = obj.describe(target_ours)
            kind_theirs, what_theirs = retail.describe(target_theirs)
            if kind_ours == "code":
                expected = retail.by_name.get(what_ours)
                if expected != target_theirs:
                    return Result(name, "DIFFERS", f"+{offset:#x} refers to {what_ours}", size)
            elif kind_ours in ("string", "pointer"):
                if (kind_ours, what_ours) != (kind_theirs, what_theirs):
                    return Result(name, "DIFFERS", f"+{offset:#x} refers to {kind_ours} "
                                  f"{what_ours!r}, retail {kind_theirs} {what_theirs!r}", size)
            else:
                unchecked.append(f"+{offset:#x}: {what_ours} -> retail {what_theirs}")
            masked.update(range(offset, offset + 4))
        elif reloc.type == ARM_RELOC_VANILLA:
            unchecked.append(f"+{offset:#x}: absolute reference")
            masked.update(range(offset, offset + 4))
        else:
            return Result(name, "DIFFERS", f"unsupported relocation type {reloc.type}", size)
    for position in range(size):
        if position not in masked and ours[position] != theirs[position]:
            return Result(name, "DIFFERS", f"bytes differ at +{position:#x}", size)
    return Result(name, "REFS" if unchecked else "EXACT", "; ".join(unchecked[:3]), size, unchecked)


def find(obj: ObjectFile, index: int, retail: Retail) -> list[int]:
    """iPad function starts where this compiled function matches EXACT or REFS.

    Candidates are catalogued starts whose first word equals the compiled
    first word (when that word is not relocated) and whose catalogued size
    is at least the compiled size: a catalogue boundary can be missing where
    the next function is reached only from code the catalogue missed.
    """
    start, end = obj.extent(index)
    size = end - start
    first = struct.unpack_from("<I", obj.image.read(start, 4))[0]
    relocated = any(r.address == start for r in obj.text.relocations)
    found = []
    for address in retail.starts_by_word.get(None if relocated else first, ()) if not relocated \
            else retail.sizes:
        if retail.sizes.get(address, 0) < size:
            continue
        result = check_function(obj, index, retail, address, exact_size=False)
        if result.verdict in ("EXACT", "REFS"):
            found.append(address)
    return found


@lru_cache(maxsize=1)
def retail() -> Retail:
    return Retail()


def check_object(path: Path, only: str | None = None) -> list[Result]:
    obj = ObjectFile(path)
    results = []
    for index, (_, name) in enumerate(obj.functions):
        if only and name != only:
            continue
        results.append(check_function(obj, index, retail()))
    return results


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("object", type=Path)
    parser.add_argument("--func")
    args = parser.parse_args(argv)
    failed = False
    for result in check_object(args.object, args.func):
        print(f"{result.verdict:8} {result.name}  {result.size} bytes"
              + (f"  ({result.detail})" if result.detail else ""))
        failed = failed or result.verdict != "EXACT"
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())

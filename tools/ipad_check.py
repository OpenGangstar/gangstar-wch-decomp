"""Compare compiled iPad functions with the iPad retail binary, relocation-aware.

    python tools/ipad_check.py object.o [--func NAME]

Each function of the object's ``__text`` is looked up in
``config/versions/ipad/functions.tsv`` by name (the catalogue's symbol, its
Android counterpart's) and compared with the retail bytes at that address:

* every byte outside a relocated field must be equal;
* a call (``BR24``) must reach, in the retail binary, the function or symbol
  stub of the name the object calls, or the same offset inside the function;
* a PC-relative literal (``SECTDIFF`` with its ``PAIR``) must reach the same
  thing: the same string, the same imported pointer, the same function, the
  same Objective-C selector, class or constant string, the same exception
  table;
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
from dataclasses import dataclass, field, replace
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


def exception_table(image: MachOFile, address: int) -> bytes | None:
    """The bytes of the SjLj exception table at ``address``, None if unreadable.

    The header, the call-site table, every action record a call site reaches
    and the exception specifications those actions name. A table with a catch
    type or a nonempty specification refers to type information and is not
    comparable by its bytes, so it is refused.
    """
    section = image.section_for_address(address)
    if section is None:
        return None
    data = image.read(address, section.end - address)

    def leb(position: int, signed: bool = False) -> tuple[int, int]:
        value = shift = 0
        while True:
            byte = data[position]
            position += 1
            value |= (byte & 0x7F) << shift
            shift += 7
            if not byte & 0x80:
                return (value - (1 << shift) if signed and byte & 0x40 else value), position

    try:
        if data[0] != 0xFF:                         # landing pads relative to a base
            return None
        types, position = None, 2
        if data[1] != 0xFF:
            offset, position = leb(2)
            types = position + offset
        if data[position] != 0x03:                  # udata4, what SjLj tables declare
            return None
        length, position = leb(position + 1)
        actions = position + length
        end, pending = max(actions, types or 0), []
        while position < actions:
            _, position = leb(position)
            action, position = leb(position)
            if action:
                pending.append(actions + action - 1)
        seen: set[int] = set()
        while pending:
            record = pending.pop()
            if record in seen:
                continue
            seen.add(record)
            kind, following = leb(record, True)
            step, after = leb(following, True)
            end = max(end, after)
            if step:
                pending.append(following + step)
            if kind > 0:
                return None
            if kind < 0:
                if types is None or data[types - kind - 1]:
                    return None
                end = max(end, types - kind)
    except IndexError:
        return None
    return data[:end]


def platform_data(image: MachOFile, address: int, extern: dict[int, str]) -> tuple[str, str] | None:
    """What Objective-C or exception data at ``address`` is, by its content.

    ``extern`` names the word at an address that another image fills. None
    when the section holds no such data or the content is not decidable.
    """
    section = image.section_for_address(address)
    if section is None:
        return None
    if section.name == "__gcc_except_tab":
        table = exception_table(image, address)
        return None if table is None else ("exceptions", table.hex())
    if section.name not in ("__objc_selrefs", "__objc_classrefs", "__cfstring"):
        return None
    if section.name == "__objc_classrefs":
        return ("class", extern[address]) if address in extern else None

    def text(slot: int, length: int | None = None) -> str | None:
        target = image.word(slot)
        holder = image.section_for_address(target)
        if holder is None or holder.name not in ("__cstring", "__objc_methname"):
            return None
        value = image.cstring(target).decode("latin-1")
        return None if length is not None and len(value) != length else value

    if section.name == "__objc_selrefs":
        selector = text(address)
        return None if selector is None else ("selector", selector)
    value = text(address + 8, image.word(address + 12))
    if value is None or address not in extern:
        return None
    return "cfstring", f"{extern[address]}:{image.word(address + 4):#x}:{value}"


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
            # func_<tag>_<address> is the catalogue's placeholder, not a name.
            if not row["symbol"].startswith("func_"):
                self.by_name.setdefault(row["symbol"], address)
        for symbol in self.image.defined_symbols():
            self.by_name.setdefault(plain(symbol.name), symbol.value & ~1)
        # Names identified by analysis (names.tsv) win over catalogue names.
        for address, name in versions.names(version).items():
            old = next((n for n, a in self.by_name.items() if a == address), None)
            if old is not None and old != name:
                del self.by_name[old]
            self.by_name[name] = address
            if address not in self.sizes:
                # A listed start inside a catalogue row splits that row.
                before = max((a for a in self.sizes if a < address), default=None)
                if before is not None and before + self.sizes[before] > address:
                    self.sizes[address] = before + self.sizes[before] - address
                    self.sizes[before] = address - before
        # size_t mangles as unsigned long ('m') on the iPad and unsigned int
        # ('j') on Android: the catalogue's Android name for operator new and
        # new[] is also the iPad's under its own spelling.
        for name, address in list(self.by_name.items()):
            if name.startswith(("_Znwj", "_Znaj")):
                self.by_name.setdefault(name[:4] + "m" + name[5:], address)
        self.stubs = {plain(n): a for a, n in self.image.stubs().items()}
        self.names = {address: name for name, address in self.by_name.items()}
        self.extern = {a: plain(n) for a, (n, addend) in self.image.binds.items() if not addend}
        #: Callee name -> retail addresses that verified callers reach it at.
        self.proposals: dict[str, set[int]] = {}
        #: atexit callback -> retail addresses its registering functions pass.
        self.callbacks: dict[str, set[int]] = {}
        self.starts_by_word: dict[int, list[int]] = {}
        for address in self.sizes:
            self.starts_by_word.setdefault(self.image.word(address), []).append(address)
        self.pointers = self._pointers(self.image)

    def place(self, placed: dict[str, int]) -> None:
        """Adopt solved names (solve()), replacing other names at those addresses."""
        for name, address in placed.items():
            old = self.names.get(address)
            if old is not None and old != name and self.by_name.get(old) == address:
                del self.by_name[old]
            self.by_name[name] = address
        self.names = {address: name for name, address in self.by_name.items()}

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
                if held == self.image.base_address():
                    # The image's own Mach header: what __dso_handle names.
                    return "pointer", "__dso_handle"
                slot = self.names.get(held & ~1, slot)
            return "pointer", slot
        if section.name == "__text":
            return "code", f"{address:#x}"
        return platform_data(self.image, address, self.extern) \
            or ("data", f"{section.name}:{address:#x}")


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


def hidden_slots(assembly: Path, image: MachOFile) -> dict[int, str]:
    """Pointer slots the compiler keeps in ``__data``: address -> name.

    A hidden weak symbol (a guard, an inline static) is reached through an
    ordinary ``.long`` in ``.data`` labelled ``L<name>$non_lazy_ptr``, after
    whatever variable came before it. The label is local, so the object keeps
    only the words: the pointer words of the assembly's ``.data``, in order,
    are paired with the relocated words of the section.
    """
    words: list[str | None] = []
    label, inside = "", False
    for line in assembly.read_text(encoding="utf-8", errors="replace").splitlines():
        text = line.strip()
        if text.endswith(":"):
            label = text[:-1]
        elif text == ".data":
            inside = True
        elif text.startswith((".section", ".text", ".const", ".cstring", ".literal", ".non_lazy",
                              ".lazy", ".mod_init", ".constructor", ".destructor")):
            inside = False
        elif inside and text.startswith(".long"):
            if not text[5:].strip().lstrip("-").isdigit():
                hidden = label.startswith("L") and label.endswith("$non_lazy_ptr")
                words.append(plain(label[1:-len("$non_lazy_ptr")]) if hidden else None)
            label = ""
    section = image.section("__DATA", "__data")
    if section is None or not any(words):
        return {}
    places = sorted(section.addr + r.address for r in section.relocations)
    if len(places) != len(words):
        return {}
    return {a: name for a, name in zip(places, words) if name}


#: Compiler generated functions every unit has under the same local name.
UNIT_LOCAL = ("__tcf_", "_Z41__static_initialization_and_destruction_0",
              "_ZL41__static_initialization_and_destruction_0")


class ObjectFile:
    def __init__(self, path: Path, assembly: Path | None = None) -> None:
        self.image = MachOFile.load(str(path))
        self.text = self.image.section("__TEXT", "__text")
        # Weak and inline definitions go to the coalesced text section; the
        # linker places them in __text with the rest. Static initialisers and
        # what only they call go to __StaticInit, which the linker puts first.
        self.code = [s for s in (self.text, self.image.section("__TEXT", "__textcoal_nt"),
                                 self.image.section("__TEXT", "__StaticInit"))
                     if s is not None]
        by_index = {section.index: section for section in self.code}
        symbols = [s for s in self.image.symbols
                   if s.defined and s.sect in by_index and not s.name.startswith("L")]
        # Every unit numbers its own atexit callbacks from __tcf_0 and has
        # its own static initialiser: the unit is part of their name.
        self.unit = path.stem
        self.functions = sorted({(s.value, self.own_name(s.name)) for s in symbols})
        self._section_of = {s.value: by_index[s.sect] for s in symbols}
        self._relocations: dict[int, list] = {}
        self.pointers = Retail._pointers(self.image)
        self.extern = {s.addr + r.address: plain(self.image.symbols[r.symbolnum].name)
                       for s in self.image.sections for r in s.relocations
                       if r.extern and not r.scattered and r.type == ARM_RELOC_VANILLA
                       and s.segment == "__DATA" and not self.image.word(s.addr + r.address)}
        # PIC calls to other units go through the object's own symbol stubs.
        self.stubs = {a: plain(n) for a, n in self.image.stubs().items()}
        self.hidden_slots: dict[int, str] = {}
        if assembly is not None and assembly.exists():
            self.hidden_slots = hidden_slots(assembly, self.image)
            stubs, pointers = indirect_from_assembly(assembly, self.image)
            self.stubs.update(stubs)
            self.pointers.update(pointers)

    def own_name(self, symbol: str) -> str:
        name = plain(symbol)
        return f"{name}@{self.unit}" if name.startswith(UNIT_LOCAL) else name

    def extent(self, index: int) -> tuple[int, int]:
        start = self.functions[index][0]
        section = self._section_of[start]
        following = self.functions[index + 1][0] if index + 1 < len(self.functions) else None
        end = following if following is not None and following <= section.end else section.end
        return start, end

    def relocations(self, index: int) -> list:
        """The relocations of the function's section, at addresses (not offsets)."""
        section = self._section_of[self.functions[index][0]]
        if section.index not in self._relocations:
            self._relocations[section.index] = [
                replace(r, address=r.address + section.addr) for r in section.relocations]
        return self._relocations[section.index]

    def name_at(self, address: int) -> str | None:
        for value, name in self.functions:
            if value == address:
                return name
        return None

    def describe(self, address: int) -> tuple[str, str]:
        if address in self.hidden_slots:
            return "pointer", self.hidden_slots[address]
        section = self.image.section_for_address(address)
        if section is None:
            return "none", f"{address:#x}"
        if section.name == "__cstring":
            return "string", self.image.cstring(address).decode("latin-1")
        if section.name in POINTER_SECTIONS:
            return "pointer", self.pointers.get(address, f"{address:#x}")
        if section.name == "__text":
            return "code", self.name_at(address) or f"{address:#x}"
        return platform_data(self.image, address, self.extern) \
            or ("data", f"{section.name}:{address:#x}")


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
    relocations = list(obj.relocations(index))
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
                callee = obj.own_name(obj.image.symbols[reloc.symbolnum].name)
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
            elif expected != target and retail.stubs.get(callee) != target:
                # A symbol the binary both defines and imports (operator
                # delete) is reached through the import stub from code built
                # apart from the game (menufx): either target is the callee.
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
            if target_ours in obj.hidden_slots and what_theirs.startswith("__data:") \
                    and target_theirs % 4 == 0:
                # Retail's slot is a word of __data too: what it holds decides.
                held = retail.image.word(target_theirs)
                kind_theirs, what_theirs = "pointer", retail.names.get(held, f"@{held:x}")
            if kind_ours == "code" and what_ours.startswith("__tcf_"):
                # The compiler's static destructor callbacks: every unit has
                # its own function of this name, so the name proves nothing.
                # This unit's callback must match at the address retail uses.
                callback = next(i for i, (a, _) in enumerate(obj.functions) if a == target_ours)
                inner = check_function(obj, callback, retail, target_theirs)
                if inner.verdict == "DIFFERS":
                    return Result(name, "DIFFERS", f"+{offset:#x} refers to {what_ours}: "
                                  f"{inner.detail}", size)
                retail.callbacks.setdefault(what_ours, set()).add(target_theirs)
                unchecked.extend(f"+{offset:#x}: {what_ours} at {target_theirs:#x}: "
                                 f"{item.split(': ', 1)[-1]}" for item in inner.unchecked)
            elif kind_ours == "code":
                expected = retail.by_name.get(what_ours)
                if expected != target_theirs:
                    return Result(name, "DIFFERS", f"+{offset:#x} refers to {what_ours}", size)
            elif kind_ours == "pointer" and kind_theirs == "pointer" and what_theirs.startswith("@"):
                # Retail's local pointer holds data no table names yet: the
                # reference cannot be verified, so it is never credited.
                unchecked.append(f"+{offset:#x}: pointer to {what_ours} -> retail {what_theirs}")
            elif kind_ours in ("string", "pointer", "selector", "class", "cfstring", "exceptions"):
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
    relocated = any(r.address == start for r in obj.relocations(index))
    # The bytes outside every relocated word must be equal: comparing them
    # first rejects nearly every candidate without the full check.
    ours = obj.image.read(start, size)
    holes = sorted({r.address - start for r in obj.relocations(index) if start <= r.address < end})
    fixed, position = [], 0
    for hole in [*holes, size]:
        if hole > position:
            fixed.append((position, ours[position:hole]))
        position = max(position, hole + 4)
    # A relocated call keeps its condition and opcode byte.
    fixed += [(r.address - start + 3, ours[r.address - start + 3:r.address - start + 4])
              for r in obj.relocations(index)
              if start <= r.address < end and r.type == ARM_RELOC_BR24]
    found = []
    for address in retail.starts_by_word.get(None if relocated else first, ()) if not relocated \
            else retail.sizes:
        if retail.sizes.get(address, 0) < size:
            continue
        theirs = retail.image.read(address, size)
        if any(theirs[at:at + len(run)] != run for at, run in fixed):
            continue
        result = check_function(obj, index, retail, address, exact_size=False)
        if result.verdict in ("EXACT", "REFS"):
            found.append(address)
    return found


def loose_matches(obj: ObjectFile, index: int, retail: Retail) -> list[tuple[int, list[tuple[str, int]]]]:
    """Same-size iPad functions equal to this one apart from call targets and data.

    Returns (address, [(callee, retail call target)]) per candidate. Only
    placement evidence: nothing is credited from it (check_function decides).
    """
    start, end = obj.extent(index)
    size = end - start
    ours = obj.image.read(start, size)
    relocations = [r for r in obj.relocations(index)
                   if start <= r.address < end and r.type != ARM_RELOC_PAIR]
    relocated = any(r.address == start for r in relocations)
    first = struct.unpack_from("<I", ours)[0]
    candidates = retail.sizes if relocated else retail.starts_by_word.get(first, ())
    found = []
    for address in candidates:
        if retail.sizes.get(address) != size:
            continue
        theirs = retail.image.read(address, size)
        masked: set[int] = set()
        calls: list[tuple[str, int]] = []
        good = True
        for reloc in relocations:
            offset = reloc.address - start
            if reloc.type != ARM_RELOC_BR24:
                masked.update(range(offset, offset + 4))
                continue
            if ours[offset + 3] != theirs[offset + 3]:
                good = False
                break
            ours_word = struct.unpack_from("<I", ours, offset)[0]
            target = branch_target(address + offset, struct.unpack_from("<I", theirs, offset)[0])
            if reloc.extern:
                callee = obj.own_name(obj.image.symbols[reloc.symbolnum].name)
            else:
                local = branch_target(reloc.address, ours_word)
                if start <= local < end:
                    if local - start != target - address:
                        good = False
                        break
                    masked.update(range(offset, offset + 3))
                    continue
                callee = obj.name_at(local) or obj.stubs.get(local) or f"{local:#x}"
            calls.append((callee, target))
            masked.update(range(offset, offset + 3))
        if good and all(ours[k] == theirs[k] for k in range(size) if k not in masked):
            found.append((address, calls))
    return found


def solve(candidates: dict[str, list[tuple[int, list[tuple[str, int]]]]],
          trusted: dict[str, int], stubs: dict[str, int],
          starts: set[int] | dict[int, int]) -> tuple[dict[str, int], dict[str, int]]:
    """Names for iPad functions, from loose matches that agree on every call.

    ``trusted`` holds names already proven (the image's symbols). A function
    is placed when exactly one of its loose matches is consistent: no other
    function holds that address, and every call it makes reaches the
    callee's known address, or an address no other name holds. Its unknown
    callees are then placed at the targets it calls, when those are function
    starts (``starts``). Repeats until nothing changes.

    Returns (placed by their own bytes, placed only as callees). A name of
    the second kind rests on its callers alone; it counts as located only
    when two or more placed callers call it there (``callee_names``), so no
    caller is verified by a name derived from its own call. Placement is
    evidence for naming; crediting still needs an EXACT check.
    """
    known = dict(trusted)
    owner = {address: name for name, address in known.items()}
    placed: dict[str, int] = {}
    callees: dict[str, int] = {}

    def where(name: str) -> int | None:
        return known.get(name, stubs.get(name))

    changed = True
    while changed:
        changed = False
        for name in sorted(candidates):
            if name in known and name not in callees:
                continue
            consistent = []
            for address, calls in candidates[name]:
                if owner.get(address, name) != name:
                    continue
                if all((where(callee) == target) if where(callee) is not None
                       else owner.get(target, callee) == callee for callee, target in calls):
                    consistent.append((address, calls))
            if len(consistent) != 1:
                continue
            address, calls = consistent[0]
            if name in callees:
                # Placed as a callee first: its own bytes must agree.
                if callees[name] != address:
                    continue
                del callees[name]
            known[name] = placed[name] = address
            owner[address] = name
            for callee, target in calls:
                if where(callee) is None and target not in owner and target in starts:
                    known[callee] = callees[callee] = target
                    owner[target] = callee
            changed = True
    return placed, callees


def callee_names(placed: dict[str, int], callees: dict[str, int],
                 candidates: dict[str, list[tuple[int, list[tuple[str, int]]]]]) -> dict[str, int]:
    """Callee-only names that two or more placed callers call at their address."""
    support: dict[str, set[str]] = {}
    for name, address in placed.items():
        for found, calls in candidates.get(name, ()):
            if found != address:
                continue
            for callee, target in calls:
                if callees.get(callee) == target:
                    support.setdefault(callee, set()).add(name)
    return {n: a for n, a in callees.items() if len(support.get(n, ())) >= 2}


def vtable_names(units: list[tuple[str, ObjectFile]], known: dict[str, int],
                 retail: Retail) -> dict[str, int]:
    """Functions named by their slot in a vtable that is already placed.

    A verified function (EXACT or REFS at its known address) that loads a
    vtable shows where retail keeps it. Each slot of our vtable names a
    function and the same retail word holds an address. A vtable counts only
    if every slot whose function is already known agrees. A new name is
    accepted when all vtables agree on one function start no other name
    holds and our compiled body checks EXACT or REFS there.
    """
    from .version_data import literal_pairs

    bodies: dict[str, tuple[ObjectFile, int]] = {}
    tables: dict[tuple[int, int], set[int]] = {}
    objects = {id(obj): obj for _, obj in units}
    for _, obj in units:
        starts = sorted(s.value for s in obj.image.symbols
                        if s.defined and plain(s.name).startswith("_ZTV"))
        for index, (_, name) in enumerate(obj.functions):
            bodies.setdefault(name, (obj, index))
            address = known.get(name)
            if address is None or not starts or address not in retail.sizes:
                continue
            if check_function(obj, index, retail, address).verdict == "DIFFERS":
                continue
            for ours, theirs in literal_pairs(obj, index, address, retail.image):
                if ours in starts:
                    tables.setdefault((id(obj), ours), set()).add(theirs)
    held = set(known.values())
    votes: dict[str, set[int]] = {}
    for (which, start), places in tables.items():
        if len(places) != 1:
            continue
        obj, (place,) = objects[which], places
        image = obj.image
        section = image.section_for_address(start)
        end = min((s.value for s in image.symbols if s.defined and s.sect == section.index
                   and s.value > start and not s.name.startswith("L")), default=section.end)
        slots: dict[str, set[int]] = {}
        for reloc in section.relocations:
            slot = section.addr + reloc.address
            if not start <= slot < end or reloc.type != ARM_RELOC_VANILLA or reloc.scattered:
                continue
            if reloc.extern:
                name = plain(image.symbols[reloc.symbolnum].name)
            else:
                name = obj.name_at(image.word(slot))
            if name is not None and not name.startswith("__cxa"):
                slots.setdefault(name, set()).add(retail.image.word(place + slot - start))
        if any(name in known and addresses != {known[name]} for name, addresses in slots.items()):
            continue
        for name, addresses in slots.items():
            if name not in known:
                votes.setdefault(name, set()).update(addresses)
    named: dict[str, int] = {}
    for name, addresses in votes.items():
        if len(addresses) != 1 or name not in bodies:
            continue
        address, = addresses
        if address in held or address not in retail.sizes:
            continue
        obj, index = bodies[name]
        if check_function(obj, index, retail, address).verdict != "DIFFERS":
            named[name] = address
    taken = list(named.values())
    return {n: a for n, a in named.items() if taken.count(a) == 1}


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

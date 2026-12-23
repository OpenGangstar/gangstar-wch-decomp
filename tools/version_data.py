"""Phase 7: another version's data catalogue, data matching and linking.

    python tools/version_data.py --version ipad

Writes ``config/versions/<key>/data.tsv`` with the columns of
``config/data.tsv`` (tools/data_catalogue.py ``HEADER``), so
``tools/bytematch.py`` reports it like the Android table. Only the iPad
(Mach-O) is supported. Needs the retail binary and the compiled objects of
``python tools/ipad_reuse.py`` (``build/ipad-reuse/*.o``); CI only validates
the committed table (``python tools/versions.py tables``). docs/IPAD.md,
Phase 7, explains every rule below.

**Rows.** Every catalogued section (``SECTIONS``) is tiled without gaps or
overlaps. The binary has no symbol sizes and no relocations, so objects are
bounded by what the binary itself shows:

* named symbols (exported and weak ones: vtables, typeinfo, guards);
* addresses the code refers to: PC-relative literals (``ldr rT, [pc, #n]``
  then ``add rD, pc, rT`` or ``ldr rD, [pc, rT]``), directly or through a
  local non-lazy pointer slot;
* addresses that data words point to (vtables, tables, initializers);
* in ``__cstring``, every string (a run of NULs stays with the string before
  it); in ``__TEXT,__const``, unnamed ranges are split into string and binary
  literals by ``data_catalogue.split_anonymous``;
* ``__mod_init_func``: one row per initializer pointer.

**Owner.** In order: a named object whose name classifies as a library
belongs to that library; otherwise the functions that load the object
directly (a PC-relative literal: the same translation unit on Mach-O) decide,
any game function making it game data of the most frequent game source; then
the functions a row points to (vtables, by majority); then the rows that
point to it; then the functions that reach it through a non-lazy pointer.
Unreferenced objects, and objects only unattributed functions refer to, have
no origin and are not game data.

**Matching** (an object is never matched by similarity):

1. Placement. A compiled function that ``tools/ipad_check.py`` verifies EXACT
   or REFS at its retail address (``reuse.tsv`` ``shared``/``refs``) loads a
   literal: the compiled ``SECTDIFF`` pair names the compiled object and
   offset, the same literal in the retail function gives the retail address.
   The compiled object is the atom around that offset (from the preceding
   non-temporary symbol to the next; a whole string in ``__cstring``).
   An ``__mod_init_func`` entry is placed where the retail entry holds the
   address of the initializer verified from the same object.
2. Comparison. The atom's section must map to the retail section
   (``COMPILED_SECTIONS``). Every byte outside a relocation must be equal;
   every pointer word (``VANILLA``) must hold the retail address of the same
   function, the same string, or the same compiled object placed by step 1.
   Any other relocation rejects the atom. Strings compare by content;
   zero-fill atoms by placement and size only.
3. A row is ``matched`` when verified atoms cover all of it but at most 3
   trailing zero bytes, as on Android.

**Linking.** The iPad has no verification link: no linker scripts, no
absolute retail symbols, nothing binds a compiled object to a retail address
but the evidence above. So a matched row is ``linked`` exactly when one of
the atoms that verified it came from its owning source's own compiled object
(``is_linked``).
"""

from __future__ import annotations

if __package__ in (None, ""):
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import bisect
import struct
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path

from . import versions
from .data_catalogue import HEADER, address_alignment, anonymous_kind, name_kind, split_anonymous
from .demangle import demangle_many
from .macho import (ARM_RELOC_LOCAL_SECTDIFF, ARM_RELOC_PAIR, ARM_RELOC_SECTDIFF,
                    ARM_RELOC_VANILLA, MachOFile)
from .project import ROOT, read_tsv, write_tsv
from .provenance import classify

MASK = 0xFFFFFFFF
INDIRECT_SYMBOL_LOCAL = 0x80000000

#: The catalogued sections of each version's binary, in address order, with
#: their retail (address, size). The generator checks them against the binary;
#: the table check, which runs without it, uses them to prove the tiling.
SECTIONS = {
    "ipad": {
        "__TEXT,__cstring": (0x00432C60, 0x17FDC),
        "__TEXT,__const": (0x0044AC3C, 0x63964),
        "__DATA,__mod_init_func": (0x004B0518, 0x40C),
        "__DATA,__const": (0x004B1904, 0x38704),
        "__DATA,__data": (0x004EDFC0, 0x3A6C),
        "__DATA,__common": (0x004F1A2C, 0x754),
        "__DATA,__bss": (0x004F2180, 0xA97C),
    },
}

#: Zero-fill sections: no stored bytes, matched by placement and size only and
#: reported apart (bytematch.BSS_SECTIONS).
ZEROFILL = ("__DATA,__common", "__DATA,__bss")
INIT_SECTION = "__DATA,__mod_init_func"

#: Allocated sections of the iPad binary that are not catalogued, and why.
EXCLUDED_SECTIONS = {
    "__TEXT,__text": "code, tracked by functions.tsv",
    "__TEXT,__stub_helper": "lazy-binding helper code, generated by the static linker",
    "__TEXT,__symbolstub1": "import stubs, generated by the static linker",
    "__TEXT,__gcc_except_tab": "compiler-generated exception tables (as .ARM.extab on Android)",
    "__TEXT,__ustring": "UTF-16 literals of CFString constants: iOS platform layer only",
    "__DATA,__lazy_symbol": "lazy import pointers, generated by the static linker",
    "__DATA,__nl_symbol_ptr": "non-lazy pointer slots, generated by the static linker; "
                              "the objects they point to are catalogued",
    "__DATA,__program_vars": "C runtime startup variables (crt1.o)",
    "__DATA,__cfstring": "CFString constants: iOS platform layer only",
    "__DATA,__objc_data": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_selrefs": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_classrefs": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_superrefs": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_const": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_classlist": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_protolist": "Objective-C metadata: iOS platform layer only",
    "__DATA,__objc_imageinfo": "Objective-C metadata: iOS platform layer only",
}

#: Excluded sections whose pointers still count as references: a string only
#: Objective-C metadata points to is platform data, not unreferenced.
PLATFORM_POINTERS = tuple(k for k in EXCLUDED_SECTIONS
                          if k.startswith("__DATA,__objc_") or k == "__DATA,__cfstring")
#: Catalogued sections whose words are scanned for pointers.
POINTER_ROWS = ("__DATA,__mod_init_func", "__DATA,__const", "__DATA,__data")

#: A compiled object's section -> the retail section the static linker puts
#: it in (coalesced sections are merged into their plain counterparts).
COMPILED_SECTIONS = {
    "__TEXT,__cstring": "__TEXT,__cstring",
    "__TEXT,__const": "__TEXT,__const",
    "__TEXT,__literal4": "__TEXT,__const",
    "__TEXT,__literal8": "__TEXT,__const",
    "__TEXT,__const_coal": "__TEXT,__const",
    "__DATA,__const": "__DATA,__const",
    "__DATA,__const_coal": "__DATA,__const",
    "__DATA,__data": "__DATA,__data",
    "__DATA,__datacoal_nt": "__DATA,__data",
    "__DATA,__mod_init_func": "__DATA,__mod_init_func",
    "__DATA,__bss": "__DATA,__bss",
    "__DATA,__common": "__DATA,__common",
}
CODE_SECTIONS = ("__TEXT,__text", "__TEXT,__textcoal_nt", "__TEXT,__StaticInit")

#: Trailing zero bytes a matched row may leave uncovered (alignment padding).
MAX_TAIL = 3

KINDS = {"object", "vtable", "typeinfo", "typeinfo_name", "vtt", "guard", "string",
         "literal", "padding", "init_array", "bss"}
STATUSES = {"pending", "matched", "excluded"}
LINKS = {"linked", "unlinked", "excluded"}


def plain(name: str) -> str:
    return name[1:] if name.startswith("_") else name


def full_name(section) -> str:
    return f"{section.segment},{section.name}"


@dataclass
class Row:
    address: int
    size: int
    section: str
    kind: str
    symbol: str = "-"
    aliases: list[str] = field(default_factory=list)
    source: str = "-"
    origin: str = "-"
    area: str = "-"
    how: str = "-"
    status: str = "pending"
    link: str = "unlinked"
    evidence: list[str] = field(default_factory=list)

    @property
    def end(self) -> int:
        return self.address + self.size


# -- the retail binary ------------------------------------------------------

class Functions:
    """The version's function table, looked up by any address inside a function."""

    def __init__(self, rows: list[dict]) -> None:
        self.rows = sorted(rows, key=lambda r: int(r["address"], 16))
        self.starts = [int(r["address"], 16) for r in self.rows]
        self.ends = [s + int(r["size"], 16) for s, r in zip(self.starts, self.rows)]
        areas: dict[str, Counter] = defaultdict(Counter)
        for row in self.rows:
            if row["origin"] == "game":
                areas[row["source_file"]][row["area"]] += 1
        self.areas = {source: counts.most_common(1)[0][0] for source, counts in areas.items()}

    def at(self, address: int) -> dict | None:
        index = bisect.bisect_right(self.starts, address) - 1
        if index >= 0 and address < self.ends[index]:
            return self.rows[index]
        return None


def catalogued(image: MachOFile, sections: dict[str, tuple[int, int]]) -> dict[str, object]:
    """The binary's catalogued sections, after checking them against SECTIONS."""
    result = {}
    for name, (address, size) in sections.items():
        section = image.section(*name.split(","))
        if section is None or (section.addr, section.size) != (address, size):
            raise SystemExit(f"{name}: the binary's section differs from SECTIONS")
        result[name] = section
    return result


def section_of(sections: dict[str, object], address: int) -> str | None:
    for name, section in sections.items():
        if section.contains(address):
            return name
    return None


def local_pointer_slots(image: MachOFile) -> dict[int, int]:
    """Local non-lazy pointer slot -> the address it holds."""
    slots = {}
    section = image.section("__DATA", "__nl_symbol_ptr")
    if section is None:
        return slots
    for index in range(section.size // 4):
        entry = section.reserved1 + index
        if entry < len(image.indirect) and image.indirect[entry] & INDIRECT_SYMBOL_LOCAL:
            slots[section.addr + index * 4] = image.word(section.addr + index * 4)
    return slots


def guard_slots(image: MachOFile, references: list[tuple[int, int, bool]]) -> set[int]:
    """Words of ``__data`` that repeat a pointer slot the code reads elsewhere.

    Each is another unit's slot for the same hidden variable, a word of its
    own although nothing reads it: a row starts at it.
    """
    section = image.section("__DATA", "__data")
    if section is None:
        return set()
    held = {image.word(t) for _, t, direct in references
            if direct and section.contains(t) and t % 4 == 0 and t + 4 <= section.end}
    held = {v for v in held if section.contains(v)}
    return {a for a in range(section.addr + 3 & ~3, section.end - 3, 4) if image.word(a) in held}


def code_references(image: MachOFile, functions: Functions) -> list[tuple[int, int, bool]]:
    """(function start, target, direct) for every PC-relative literal the code resolves.

    ``ldr rT, [pc, #n]`` loads an offset; ``add rD, pc, rT`` or ``ldr rD, [pc,
    rT]`` adds the PC (the instruction's address + 8). A target that is a
    local non-lazy pointer slot is followed to the address it holds
    (``direct`` False: another translation unit's object, reached through a
    pointer).
    """
    text = image.section("__TEXT", "__text")
    lo = text.addr
    code = image.read(lo, text.size)
    words = struct.unpack(f"<{text.size // 4}I", code[:text.size // 4 * 4])
    slots = local_pointer_slots(image)
    found = []
    for start, end in zip(functions.starts, functions.ends):
        registers: dict[int, int] = {}
        for address in range(start, min(end, text.end) & ~3, 4):
            word = words[(address - lo) // 4]
            if (word & 0x0F7F0000) == 0x051F0000:                      # ldr rT, [pc, #+-n]
                offset = word & 0xFFF
                literal = address + 8 + (offset if word & 0x00800000 else -offset)
                if lo <= literal < text.end - 3:
                    registers[(word >> 12) & 15] = words[(literal & ~3) - lo >> 2]
                continue
            target = None
            if (word & 0x0FEF0FF0) == 0x008F0000 and (word & 15) in registers:   # add rD, pc, rM
                target = (registers[word & 15] + address + 8) & MASK
            elif (word & 0x0FFF0FF0) == 0x079F0000 and (word & 15) in registers:  # ldr rD, [pc, rM]
                target = (registers[word & 15] + address + 8) & MASK
            if target is not None:
                if target in slots:
                    found.append((start, slots[target], False))
                else:
                    found.append((start, target, True))
            if (word & 0x0F000000) == 0x0B000000:                      # bl: r0-r3, r12, lr
                for register in (0, 1, 2, 3, 12, 14):
                    registers.pop(register, None)
            registers.pop((word >> 12) & 15, None)
    return found


def data_pointers(image: MachOFile, names: tuple[str, ...]) -> list[tuple[int, int]]:
    """(word address, value) of every aligned word of the named sections."""
    result = []
    for name in names:
        section = image.section(*name.split(","))
        if section is None or section.zerofill:
            continue
        start = (section.addr + 3) & ~3
        count = (section.end - start) // 4
        values = struct.unpack(f"<{count}I", image.read(start, count * 4))
        result += [(start + 4 * i, v) for i, v in enumerate(values)]
    return result


def cstring_chunks(data: bytes) -> list[tuple[int, int]]:
    """Split a ``__cstring`` section into strings; trailing NUL runs stay with them."""
    chunks, start, index = [], 0, 0
    while index < len(data):
        if data[index] == 0:
            end = index
            while end < len(data) and data[end] == 0:
                end += 1
            chunks.append((start, end))
            start = index = end
        else:
            index += 1
    if start < len(data):
        chunks.append((start, len(data)))
    return chunks


def build_rows(image: MachOFile, sections: dict[str, object], names: dict[int, list[str]],
               boundaries: set[int]) -> list[Row]:
    rows: list[Row] = []
    for name, section in sections.items():
        if name == "__TEXT,__cstring":
            data = image.read(section.addr, section.size)
            for begin, end in cstring_chunks(data):
                rows.append(Row(section.addr + begin, end - begin, name,
                                anonymous_kind(data[begin:end])))
            continue
        if name == INIT_SECTION:
            rows += [Row(a, 4, name, "init_array") for a in range(section.addr, section.end, 4)]
            continue
        cuts = sorted({section.addr, section.end} |
                      {b for b in boundaries if section.addr < b < section.end})
        for begin, end in zip(cuts, cuts[1:]):
            symbols = names.get(begin)
            if name in ZEROFILL:
                kind = "bss"
            elif symbols:
                kind = name_kind(symbols[0])
            else:
                kind = None
            if kind is not None:
                rows.append(Row(begin, end - begin, name, kind,
                                symbols[0] if symbols else "-", symbols[1:] if symbols else []))
            elif name == "__TEXT,__const":
                data = image.read(begin, end - begin)
                rows += [Row(begin + b, e - b, name, k) for b, e, k in split_anonymous(data)]
            else:
                rows.append(Row(begin, end - begin, name, "object"))
    return rows


# -- ownership ---------------------------------------------------------------

def vote(functions: list[dict], game_wins: bool = True) -> tuple[str, str] | None:
    """(origin, source file) the referring functions give, or None.

    With ``game_wins`` any game function makes the object game data of the
    most frequent game source; otherwise the most frequent origin wins.
    Unattributed functions (origin ``-``) say nothing.
    """
    known = [f for f in functions if f["origin"] != "-"]
    if not known:
        return None
    game = [f for f in known if f["origin"] == "game"]
    if game_wins and game:
        origin = "game"
    else:
        origin = Counter(f["origin"] for f in known).most_common(1)[0][0]
    members = [f for f in known if f["origin"] == origin]
    return origin, Counter(f["source_file"] for f in members).most_common(1)[0][0]


def parent_order(parent) -> tuple[int, int]:
    """A fixed order for a row's parents: Objective-C first, then by row.

    The parent set mixes row indices with the string ``objc``, whose hash
    changes per run, so iterating it unsorted made vote ties flip.
    """
    return (0, 0) if parent == "objc" else (1, parent)


def assign_owners(rows: list[Row], functions: Functions, direct: dict[int, list[dict]],
                  indirect: dict[int, list[dict]], pointed: dict[int, list[dict]],
                  parents: dict[int, set], foreign: frozenset[str] | set[str] = frozenset()) -> None:
    def own(row: Row, result: tuple[str, str] | None, how: str) -> bool:
        if result is None:
            return False
        row.origin, row.source = result
        row.area = functions.areas.get(row.source, "-") if row.origin == "game" else "-"
        if row.origin == "game" and row.area == "-":
            row.area = classify(row.symbol if row.symbol != "-" else "", row.source).area or "-"
        row.how = how
        return True

    for index, row in enumerate(rows):
        if row.symbol in foreign and classify(row.symbol).origin == "game":
            row.how = "name"
            continue
        if row.symbol != "-":
            library = classify(row.symbol).origin
            if library != "game":
                sources = [f for f in direct.get(index, []) + pointed.get(index, [])
                           if f["origin"] == library]
                row.origin, row.how = library, "name"
                row.source = Counter(f["source_file"] for f in sources).most_common(1)[0][0] \
                    if sources else "-"
                continue
        if own(row, vote(direct.get(index, [])), "code"):
            continue
        own(row, vote(pointed.get(index, []), game_wins=False), "pointers")
    changed = True
    while changed:
        changed = False
        for index, row in enumerate(rows):
            if row.how != "-":
                continue
            owners = [{"origin": "objc", "source_file": "-"} if p == "objc" else
                      {"origin": rows[p].origin, "source_file": rows[p].source}
                      for p in sorted(parents.get(index, ()), key=parent_order)
                      if p == "objc" or rows[p].how != "-"]
            if own(row, vote(owners), "table") or own(row, vote(indirect.get(index, [])),
                                                       "pointer-slot"):
                changed = True


# -- matching ----------------------------------------------------------------

@dataclass
class Piece:
    """A compiled atom placed at a retail address by evidence."""

    source: str           # the source file (base name) whose object emitted it
    section: str          # retail section
    compiled: int         # atom start in the object
    size: int
    address: int          # retail address
    obj: object = field(repr=False, default=None)
    verified: bool = False
    reason: str = ""

    @property
    def end(self) -> int:
        return self.address + self.size


def is_linked(row: Row) -> bool:
    """The linking rule: matched, and verified by its own source's compiled object."""
    return row.status == "matched" and row.source in row.evidence


def atom_bounds(image: MachOFile, section, target: int) -> tuple[int, int]:
    """The compiled atom around *target*: a string, or symbol to next symbol."""
    if section.name == "__cstring":
        data = image.read(section.addr, section.size)
        offset = target - section.addr
        start = data.rfind(b"\0", 0, offset) + 1
        end = data.find(b"\0", offset)
        return section.addr + start, section.addr + (end + 1 if end >= 0 else section.size)
    values = sorted({s.value for s in image.symbols if s.defined and s.sect == section.index
                     and not s.name.startswith("L")})
    index = bisect.bisect_right(values, target) - 1
    start = values[index] if index >= 0 else section.addr
    end = values[index + 1] if index + 1 < len(values) else section.end
    return start, end


class Matcher:
    def __init__(self, image: MachOFile, sections: dict[str, object], retail_names: dict[str, int],
                 functions: Functions) -> None:
        self.image = image
        self.sections = sections
        self.retail_names = retail_names
        self.functions = functions
        self.pieces: dict[tuple[str, int], Piece] = {}
        self.conflicts: list[str] = []
        self.unverified: list[str] = []
        self.followers: set[tuple[str, int]] = set()        # slots placed by the variable before
        #: Pieces placed by a function of the unit's own row, not by an inline copy.
        self.settled: set[tuple[str, int]] = set()
        self.objects: dict[str, object] = {}        # source -> its compiled object
        self.link_order: dict[str, float] = {}      # source -> place in retail's code
        self.guard_words: set[int] = set()      # retail's slots for singleton guards
        self.library: dict[str, int] = {}       # variables of libraries, located by their users

    # placement

    def place(self, source: str, obj, compiled_target: int, retail_target: int,
              own: bool = True) -> None:
        image = obj.image
        section = image.section_for_address(compiled_target)
        if section is None:
            return
        compiled_name = full_name(section)
        if compiled_name in CODE_SECTIONS or section.name in ("__nl_symbol_ptr", "__la_symbol_ptr",
                                                              "__picsymbolstub4", "__symbol_stub4",
                                                              "__pointers"):
            return
        start, end = atom_bounds(image, section, compiled_target)
        slots: list[int] = []
        if section.name == "__data":
            # A hidden symbol's pointer slot is a word of its own, not part of
            # the variable before it.
            if compiled_target in obj.hidden_slots:
                start, end = compiled_target, compiled_target + 4
            else:
                slots = [a for a in obj.hidden_slots if compiled_target < a < end]
                end = min(slots + [end])
                start = max([a + 4 for a in obj.hidden_slots if start <= a < compiled_target] + [start])
        address = retail_target - (compiled_target - start)
        key = (source, start)
        piece = self.pieces.get(key)
        if piece is not None:
            if piece.address != address and key not in self.followers \
                    and (own or key not in self.settled):
                self.conflicts.append(f"{source} {compiled_name}+{start - section.addr:#x}: "
                                      f"{piece.address:#x} and {address:#x}")
                piece.reason = "conflicting placements"
            elif own and key in self.followers and piece.address != address:
                # The unit's own function reads the slot: that says where it
                # is, whatever order our compiler gave the slots.
                piece.address = address
                self.followers.discard(key)
                self.settled.add(key)
            return
        retail_section = COMPILED_SECTIONS.get(compiled_name)
        piece = Piece(source, retail_section or compiled_name, start, end - start, address, obj)
        actual = section_of(self.sections, address)
        if retail_section is None:
            piece.reason = f"compiled section {compiled_name} has no catalogued counterpart"
        elif actual != retail_section or section_of(self.sections, piece.end - 1) != retail_section:
            piece.reason = f"compiled {compiled_name} placed in retail {actual}"
        self.pieces[key] = piece
        if own:
            self.settled.add(key)
        # The slots after a variable follow it in retail too. That decides
        # their place: a function another unit supplied uses that unit's slot.
        for slot in slots:
            self.followers.add((source, slot))
            self.pieces[(source, slot)] = Piece(source, piece.section, slot, 4,
                                                address + slot - start, obj, reason=piece.reason)

    def placed(self, source: str, compiled: int) -> int | None:
        for (owner, start), piece in self.pieces.items():
            if owner == source and start <= compiled < start + piece.size and not piece.reason:
                return piece.address + compiled - start
        return None

    # comparison

    def resolve(self, piece: Piece, compiled: int) -> tuple[str, int | None]:
        """What a compiled address is, and the retail address it must be (None: any string)."""
        image = piece.obj.image
        section = image.section_for_address(compiled)
        if section is None:
            return "nothing", None
        name = full_name(section)
        if name in CODE_SECTIONS:
            symbols = [s for s in image.symbols if s.defined and s.sect == section.index
                       and s.value <= compiled and not s.name.startswith("L")]
            if not symbols:
                return "code", None
            symbol = max(symbols, key=lambda s: s.value)
            base = self.retail_names.get(plain(symbol.name))
            return plain(symbol.name), None if base is None else base + compiled - symbol.value
        if section.name == "__cstring":
            return "string", -1
        return f"{name}+{compiled - section.addr:#x}", self.placed(piece.source, compiled)

    def verify(self, piece: Piece) -> None:
        if piece.reason:
            return
        image = piece.obj.image
        section = image.section_for_address(piece.compiled)
        if piece.section in ZEROFILL:
            piece.verified = True       # placement and size only: no bytes exist
            return
        ours = image.read(piece.compiled, piece.size)
        theirs = self.image.read(piece.address, piece.size)
        if section.name == "__cstring":
            piece.verified = ours == theirs
            piece.reason = "" if piece.verified else "string differs"
            return
        masked: set[int] = set()
        for reloc in section.relocations:
            offset = section.addr + reloc.address - piece.compiled
            if not 0 <= offset < piece.size:
                continue
            if reloc.type != ARM_RELOC_VANILLA or reloc.length != 2 or reloc.pcrel \
                    or offset + 4 > piece.size:
                piece.reason = f"+{offset:#x}: unsupported relocation type {reloc.type}"
                return
            word = struct.unpack_from("<I", ours, offset)[0]
            retail_word = struct.unpack_from("<I", theirs, offset)[0]
            if reloc.scattered:
                what, expected = self.resolve(piece, reloc.value)
                addend = (word - reloc.value) & MASK
            elif reloc.extern:
                symbol = image.symbols[reloc.symbolnum]
                what, addend = plain(symbol.name), word
                expected = self.retail_names.get(what)
                if not symbol.defined and offset + piece.address in self.image.binds:
                    # An import: retail's word is filled at load time, by name.
                    held, held_addend = self.image.binds[offset + piece.address]
                    if (plain(held), held_addend & MASK) != (what, addend):
                        piece.reason = f"+{offset:#x}: bound to {plain(held)}, ours to {what}"
                        return
                    masked.update(range(offset, offset + 4))
                    continue
                if expected is None and symbol.defined:
                    _, expected = self.resolve(piece, symbol.value)
            else:
                what, expected = self.resolve(piece, word)
                addend = 0
            if expected == -1:          # a string: the same text at the retail pointer
                target = word if not reloc.extern else None
                if target is None or section_of(self.sections, retail_word) != "__TEXT,__cstring" \
                        or self.image.cstring(retail_word) != image.cstring(target):
                    piece.reason = f"+{offset:#x}: points to a different string"
                    return
            elif expected is None:
                piece.reason = f"+{offset:#x}: pointer to {what} has no verified retail address"
                return
            elif (expected + addend) & MASK != retail_word:
                piece.reason = f"+{offset:#x}: pointer to {what} differs"
                return
            masked.update(range(offset, offset + 4))
        for position in range(piece.size):
            if position not in masked and ours[position] != theirs[position]:
                piece.reason = f"bytes differ at +{position:#x}"
                return
        piece.verified = True


def data_pairs(matcher: Matcher, piece: Piece) -> list[tuple[int, int]]:
    """(compiled target, retail target) of each data pointer in a placed atom.

    Only an atom whose other bytes all equal retail's gives any: its
    pointers then say where the atoms they reach are (the strings of a
    table, for example).
    """
    image = piece.obj.image
    section = image.section_for_address(piece.compiled)
    if piece.reason or piece.section in ZEROFILL or section.name == "__cstring":
        return []
    ours = image.read(piece.compiled, piece.size)
    theirs = matcher.image.read(piece.address, piece.size)
    pointers: set[int] = set()
    pairs = []
    for reloc in section.relocations:
        offset = section.addr + reloc.address - piece.compiled
        if not 0 <= offset <= piece.size - 4:
            continue
        if reloc.type != ARM_RELOC_VANILLA or reloc.length != 2 or reloc.pcrel:
            return []
        pointers.update(range(offset, offset + 4))
        word = struct.unpack_from("<I", ours, offset)[0]
        held = struct.unpack_from("<I", theirs, offset)[0]
        if reloc.extern:
            symbol = image.symbols[reloc.symbolnum]
            if not symbol.defined:
                continue
            target, addend = symbol.value, word
        elif reloc.scattered:
            target, addend = reloc.value, (word - reloc.value) & MASK
        else:
            target, addend = word, 0
        pairs.append((target, (held - addend) & MASK))
    if any(ours[k] != theirs[k] for k in range(piece.size) if k not in pointers):
        return []
    return [(target, held) for target, held in pairs if section_of(matcher.sections, held)]


def literal_pairs(obj, index: int, where: int, image: MachOFile) -> list[tuple[int, int]]:
    """(compiled target, retail target) of each PC-relative literal of a function."""
    start, end = obj.extent(index)
    relocations = obj.relocations(index)
    pairs = []
    k = 0
    while k < len(relocations):
        reloc = relocations[k]
        k += 1
        if reloc.type not in (ARM_RELOC_SECTDIFF, ARM_RELOC_LOCAL_SECTDIFF) or not reloc.scattered \
                or not start <= reloc.address < end:
            continue
        if k >= len(relocations) or relocations[k].type != ARM_RELOC_PAIR:
            continue
        base = relocations[k].value
        k += 1
        if not start <= base < end:
            continue
        ours = struct.unpack_from("<I", obj.image.read(reloc.address, 4))[0]
        theirs = image.word(where + reloc.address - start)
        # ARM reads pc as the instruction's address + 8: the literal holds
        # target - (anchor + 8), where the PAIR names the anchor.
        pairs.append(((ours + base + 8) & MASK, (theirs + where + base - start + 8) & MASK))
    return pairs


def initializer_pairs(obj, verified: dict[str, int]) -> list[tuple[int, int]]:
    """(compiled entry, retail address of its verified initializer) of __mod_init_func."""
    image = obj.image
    section = image.section("__DATA", "__mod_init_func")
    if section is None:
        return []
    pairs = []
    for reloc in section.relocations:
        if reloc.type != ARM_RELOC_VANILLA or reloc.extern or reloc.scattered:
            continue
        entry = section.addr + reloc.address
        target = image.word(entry)
        names = [plain(s.name) for s in image.symbols if s.defined and s.value == target
                 and s.sect != section.index]
        for name in names:
            if name in verified:
                pairs.append((entry, verified[name]))
    return pairs


#: Exit callbacks and static initialisers lie apart from their unit's other code.
STARTUP_CODE = ("__tcf_", "_GLOBAL__", "_Z41__static", "_ZL41__static")


def place_guard_slots(matcher: Matcher, units: list[tuple[str, object]],
                      words: list[int]) -> int:
    """Place the pointer slots of singleton guards that no retail function reads.

    *units* are (source, object) in link order. A unit whose inline singleton
    the linker took from another unit still keeps the guard's pointer slot,
    after the last variable of its own ``__data``. So between the last
    variable of one unit and the first of the next lie the slots of the first,
    then those of the units in between that have no variable. *words* are
    retail's guard slots (``guard_slots``): ours are placed only when the gap
    holds exactly as many. Placement proves nothing by itself: each slot must
    still hold its own guard's address.
    """
    placed = 0
    end = None
    waiting: list[tuple[str, object, int]] = []
    for source, obj in units:
        section = obj.image.section("__DATA", "__data")
        variables = [piece for key, piece in matcher.pieces.items()
                     if key[0] == source and key in matcher.settled and not piece.reason
                     and piece.compiled not in obj.hidden_slots
                     and piece.section == "__DATA,__data"
                     and section is not None and section.addr <= piece.compiled < section.end]
        if variables:
            if end is not None and waiting:
                start = min(v.address for v in variables)
                between = [a for a in words if end <= a < start]
                if len(between) == len(waiting):
                    for address, (name, unit, slot) in zip(between, waiting):
                        # A copy the linker took from another unit reads that
                        # unit's slot: only this unit's own functions say more
                        # about its slot than its place does.
                        if (name, slot) not in matcher.settled:
                            matcher.pieces[(name, slot)] = Piece(
                                name, "__DATA,__data", slot, 4, address, unit)
                            placed += 1
            waiting, end = [], max(v.end for v in variables)
        waiting += [(source, obj, slot) for slot, name in sorted(obj.hidden_slots.items())
                    if name.startswith("_ZGV")]
    return placed


def match(matcher: Matcher, version: versions.Version, work: Path,
          experiment: bool = False) -> Counter:
    """Place and verify every compiled atom the verified functions give evidence for."""
    from .ipad_check import ObjectFile, check_function, retail

    target = retail()
    stats: Counter = Counter()
    # Evidence comes from functions reuse.tsv records as verified (shared or
    # refs) that the checker verifies again now, at the recorded address: the
    # committed table's check can then prove every evidence source from
    # reuse.tsv. An experiment (other objects, such as other flags) may use
    # any function the checker verifies at its paired address instead.
    reuse = read_tsv(version.config / "reuse.tsv")
    found = {r["symbol"]: int(r["address"], 16) for r in reuse if r["address"] != "-"}
    recorded = {r["symbol"] for r in reuse if r["reuse"] in ("shared", "refs")}
    verified = {Path(r["source"]).name for r in reuse
                if r["reuse"] in ("shared", "refs") and r["address"] != "-"}
    # A static callback's name says which function it is only in the unit its row names.
    owners = {r["symbol"]: r["source"] for r in reuse if r["source"] != "-"}
    callbacks = {r["symbol"]: r["source"] for r in reuse if r["symbol"].startswith("__tcf_")}
    init_rows = {matcher.image.word(a): a for a in range(*_range(matcher.sections[INIT_SECTION]), 4)}
    # A verified function's local pointer slot that retail fills with an
    # address places the variable the compiled slot names (in whichever
    # object defines it) there.
    held_by_slots: list[tuple[str, int]] = []
    users: dict[str, set[str]] = defaultdict(set)
    objects: dict[str, object] = {}
    text_order: dict[str, float] = {}     # source -> its middle own function in retail
    for source in sorted({r["source"] for r in reuse if r["source"] != "-"}):
        path = work / (Path(source).stem + ".o")
        if not path.exists():
            raise SystemExit(f"missing {path}: run python tools/ipad_reuse.py")
        if path.stat().st_mtime < (ROOT / source).stat().st_mtime:
            raise SystemExit(f"{path} is older than {source}: run python tools/ipad_reuse.py")
        obj = ObjectFile(path, path.with_suffix(".ual.s"))
        base = Path(source).name
        objects[base] = obj
        if base not in verified and not experiment:
            continue        # no function of its own row is verified: no evidence from it
        own_code = {plain(s.name) for s in obj.image.symbols if s.defined and not s.weak
                    and obj.text is not None and s.sect == obj.text.index}
        confirmed = {}
        # An inline copy that the image kept from another unit uses that unit's
        # data: this unit's own functions decide first where a piece lies.
        for index, (_, name) in sorted(enumerate(obj.functions),
                                       key=lambda item: owners.get(item[1][1], source) != source):
            if callbacks.get(name, source) != source:
                continue
            address = found.get(name, target.by_name.get(name))
            if address is None or name in confirmed or (name not in recorded and not experiment):
                continue
            result = check_function(obj, index, target, address)
            if result.verdict not in ("EXACT", "REFS"):
                if name in recorded:
                    matcher.unverified.append(f"{source} {name}: reuse.tsv records it verified, "
                                              f"the checker now says {result.verdict} at "
                                              f"{address:#x} ({result.detail})")
                    stats["functions recorded verified but not verified now"] += 1
                continue
            stats["verified functions (EXACT or REFS)"] += 1
            confirmed[name] = address
            for item in result.unchecked:
                text = item.split(": ", 1)[-1]
                held_name, _, held = text[len("pointer to "):].partition(" -> retail @")
                if text.startswith("pointer to ") and held:
                    held_by_slots.append((held_name, int(held, 16)))
                    users[held_name].add(name)
            for compiled, retail_target in literal_pairs(obj, index, address, matcher.image):
                if obj.describe(compiled)[0] in CHECKED_KINDS:
                    continue
                stats["literals of verified functions"] += 1
                # Which unit's copy of an inline function the linker kept is
                # not known, so it does not settle a guard slot.
                matcher.place(base, obj, compiled, retail_target,
                              own=owners.get(name, source) == source
                              and (name in own_code or compiled not in obj.hidden_slots))
        own_places = [address for name, address in confirmed.items() if name in own_code
                      and owners.get(name) == source and not name.startswith(STARTUP_CODE)]
        if own_places:
            text_order[base] = sorted(own_places)[len(own_places) // 2]
        for entry, initializer in initializer_pairs(obj, confirmed):
            if initializer in init_rows:
                matcher.place(base, obj, entry, init_rows[initializer])
    definitions: dict[str, list[tuple[str, object, int, bool]]] = defaultdict(list)
    for base, obj in objects.items():
        for symbol in obj.image.symbols:
            if symbol.defined and not symbol.name.startswith("L"):
                definitions[plain(symbol.name)].append((base, obj, symbol.value, symbol.weak))
    places: dict[str, set[int]] = defaultdict(set)
    for held_name, held in held_by_slots:
        places[held_name].add(held)
    addresses = Counter(next(iter(p)) for p in places.values() if len(p) == 1)
    for address, name in versions.names(version).items():
        if name not in definitions and section_of(matcher.sections, address):
            matcher.library[name] = address
        elif section_of(matcher.sections, address):
            # Identified by analysis: the checker settles references to it by
            # name, so they do not show up among the slots above.
            held_by_slots.append((name, address))
    for held_name, where in places.items():
        # A library variable no object of ours defines: like a callee without
        # a compiled body, it counts as located when two or more verified
        # functions agree on one address that no other name holds.
        if held_name not in definitions and len(where) == 1 and len(users[held_name]) >= 2 \
                and addresses[next(iter(where))] == 1:
            matcher.library[held_name] = next(iter(where))
    for held_name, held in sorted(set(held_by_slots)):
        # One definition, or weak copies (guards, inline statics) that the
        # linker merged into the word retail's slots hold.
        found_in = definitions.get(held_name, ())
        if len(found_in) == 1 or all(weak for *_, weak in found_in):
            for base, obj, value, _ in found_in:
                if base not in verified:
                    continue        # evidence comes only from sources with a verified function
                stats["variables placed by pointer slots"] += 1
                matcher.place(base, obj, value, held)
    followed: set[tuple[str, int]] = set()
    while len(followed) < len(matcher.pieces):
        for key, piece in list(matcher.pieces.items()):
            if key in followed:
                continue
            followed.add(key)
            for compiled, held in data_pairs(matcher, piece):
                stats["atoms reached through data"] += 1
                matcher.place(piece.source, piece.obj, compiled, held)
    # A unit with startup code only follows the unit before it in the
    # initialiser order.
    initializers = version.config / "initializers.tsv"
    if initializers.exists():
        order = [(int(r["index"]), Path(r["source"]).name) for r in read_tsv(initializers)]
        for (before, previous), (index, base) in zip(order, order[1:]):
            if index == before + 1 and base not in text_order and base in verified \
                    and previous in text_order:
                text_order[base] = text_order[previous] + 0.5
    matcher.objects, matcher.link_order = objects, text_order
    stats["guard slots placed by link order"] = place_guard_slots(
        matcher, [(base, objects[base]) for base in sorted(text_order, key=text_order.get)],
        sorted(matcher.guard_words))
    for piece in matcher.pieces.values():
        matcher.verify(piece)
        stats["pieces verified" if piece.verified else "pieces rejected"] += 1
    return stats


#: Unverified references check_function reports that data verification
#: cannot settle: unlocated callees, local pointer slots, absolute words.
UNSETTLED = ("calls unlocated ", "base outside", "absolute reference")
POINTER_SECTIONS = ("__nl_symbol_ptr", "__la_symbol_ptr", "__pointers")
#: References ipad_check.py verifies by content, so no placed atom is needed.
CHECKED_KINDS = ("selector", "class", "cfstring", "exceptions")


def confirmed_references(version: versions.Version, work: Path) -> dict[str, int]:
    """Functions whose only unverified references are to data verified in place.

    A REFS function equals retail apart from references. When every one of
    them reaches a compiled atom that this tool placed at the matching retail
    address and verified byte for byte (pointers included; zerofill by
    placement and size), the references are settled as a link would settle
    them, and the function is exact. A local pointer slot is settled the
    same way: the variable it holds must be a verified atom (of whichever
    object defines it) at the address retail's slot holds. Returns
    symbol -> address.
    """
    from .ipad_check import ObjectFile, check_function, retail

    _, _, matcher = collect(version, work)
    target = retail()
    pieces: dict[str, list[Piece]] = defaultdict(list)
    for piece in matcher.pieces.values():
        if piece.verified:
            pieces[piece.source].append(piece)
    # Where verified atoms put each symbol they define.
    placed_symbols: dict[str, set[int]] = defaultdict(set)
    for piece in matcher.pieces.values():
        if not piece.verified:
            continue
        for symbol in piece.obj.image.symbols:
            if symbol.defined and piece.compiled <= symbol.value < piece.compiled + piece.size \
                    and piece.obj.image.section_for_address(symbol.value) is not None:
                placed_symbols[plain(symbol.name)].add(piece.address + symbol.value - piece.compiled)
    def is_settled(source: str, obj, index: int, address: int) -> bool:
        check = check_function(obj, index, target, address)
        if check.verdict == "DIFFERS":
            return False
        for item in check.unchecked:
            text = item.split(": ", 1)[-1]
            if text.startswith("__tcf_"):
                continue        # its own references are settled below
            if text.startswith(UNSETTLED):
                return False
            if text.startswith("pointer to "):
                held_name, _, held = text[len("pointer to "):].partition(" -> retail @")
                if not held or int(held, 16) != matcher.library.get(held_name) \
                        and placed_symbols.get(held_name) != {int(held, 16)}:
                    return False
        for compiled, retail_target in literal_pairs(obj, index, address, matcher.image):
            section = obj.image.section_for_address(compiled)
            if section is None:
                return False
            if full_name(section) in CODE_SECTIONS:
                callback = next((i for i, (a, n) in enumerate(obj.functions)
                                 if a == compiled and n.startswith("__tcf_")), None)
                if callback is not None and callback != index \
                        and not is_settled(source, obj, callback, retail_target):
                    return False
                continue        # check_function verified the reference itself
            if section.name in POINTER_SECTIONS or section.name == "__cstring" \
                    or compiled in obj.hidden_slots or obj.describe(compiled)[0] in CHECKED_KINDS:
                continue
            if not any(p.compiled <= compiled < p.compiled + p.size
                       and p.address + compiled - p.compiled == retail_target
                       for p in pieces[Path(source).name]):
                return False
        return True

    objects: dict[str, object] = {}
    result: dict[str, int] = {}
    for row in read_tsv(version.config / "reuse.tsv"):
        if row["reuse"] not in ("refs", "shared") or row["source"] == "-" or row["address"] == "-":
            continue
        source, address = row["source"], int(row["address"], 16)
        if source not in objects:
            path = work / (Path(source).stem + ".o")
            objects[source] = ObjectFile(path, path.with_suffix(".ual.s"))
        obj = objects[source]
        index = next((i for i, (_, n) in enumerate(obj.functions) if n == row["symbol"]), None)
        if index is not None and check_function(obj, index, target, address).verdict == "REFS" \
                and is_settled(source, obj, index, address):
            result[row["symbol"]] = address
    return result


def _range(section) -> tuple[int, int]:
    return section.addr, section.end


def apply_matches(rows: list[Row], pieces: list[Piece], image: MachOFile,
                  functions: Functions) -> None:
    verified = sorted((p for p in pieces if p.verified), key=lambda p: p.address)
    starts = [p.address for p in verified]
    longest = max((p.size for p in verified), default=0)
    for row in rows:
        lo = bisect.bisect_left(starts, row.address - longest)
        covering = [p for p in verified[lo:] if p.address < row.end and p.end > row.address]
        if not covering:
            continue
        if row.section in ZEROFILL:
            tail = min(MAX_TAIL, row.size)
        else:
            data = image.read(row.address, row.size)
            tail = min(MAX_TAIL, len(data) - len(data.rstrip(b"\0")))
        need, position = row.end - tail, row.address
        for piece in sorted(covering, key=lambda p: p.address):
            if piece.address > position:
                break
            position = max(position, piece.end)
        if position < need:
            continue
        row.status = "matched"
        row.evidence = sorted({p.source for p in covering})
        if row.symbol == "-" and len(row.evidence) == 1:
            # The single source whose compiled object emitted the unnamed row
            # at its retail address owns it (as data_catalogue does).
            row.source, row.origin, row.how = row.evidence[0], "game", "evidence"
            row.area = functions.areas.get(row.source, "-")
            if row.area == "-":
                row.area = classify("", row.source).area or "-"


def emits(obj, piece: Piece) -> bool:
    """Whether another unit's object holds a definition of the same atom."""
    if piece.section == "__TEXT,__cstring":
        section = obj.image.section("__TEXT", "__cstring")
        text = piece.obj.image.read(piece.compiled, piece.size)
        return section is not None and any(
            text == part + b"\0"
            for part in obj.image.read(section.addr, section.size).split(b"\0"))
    names = {s.name for s in piece.obj.image.symbols if s.defined and not s.name.startswith("L")
             and piece.compiled <= s.value < piece.compiled + piece.size}
    return not names or any(s.defined and s.name in names for s in obj.image.symbols)


def assign_emitters(rows: list[Row], pieces: list[Piece], objects: dict[str, object],
                    order: dict[str, float], areas: dict[str, str]) -> int:
    """Give matched data its class's file does not emit to the unit that does.

    An inline singleton lives in every object that uses it, not in its
    class's; the linker keeps the copy of the first one in link order.
    """
    at: dict[int, list[Piece]] = defaultdict(list)
    for piece in pieces:
        if piece.verified:
            at[piece.address].append(piece)
    changed = 0
    for row in rows:
        if row.origin != "game" or row.status != "matched" or row.source in row.evidence \
                or row.source not in objects:
            continue
        copies = at.get(row.address, [])
        emitters = [s for s in row.evidence if s in order and areas.get(s, "-") != "-"]
        if not copies or not emitters or any(emits(objects[row.source], p) for p in copies):
            continue
        row.source = min(emitters, key=order.get)
        row.area, row.how = areas[row.source], "emitter"
        changed += 1
    return changed


def finish(rows: list[Row]) -> None:
    for row in rows:
        if row.origin != "game" or row.kind == "padding":
            row.status = row.link = "excluded"
            row.evidence = []       # library data a game object also emits
        else:
            row.link = "linked" if is_linked(row) else "unlinked"


# -- the catalogue -----------------------------------------------------------

def located_names(version: versions.Version) -> dict[str, int]:
    """Functions a pointer may name although their own row is still pending.

    A destructor whose only open reference is its vtable, and that vtable,
    settle each other: a body that equals retail apart from references is
    where its vtable must point. So is a library function that names.tsv
    identifies and that no source of ours compiles.
    """
    reuse = read_tsv(version.config / "reuse.tsv")
    places: dict[str, set[int]] = defaultdict(set)
    for row in reuse:
        if row["reuse"] in ("shared", "refs") and row["address"] != "-" \
                and not row["symbol"].startswith("__tcf_"):
            places[row["symbol"]].add(int(row["address"], 16))
    compiled = {row["symbol"] for row in reuse}
    for address, name in versions.names(version).items():
        if name not in compiled:
            places[name].add(address)
    return {name: next(iter(where)) for name, where in places.items() if len(where) == 1}


def collect(version: versions.Version, work: Path | None,
            experiment: bool = False) -> tuple[list[Row], Counter, Matcher | None]:
    image = MachOFile.load(str(versions.binary(version)))
    sections = catalogued(image, SECTIONS[version.key])
    functions = Functions(read_tsv(version.functions))
    stats: Counter = Counter()

    names: dict[int, list[str]] = defaultdict(list)
    for symbol in image.defined_symbols():
        if section_of(sections, symbol.value):
            names[symbol.value].append(plain(symbol.name))
    # Library variables identified by analysis (names.tsv, outside the code).
    listed = {name: address for address, name in versions.names(version).items()
              if section_of(sections, address)}
    for name, address in listed.items():
        names[address].append(name)
    for value in names:
        names[value].sort(key=lambda n: (len(n), n))

    references = code_references(image, functions)
    pointers = data_pointers(image, POINTER_ROWS + PLATFORM_POINTERS)
    slots = local_pointer_slots(image)
    boundaries = set(names)
    boundaries |= {t for _, t, _ in references if section_of(sections, t)}
    boundaries |= {v for _, v in pointers if section_of(sections, v)}
    boundaries |= {v for v in slots.values() if section_of(sections, v)}
    guard_words = guard_slots(image, references)
    boundaries |= guard_words
    rows = build_rows(image, sections, names, boundaries)
    starts = [r.address for r in rows]

    def row_index(address: int) -> int | None:
        index = bisect.bisect_right(starts, address) - 1
        return index if index >= 0 and address < rows[index].end else None

    direct: dict[int, list[dict]] = defaultdict(list)
    indirect: dict[int, list[dict]] = defaultdict(list)
    for function_start, target, is_direct in references:
        index = row_index(target)
        if index is not None:
            (direct if is_direct else indirect)[index].append(functions.at(function_start))
            stats["code references" if is_direct else "pointer-slot references"] += 1
    pointed: dict[int, list[dict]] = defaultdict(list)
    parents: dict[int, set] = defaultdict(set)
    text = image.section("__TEXT", "__text")
    platform = {n: image.section(*n.split(",")) for n in PLATFORM_POINTERS}
    for where, value in pointers:
        source = row_index(where)
        if source is None and not any(s is not None and s.contains(where)
                                      for s in platform.values()):
            continue
        if text.contains(value):
            # A pointer into the code holds a function's start; an integer
            # (pixels of a bitmap, say) can equal any other code address.
            function = functions.at(value)
            if function is not None and source is not None \
                    and int(function["address"], 16) == value:
                pointed[source].append(function)
            continue
        target = row_index(value)
        if target is not None and target != source:
            parents[target].add(source if source is not None else "objc")
            stats["data pointers"] += 1
    for row in rows:
        if row.kind == "init_array":
            # Named after the initializer it calls, as on Android.
            function = functions.at(image.word(row.address))
            if function is not None and int(function["address"], 16) == image.word(row.address):
                row.symbol = function["symbol"]
    # What Android leaves out as library data is left out here too.
    foreign = {row["symbol"] for row in read_tsv(ROOT / "config" / "data.tsv")
               if row["status"] == "excluded" and row["symbol"] in listed} if listed else set()
    assign_owners(rows, functions, direct, indirect, pointed, parents, foreign)
    for previous, row in zip(rows, rows[1:]):
        if row.address in guard_words and row.how == "-":
            # Game data although nothing reads it: its unit follows the
            # variable before it (evidence may name the unit exactly).
            row.origin, row.how = "game", "neighbour"
            row.source, row.area = previous.source, previous.area

    matcher = None
    if work is not None:
        retail_names = {plain(s.name): s.value & ~1 for s in image.defined_symbols()}
        for row in functions.rows:
            retail_names.setdefault(row["symbol"], int(row["address"], 16))
        retail_names.update(located_names(version))
        matcher = Matcher(image, sections, retail_names, functions)
        matcher.guard_words = guard_words
        stats.update(match(matcher, version, work, experiment))
        apply_matches(rows, list(matcher.pieces.values()), image, functions)
        stats["rows given to the unit that emits them"] = assign_emitters(
            rows, list(matcher.pieces.values()), matcher.objects, matcher.link_order,
            functions.areas)
    finish(rows)
    return rows, stats, matcher


def table(rows: list[Row]) -> list[list[object]]:
    demangled = demangle_many(sorted({r.symbol for r in rows if r.symbol.startswith("_Z")}))
    return [[
        f"0x{r.address:08x}", f"0x{r.size:x}", r.section, r.kind, address_alignment(r.address),
        r.source, r.origin, r.area, "-", r.status, r.link, ",".join(r.evidence) or "-",
        r.symbol, ",".join(r.aliases) or "-", demangled.get(r.symbol, r.symbol),
    ] for r in rows]


# -- the committed table's check (CI: no binary needed) -----------------------

def check_rows(key: str, header: list[str], rows: list[dict],
               verified_sources: set[str]) -> list[str]:
    """Every inconsistency of a version's data table.

    *verified_sources* are the base names of the sources with a verified
    (``shared``/``refs``) function in the version's reuse.tsv: the only
    objects that can be evidence.
    """
    if header != HEADER:
        return [f"header {header} differs from {HEADER}"]
    if not rows:
        return ["the data table is empty"]
    sections = SECTIONS[key]
    order = list(sections)
    errors: list[str] = []
    covered: dict[str, list[tuple[int, int]]] = defaultdict(list)
    previous = None
    for row in rows:
        where = f"{row['address']} {row['symbol']}"
        try:
            address, size = int(row["address"], 16), int(row["size"], 16)
        except ValueError:
            errors.append(f"{where}: bad address or size")
            continue
        name = row["section"]
        if name not in sections:
            errors.append(f"{where}: unknown section {name}")
            continue
        if size <= 0:
            errors.append(f"{where}: empty row")
        if previous is not None:
            p_section, p_end = previous
            if order.index(name) < order.index(p_section):
                errors.append(f"{where}: sections out of order")
            elif name == p_section and address != p_end:
                errors.append(f"{where}: {'overlaps' if address < p_end else 'gap after'} "
                              f"the previous row")
        previous = (name, address + size)
        covered[name].append((address, address + size))
        if row["kind"] not in KINDS:
            errors.append(f"{where}: unknown kind {row['kind']}")
        if row["status"] not in STATUSES or row["link"] not in LINKS:
            errors.append(f"{where}: unknown status {row['status']}/{row['link']}")
        excluded = row["origin"] != "game" or row["kind"] == "padding"
        if excluded != (row["status"] == "excluded") or excluded != (row["link"] == "excluded"):
            errors.append(f"{where}: excluded status disagrees with origin/kind")
        if row["origin"] == "game" and "-" in (row["source_file"], row["area"]):
            errors.append(f"{where}: game data without a source file or area")
        zerofill = name in ZEROFILL
        if zerofill != (row["kind"] == "bss"):
            errors.append(f"{where}: zero-fill rows must be exactly the bss kind")
        if (name == INIT_SECTION) != (row["kind"] == "init_array") or \
                (name == INIT_SECTION and (size != 4 or address % 4)):
            errors.append(f"{where}: initializer entries are aligned words of {INIT_SECTION}")
        evidence = [] if row["evidence"] == "-" else row["evidence"].split(",")
        if row["status"] == "matched":
            if not evidence:
                errors.append(f"{where}: matched without evidence")
            for source in evidence:
                if source not in verified_sources:
                    errors.append(f"{where}: evidence {source} has no verified function")
        elif evidence:
            errors.append(f"{where}: evidence on a row that is not matched")
        if row["link"] == "linked" and (row["status"] != "matched"
                                        or row["source_file"] not in evidence):
            errors.append(f"{where}: linked without a match from its own source's object")
        if row["link"] == "unlinked" and row["status"] == "matched" \
                and row["source_file"] in evidence:
            errors.append(f"{where}: matched by its own source's object but not linked")
    for name, (start, size) in sections.items():
        spans = covered.get(name)
        if not spans:
            errors.append(f"{name}: no rows")
        elif spans[0][0] != start or spans[-1][1] != start + size:
            errors.append(f"{name}: rows cover {spans[0][0]:#x}..{spans[-1][1]:#x}, "
                          f"the section is {start:#x}..{start + size:#x}")
    return errors


def verified_sources(version: versions.Version) -> set[str]:
    return {Path(r["source"]).name for r in read_tsv(version.config / "reuse.tsv")
            if r["reuse"] in ("shared", "refs") and r["address"] != "-"}


# -- report ------------------------------------------------------------------

def summary(rows: list[Row]) -> list[str]:
    lines = [f"  {'section':24} {'rows':>6} {'bytes':>8} {'game rows':>9} {'game bytes':>10} "
             f"{'matched':>8} {'linked':>8}"]
    for name in dict.fromkeys(r.section for r in rows):
        members = [r for r in rows if r.section == name]
        game = [r for r in members if r.status != "excluded"]
        lines.append(f"  {name:24} {len(members):6} {sum(r.size for r in members):8} "
                     f"{len(game):9} {sum(r.size for r in game):10} "
                     f"{sum(r.size for r in game if r.status == 'matched'):8} "
                     f"{sum(r.size for r in game if r.link == 'linked'):8}")
    return lines


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--version", default="ipad")
    parser.add_argument("--work", type=Path, default=ROOT / "build" / "ipad-reuse",
                        help="the compiled objects of tools/ipad_reuse.py")
    parser.add_argument("--output", type=Path)
    parser.add_argument("--experiment", action="store_true",
                        help="any function the checker verifies is evidence, recorded in "
                             "reuse.tsv or not (needs --output: never the committed table)")
    args = parser.parse_args(argv)
    if args.experiment and args.output is None:
        parser.error("--experiment needs --output")
    version = versions.get(args.version)
    if version.key not in SECTIONS:
        raise SystemExit(f"no data catalogue for {version.key}: one of {', '.join(SECTIONS)}")
    rows, stats, matcher = collect(version, args.work, args.experiment)
    output = args.output or version.config / "data.tsv"
    write_tsv(output, HEADER, table(rows),
              command=f"python tools/version_data.py --version {version.key}")
    game = [r for r in rows if r.status != "excluded"]
    print(f"wrote {output} ({len(rows)} rows, {len(game)} game rows)")
    for line in summary(rows):
        print(line)
    print("  owners: " + ", ".join(f"{k} {v}" for k, v in
                                   Counter(r.how for r in game).most_common()))
    for key, count in sorted(stats.items()):
        print(f"  {key}: {count}")
    if matcher is not None:
        reasons = Counter(p.reason.split(":")[-1].strip() if p.reason.startswith("+") else p.reason
                          for p in matcher.pieces.values() if not p.verified)
        for reason, count in reasons.most_common(12):
            print(f"  REJECTED x{count}: {reason}")
        for line in (matcher.conflicts + matcher.unverified)[:20]:
            print(f"  {line}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

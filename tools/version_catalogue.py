"""Find another version's functions and pair them with the primary's.

    python tools/version_catalogue.py --version ipad

Writes ``config/versions/<key>/functions.tsv``: one row per function of the
version's code, with its address and size, and, where it is paired with a
function of the primary (Android) library, that function's address, name,
origin, gameplay area and source file. Needs both retail binaries; CI only
validates the committed table (``python tools/versions.py tables``).

The iPad binary is stripped of everything but exported and weak symbols, so
its functions are found from the code itself:

* starts: defined symbols, pointers in ``__DATA`` into ``__text`` (vtables,
  initializers, callbacks), ``BL`` targets, addresses that code takes
  PC-relatively (atexit callbacks), and ``push {..., lr}`` prologues that
  follow the end of a function or literal data;
* ends: the next start.

Pairs are made by evidence, never by guessing, and each row says how:

``compile`` the Android function, compiled by the iPad compiler, builds this
            function's bytes (config/versions/<key>/reuse.tsv); the row is
            ``matched`` when it is EXACT;
``symbol``  the same mangled name is defined in both binaries;
``string``  the only function on each side that loads a given string literal,
            or the mutual best match of the literal sets two functions load;
``order``   both binaries lay a translation unit's functions out in source
            order: between two paired functions, an unpaired run of the same
            length on both sides is paired position by position;
``call``    the same rule applied to the ordered calls of a paired function;
``vtable``  vtables of the same length whose paired slots agree pair their
            remaining slots.

``attributed_by`` says where a row's origin, area and source file come from:
``pair`` (its counterpart), ``neighbours`` (an unpaired run between two
paired functions of the same source file, whose own name stays unknown),
``symbol`` (a library name the binary keeps) or ``-`` (unknown: the row
counts in no total, see docs/VERSIONS.md).

The passes repeat until nothing changes. A proposal that conflicts with
another is dropped, so a function is paired at most once.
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
from .demangle import demangle_many
from .elf import ElfFile
from .macho import MachOFile
from .project import read_tsv, repo_path, write_tsv
from .provenance import classify

MIN_STRING = 3
SIZE_RATIO = (0.25, 4.0)
#: ARM code is about 1.44 times its Thumb counterpart; runs of unequal length
#: are extended only while each pair stays inside this band.
SIMILAR = (1.1, 1.9)
DATA_SECTIONS = (("__DATA", "__const"), ("__DATA", "__data"), ("__DATA", "__mod_init_func"),
                 ("__DATA", "__objc_const"))


@dataclass
class Function:
    address: int
    size: int
    strings: set[bytes] = field(default_factory=set)
    callees: list[int] = field(default_factory=list)
    stores: int = 0


# -- the version's functions (ARM-mode Mach-O) ------------------------------

def is_prologue(word: int) -> bool:
    """``push {..., lr}`` (``stmdb sp!``) with the always condition."""
    return (word & 0xFFFF0000) == 0xE92D0000 and bool(word & 0x4000)


def is_terminator(word: int) -> bool:
    return (word == 0xE12FFF1E                       # bx lr
            or word == 0xE1A0F00E                    # mov pc, lr
            or (word & 0xFFFF8000) == 0xE8BD8000     # pop {..., pc}
            or (word >> 24) == 0xEA                  # b
            or (word & 0xFFF0F000) == 0xE590F000     # ldr pc, [rN, #imm]
            or (word & 0x0FFFFFF0) == 0x012FFF10)    # bx rN


def bl_target(address: int, word: int) -> int | None:
    if (word >> 24) == 0xEB:
        imm = word & 0xFFFFFF
        if imm & 0x800000:
            imm -= 1 << 24
        return address + 8 + imm * 4
    return None


def falls_into(address: int, lo: int, word) -> bool:
    """Whether execution runs into ``address`` from the word before it.

    An integer in the data can equal a code address (0x60004, a pair of
    halfwords). It is no pointer when the code before it neither ends a
    function nor is padding, and no prologue starts there.
    """
    if address <= lo or is_prologue(word(address)):
        return False
    previous = word(address - 4)
    return previous >> 28 == 0xE and previous != 0xE1A00000 and not is_terminator(previous)


def taken_addresses(lo: int, hi: int, word) -> set[int]:
    """Functions whose address only code takes: ``ldr rX, =d; add rX, pc, rX``.

    The atexit callbacks of static objects are such functions. They follow a
    terminator or a literal pool. An exception landing pad is taken the same
    way, but one of its first three instructions, before any prologue, reads
    the frame (sp or r7).
    """
    found: set[int] = set()
    for address in range(lo, hi - 4, 4):
        load = word(address)
        if load & 0xFF7F0000 != 0xE51F0000:
            continue
        offset = load & 0xFFF
        literal = address + 8 + (offset if load & 0x00800000 else -offset)
        if literal % 4 or not lo <= literal < hi - 3:
            continue
        register = (load >> 12) & 15
        for use in range(address + 4, min(address + 64, hi), 4):
            add = word(use)
            if add & 0xFFFF0FFF == 0xE08F0000 | register:
                target = (word(literal) + use + 8) & 0xFFFFFFFF
                if lo + 4 <= target < hi and target % 4 == 0:
                    first, previous = word(target), word(target - 4)
                    frame = False
                    for early in range(target, min(target + 12, hi), 4):
                        if is_prologue(word(early)):
                            break
                        frame |= word(early) & 0x0C000000 == 0x04000000 and (word(early) >> 16) & 15 in (7, 13)
                    if not frame and first >> 28 == 0xE \
                            and (is_terminator(previous) or previous >> 28 != 0xE):
                        found.add(target)
                break
    return found


def branch_starts(lo: int, hi: int, word, starts: dict[int, str]) -> set[int]:
    """Starts reached only by a ``b`` from another function.

    A function that nothing calls with ``BL`` or points to, whose code
    follows a leaf without a prologue, hides inside its predecessor: a C2
    structor that only its C1 tail-calls, for example. A ``b`` whose target
    lies inside a different function, past that function's start and right
    after a terminator, is a tail call to a function of its own. Repeats
    until no new start appears, since each start can expose another.
    """
    found: set[int] = set()
    known = sorted(starts)
    while True:
        new: set[int] = set()
        for address in range(lo, hi, 4):
            current = word(address)
            if current >> 24 != 0xEA:
                continue
            imm = current & 0xFFFFFF
            if imm & 0x800000:
                imm -= 1 << 24
            target = address + 8 + imm * 4
            if not lo + 4 <= target < hi or target in starts or target in found:
                continue
            index = bisect.bisect_right(known, target) - 1
            if index < 0 or known[index] <= address < (known[index + 1] if index + 1 < len(known) else hi):
                continue                                   # same function
            if is_terminator(word(target - 4)):
                new.add(target)
        if not new:
            return found
        found |= new
        known = sorted(set(known) | new)


def macho_functions(image: MachOFile, extra: dict[int, str] | None = None) \
        -> tuple[dict[int, Function], dict[int, str]]:
    text = image.section("__TEXT", "__text")
    lo, hi = text.addr, text.end
    code = image.read(lo, text.size)
    words = struct.unpack(f"<{text.size // 4}I", code[:text.size // 4 * 4])
    word = lambda address: words[(address - lo) // 4]  # noqa: E731

    starts: dict[int, str] = {}
    for symbol in image.defined_symbols():
        if text.contains(symbol.value) and symbol.sect == text.index:
            starts[symbol.value & ~1] = symbol.name[1:] if symbol.name.startswith("_") else symbol.name
    for segment, name in DATA_SECTIONS:
        section = image.section(segment, name)
        if section is None:
            continue
        for address in range(section.addr, section.end, 4):
            value = image.word(address)
            if lo <= value < hi and value % 4 == 0 and not falls_into(value, lo, word):
                starts.setdefault(value, "")
    for address in range(lo, hi, 4):
        target = bl_target(address, word(address))
        if target is not None and lo <= target < hi:
            starts.setdefault(target, "")
    for address in range(lo + 4, hi, 4):
        current = word(address)
        if is_prologue(current) and address not in starts:
            previous = word(address - 4)
            if is_terminator(previous) or previous >> 28 != 0xE:
                starts.setdefault(address, "")

    for address in taken_addresses(lo, hi, word):
        starts.setdefault(address, "")

    # Functions identified by analysis (names.tsv) start where they are listed.
    for address in extra or ():
        if lo <= address < hi:
            starts.setdefault(address, "")
    starts.update(dict.fromkeys(branch_starts(lo, hi, word, starts), ""))
    ordered = sorted(starts)
    functions = {a: Function(a, (ordered[i + 1] if i + 1 < len(ordered) else hi) - a)
                 for i, a in enumerate(ordered)}

    cstring = image.section("__TEXT", "__cstring")
    stubs = {address: name[1:] if name.startswith("_") else name
             for address, name in image.stubs().items()}
    for start, function in functions.items():
        registers: dict[int, int] = {}
        for address in range(start, start + function.size, 4):
            current = word(address)
            if current >> 28 == 0xE and ((current & 0x0C100000) == 0x04000000      # str/strb
                                         or (current & 0x0E1000F0) == 0x000000B0  # strh
                                         or (current & 0x0FD00000) == 0x08800000  # stm ia
                                         or (current & 0x0FD00000) == 0x09000000):  # stmdb/push
                function.stores += 1
            target = bl_target(address, current)
            if target in functions:
                function.callees.append(target)
            elif target in stubs:
                function.strings.add(IMPORT + stubs[target].encode())
            if cstring.contains(current):
                add_string(function, image.cstring(current))
            if current >> 28 != 0xE:
                registers.clear()
                continue
            if (current & 0x0F7F0000) == 0x051F0000:          # ldr rT, [pc, #+-imm]
                offset = current & 0xFFF
                literal = address + 8 + (offset if current & 0x00800000 else -offset)
                if lo <= literal < hi - 3:
                    registers[(current >> 12) & 15] = word(literal & ~3)
                continue
            if (current & 0x0FE00010) == 0x00800000 and (current >> 16) & 15 == 15 \
                    and (current & 15) in registers:          # add rD, pc, rM
                value = (registers[current & 15] + address + 8) & 0xFFFFFFFF
                if cstring.contains(value):
                    add_string(function, image.cstring(value))
            registers.pop((current >> 12) & 15, None)
    return functions, starts


#: Calls to imported functions count as evidence like string literals; the
#: prefix keeps them apart from real strings.
IMPORT = b"\0call:"


def add_string(function: Function, text: bytes) -> None:
    if len(text) >= MIN_STRING:
        function.strings.add(text)


# -- the primary's functions (Thumb ELF) ------------------------------------

GOT = 0x004B0048


def elf_functions(elf: ElfFile, rows: list[dict]) -> dict[int, Function]:
    functions: dict[int, Function] = {}
    for row in rows:
        address = int(row["address"], 16) & ~1
        size = int(row["size"], 16)
        if address not in functions or size > functions[address].size:
            functions[address] = Function(address, size)
    rodata = elf.section(".rodata")
    lo, hi = rodata.sh_addr, rodata.sh_addr + rodata.sh_size
    plt = plt_names(elf)
    for start, function in functions.items():
        data = elf.read_at(start, function.size)
        for offset in range((4 - start % 4) % 4, len(data) - 3, 4):
            target = (GOT + struct.unpack_from("<I", data, offset)[0]) & 0xFFFFFFFF
            if lo <= target < hi:
                add_string(function, elf.read_at(target, 512).split(b"\0")[0])
        for offset in range(0, len(data) - 1, 2):
            half = struct.unpack_from("<H", data, offset)[0]
            if ((half & 0xF800) in (0x6000, 0x7000, 0x8000, 0x9000, 0xC000)
                    or (half & 0xFE00) in (0x5000, 0x5200, 0x5400) or (half & 0xFE00) == 0xB400):
                function.stores += 1
        for offset in range(0, len(data) - 3, 2):
            first, second = struct.unpack_from("<2H", data, offset)
            if (first & 0xF800) == 0xF000 and (second & 0xE800) == 0xE800:
                value = ((first & 0x7FF) << 12) | ((second & 0x7FF) << 1)
                if value & 0x400000:
                    value -= 1 << 23
                target = start + offset + 4 + value
                if not second & 0x1000:
                    target &= ~3
                if target in functions:
                    function.callees.append(target)
                elif target in plt:
                    function.strings.add(IMPORT + plt[target].encode())
    return functions


def plt_names(elf: ElfFile) -> dict[int, str]:
    """PLT entry address -> the imported name it calls (20-byte header, 12-byte entries)."""
    plt, rel = elf.section(".plt"), elf.section(".rel.plt")
    if plt is None or rel is None:
        return {}
    dynsym = [s for s in elf.symbols if s.table == ".dynsym"]
    result = {}
    for index in range(rel.sh_size // 8):
        info = struct.unpack_from("<I", elf.data, rel.sh_offset + index * 8 + 4)[0]
        if (info >> 8) < len(dynsym):
            result[plt.sh_addr + 20 + 12 * index] = dynsym[info >> 8].name
    return result


# -- pairing -----------------------------------------------------------------

class Pairing:
    def __init__(self, ours: dict[int, Function], theirs: dict[int, Function]) -> None:
        self.ours, self.theirs = ours, theirs
        self.forward: dict[int, int] = {}
        self.backward: dict[int, int] = {}
        self.how: dict[int, str] = {}
        #: Identified functions of ours (names.tsv) -> the counterpart of that
        #: name, or None: no other one is accepted, whatever order, calls or
        #: strings suggest.
        self.identified: dict[int, int | None] = {}

    def plausible(self, mine: int, other: int) -> bool:
        ratio = self.ours[mine].size / max(1, self.theirs[other].size)
        return SIZE_RATIO[0] <= ratio <= SIZE_RATIO[1]

    def similar(self, mine: int, other: int) -> bool:
        """Sizes in the ARM/Thumb ratio band, and about as many memory stores.

        Order alone cannot tell a function from its neighbour when one side
        inlined a function the other kept (the iPad inlines AnimObject's
        ChangeAnim and Restart), so the shape must agree too.
        """
        mine_f, other_f = self.ours[mine], self.theirs[other]
        ratio = mine_f.size / max(1, other_f.size)
        if not SIMILAR[0] <= ratio <= SIMILAR[1]:
            return False
        slack = max(1, (max(mine_f.stores, other_f.stores) + 3) // 4)
        return abs(mine_f.stores - other_f.stores) <= slack

    def accept(self, proposals: dict[int, set[int]], how: str, check_size: bool = True) -> int:
        """Accept every unambiguous proposal between two unpaired functions."""
        claimed = Counter(next(iter(v)) for v in proposals.values() if len(v) == 1)
        added = 0
        for mine, others in proposals.items():
            if len(others) != 1 or mine in self.forward:
                continue
            other = next(iter(others))
            if self.identified.get(mine, other) != other:
                continue
            if claimed[other] != 1 or other in self.backward:
                continue
            if check_size and not self.plausible(mine, other):
                continue
            self.forward[mine], self.backward[other], self.how[mine] = other, mine, how
            added += 1
        return added

    def align(self, mine: list[int], theirs: list[int], proposals: dict[int, set[int]]) -> None:
        """Between two neighbouring pairs, unpaired runs pair in order.

        Two paired functions that follow each other on this side anchor a
        run when their counterparts follow each other on the other side too,
        with no paired function between them. The objects are linked in a
        different order, so each run is judged on its own.
        """
        position = {}
        for index, address in enumerate(theirs):
            position.setdefault(address, index)
        paired_before = [0]
        for address in theirs:
            paired_before.append(paired_before[-1] + (address in self.backward))
        anchors = [(index, position[self.forward[address]]) for index, address in enumerate(mine)
                   if address in self.forward and self.forward[address] in position]
        runs = []
        for (i0, j0), (i1, j1) in zip(anchors, anchors[1:]):
            if j1 > j0 and paired_before[j1] - paired_before[j0 + 1] == 0:
                runs.append(((i0, j0), (i1, j1)))
        # From every anchor, the next functions on both sides are usually the
        # rest of the same translation unit: extend while the sizes agree.
        for i0, j0 in anchors:
            for step in (1, -1):
                k = 1
                while 0 <= i0 + step * k < len(mine) and 0 <= j0 + step * k < len(theirs):
                    a, b = mine[i0 + step * k], theirs[j0 + step * k]
                    if a in self.forward or b in self.backward or not self.similar(a, b):
                        break
                    proposals[a].add(b)
                    k += 1
        for (i0, j0), (i1, j1) in runs:
            gap = i1 - i0 - 1
            if gap <= 0 or j1 - j0 - 1 <= 0:
                continue
            if gap == j1 - j0 - 1:
                for k in range(1, gap + 1):
                    a, b = mine[i0 + k], theirs[j0 + k]
                    if a not in self.forward and b not in self.backward and self.similar(a, b):
                        proposals[a].add(b)
                continue
            # Unequal runs: extend from each anchor while the sizes agree.
            for step, (ia, ja) in ((1, (i0, j0)), (-1, (i1, j1))):
                k = 1
                while 0 < k <= min(gap, j1 - j0 - 1):
                    a, b = mine[ia + step * k], theirs[ja + step * k]
                    if a in self.forward or b in self.backward or not self.similar(a, b):
                        break
                    proposals[a].add(b)
                    k += 1

    # -- passes --

    def by_symbol(self, ours_names: dict[int, str], theirs_names: dict[str, int]) -> int:
        proposals = defaultdict(set)
        for address, name in ours_names.items():
            if name and name in theirs_names and address in self.ours:
                proposals[address].add(theirs_names[name])
        return self.accept(proposals, "symbol", check_size=False)

    def by_unique_string(self) -> int:
        ours_by, theirs_by = defaultdict(set), defaultdict(set)
        for address, function in self.ours.items():
            for text in function.strings:
                ours_by[text].add(address)
        for address, function in self.theirs.items():
            for text in function.strings:
                theirs_by[text].add(address)
        proposals = defaultdict(set)
        for text, mine in ours_by.items():
            other = theirs_by.get(text)
            if other and len(mine) == 1 and len(other) == 1:
                proposals[next(iter(mine))].add(next(iter(other)))
        return self.accept(proposals, "string")

    def by_string_set(self) -> int:
        theirs_by = defaultdict(set)
        for address, function in self.theirs.items():
            if address not in self.backward:
                for text in function.strings:
                    theirs_by[text].add(address)

        def best(strings: set[bytes], candidates, other_strings) -> tuple[float, int | None, bool]:
            scores = []
            for candidate in candidates:
                shared = len(strings & other_strings(candidate))
                if shared >= 2:
                    scores.append((shared / len(strings | other_strings(candidate)), candidate))
            if not scores:
                return 0.0, None, False
            scores.sort(reverse=True)
            unique = len(scores) == 1 or scores[0][0] > scores[1][0]
            return scores[0][0], scores[0][1], unique

        ours_by = defaultdict(set)
        for address, function in self.ours.items():
            if address not in self.forward:
                for text in function.strings:
                    ours_by[text].add(address)
        proposals = defaultdict(set)
        for address, function in self.ours.items():
            if address in self.forward or len(function.strings) < 2:
                continue
            candidates = set().union(*(theirs_by.get(t, set()) for t in function.strings))
            score, other, unique = best(function.strings, candidates,
                                        lambda c: self.theirs[c].strings)
            if other is None or not unique or score < 0.5:
                continue
            back = set().union(*(ours_by.get(t, set()) for t in self.theirs[other].strings))
            _, mine, unique_back = best(self.theirs[other].strings, back,
                                        lambda c: self.ours[c].strings)
            if mine == address and unique_back:
                proposals[address].add(other)
        return self.accept(proposals, "string")

    def by_order(self) -> int:
        proposals = defaultdict(set)
        self.align(sorted(self.ours), sorted(self.theirs), proposals)
        return self.accept(proposals, "order")

    def by_calls(self) -> int:
        proposals = defaultdict(set)
        for mine, other in list(self.forward.items()):
            self.align(self.ours[mine].callees, self.theirs[other].callees, proposals)
        return self.accept(proposals, "call")

    def by_vtables(self, ours: list[list[int]], theirs: list[list[int]]) -> int:
        by_length = defaultdict(list)
        for table in theirs:
            by_length[len(table)].append(table)
        proposals = defaultdict(set)
        for table in ours:
            matches = []
            for candidate in by_length.get(len(table), ()):
                agree = sum(1 for a, b in zip(table, candidate)
                            if a in self.forward and self.forward[a] == b)
                clash = any(a in self.forward and b and self.forward[a] != b
                            for a, b in zip(table, candidate))
                if agree and not clash:
                    matches.append(candidate)
            if len(matches) == 1:
                for a, b in zip(table, matches[0]):
                    if a and b and a not in self.forward and b not in self.backward:
                        proposals[a].add(b)
        return self.accept(proposals, "vtable")


def macho_vtables(image: MachOFile, functions: dict[int, Function]) -> list[list[int]]:
    """Runs of {0, 0 (no RTTI), slots...} in ``__DATA __const``."""
    section = image.section("__DATA", "__const")
    words = [image.word(a) for a in range(section.addr, section.end, 4)]
    tables = []
    index = 0
    while index < len(words) - 2:
        if words[index] == 0 and words[index + 1] == 0 and words[index + 2] in functions:
            slots = []
            k = index + 2
            while k < len(words) and (words[k] in functions or (words[k] == 0 and slots
                                                                  and k + 1 < len(words)
                                                                  and words[k + 1] in functions)):
                slots.append(words[k])
                k += 1
            tables.append(slots)
            index = k
        else:
            index += 1
    return tables


def elf_vtables(elf: ElfFile, functions: dict[int, Function]) -> list[list[int]]:
    tables = []
    for row in read_tsv(repo_path("config", "data.tsv")):
        if row["kind"] != "vtable":
            continue
        address, size = int(row["address"], 16), int(row["size"], 16)
        words = struct.unpack(f"<{size // 4}I", elf.read_at(address, size // 4 * 4))
        slots = [w & ~1 if (w & ~1) in functions else 0 for w in words[2:]]
        while slots and slots[-1] == 0:
            slots.pop()
        if slots:
            tables.append(slots)
    return tables


# -- the table -----------------------------------------------------------------

def build(version: versions.Version) -> tuple[list[list[object]], Counter]:
    image = MachOFile.load(str(versions.binary(version)))
    primary_path = versions.binary(versions.PRIMARY)
    elf = ElfFile.load(str(primary_path))
    rows = read_tsv(repo_path("config", "functions.tsv"))
    ours, names = macho_functions(image, versions.names(version))
    theirs = elf_functions(elf, rows)
    by_address: dict[int, dict] = {}
    by_name: dict[str, int] = {}
    for row in rows:
        address = int(row["address"], 16) & ~1
        by_address.setdefault(address, row)
        by_name.setdefault(row["symbol"], address)

    pairing = Pairing(ours, theirs)
    shared = compiled_pairs(version)
    # Compile-proven pairs are keyed by symbol: Android aliases C1/C2 (and
    # D1/D2) to one address, while the iPad has a body and a thunk, so two
    # iPad functions can share one Android counterpart.
    compiled_symbol: dict[int, str] = {}
    claims = Counter(address for address, _ in shared.values())
    for symbol, (address, _) in shared.items():
        android = symbol if symbol in by_name else structor_alias(symbol, by_name)
        if address in ours and android is not None and claims[address] == 1:
            other = by_name[android]
            pairing.forward[address], pairing.how[address] = other, "compile"
            pairing.backward.setdefault(other, address)
            compiled_symbol[address] = symbol
    # A function the iPad compiler builds EXACT at a unique address but that
    # has no Android row of its name (an iPad-only helper, or an inline or
    # weak copy Android never emitted out of line) is still compile-proven:
    # it is named and matched from its own source, with no counterpart.
    sources = {r["symbol"]: r["source"] for r in read_tsv(version.config / "reuse.tsv")}
    ipad_only: dict[int, str] = {}
    for symbol, (address, reuse) in shared.items():
        if reuse == "shared" and address in ours and claims[address] == 1 \
                and address not in compiled_symbol and sources.get(symbol, "-") != "-":
            ipad_only[address] = symbol
    pairing.by_symbol(names, by_name)
    for address, name in versions.names(version).items():
        android = name if name in by_name else structor_alias(name, by_name)
        pairing.identified[address] = by_name[android] if android is not None else None
    pairing.accept({address: {other} for address, other in pairing.identified.items()
                    if other is not None and address in ours}, "symbol", check_size=False)
    ours_tables, theirs_tables = macho_vtables(image, ours), elf_vtables(elf, theirs)
    while True:
        added = (pairing.by_unique_string() + pairing.by_string_set() + pairing.by_order()
                 + pairing.by_calls() + pairing.by_vtables(ours_tables, theirs_tables))
        if not added:
            break

    own_names = {a: n for a, n in names.items() if n}
    demangled = demangle_many([n for n in own_names.values() if n.startswith("_Z")]
                              + [r["symbol"] for r in rows if r["symbol"].startswith("_Z")])
    ordered = sorted(ours)
    located = neighbour_files(ordered, pairing.forward, by_address)
    table: list[list[object]] = []
    stats: Counter = Counter()
    for address in ordered:
        function = ours[address]
        other = pairing.forward.get(address)
        if address in ipad_only:
            symbol = ipad_only[address]
            source = Path(sources[symbol]).name
            kind = classify(symbol, source)
            origin, area = kind.origin or "-", kind.area or "-"
            counterpart, how, attributed, status = "-", "-", "compile", "matched"
        elif other is not None:
            row = by_address[other]
            origin, area, source, symbol = row["origin"], row["area"], row["source_file"], row["symbol"]
            symbol = compiled_symbol.get(address, symbol)
            counterpart, how, attributed = f"0x{int(row['address'], 16):08x}", pairing.how[address], "pair"
            match = shared.get(symbol)
            status = "matched" if match and match == (address, "shared") else "pending"
        else:
            symbol = own_names.get(address) or f"func_{version.tag}_{address:08x}"
            counterpart, how, status = "-", "-", "pending"
            if address in located:
                origin, area, source = located[address]
                attributed = "neighbours"
            else:
                origin = classify(symbol).origin if address in own_names else "-"
                attributed = "symbol" if origin not in ("game", None, "-") else "-"
                origin = origin if attributed == "symbol" else "-"
                area, source = "-", "-"
        stats[(origin, attributed)] += 1
        table.append([f"0x{address:08x}", f"0x{function.size:x}", origin, area, source, status,
                      counterpart, how, attributed, symbol, demangled.get(symbol, symbol)])
    return table, stats


def reverify(version: versions.Version, table: list[list[object]]) -> int:
    """Demote matched rows that no longer verify against this table's own names.

    A function's check depends on where the catalogue names its callees (a
    C1 thunk branches to C2), so a row is kept matched only if the compiled
    object (build/ipad-reuse, from tools/ipad_reuse.py) still checks EXACT
    at its address with the table just written, or checks REFS with every
    reference reaching data verified in place (version_data). Without those
    objects every matched row is demoted: nothing is credited unchecked.
    """
    from pathlib import Path as _Path

    from . import ipad_check
    from .project import ROOT

    from .version_data import confirmed_references

    sources = {r["symbol"]: r["source"] for r in read_tsv(version.config / "reuse.tsv")}
    ipad_check.retail.cache_clear()
    confirmed = confirmed_references(version, ROOT / "build" / "ipad-reuse")
    target = ipad_check.retail()
    objects: dict[str, ipad_check.ObjectFile] = {}
    demoted = 0
    for row in table:
        if row[5] != "matched":
            continue
        address, symbol = int(row[0], 16), row[9]
        source = sources.get(symbol)
        obj_path = ROOT / "build" / "ipad-reuse" / (_Path(source).stem + ".o") if source else None
        verdict = None
        if obj_path is not None and obj_path.exists():
            if source not in objects:
                objects[source] = ipad_check.ObjectFile(obj_path, obj_path.with_suffix(".ual.s"))
            obj = objects[source]
            index = next((i for i, (_, name) in enumerate(obj.functions) if name == symbol), None)
            if index is not None:
                verdict = ipad_check.check_function(obj, index, target, address).verdict
        if verdict == "REFS" and confirmed.get(symbol) == address:
            verdict = "EXACT"       # every reference reaches data verified in place
        if verdict != "EXACT":
            row[5] = "pending"
            demoted += 1
    return demoted


def structor_alias(symbol: str, by_name: dict[str, int]) -> str | None:
    """The Android name of a constructor or destructor variant it lists under another.

    Android aliases C1/C2 (D1/D2) to one body and lists one of the names;
    the iPad has both. ``_ZN1AC1Ev`` finds ``_ZN1AC2Ev`` and the reverse.
    """
    import re

    match = re.search(r"([CD])([12])E", symbol)
    if match is None:
        return None
    other = symbol[:match.start(2)] + ("2" if match.group(2) == "1" else "1") + symbol[match.end(2):]
    return other if other in by_name else None


def compiled_pairs(version: versions.Version) -> dict[str, tuple[int, str]]:
    """Android symbol -> (iPad address, reuse) for functions the iPad compiler placed.

    ``reuse.tsv`` (tools/ipad_reuse.py) records which Android functions build
    which iPad bytes. An EXACT build at a unique address is the strongest
    pairing evidence there is, and the only one that marks a function matched.
    A solved placement (bytes equal apart from calls and data, every call
    consistent) pairs the function without marking it matched.
    """
    path = version.config / "reuse.tsv"
    result = {}
    for row in read_tsv(path):
        if row["address"] != "-" and (row["reuse"] in ("shared", "refs")
                                       or row["found_by"] == "solve"):
            result[row["symbol"]] = (int(row["address"], 16), row["reuse"])
    return result


def neighbour_files(ordered: list[int], forward: dict[int, int],
                    by_address: dict[int, dict]) -> dict[int, tuple[str, str, str]]:
    """Unpaired runs between two paired functions of the same source file.

    A translation unit's functions are contiguous in both binaries, so an
    unpaired run whose neighbours on both sides come from one source file
    belongs to that file. Its name stays unknown.
    """
    located: dict[int, tuple[str, str, str]] = {}
    last = None
    run: list[int] = []
    for address in ordered:
        other = forward.get(address)
        if other is None:
            run.append(address)
            continue
        row = by_address[other]
        if last is not None and run and last["source_file"] == row["source_file"] \
                and last["source_file"] not in ("", "-"):
            for member in run:
                located[member] = (row["origin"], row["area"], row["source_file"])
        last, run = row, []
    return located


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--version", required=True, help="a version key or report id")
    args = parser.parse_args(argv)
    version = versions.get(args.version)
    if version.primary:
        raise SystemExit("the primary's catalogue is tools/catalogue.py")
    table, stats = build(version)
    output: Path = version.functions
    write_tsv(output, versions.CATALOGUE_HEADER, table,
              command=f"python tools/version_catalogue.py --version {version.key}")
    paired = sum(v for (o, a), v in stats.items() if a == "pair")
    demoted = reverify(version, table)
    if demoted:
        write_tsv(output, versions.CATALOGUE_HEADER, table,
                  command=f"python tools/version_catalogue.py --version {version.key}")
    print(f"wrote {output} ({len(table)} functions, {paired} paired, "
          f"{sum(r[5] == 'matched' for r in table)} matched, {demoted} demoted)")
    for (origin, attributed), count in sorted(stats.items()):
        print(f"  {origin:10} {attributed:11} {count}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

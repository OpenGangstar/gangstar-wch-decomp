"""A minimal reader for 32-bit little-endian Mach-O executables (iOS armv7).

Only what the version tools need: segments and sections, the symbol table,
the encryption state and virtual-address reads. No third-party package.
"""

from __future__ import annotations

import struct
from dataclasses import dataclass, field

MH_MAGIC = 0xFEEDFACE
CPU_TYPE_ARM = 12

LC_SEGMENT = 0x1
LC_SYMTAB = 0x2
LC_DYSYMTAB = 0xB
LC_ENCRYPTION_INFO = 0x21

N_STAB = 0xE0
N_EXT = 0x01
N_TYPE = 0x0E
N_SECT = 0x0E
N_ARM_THUMB_DEF = 0x0008
N_WEAK_DEF = 0x80
LC_DYLD_INFO = (0x22, 0x80000022)


class MachOError(Exception):
    """The file is not a 32-bit little-endian Mach-O image this reader handles."""


@dataclass
class Section:
    segment: str
    name: str
    addr: int
    size: int
    offset: int
    index: int
    reserved1: int = 0
    reserved2: int = 0
    relocations: list[Relocation] = field(default_factory=list)

    @property
    def end(self) -> int:
        return self.addr + self.size

    @property
    def zerofill(self) -> bool:
        return self.offset == 0

    def contains(self, address: int) -> bool:
        return self.addr <= address < self.end


@dataclass
class Relocation:
    """One relocation entry of a section (object files only)."""

    address: int        # offset in the section
    type: int
    pcrel: bool
    length: int
    extern: bool
    symbolnum: int      # symbol index (extern) or section number (local)
    scattered: bool = False
    value: int = 0      # scattered: the address the entry refers to


ARM_RELOC_VANILLA = 0
ARM_RELOC_PAIR = 1
ARM_RELOC_SECTDIFF = 2
ARM_RELOC_LOCAL_SECTDIFF = 3
ARM_RELOC_BR24 = 5


@dataclass
class Segment:
    name: str
    vmaddr: int
    vmsize: int
    fileoff: int
    filesize: int


@dataclass
class Symbol:
    name: str
    type: int
    sect: int
    desc: int
    value: int

    @property
    def defined(self) -> bool:
        return not self.type & N_STAB and self.type & N_TYPE == N_SECT

    @property
    def thumb(self) -> bool:
        return bool(self.desc & N_ARM_THUMB_DEF)

    @property
    def external(self) -> bool:
        """Visible outside its object, hidden visibility included."""
        return bool(self.type & N_EXT)

    @property
    def weak(self) -> bool:
        """A weak definition: the linker merges every object's copy into one."""
        return self.defined and bool(self.desc & N_WEAK_DEF)


@dataclass
class MachOFile:
    path: str
    data: bytes = field(repr=False)
    cputype: int = 0
    cpusubtype: int = 0
    segments: list[Segment] = field(default_factory=list)
    sections: list[Section] = field(default_factory=list)
    symbols: list[Symbol] = field(default_factory=list)
    cryptid: int | None = None
    indirect: list[int] = field(default_factory=list)
    #: Address of each word dyld fills at load time -> (symbol, addend).
    binds: dict[int, tuple[str, int]] = field(default_factory=dict)

    @classmethod
    def load(cls, path: str) -> "MachOFile":
        with open(path, "rb") as handle:
            return cls.parse(path, handle.read())

    @classmethod
    def parse(cls, path: str, data: bytes) -> "MachOFile":
        if len(data) < 28:
            raise MachOError(f"{path}: too short for a Mach-O header")
        magic, cputype, cpusubtype, _, ncmds, _, _ = struct.unpack_from("<7I", data, 0)
        if magic != MH_MAGIC:
            raise MachOError(f"{path}: not a 32-bit little-endian Mach-O image")
        image = cls(path, data, cputype, cpusubtype)
        offset = 28
        streams: list[tuple[int, int]] = []
        for _ in range(ncmds):
            cmd, size = struct.unpack_from("<2I", data, offset)
            if cmd in LC_DYLD_INFO:
                fields = struct.unpack_from("<10I", data, offset + 8)
                streams += [(fields[2], fields[3]), (fields[4], fields[5])]     # bind, weak bind
            if cmd == LC_SEGMENT:
                image._read_segment(offset)
            elif cmd == LC_SYMTAB:
                image._read_symbols(*struct.unpack_from("<4I", data, offset + 8))
            elif cmd == LC_DYSYMTAB:
                indirectoff, nindirect = struct.unpack_from("<2I", data, offset + 8 + 4 * 12)
                image.indirect = list(struct.unpack_from(f"<{nindirect}I", data, indirectoff))
            elif cmd == LC_ENCRYPTION_INFO:
                image.cryptid = struct.unpack_from("<3I", data, offset + 8)[2]
            offset += size
        for start, length in streams:
            image._read_binds(data[start:start + length])
        return image

    def _read_binds(self, stream: bytes) -> None:
        """Run a dyld binding opcode stream (mach-o/loader.h, BIND_OPCODE_*)."""
        position = 0

        def uleb() -> int:
            nonlocal position
            result = shift = 0
            while True:
                byte = stream[position]
                position += 1
                result |= (byte & 0x7F) << shift
                shift += 7
                if not byte & 0x80:
                    return result

        def sleb() -> int:
            begin = position
            value = uleb()
            bits = 7 * (position - begin)
            return value - (1 << bits) if value >> (bits - 1) & 1 else value

        name, addend, address = "", 0, 0
        while position < len(stream):
            opcode, immediate = stream[position] & 0xF0, stream[position] & 0x0F
            position += 1
            if opcode == 0x20:                      # SET_DYLIB_ORDINAL_ULEB
                uleb()
            elif opcode == 0x40:                    # SET_SYMBOL_TRAILING_FLAGS_IMM
                end = stream.index(b"\0", position)
                name, position = stream[position:end].decode("latin-1"), end + 1
            elif opcode == 0x60:                    # SET_ADDEND_SLEB
                addend = sleb()
            elif opcode == 0x70:                    # SET_SEGMENT_AND_OFFSET_ULEB
                address = self.segments[immediate].vmaddr + uleb()
            elif opcode == 0x80:                    # ADD_ADDR_ULEB
                address = (address + uleb()) & 0xFFFFFFFF
            elif opcode in (0x90, 0xA0, 0xB0, 0xC0):
                count = skip = 0
                if opcode == 0xC0:                  # DO_BIND_ULEB_TIMES_SKIPPING_ULEB
                    count, skip = uleb(), uleb()
                else:                               # DO_BIND, _ADD_ADDR_ULEB, _ADD_ADDR_IMM_SCALED
                    count = 1
                    skip = uleb() if opcode == 0xA0 else immediate * 4 if opcode == 0xB0 else 0
                for _ in range(count):
                    self.binds[address] = (name, addend)
                    address = (address + 4 + skip) & 0xFFFFFFFF
            elif opcode not in (0x00, 0x10, 0x30, 0x50):
                raise MachOError(f"{self.path}: unknown bind opcode {opcode:#x}")

    def _read_segment(self, offset: int) -> None:
        name = self.data[offset + 8:offset + 24].rstrip(b"\0").decode("ascii")
        vmaddr, vmsize, fileoff, filesize, _, _, nsects, _ = struct.unpack_from(
            "<8I", self.data, offset + 24)
        self.segments.append(Segment(name, vmaddr, vmsize, fileoff, filesize))
        for index in range(nsects):
            base = offset + 56 + index * 68
            sectname = self.data[base:base + 16].rstrip(b"\0").decode("ascii")
            segname = self.data[base + 16:base + 32].rstrip(b"\0").decode("ascii")
            addr, size, fileoffset = struct.unpack_from("<3I", self.data, base + 32)
            reloff, nreloc = struct.unpack_from("<2I", self.data, base + 48)
            reserved1, reserved2 = struct.unpack_from("<2I", self.data, base + 60)
            section = Section(segname, sectname, addr, size, fileoffset,
                              len(self.sections) + 1, reserved1, reserved2)
            for index in range(nreloc):
                section.relocations.append(self._read_relocation(reloff + index * 8))
            self.sections.append(section)

    def _read_relocation(self, offset: int) -> Relocation:
        word, info = struct.unpack_from("<2I", self.data, offset)
        if word & 0x80000000:
            return Relocation(word & 0xFFFFFF, (word >> 24) & 0xF, bool((word >> 30) & 1),
                              (word >> 28) & 3, False, 0, True, info)
        return Relocation(word, info >> 28, bool((info >> 24) & 1), (info >> 25) & 3,
                          bool((info >> 27) & 1), info & 0xFFFFFF)

    def _read_symbols(self, symoff: int, nsyms: int, stroff: int, _strsize: int) -> None:
        for index in range(nsyms):
            strx, ntype, sect, desc, value = struct.unpack_from(
                "<IBBHI", self.data, symoff + index * 12)
            start = stroff + strx
            end = self.data.index(b"\0", start)
            name = self.data[start:end].decode("latin-1")
            self.symbols.append(Symbol(name, ntype, sect, desc, value))

    # -- queries ----------------------------------------------------------------

    def section(self, segment: str, name: str) -> Section | None:
        for section in self.sections:
            if section.segment == segment and section.name == name:
                return section
        return None

    def section_for_address(self, address: int) -> Section | None:
        for section in self.sections:
            if section.contains(address):
                return section
        return None

    def file_offset(self, address: int) -> int:
        for segment in self.segments:
            if segment.vmaddr <= address < segment.vmaddr + segment.filesize:
                return segment.fileoff + address - segment.vmaddr
        raise MachOError(f"{address:#x} has no file contents")

    def read(self, address: int, size: int) -> bytes:
        offset = self.file_offset(address)
        return self.data[offset:offset + size]

    def word(self, address: int) -> int:
        return struct.unpack_from("<I", self.data, self.file_offset(address))[0]

    def cstring(self, address: int, limit: int = 1024) -> bytes:
        offset = self.file_offset(address)
        end = self.data.find(b"\0", offset, offset + limit)
        return self.data[offset:end if end >= 0 else offset + limit]

    def indirect_names(self, kinds: tuple[str, ...]) -> dict[int, str]:
        """Address of each pointer or stub slot in the named sections -> its symbol."""
        result = {}
        for section in self.sections:
            if section.name not in kinds:
                continue
            size = section.reserved2 or 4
            for index in range(section.size // size):
                symbol = self.indirect[section.reserved1 + index] if \
                    section.reserved1 + index < len(self.indirect) else 0xFFFFFFFF
                if symbol < len(self.symbols):
                    result[section.addr + index * size] = self.symbols[symbol].name
        return result

    def stubs(self) -> dict[int, str]:
        """Symbol stub address -> the imported name it calls."""
        result = {}
        for section in self.sections:
            if section.name not in ("__symbolstub1", "__symbol_stub4", "__picsymbolstub4") \
                    or not section.reserved2:
                continue
            for index in range(section.size // section.reserved2):
                symbol = self.indirect[section.reserved1 + index]
                if symbol < len(self.symbols):
                    result[section.addr + index * section.reserved2] = self.symbols[symbol].name
        return result

    def base_address(self) -> int:
        """Where the Mach header is mapped: the segment that maps file offset 0."""
        for segment in self.segments:
            if segment.fileoff == 0 and segment.filesize:
                return segment.vmaddr
        return 0

    def defined_symbols(self) -> list[Symbol]:
        return [s for s in self.symbols if s.defined]

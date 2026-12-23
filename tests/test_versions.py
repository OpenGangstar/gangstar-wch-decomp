import struct
import unittest

from tools import versions
from tools.bytematch import add_unattributed, report, validate
from tools.macho import MachOError, MachOFile
from tools.project import read_tsv
from tools.version_catalogue import (Function, Pairing, bl_target, branch_starts, falls_into,
                                     is_prologue, is_terminator, neighbour_files,
                                     taken_addresses)


def tiny_macho() -> bytes:
    """A Mach-O image with one __TEXT segment holding one __text section and one symbol."""
    text = struct.pack("<2I", 0xE92D4080, 0xE8BD8080)  # push {r7, lr}; pop {r7, pc}
    header_size = 28
    segment = 56 + 68
    symtab = 24
    code_offset = 0x100
    symoff = code_offset + len(text)
    strtab = b"\0_f\0"
    stroff = symoff + 12
    data = bytearray(stroff + len(strtab))
    struct.pack_into("<7I", data, 0, 0xFEEDFACE, 12, 9, 2, 2, segment + symtab, 0)
    struct.pack_into("<2I16s8I", data, header_size, 1, segment, b"__TEXT", 0x1000, 0x1000,
                     0, len(data), 5, 5, 1, 0)
    struct.pack_into("<16s16s9I", data, header_size + 56, b"__text", b"__TEXT",
                     0x1000 + code_offset, len(text), code_offset, 2, 0, 0, 0, 0, 0)
    struct.pack_into("<6I", data, header_size + segment, 2, symtab, symoff, 1, stroff, len(strtab))
    data[code_offset:code_offset + len(text)] = text
    struct.pack_into("<IBBHI", data, symoff, 1, 0x0F, 1, 0, 0x1000 + code_offset)
    data[stroff:] = strtab
    return bytes(data)


class MachOTests(unittest.TestCase):
    def test_sections_symbols_and_reads(self):
        image = MachOFile.parse("tiny", tiny_macho())
        text = image.section("__TEXT", "__text")
        self.assertEqual((text.addr, text.size), (0x1100, 8))
        self.assertEqual(image.word(0x1100), 0xE92D4080)
        [symbol] = image.defined_symbols()
        self.assertEqual((symbol.name, symbol.value, symbol.thumb), ("_f", 0x1100, False))
        self.assertIsNone(image.cryptid)

    def test_rejects_other_files(self):
        with self.assertRaises(MachOError):
            MachOFile.parse("elf", b"\x7fELF" + bytes(40))


class ArmTests(unittest.TestCase):
    def test_instruction_classes(self):
        self.assertTrue(is_prologue(0xE92D4080))       # push {r7, lr}
        self.assertFalse(is_prologue(0xE92D0030))      # push {r4, r5}: no lr
        self.assertTrue(is_terminator(0xE12FFF1E))     # bx lr
        self.assertTrue(is_terminator(0xE8BD8080))     # pop {r7, pc}
        self.assertFalse(is_terminator(0xE1A00000))    # mov r0, r0
        self.assertEqual(bl_target(0x1000, 0xEB000002), 0x1000 + 8 + 8)
        self.assertEqual(bl_target(0x1000, 0xEBFFFFFE), 0x1000)
        self.assertIsNone(bl_target(0x1000, 0xEA000000))

    def test_tail_called_function_after_a_leaf_is_a_start(self):
        def b(source: int, target: int) -> int:
            return 0xEA000000 | (((target - source - 8) >> 2) & 0xFFFFFF)
        # 0x00 leaf "ldr r0,[r0,#4]; bx lr", 0x08 hidden C2 (mov r0,#0; bx lr),
        # 0x10 C1 that tail-calls the C2, 0x14 a loop branching back inside itself.
        words = [0xE5900004, 0xE12FFF1E, 0xE3A00000, 0xE12FFF1E,
                 b(0x10, 0x08), 0xE3A00001, b(0x18, 0x14), 0xE12FFF1E]
        word = lambda address: words[address // 4]  # noqa: E731
        starts = {0x00: "", 0x10: ""}
        self.assertEqual(branch_starts(0, len(words) * 4, word, starts), {0x08})

    def test_integer_equal_to_a_code_address_is_no_start(self):
        # mov r0,#4; mov r0,#8; bx lr; mov r0,#0; push {r7, lr}
        words = [0xE3A00004, 0xE3A00008, 0xE12FFF1E, 0xE3A00000, 0xE92D4080]
        word = lambda address: words[address // 4]  # noqa: E731
        self.assertTrue(falls_into(0x04, 0, word))
        self.assertFalse(falls_into(0x0C, 0, word))     # after bx lr
        self.assertFalse(falls_into(0x10, 0, word))     # a prologue
        self.assertFalse(falls_into(0x00, 0, word))

    def test_callback_whose_address_only_code_takes_is_a_start(self):
        def taker(first: int) -> list[int]:
            # ldr r3,[pc,#4]; add r3,pc,r3; bx lr; .word target-0xC; target
            return [0xE59F3004, 0xE08F3003, 0xE12FFF1E, 0x10 - 0x0C, first, 0xE12FFF1E]
        for first, expected in ((0xE59F0004, {0x10}),   # ldr r0,[pc,#4]
                                (0xE59D3010, set())):   # landing pad: ldr r3,[sp,#16]
            words = taker(first)
            word = lambda address: words[address // 4]  # noqa: E731, B023
            self.assertEqual(taken_addresses(0, len(words) * 4, word), expected)


def functions(*sizes, start=0x1000):
    result, address = {}, start
    for size in sizes:
        result[address] = Function(address, size)
        address += size
    return result


class PairingTests(unittest.TestCase):
    def test_conflicting_proposals_are_dropped(self):
        ours, theirs = functions(14, 14, 14), functions(10, 10, 10, start=0x9000)
        pairing = Pairing(ours, theirs)
        added = pairing.accept({0x1000: {0x9000}, 0x100E: {0x9000}, 0x101C: {0x900A, 0x9014}},
                               "string")
        self.assertEqual(added, 0)
        self.assertEqual(pairing.forward, {})

    def test_size_plausibility(self):
        pairing = Pairing(functions(400), functions(10, start=0x9000))
        self.assertEqual(pairing.accept({0x1000: {0x9000}}, "string"), 0)
        self.assertEqual(pairing.accept({0x1000: {0x9000}}, "symbol", check_size=False), 1)

    def test_equal_runs_between_anchors_pair_in_order(self):
        ours, theirs = functions(14, 28, 42, 14), functions(10, 20, 30, 10, start=0x9000)
        pairing = Pairing(ours, theirs)
        mine, other = sorted(ours), sorted(theirs)
        pairing.accept({mine[0]: {other[0]}, mine[3]: {other[3]}}, "symbol")
        self.assertEqual(pairing.by_order(), 2)
        self.assertEqual(pairing.forward[mine[1]], other[1])
        self.assertEqual(pairing.how[mine[2]], "order")

    def test_runs_out_of_link_order_are_not_bridged(self):
        # The counterparts of two neighbouring anchors are not neighbours.
        ours, theirs = functions(14, 14, 14), functions(10, 10, 10, 10, start=0x9000)
        pairing = Pairing(ours, theirs)
        mine, other = sorted(ours), sorted(theirs)
        pairing.accept({mine[0]: {other[3]}, mine[2]: {other[0]}}, "symbol")
        pairing.by_order()
        self.assertNotIn(mine[1], pairing.forward)

    def test_neighbour_attribution(self):
        rows = {0x9000: {"origin": "game", "area": "ai", "source_file": "NPC.cpp"},
                0x9100: {"origin": "game", "area": "ai", "source_file": "NPC.cpp"},
                0x9200: {"origin": "irrlicht", "area": "-", "source_file": "CNode.cpp"}}
        located = neighbour_files([1, 2, 3, 4, 5], {1: 0x9000, 3: 0x9100, 5: 0x9200}, rows)
        self.assertEqual(located, {2: ("game", "ai", "NPC.cpp")})


def catalogue_row(address, **fields):
    row = dict(address=f"0x{address:08x}", size="0x10", origin="game", area="ai",
               source_file="NPC.cpp", status="pending", counterpart="0x002fe0e9",
               paired_by="string", attributed_by="pair", symbol="f", demangled="f")
    row.update(fields)
    return row


class CatalogueCheckTests(unittest.TestCase):
    header = versions.CATALOGUE_HEADER

    def test_consistent_rows_pass(self):
        rows = [catalogue_row(0x1000),
                catalogue_row(0x1010, counterpart="-", paired_by="-", attributed_by="neighbours"),
                catalogue_row(0x1020, origin="-", area="-", source_file="-", counterpart="-",
                              paired_by="-", attributed_by="-")]
        self.assertEqual(versions.check_catalogue(rows, self.header), [])

    def test_each_inconsistency_is_found(self):
        cases = {
            "overlaps": [catalogue_row(0x1000), catalogue_row(0x1008, counterpart="0x1")],
            "also paired": [catalogue_row(0x1000), catalogue_row(0x1010)],
            "disagree": [catalogue_row(0x1000, paired_by="-")],
            "without an EXACT build": [catalogue_row(0x1000, status="matched")],
            "unattributed": [catalogue_row(0x1000, counterpart="-", paired_by="-",
                                           attributed_by="-")],
        }
        for message, rows in cases.items():
            with self.subTest(message):
                errors = versions.check_catalogue(rows, self.header)
                self.assertTrue(any(message in e for e in errors), errors)

    def test_committed_catalogues_are_consistent(self):
        for version in versions.OTHERS:
            with self.subTest(version.key):
                rows = read_tsv(version.functions)
                self.assertEqual(versions.check_catalogue(rows, versions.read_header(
                    version.functions), versions.verified_builds(version)), [])


class RegistryTests(unittest.TestCase):
    def test_lookup_and_paths(self):
        self.assertTrue(versions.PRIMARY.primary)
        self.assertEqual(versions.get(None).id, "android-arm")
        ipad = versions.get("ipad-hd-1.0.0")
        self.assertIs(ipad, versions.get("ipad"))
        self.assertEqual(ipad.functions.parts[-3:], ("versions", "ipad", "functions.tsv"))
        self.assertEqual(versions.PRIMARY.report.parts[-2:], ("android-arm", "report.json"))
        self.assertEqual(len({v.id for v in versions.VERSIONS}), len(versions.VERSIONS))
        with self.assertRaises(SystemExit):
            versions.get("nope")


class VersionReportTests(unittest.TestCase):
    def test_unattributed_rows_count_in_no_total(self):
        rows = [catalogue_row(0x1000), catalogue_row(0x1010, origin="-", area="-",
                                                     source_file="-", counterpart="-",
                                                     paired_by="-", attributed_by="-")]
        result = report(rows, [], data_verified=False)
        add_unattributed(result, rows)
        validate(result)
        self.assertEqual(result["measures"]["total_functions"], 1)
        categories = {c["id"]: c for c in result["categories"]}
        self.assertEqual(categories["unattributed"]["measures"]["total_functions"], 1)
        self.assertEqual(result["measures"]["matched_code"], 0)

    def test_committed_version_reports_validate(self):
        for version in versions.OTHERS:
            with self.subTest(version.key):
                rows = read_tsv(version.functions)
                result = report(rows, [], data_verified=False)
                add_unattributed(result, rows)
                validate(result)


if __name__ == "__main__":
    unittest.main()


class IpadAssemblerTests(unittest.TestCase):
    def test_only_pre_ual_block_transfers_are_respelled(self):
        from tools.ipad_asm import to_ual
        text = ("\tldmgtfd\tsp!, {r4, r7, pc}\n\tstmeqia\tr0, {r1, r2}\n"
                "\tldmfd\tsp!, {r4, pc}\n\tldrgt\tr0, [r1]\n\tldmgtfdx\tr0, {r1}\n")
        out, count = to_ual(text)
        self.assertEqual(count, 2)
        self.assertEqual(out.splitlines(), ["\tldmfdgt\tsp!, {r4, r7, pc}", "\tstmiaeq\tr0, {r1, r2}",
                                            "\tldmfd\tsp!, {r4, pc}", "\tldrgt\tr0, [r1]",
                                            "\tldmgtfdx\tr0, {r1}"])


class IpadAssemblerEncodingTests(unittest.TestCase):
    """Every respelling encodes as the original (both assemblers needed)."""

    def test_respelled_corpus_encodes_identically(self):
        import os
        import subprocess
        import tempfile
        from pathlib import Path

        from tools.elf import ElfFile
        from tools.ipad_asm import LLVM_MC, to_ual
        from tools.project import ROOT

        gnu_as = ROOT / "toolchain/android-ndk-r4b/build/prebuilt/windows/arm-eabi-4.2.1/bin/arm-eabi-as.exe"
        if not (gnu_as.exists() and LLVM_MC.exists()):
            self.skipTest("needs the NDK assembler and toolchain/ipad/llvm-mc.exe")
        lines = (ROOT / "tests/data/ipad_pre_ual.s").read_text().splitlines()
        with tempfile.TemporaryDirectory() as work:
            work = Path(work)
            (work / "a.s").write_text("\t.syntax divided\n\t.fpu vfp\n" + "\n".join(lines) + "\n")
            (work / "b.s").write_text("\t.syntax unified\n" + to_ual("\n".join(lines) + "\n")[0])
            env = dict(os.environ, PATH=str(ROOT / "toolchain/cygwin32/bin") + os.pathsep
                       + os.environ["PATH"])
            subprocess.run([str(gnu_as), "-march=armv7-a", "-mfpu=vfp", "-o", str(work / "a.o"),
                            str(work / "a.s")], check=True, env=env)
            subprocess.run([str(LLVM_MC), "-triple", "armv7-apple-ios", "-filetype=obj",
                            str(work / "b.s"), "-o", str(work / "b.o")], check=True)
            elf = ElfFile.load(str(work / "a.o"))
            text = elf.section(".text")
            expected = elf.data[text.sh_offset:text.sh_offset + text.sh_size]
            obj = MachOFile.load(str(work / "b.o"))
            section = obj.section("__TEXT", "__text")
            self.assertEqual(obj.read(section.addr, section.size), expected)

import json
import struct
import unittest
from types import SimpleNamespace

from tools.bytematch import report, validate
from tools.data_catalogue import (HEADER, R_ARM_ABS32, R_ARM_RELATIVE, DataItem, Piece,
                                  address_alignment, anonymous_kind, apply_verification,
                                  compare_piece, name_kind)
from tools.data_check import check_rows, load_units, read_header
from tools.project import read_tsv, repo_path

SHT_PROGBITS, SHT_NOBITS = 1, 8


class FakeImage:
    """A one-section image: just enough of ElfFile for compare_piece."""

    def __init__(self, base, data, sh_type=SHT_PROGBITS):
        self.base, self.data = base, bytes(data)
        self.section = SimpleNamespace(sh_addr=base, sh_size=len(data), sh_type=sh_type)

    def section_for_address(self, address):
        lo = self.base
        return self.section if lo <= address < lo + len(self.data) else None

    def read_at(self, address, size):
        return self.data[address - self.base:address - self.base + size]


def words(*values):
    return b"".join(struct.pack("<I", v) for v in values)


class CompareTests(unittest.TestCase):
    BASE = 0x1000

    def compare(self, retail_bytes, image_bytes, relocs, retail_relocs, size=None, nobits=False):
        retail = FakeImage(self.BASE, retail_bytes, SHT_NOBITS if nobits else SHT_PROGBITS)
        image = FakeImage(self.BASE, image_bytes)
        piece = Piece("unit", ".data.x", self.BASE, size or len(retail_bytes), nobits)
        return compare_piece(retail, image, piece, relocs, retail_relocs)

    def test_identical_bytes_without_relocations(self):
        self.assertEqual(self.compare(words(1, 2), words(1, 2), [], {}), "")

    def test_byte_difference_is_reported(self):
        self.assertIn("bytes differ", self.compare(words(1, 2), words(1, 3), [], {}))

    def test_pointer_needs_a_compiled_relocation(self):
        # Retail holds a resolved pointer; the source wrote the same integer.
        retail = {self.BASE: (R_ARM_RELATIVE, "")}
        self.assertIn("no compiled relocation",
                      self.compare(words(0x2000), words(0x2000), [], retail))
        self.assertEqual(self.compare(words(0x2000), words(0x2000),
                                      [(0, R_ARM_ABS32, "target", 0)], retail), "")

    def test_pointer_target_must_resolve_to_the_retail_value(self):
        retail = {self.BASE: (R_ARM_RELATIVE, "")}
        self.assertIn("bytes differ", self.compare(words(0x2000), words(0x2004),
                                                   [(0, R_ARM_ABS32, "target", 0)], retail))

    def test_integer_must_not_become_a_pointer(self):
        self.assertIn("no retail relocation",
                      self.compare(words(0x2000), words(0x2000), [(0, R_ARM_ABS32, "t", 0)], {}))

    def test_abs32_compares_symbol_and_addend_not_image_bytes(self):
        retail = {self.BASE: (R_ARM_ABS32, "__cxa_pure_virtual")}
        same = [(0, R_ARM_ABS32, "__cxa_pure_virtual", 0)]
        self.assertEqual(self.compare(words(0), words(0x1c4000), same, retail), "")
        other = [(0, R_ARM_ABS32, "abort", 0)]
        self.assertIn("refers to abort", self.compare(words(0), words(0), other, retail))
        addend = [(0, R_ARM_ABS32, "__cxa_pure_virtual", 4)]
        self.assertIn("refers to", self.compare(words(0), words(0), addend, retail))

    def test_unsupported_relocation_type_is_rejected(self):
        self.assertIn("unsupported", self.compare(words(0), words(0), [(0, 99, "x", 0)], {}))

    def test_bss_requires_nobits_on_both_sides(self):
        self.assertEqual(self.compare(bytes(8), bytes(8), [], {}, nobits=True), "")
        retail = FakeImage(self.BASE, bytes(8))
        piece = Piece("unit", ".bss.x", self.BASE, 8, True)
        self.assertIn("storage class", compare_piece(retail, FakeImage(self.BASE, bytes(8)),
                                                     piece, [], {}))

    def test_piece_outside_a_retail_section(self):
        retail = FakeImage(self.BASE, bytes(4))
        piece = Piece("unit", ".rodata.x", self.BASE, 8, False)
        self.assertIn("outside", compare_piece(retail, FakeImage(self.BASE, bytes(8)), piece, [], {}))


class HelperTests(unittest.TestCase):
    def test_kinds_and_alignment(self):
        self.assertEqual(name_kind("_ZTV9AIManager"), "vtable")
        self.assertEqual(name_kind("_ZTI6IEvent"), "typeinfo")
        self.assertEqual(name_kind("_ZTS6IEvent"), "typeinfo_name")
        self.assertEqual(name_kind("_ZGVZ1fvE1x"), "guard")
        self.assertEqual(name_kind("s_table"), "object")
        self.assertEqual(anonymous_kind(b"pressed\x00"), "string")
        self.assertEqual(anonymous_kind(b"\x01\x02\x00\x00"), "literal")
        self.assertEqual(anonymous_kind(b"\x00\x00"), "literal")
        self.assertEqual([address_alignment(a) for a in (8, 12, 6, 7)], [8, 4, 2, 1])

    def test_unnamed_ranges_split_into_literals(self):
        from tools.data_catalogue import split_anonymous

        data = b"car_exit\x00\x00\x00\x00" + b"open\x00\x00\x00\x00" + b"\x01\x00\x00\x00\x02\x00\x00\x00"
        self.assertEqual(split_anonymous(data),
                         [(0, 12, "string"), (12, 20, "string"), (20, 28, "literal")])
        self.assertEqual(split_anonymous(b"\x00\x00\x80\x3f"), [(0, 4, "literal")])
        self.assertEqual(sum(e - b for b, e, _ in split_anonymous(data)), len(data))

    def test_verified_anonymous_bytes_belong_to_the_emitting_source(self):
        rows = [item(0x100, 8, owner="AnimObject.cpp"), item(0x108, 8, owner="AnimObject.cpp")]
        rows[1].symbol = "named"
        pieces = [Piece("sprite", ".rodata.str1.4", 0x100, 16, False, True)]
        files = ({"ASpriteData.cpp": "game", "AnimObject.cpp": "game"},
                 {"ASpriteData.cpp": "rendering", "AnimObject.cpp": "characters"})
        apply_verification(rows, pieces, {}, {"sprite": "ASpriteData.cpp"}, files)
        self.assertEqual((rows[0].owner, rows[0].area), ("ASpriteData.cpp", "rendering"))
        self.assertEqual(rows[1].owner, "AnimObject.cpp")  # named objects keep their owner

    def test_library_named_object_in_a_game_file_is_library_data(self):
        from tools.data_catalogue import row_origin

        def named(symbol):
            return DataItem(0x100, 4, ".rodata", "object", "Vehicle.cpp", symbol=symbol)

        self.assertEqual(row_origin(named("_ZN3irr5scene6quake315irrEmptyStringcE"), "game"), "irrlicht")
        self.assertEqual(row_origin(named("_ZN8gameloft2ai16civPassive_transE"), "game"), "game")
        self.assertEqual(row_origin(DataItem(0x100, 4, ".rodata", "string", "Vehicle.cpp"), "game"), "game")
        self.assertEqual(row_origin(named("_ZN8gameloft2ai16civPassive_transE"), "irrlicht"), "irrlicht")


def item(address, size, owner="A.cpp", kind="object", status="pending"):
    entry = DataItem(address, size, ".rodata", kind, owner, origin="game")
    entry.status = status
    return entry


class VerificationTests(unittest.TestCase):
    def test_row_needs_full_coverage_by_verified_pieces(self):
        rows = [item(0x100, 8), item(0x108, 8), item(0x110, 8)]
        pieces = [Piece("u1", ".a", 0x100, 4, False, True), Piece("u2", ".b", 0x104, 8, False, True),
                  Piece("u3", ".c", 0x110, 8, False, False)]
        apply_verification(rows, pieces, {}, {"u1": "A.cpp", "u2": "A.cpp"})
        self.assertEqual(rows[0].status, "matched")
        self.assertEqual(rows[0].evidence, ["u1", "u2"])
        self.assertEqual(rows[1].status, "pending")  # only half covered
        self.assertEqual(rows[2].status, "pending")  # rejected piece earns nothing

    def test_overlapping_pieces_from_several_units(self):
        rows = [item(0x100, 0x100), item(0x300, 8)]
        pieces = [Piece("long", ".rodata.str1.4", 0x100, 0x200, False, True),
                  Piece("small", ".rodata.x", 0x180, 8, False, True)]
        apply_verification(rows, pieces, {}, {"long": "A.cpp", "small": "A.cpp"})
        self.assertEqual(rows[0].status, "matched")
        self.assertEqual(rows[0].evidence, ["long", "small"])
        self.assertEqual(rows[1].status, "pending")

    def test_small_bss_static_with_padding_tail(self):
        rows = [DataItem(0x100, 4, ".bss", "bss", "A.cpp", origin="game", zero_tail=4),
                DataItem(0x104, 4, ".bss", "bss", "A.cpp", origin="game", zero_tail=4),
                DataItem(0x108, 8, ".rodata", "string", "A.cpp", origin="game", zero_tail=2),
                DataItem(0x110, 8, ".rodata", "literal", "A.cpp", origin="game", zero_tail=0)]
        pieces = [Piece("u", ".bss.a", 0x100, 1, True, True), Piece("u", ".bss.b", 0x106, 2, True, True),
                  Piece("u", ".rodata.s", 0x108, 7, False, True), Piece("u", ".rodata.t", 0x110, 7, False, True)]
        apply_verification(rows, pieces, {}, {"u": "A.cpp"})
        self.assertEqual(rows[0].status, "matched")  # one byte plus three of padding
        self.assertEqual(rows[1].status, "pending")  # its start is not covered
        self.assertEqual(rows[2].status, "matched")  # 7-byte string plus a zero pad byte
        self.assertEqual(rows[3].status, "pending")  # the uncovered byte is not zero

    def test_retail_backed_reference_from_own_unit_blocks_linking(self):
        rows = [item(0x100, 8), item(0x108, 8, owner="B.cpp")]
        pieces = [Piece("ua", ".a", 0x100, 16, False, True)]
        absolute = {"ua": [(0x104, "retail_copy")], "ub": []}
        apply_verification(rows, pieces, absolute, {"ua": "A.cpp", "ub": "B.cpp"})
        self.assertEqual((rows[0].status, rows[0].link), ("matched", "unlinked"))
        # Another unit's absolute reference is an ordinary external reference.
        self.assertEqual((rows[1].status, rows[1].link), ("matched", "linked"))

    def test_excluded_rows_stay_excluded(self):
        row = item(0x100, 4, status="excluded")
        row.link = "excluded"
        apply_verification([row], [Piece("u", ".a", 0x100, 4, False, True)], {}, {"u": "A.cpp"})
        self.assertEqual((row.status, row.link), ("excluded", "excluded"))


def data_row(address, size, section=".rodata", kind="object", status="pending", link="unlinked",
             evidence="-", origin="game", source="Weapon.cpp", area="combat"):
    return dict(address=hex(address), size=hex(size), section=section, kind=kind, align="4",
                source_file=source, origin=origin, area=area, relocs="-", status=status,
                link=link, evidence=evidence, symbol="s", aliases="-", demangled="s")


UNITS = {"weapon": {"linker_script": "config/linker/Weapon.ld"}, "plain": {}}


class CheckTests(unittest.TestCase):
    def test_consistent_rows_pass(self):
        rows = [data_row(0x100, 8, status="matched", link="linked", evidence="weapon"),
                data_row(0x108, 4, kind="padding", status="excluded", link="excluded"),
                data_row(0x10c, 4, origin="irrlicht", status="excluded", link="excluded")]
        self.assertEqual(check_rows(HEADER, rows, UNITS), [])

    def test_each_inconsistency_is_found(self):
        cases = {
            "overlaps": [data_row(0x100, 8), data_row(0x104, 8)],
            "gap": [data_row(0x100, 8), data_row(0x10c, 4)],
            "linked but not matched": [data_row(0x100, 8, link="linked")],
            "matched without evidence": [data_row(0x100, 8, status="matched")],
            "no linked verification": [data_row(0x100, 8, status="matched", evidence="plain")],
            "excluded status": [data_row(0x100, 8, origin="irrlicht")],
            "bss kind": [data_row(0x100, 8, section=".bss")],
            "init_array": [data_row(0x101, 4, section=".init_array", kind="init_array")],
        }
        for message, rows in cases.items():
            with self.subTest(message):
                errors = check_rows(HEADER, rows, UNITS)
                self.assertTrue(any(message in e for e in errors), errors)

    def test_wrong_header_fails(self):
        self.assertTrue(check_rows(HEADER[:-1], [data_row(0x100, 4)], UNITS))

    def test_checked_in_catalogue_is_consistent(self):
        path = repo_path("config", "data.tsv")
        rows = read_tsv(path)
        self.assertEqual(check_rows(read_header(path), rows, load_units()), [])


def function(symbol, source, status="matched", size=16, area="combat"):
    return dict(symbol=symbol, status=status, origin="game", area=area, source_file=source,
                size=hex(size), address="0x330665", demangled=symbol)


class DataReportTests(unittest.TestCase):
    def test_data_measures_and_completion(self):
        functions = [function("f", "Weapon.cpp"), function("g", "Item.cpp")]
        data = [data_row(0x100, 10, status="matched", link="linked", evidence="weapon"),
                data_row(0x10a, 6, source="Item.cpp", status="matched", link="unlinked",
                         evidence="weapon"),
                data_row(0x110, 4, source="Item.cpp"),
                data_row(0x200, 32, section=".bss", kind="bss", status="matched", link="linked",
                         evidence="weapon")]
        result = report(functions, data)
        validate(result)
        m = result["measures"]
        self.assertEqual((m["total_data"], m["matched_data"], m["complete_data"]), (20, 16, 10))
        # Code completion stays independent of data completion.
        self.assertEqual(m["complete_code"], 32)
        self.assertEqual(m["complete_units"], 1)
        units = {u["name"]: u for u in result["units"]}
        self.assertTrue(units["game/combat/Weapon"]["metadata"]["complete"])
        self.assertFalse(units["game/combat/Item"]["metadata"]["complete"])
        self.assertEqual([s["name"] for s in units["game/combat/Weapon"]["sections"]],
                         [".rodata", ".bss"])
        bss = {c["id"]: c for c in result["categories"]}["bss"]["measures"]
        self.assertEqual((bss["total_data"], bss["matched_data"], bss["complete_data"]), (32, 32, 32))

    def test_bss_never_counts_as_stored_data(self):
        functions = [function("f", "Weapon.cpp")]
        data = [data_row(0x200, 32, section=".bss", kind="bss")]
        m = report(functions, data)["measures"]
        self.assertEqual(m["total_data"], 0)
        self.assertEqual(m["complete_units"], 0)  # unverified storage blocks completion

    def test_validate_rejects_impossible_measures(self):
        result = report([function("f", "Weapon.cpp")],
                        [data_row(0x100, 8, status="matched", link="linked", evidence="weapon")])
        result["measures"]["complete_data"] = result["measures"]["matched_data"] + 1
        with self.assertRaises(ValueError):
            validate(result)

    def test_report_is_deterministic(self):
        functions = read_tsv(repo_path("config", "functions.tsv"))
        data = read_tsv(repo_path("config", "data.tsv"))
        first = json.dumps(report(functions, data), sort_keys=True)
        self.assertEqual(first, json.dumps(report(functions, data), sort_keys=True))
        validate(report(functions, data))


if __name__ == "__main__":
    unittest.main()

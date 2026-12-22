import unittest
from pathlib import Path

from tools import version_data, versions
from tools.bytematch import report, validate
from tools.data_catalogue import HEADER
from tools.project import read_tsv
from tools.version_data import (Piece, Row, apply_matches, check_rows, cstring_chunks,
                                finish, is_linked, vote)

TEST_SECTIONS = {
    "__TEXT,__cstring": (0x1000, 0x10),
    "__DATA,__mod_init_func": (0x2000, 0x8),
    "__DATA,__const": (0x3000, 0x10),
    "__DATA,__bss": (0x4000, 0x10),
}


def data_row(address, size, section, kind="object", source="A.cpp", origin="game",
             area="ai", status="pending", link="unlinked", evidence="-", symbol="-"):
    return {"address": f"0x{address:08x}", "size": f"0x{size:x}", "section": section,
            "kind": kind, "align": "4", "source_file": source, "origin": origin,
            "area": area, "relocs": "-", "status": status, "link": link,
            "evidence": evidence, "symbol": symbol, "aliases": "-", "demangled": symbol}


def consistent_rows():
    return [
        data_row(0x1000, 0x8, "__TEXT,__cstring", "string", status="matched", link="linked",
                 evidence="A.cpp"),
        data_row(0x1008, 0x8, "__TEXT,__cstring", "string", source="-", origin="-", area="-",
                 status="excluded", link="excluded"),
        data_row(0x2000, 0x4, "__DATA,__mod_init_func", "init_array"),
        data_row(0x2004, 0x4, "__DATA,__mod_init_func", "init_array"),
        data_row(0x3000, 0x10, "__DATA,__const", status="matched", link="unlinked",
                 evidence="B.cpp"),
        data_row(0x4000, 0x10, "__DATA,__bss", "bss"),
    ]


class TableCheckTests(unittest.TestCase):
    def setUp(self):
        version_data.SECTIONS["test"] = TEST_SECTIONS

    def tearDown(self):
        del version_data.SECTIONS["test"]

    def errors(self, rows):
        return check_rows("test", HEADER, rows, {"A.cpp", "B.cpp"})

    def test_consistent_rows_pass(self):
        self.assertEqual(self.errors(consistent_rows()), [])

    def test_each_inconsistency_is_found(self):
        cases = {
            "gap after": lambda rows: rows.__setitem__(1, {**rows[1], "address": "0x00001009",
                                                          "size": "0x7"}),
            "rows cover": lambda rows: rows.__setitem__(5, {**rows[5], "size": "0x8"}),
            "excluded status": lambda rows: rows[1].update(status="pending", link="unlinked"),
            "bss kind": lambda rows: rows[5].update(kind="object"),
            "initializer": lambda rows: rows[2].update(kind="object"),
            "no verified function": lambda rows: rows[4].update(evidence="C.cpp"),
            "linked without": lambda rows: rows[4].update(link="linked"),
            "but not linked": lambda rows: rows[0].update(link="unlinked"),
            "evidence on a row": lambda rows: rows[2].update(evidence="A.cpp"),
            "without evidence": lambda rows: rows[0].update(evidence="-", link="unlinked"),
            "without a source": lambda rows: rows[3].update(source_file="-"),
            "out of order": lambda rows: rows.insert(0, rows.pop(5)),
        }
        for expected, damage in cases.items():
            with self.subTest(expected):
                rows = [dict(r) for r in consistent_rows()]
                damage(rows)
                errors = self.errors(rows)
                self.assertTrue(any(expected in e for e in errors), errors)

    def test_header_must_be_the_android_header(self):
        self.assertTrue(check_rows("test", HEADER[:-1], consistent_rows(), set()))


class OwnershipTests(unittest.TestCase):
    def function(self, origin, source):
        return {"origin": origin, "source_file": source}

    def test_any_game_reference_makes_game_data(self):
        functions = [self.function("irrlicht", "X.cpp")] * 3 + [self.function("game", "A.cpp")]
        self.assertEqual(vote(functions), ("game", "A.cpp"))

    def test_majority_rule_for_pointers(self):
        functions = [self.function("irrlicht", "X.cpp")] * 3 + [self.function("game", "A.cpp")]
        self.assertEqual(vote(functions, game_wins=False), ("irrlicht", "X.cpp"))

    def test_unattributed_functions_say_nothing(self):
        self.assertIsNone(vote([self.function("-", "-")]))
        self.assertIsNone(vote([]))


class FakeImage:
    def __init__(self, data):
        self.data = data

    def read(self, address, size):
        return self.data.get(address, bytes(size))[:size]


class FakeFunctions:
    areas = {"A.cpp": "ai"}


class MatchingTests(unittest.TestCase):
    def test_strings_split_at_nul_runs(self):
        self.assertEqual(cstring_chunks(b"ab\0cd\0\0\0e\0"), [(0, 3), (3, 8), (8, 10)])
        self.assertEqual(cstring_chunks(b"\0x\0"), [(0, 1), (1, 3)])

    def test_rows_need_full_coverage_but_three_zero_bytes(self):
        image = FakeImage({0x100: b"abcdefg\0\0\0\0\0", 0x200: b"abcd"})
        padded = Row(0x100, 12, "__DATA,__const", "object")
        short = Row(0x200, 4, "__DATA,__const", "object")
        pieces = [Piece("A.cpp", "__DATA,__const", 0, 8, 0x100, verified=True),
                  Piece("A.cpp", "__DATA,__const", 0, 3, 0x200, verified=True)]
        apply_matches([padded, short], pieces, image, FakeFunctions())
        self.assertEqual(padded.status, "pending")     # 4 zero bytes uncovered
        pieces[0].size = 9
        apply_matches([padded], pieces, image, FakeFunctions())
        self.assertEqual(padded.status, "matched")
        self.assertEqual(short.status, "pending")       # 'd' is not covered

    def test_rejected_pieces_earn_nothing(self):
        row = Row(0x100, 4, "__DATA,__const", "object")
        apply_matches([row], [Piece("A.cpp", "__DATA,__const", 0, 4, 0x100, verified=False,
                                    reason="bytes differ")], FakeImage({}), FakeFunctions())
        self.assertEqual(row.status, "pending")

    def test_linked_only_from_the_owning_source(self):
        own = Row(0x100, 4, "__DATA,__const", "object", symbol="s", source="A.cpp",
                  origin="game", area="ai", status="matched", evidence=["A.cpp"])
        other = Row(0x104, 4, "__DATA,__const", "object", symbol="t", source="A.cpp",
                    origin="game", area="ai", status="matched", evidence=["B.cpp"])
        library = Row(0x108, 4, "__DATA,__const", "object", symbol="u", source="X.cpp",
                      origin="irrlicht", status="matched", evidence=["X.cpp"])
        finish([own, other, library])
        self.assertTrue(is_linked(own))
        self.assertEqual((own.link, other.link, library.link), ("linked", "unlinked", "excluded"))

    def test_unnamed_row_owned_by_its_single_evidence_source(self):
        row = Row(0x100, 4, "__DATA,__const", "object", source="B.cpp", origin="irrlicht")
        apply_matches([row], [Piece("A.cpp", "__DATA,__const", 0, 4, 0x100, verified=True)],
                      FakeImage({0x100: b"abcd"}), FakeFunctions())
        finish([row])
        self.assertEqual((row.source, row.origin, row.area, row.link),
                         ("A.cpp", "game", "ai", "linked"))


class ReportTests(unittest.TestCase):
    def test_zero_fill_sections_are_reported_apart(self):
        function = {"address": "0x00001000", "size": "0x10", "origin": "game", "area": "ai",
                    "source_file": "A.cpp", "status": "matched", "symbol": "f",
                    "demangled": "f()"}
        rows = [data_row(0x3000, 0x10, "__DATA,__const", status="matched", link="linked",
                         evidence="A.cpp"),
                data_row(0x4000, 0x8, "__DATA,__bss", "bss", status="matched", link="linked",
                         evidence="A.cpp"),
                data_row(0x4008, 0x8, "__DATA,__common", "bss")]
        result = report([function], rows)
        validate(result)
        self.assertEqual(result["measures"]["total_data"], 0x10)
        categories = {c["id"]: c["measures"] for c in result["categories"]}
        self.assertEqual((categories["bss"]["total_data"], categories["bss"]["complete_data"]),
                         (0x10, 0x8))
        self.assertFalse(result["units"][0]["metadata"]["complete"])

    def test_committed_data_tables_are_consistent(self):
        for version in versions.OTHERS:
            path = version.config / "data.tsv"
            if not path.exists():
                continue
            with self.subTest(version.key):
                rows = read_tsv(path)
                self.assertEqual(check_rows(version.key, versions.read_header(path), rows,
                                            version_data.verified_sources(version)), [])


if __name__ == "__main__":
    unittest.main()

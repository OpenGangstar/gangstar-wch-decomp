"""Naming iPad functions by solving loose matches (tools/ipad_check.py)."""

import unittest

from tools.ipad_check import callee_names, solve

STARTS = {0x100, 0x200, 0x300, 0x400, 0x500}


class SolveTests(unittest.TestCase):
    def test_unique_match_is_placed(self):
        placed, callees = solve({"f": [(0x100, [])]}, {}, {}, STARTS)
        self.assertEqual(placed, {"f": 0x100})
        self.assertEqual(callees, {})

    def test_ambiguous_match_is_not_placed(self):
        placed, _ = solve({"f": [(0x100, []), (0x200, [])]}, {}, {}, STARTS)
        self.assertEqual(placed, {})

    def test_known_callee_narrows_matches(self):
        candidates = {"f": [(0x100, [("g", 0x300)]), (0x200, [("g", 0x400)])]}
        placed, _ = solve(candidates, {"g": 0x400}, {}, STARTS)
        self.assertEqual(placed, {"f": 0x200})

    def test_trusted_address_is_never_taken(self):
        placed, _ = solve({"f": [(0x100, []), (0x200, [])]}, {"h": 0x100}, {}, STARTS)
        self.assertEqual(placed, {"f": 0x200})

    def test_placement_propagates_through_callees(self):
        # f is unique; it places g, which makes h's match unique.
        candidates = {
            "f": [(0x100, [("g", 0x300)])],
            "h": [(0x200, [("g", 0x300)]), (0x500, [("g", 0x400)])],
        }
        placed, callees = solve(candidates, {}, {}, STARTS)
        self.assertEqual(placed, {"f": 0x100, "h": 0x200})
        self.assertEqual(callees, {"g": 0x300})

    def test_callee_is_not_placed_off_a_function_start(self):
        placed, callees = solve({"f": [(0x100, [("malloc", 0x4afeec)])]}, {}, {}, STARTS)
        self.assertEqual(placed, {"f": 0x100})
        self.assertEqual(callees, {})

    def test_callee_with_own_body_must_agree(self):
        candidates = {"f": [(0x100, [("g", 0x300)])], "g": [(0x400, [])]}
        placed, callees = solve(candidates, {}, {}, STARTS)
        self.assertNotIn("g", placed)
        self.assertEqual(callees, {"g": 0x300})


class CalleeNameTests(unittest.TestCase):
    def test_one_caller_is_not_enough(self):
        candidates = {"f": [(0x100, [("g", 0x300)])]}
        placed, callees = solve(candidates, {}, {}, STARTS)
        self.assertEqual(callee_names(placed, callees, candidates), {})

    def test_two_callers_locate_a_callee(self):
        candidates = {"f": [(0x100, [("g", 0x300)])], "h": [(0x200, [("g", 0x300)])]}
        placed, callees = solve(candidates, {}, {}, STARTS)
        self.assertEqual(callee_names(placed, callees, candidates), {"g": 0x300})


if __name__ == "__main__":
    unittest.main()

# Script::executeCommand: layout candidate

Target: `libsanangeles.so`, `Script::executeCommand`, retail 12,636 bytes.
`Script-executeCommand-layout.patch` is unapplied and unmatched. It emits
12,632 bytes. Only the function's `.text` and its jump-table `.rodata`
differ from the canonical build; every other `Script.cpp` section is
identical.

## What the candidate establishes

- **Case-entry layout order.** Layout follows the switch successor edge
  order. Explicit same-as-default case arms (`case 4`, `case 9`) reorder
  those edges through forwarder removal.
- **Reload scratch rotation.** Rotation follows case source order. Several
  cases are moved so each one follows a case that ends on the register it
  needs.
- **Return-value copy blocks.** These match retail. Out-of-SSA groups edges
  by pending constant, and the candidate has explicit join variables for
  cases 49 and 64.
- **Block order.** Profile-time dead tests (struct-copied constants that fold
  after profiling, and late-folding pointer tests) and some `switch` forms
  (cases 24 and 49) reproduce retail's order for most cases.
- **Gcse PRE spill order.** The cse1 instruction count stays in the window
  that gives retail's spill-slot order (`n` 5009..5015).

## Remaining differences

The per-case score is 94, mostly from case 64 (50), case 86 (13) and case
101 (11).

- **Case 64:** block placement, including one far-jump direction set by
  tree block order at probability 5000.
- **Case 86:** cold-tail tie order.
- **Case 101:** a reload-rotation offset.
- **Other cases:** small reload-rotation differences.

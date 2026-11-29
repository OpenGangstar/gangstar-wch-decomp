# Script::executeCommand: layout candidate

Target: `libsanangeles.so`, `Script::executeCommand`, retail 12,636 bytes.
`Script-executeCommand-layout.patch` is unapplied and unmatched.

The patch emits a function body of 12,636 bytes. The section is 12,640 bytes
because the `.align 3` double-constant pool pads it with two `nop`s, as in
retail. Within the first 12,636 bytes, 36 bytes differ from retail. Only the
function's `.text` differs from the canonical build; every other `Script.cpp`
section is identical.

## What the candidate establishes

- **Block order comes from source spelling.** Block frequencies are fixed at
  the tree profile pass, so `if`/`else if` chains, `switch` statements and
  `&&` forms give different arm frequencies with identical code. The patch
  uses retail's evident spellings:
  - `switch` for metatype 23/34 and for cases 36, 49 and 85;
  - `if` for case 24;
  - min/max clamps for cases 96-98;
  - plain bool tests in case 64.

  These replace most of the earlier tuning hints.
- **Case-entry layout order follows the switch successor edges.** Explicit
  same-as-default arms reorder those edges.
- **Reload scratch rotation runs in insn-stream order.** That order is case
  source order, followed by the jump-threading duplicates that VRP1 appends
  in case order. Cases are ordered so each one follows a case ending on the
  register it needs.
- **Case 41 uses a `start` flag.** This makes block A a thread duplicate at
  the function end. The form is behaviour-equivalent on every path.
- **Return-value copy blocks.** Out-of-SSA groups edges by pending constant.
  These blocks match retail through explicit join variables and label
  placement.
- **gcse PRE spill order.** The cse1 instruction count stays in the window
  that gives retail's spill-slot order (`n` 5009..5016).

## Remaining differences (36 bytes)

- **Case 104:** the `s_raceTimer` GOT load uses a different reload register.
- **Case 64:**
  - the last tail duplicate at 0x2e36 uses a different register;
  - one far-branch sense at 0x303e differs (probability exactly 5000).
- **One equal-key tie:** the case-64 `message=0x3022` block and the case-89
  skipped/moveObject block are laid out in swapped order near 0x2e62.

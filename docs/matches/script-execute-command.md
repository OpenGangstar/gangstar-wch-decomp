# Script::executeCommand exact match

`Script::executeCommand(Structs::ScriptCommand const*, int, int)` matches all
12,636 retail bytes at Thumb address `0x00339cb9`, including relocations. The
function is added to `Script.cpp`. Its jump table, string literals and static
buffer are placed at their retail addresses and verified as sections.

## Source form

The function interprets one script command per call through a large `switch`
on the opcode. The retail bytes depend on block layout, register allocation
and reload rotation across the whole function. The source reproduces them with
plain spellings where possible, and no-code hints where not, each commented:

- **Block frequencies come from source spelling.** Frequencies are fixed at
  the tree profile pass, so the form of each branch decides where its blocks
  are placed:
  - `switch` for metatype 23/34 and for cases 36, 49 and 85;
  - `if` chains for case 24;
  - min/max clamps for cases 96-98;
  - plain bool tests in case 64.
- **Case-entry layout order follows the switch successor edges.** Explicit
  same-as-default arms (`case 4`, `case 9`) reorder those edges.
- **Reload scratch rotation.** Reload hands out scratch registers in
  instruction-stream order: case source order, then the jump-threading
  duplicates appended in case order. The cases are ordered so each one
  follows a case that ends on the register it needs.
  - Case 41 uses a `start` flag so its block A becomes a thread duplicate at
    the function end, as in retail. Its behaviour is unchanged on every path.
  - Case 42 reaches one exit copy through a labelled block. Nothing falls
    through into it.
- **Return-value copy blocks.** Out-of-SSA groups edges by pending constant.
  Explicit join variables (`r49`, `r64`) and label placement (`t64f`,
  `test64`) give retail's copy blocks and forwarder positions.
- **gcse PRE spill order.** The cse1 instruction count stays in the window
  that gives retail's spill-slot order. Identity pointers through
  `__builtin_frob_return_addr` and type spellings rebalance it.
- **Late-folding dead tests.** These are integer tests built from `this` that
  can never be taken and fold after the profile pass. They set the
  frequencies of the few remaining equal-key block ties. None emits code.

## Linking

The unit places `.text` at `0x00339cb8`, the jump table at `0x0042e848`, ten
string-literal sections and the `buffer` static. It also places the inline
`IEvent`/`EvNPCDespawn` destructors and vtables at their retail addresses, adds
PLT `PROVIDE`s for the libc and AEABI helpers, and binds the Thumb callees as
external functions. The section ends in two `nop` pads from the `.align 3`
double-constant pool, as in retail.

# PhysicAttributes::ComputeShortestPath exact match

`PhysicAttributes::ComputeShortestPath(int, int, vector3d<float>,
vector3d<float>, float)` matches all 1,668 retail bytes at Thumb address
`0x00320ca1`, including relocations. The function and its file-local `A*`
helpers are added to `PhysicAttributes.cpp`. Every other section of the unit
stays byte-identical.

## Source form

The function runs an `A*` search over the navigation triangles, with open and
closed node lists, and writes the resulting path. The retail bytes depend on
gcse PRE spill order, local and global register allocation, reload rotation
and commutative operand order. Each hint below is commented in the source:

- **Spill-slot order.** gcse PRE sizes its expression hash table as
  `S = max(n/4, 11) | 1` buckets, where `n` is the cse1 instruction count.
  Reaching registers are created in bucket order. Frame-address hashes are
  fixed, so only `S = 159` (`n` 636..639) gives retail's order. The function
  sits at `n = 639`. It gets there through:
  - shift-form index arithmetic in `unsigned int` locals;
  - identity pointers via `__builtin_frob_return_addr`;
  - a shared identical-arm store;
  - a selector-shaped `erase_sel`.
- **Register allocation.** `frob(0)` dead links (`if (frob(0) != 0) goto L;`,
  never taken) coalesce the erase data pointer with `u` and `found` with the
  region temporary. That gives retail's local and global allocation order.
  The constant-false jump is deleted at cse1, so it costs no instructions.
- **Operand and load order.**
  - The search key is a union with an overlapping array, so tree-sink and
    sched2 place the key stores as retail does.
  - The found-arm element is read through an under-aligned typedef, which
    keeps the load at the compare.
  - A first-iteration-only prefetch gives the pointer a second use.
  - Dead shift chains and a labelled crossjumped selector set SSA versions
    and reload rotation.
- **DECL_UID pads.** File-local symbol names feed compiler hash tables, so the
  unit's other functions depend on the file's declaration volume. Unused
  enums (`WCH_ISEG_PAD`, `CL_PAD`, `WCH_PAD`, `WCH_CSP_PAD`) keep every
  function byte-identical at the real source path. `WCH_CSP_PAD` holds 540
  enumerators.

## Linking

`.text` is placed at `0x00320ca0` in the shared
`PhysicAttributesResetSections.ld`. `CharacterAiStartup.ld` now places
`GetTriCenter` at `0x0031a4cc` instead of discarding it, because
ComputeShortestPath calls it.

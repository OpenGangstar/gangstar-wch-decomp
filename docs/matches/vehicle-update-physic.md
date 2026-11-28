# Vehicle::UpdatePhysic exact match

`Vehicle::UpdatePhysic(float)` matches all 9212 retail bytes at Thumb address
`0x0030d6c9`, including relocations. The function is inserted into
`Vehicle.cpp`; the other sections of the file are unchanged.

## Source form

The function integrates the vehicle's physics each frame: wheel contact and
ground heights, jump and drift state, drive and non-drive impulses, skid
amount, stopDrag damping, the visibility tests and the wheel-trail effects.
Behaviour follows retail, including the `4500.0f` range divisor read from the
retail literal pool and the `init228` conversion field.

The retail bytes depend on register-allocator and block-layout details. The
source therefore carries no-code hints, each commented:

- **Block layout.** bb-reorder places blocks by edge probability and
  frequency, so several kinds of dead test steer it:
  - Struct-copied constants that fold only after the profile pass.
  - Late-folding integer tests built from `this`, which fold at VRP2 through
    nonnull.
  - Expect-wrapped dead tests.
  - Prefetch-based call-heuristic moves.

  None of these emits code. Together they reproduce retail's full trace and
  chain order (253 of 253 blocks).
- **Register allocation.** These forms give retail's pseudo priorities,
  copies and stack slots:
  - Single-field struct temporaries.
  - Statement order.
  - References to body velocities.
  - TER stops through `__builtin_frob_return_addr` (no code on ARM).
  - A pre-threaded stopDrag clamp.
- **Operand order.** Commutative operands are ordered by SSA version. The
  dead struct copies in the dead tests and the
  `getAnimators().first->animator` spelling set the SSA free-list order, so
  each PRE clamp phi gets the version retail's operand order needs.
- **cse2 canonical register.** The two skid tests are emitted in the order
  that makes `fl`'s last use the 0x2 test, which gives retail's
  `[sp,#24]` / `r8` split.

## Linking

The unit places `.text._ZN7Vehicle12UpdatePhysicEf` at `0x0030d6c8`. It
provides the `atan2f`, `powf` and `__aeabi_dadd` PLT entries and binds the
PlayerTest, PhysicAttributes and AchievementManager callees as external Thumb
functions. The section ends in two `nop` pads, as in retail before
`CreateBody`.

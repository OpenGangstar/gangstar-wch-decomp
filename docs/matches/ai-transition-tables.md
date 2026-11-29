# AI transition tables: every unit's own copy

The ten AI state-machine transition tables (`gameloft::ai::civPassive_trans`
through `scripted_vehicle_trans`) are internal-linkage constants from a
header. Every retail translation unit that includes the header has its own
copy: 82 copies of 1,488 bytes each, all byte-identical and in the same
order. GCC 4.2 emits unreferenced statics under `-fno-toplevel-reorder`.

Until this change, every unit read the tables through absolute symbols that
linker scripts pointed at the unit's retail copy (`retail_<unit>_transitions`).
The data was therefore retail-backed and never matched or linked.

## Source

`src/game/ai/AITransitionTables.h` defines the tables once.

- **Rows.** Each row is `{current StateID, TransitionCondition, next StateID}`.
  The values are numeric because the original state and condition names are
  unknown, as in the reconstructed switches.
- **Element type.** It is `TransitionWord`, a typedef of `unsigned int`.
  Its declaration takes the place of the removed import namespace in the
  compiler's declaration numbering.
- **Use.** Each unit includes the header where the import block was and uses
  `gameloft::ai::` names. `Vehicle.cpp` closes and reopens its
  `gameloft::ai` block around the include.

## Linking

`config/linker/ai-transitions/<unit>.ld` places the unit's ten sections, in
order, as one 1,488-byte output section at the address of that source's
retail copy. Every linker script that links the unit's object, its own or a
dependent unit's, includes the fragment instead of the ten absolute
assignments. Each owning unit's manifest compares the section.

`wanted-update-thunk` compiles `WantedLevelManager.cpp` through a nonmatching
wrapper, so the WantedLevelManager fragment also places that object's
sections.

## Declaration pads

The removed import blocks changed the compiler's allocation order in two
units. Pads restore the matched code there:

| Unit | Pad after the include |
| --- | ---: |
| `SideMission.cpp` | 9 enumerators (`WCH_SM_PAD`) |

`PhysicAttributes.cpp` needed a 1-enumerator pad at first. Its static
constructor entry (see [static-constructors.md](static-constructors.md))
restored the matched layout, so that pad was removed.

## Not converted

`NPC.cpp` and `ScriptManager.cpp` keep their retail imports for now. They are
on the maintainer's list of local files that are not committed, so their two
copies stay pending.

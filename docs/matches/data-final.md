# Final data: the four held-back sources and the last objects

## Why four sources were held back

`NPC.cpp`, `ScriptManager.cpp`, `StringManager.cpp` and `DataReloaderManager.cpp`
showed as modified when the coordinator session started, so they were
treated as local work and kept out of commits. The backed-up launcher
patches (`docs/COMMAND-BUILD-PLAN.md` and `tools/build.py`) never touched
them. By the time they were converted, their contents equaled `HEAD`
byte for byte, so no local edit was carried into these commits.

## What they needed

- **NPC and ScriptManager.** Their AI transition tables are now their own,
  and all four sources register their `.init_array` entries.
  - Removing ScriptManager's import block shifted GCC's private constant
    counter by 10, so `loadCommand`'s `C.N` constant sections changed names.
    `ScriptManagerQuerySections.ld` now names the new sections. The code and
    the placed bytes are unchanged.
- **ScriptManager statics.**
  - `debugOn` is `true`. It is defined in the C-linkage spelling the other
    units already use.
  - `s_fadeIntensity` and `s_fadeTime` are -999.
  - Also defined: `s_playerTest`, `s_me`, the failure state and the race
    timers.
- **StringManager tables.** `LANGUAGES` and `SHEETS` are NULL-terminated name
  tables, and their literals reproduce the retail string section exactly.
  - Three sheet names ("menu", "global", "init") are MenuManager's literals.
    The retail linker merged them, so they are external references.
  - `amountReversedNbsp`, ";psbn&", is defined instead of being provided at
    its retail address.

## The last objects

- **PlayerTest's context model names.** Defined at the end of the file, so
  `switchContext` keeps its matched allocation.
- **`ASprite::s_global_transform`.** Startup-constructed storage under the
  member's symbol, like the other objects in `LocalStartupStorage.h`.
- **Tail strings.** "</font>", "btnLegend" and "btnObjective" are tails of
  longer strings in the same unit. They are now section-relative linker
  symbols in the unit's own output section, not absolute retail addresses.

Data catalogue fixes: coverage over the union of verified pieces, padding
tails, and library ownership by reference and by entity name (see
[DATA.md](../DATA.md)). Library literals and a gameswf vtable that the anchors
had attributed to game files now count as library data.

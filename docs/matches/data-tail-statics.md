# Data tail: globals, statics and tables

Most remaining game data was storage that sources only declared. Their code
reached it through `extern` declarations, hidden imports or C-linkage mangled
spellings, which the generated `retail-symbols.ld` or linker-script
assignments bound to retail addresses. Each owning source now defines the
object with its declared type and the retail initial value.
`config/linker/data/<unit>.ld` places it at the retail address. Every
dependent link includes the same fragment, before any catch-all `/DISCARD/`.

## Notable reconstructions

- **MenuManager.**
  - `s_GlypOptimizerData` is 14 `{font, size, text}` entries.
    - "title" points into the tail of "tutorialtitle", as in retail.
    - Four strings pooled with other objects stay external references: the
      engine's "default" and three of MenuWidget's matched strings.
  - `s_WeaponShopData` is 8 entries; each code is written as
    `index << 16 | category`.
  - Also defined: the cheat sequence, the table counts, and the car-rental
    storage.
  - The 24 strings anchored to `GSWeaponShopMenu.cpp` are really these
    tables' strings.
- **MenuState.** `s_gameSettings`, `s_achievementCategories` and
  `s_helpSpecializedEntries`, each with its own title strings. The 22 strings
  anchored to `MenuManager_Map.cpp` are MenuState's.
- **Vehicle.** The impact-sound tables, the 12 gear-profile tables (internal
  linkage, as in retail), and `gear_profiles::profiles`: 4 × 28-byte
  `GearProfile`, the unnamed 0x70-byte `.bss` row.
- **Static constructors.**
  - `CarSounds::s_SoundCallbacks` and `customFactory` are now ordinary global
    objects.
  - GCC generates their `__static_initialization_and_destruction_0`,
    `__tcf_0` and `.init_array` entries with the retail bytes. The
    hand-written copies are removed.
  - `CarSoundParameters`'s empty constructor and destructor move first, so
    the generated constructor is named `_GLOBAL__I__ZN18CarSoundParametersC2Ev`
    as in retail.
- **Logs.** `Logs::s_newSession = true`. This unit compiles without
  `-fdata-sections`, so its single-object `.data` section is placed whole.
- **TouchScreenBase.** `CLEAN_UP_DELAY = 0.5`, and `update()` uses it. The code
  bytes are unchanged.
- **Plain globals and statics.**
  - C globals: `app-android.c` (window size 854×480, `gAppAlive`, `isResume`,
    `mEnv`) and `wrapper.cpp`.
  - Static members: `Application`, `GS3DStuff`, `Script`'s drive statistics,
    `GSFailure`, `CControlManager`, `CopController`, `WantedLevelManager`,
    `StateBase`, `GSSplash` and `Character`.
- **Inferred types.** `npc1`, `npc2` and `item` in `COnFootControlHandler.cpp`,
  and `gsLoading` and `isInterrupt` in `Application.cpp`, have no retail use.
  Their sizes come from the retail symbols and their types from their names;
  a comment in the source says so.

## Catalogue refinements

- In `.bss`, an uncovered tail under 4 bytes that ends on a word boundary,
  after a verified prefix, is alignment padding. Some 1-byte function-local
  statics form 4-byte unnamed rows with their padding.
- Vague-linkage objects (guards, vtables, typeinfo) are linked unless one of
  the units that emitted them reaches them through a retail-address symbol.
  The anchor-assigned owner may not use them at all.

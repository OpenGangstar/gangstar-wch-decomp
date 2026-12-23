# iPad HD 1.0.0: goals, investigation and plan

The iPad release gets the same goals as the Android library:

- **100% byte-matched game code.** Every game function compiles from C++ to
  exactly the retail bytes and relocations.
- **Game data catalogued, matched and linked.** Every game data object is
  catalogued, its bytes and relocations are verified, and it is linked from
  its own definition.

It shares the Android C++ wherever the iPad bytes allow. The match standard is
unchanged: only an exact-byte comparison establishes a match, compiler output
is never edited, and approximate similarity is never credited. Version layout,
catalogue and report are in [VERSIONS.md](VERSIONS.md).

## Phase 1: the binary and its compiler (done)

| Fact | Evidence |
| --- | --- |
| Mach-O armv7, decrypted | `LC_ENCRYPTION_INFO` cryptid 0 |
| ARM-mode code | all 1,123 code symbols are ARM; data pointers into code are word-aligned |
| Built against iOS SDK 3.2 | `Info.plist`: `DTSDKName iphoneos3.2`, `MinimumOSVersion 3.2`, no `DTCompiler` key |
| Compiler: Apple GCC 4.2, build **5659** (January 2010) | Retail calls through memory as `mov lr, pc; ldr pc, [..]`; build 5664 lost that form with Apple Radar 7649286 (2010-02-16). 5659 gives the most exact functions of the published builds (below) |
| Flags: `-Os -marm -mcpu=cortex-a8 -mfloat-abi=softfp -mfpu=neon -fPIC -fvisibility=hidden -fno-rtti -fno-exceptions` (Xcode's Release defaults: `-Os`, PIC, symbols hidden) | Only `-Os` inlines `AnimObject::ChangeAnim`/`Restart` into `SetAnim(int)` without inlining `SetAnim` into `SetAnim(int,int)`, the iPad's pattern; `-O2`/`-O3` differ elsewhere |

`-Os` and the CPU flags are the best evidence so far, not final. They will be
confirmed across many functions, as the Android flags were.

## Phase 2: the toolchain (done)

Apple published GCC 4.2's source under the GPL. `tools/ipad_toolchain.sh`
builds it as a cross compiler for `arm-apple-darwin10` in MSYS2. It also
fetches `llvm-mc` (LLVM 19.1.7) as the Mach-O assembler, because Apple's
`cctools as` is not available. Both are pinned by SHA-256 and land in
`toolchain/ipad/` (git ignored, never committed).

**Host patches.** `config/toolchain/ipad/gcc-msys2-host.patch` makes two
host fixes in `config/arm/arm.c`: it removes a `<ctype.h>` include that
clashes with GCC's `safe-ctype.h` on newlib, and uses `TOLOWER`/`ISDIGIT`
instead of `tolower`/`isdigit`. Neither changes code generation.

**32-bit `HOST_WIDE_INT`.** Apple's compiler ran on i386. `config.gcc` sets
no `need_64bit_hwint` for `arm*-*-darwin*`, so its `HOST_WIDE_INT` was a
32-bit `long`. An LP64 build of the same source has 64 bits, and orders some
operands and instructions differently. `config/toolchain/ipad/gcc-hwi32.patch`
restores the 32-bit type. It changes host integer widths and host-side
format checks only, not the compiler's logic. On the same source it matches
7,680 more bytes net (`PhysicAttributes::IntersectSegmentWithHeightMap` and
`Vehicle::setSpeed`, for example).

**Assembler adapter.** GCC 4.2 prints conditional block transfers in the
pre-UAL order (`ldmgtfd`). `tools/ipad_asm.py` respells only those, in UAL
order (`ldmfdgt`): the same instruction with the same encoding. Nothing else
in the compiler's output is changed, and a unit test holds it to that.

**Proof**, with the scripted toolchain at `-Os`, against `baselib/ipad/GangstariPadUS`:

| Function | iPad address | Result |
| --- | --- | --- |
| `PlayerTest::setCash(int)`, the **unchanged Android body** | `0x00032b84` | EXACT, 32 bytes |
| `AnimObject::SetPosition(float, float, float)` | `0x000268d8` | EXACT, 16 bytes |
| `AnimObject::SetAnim(int, int)` | `0x00026914` | identical except the `BL` displacement, a relocation to `SetAnim(int)`; needs the Phase 4 checker |
| `AnimObject::SetAnim(int)` | `0x000268e8` | differs: the iPad's condition is written differently from Android's (two branches, no if-conversion); open |

## Phase 3: what can be reused from Android (done; rerun as source changes)

`python tools/ipad_reuse.py` compiles **every** Android translation unit with
the iPad compiler and flags, assembles it, and checks each game function
against the iPad binary (Phase 4's checker):
- at its paired address when the catalogue has one;
- otherwise at every catalogued start with the same first word.

The result is `config/versions/ipad/reuse.tsv`, one row per compiled Android
game function.

**Making the source portable.** Two changes, both verified by the full
Android gate (5,700 function checks, data still 161,011 / 161,011 bytes):
- **`operator new`** declarations use `__SIZE_TYPE__`, GCC's spelling of
  `size_t`: `unsigned int` on Android, `unsigned long` on Darwin. It is the
  same type on Android and adds no declaration.
- **Named ELF sections** (`.rodata.*`, `.init_array`, link-once strings) go
  through the macros in `core/Sections.h`. On Android they expand to the same
  attributes. On Darwin they use the default section, and `__mod_init_func`
  for constructor entries.

All 184 translation units compile and assemble for the iPad.

**Choosing the flags.** `-Os` gives the most exact functions (203), against
192 for `-O2` and 162 for `-O3`. It is the iPad's level.

| Result for the 3,713 Android game functions compiled | Count |
| --- | ---: |
| `shared`: the Android body builds the iPad bytes, EXACT | 203 (50 at their paired address, 153 found only by compiling) |
| `differs`: paired, bytes differ | 405 (295 by size, of which 124 within 10%; 38 same size; the rest call other targets) |
| `unplaced`: no iPad function of this name, and no unique exact match | 3,105 |

**What the numbers mean.**
- **Reusable.** Hundreds of Android bodies build the iPad's bytes
  unchanged.
- **Differs.** The iPad source differs in those functions (it is two years
  older), or the iPad inlined differently. These need their own
  definitions, under `src/versions/ipad/`.
- **Unplaced.** These are functions whose iPad counterpart has not been
  located: inlined, absent, or different enough that neither the pairing
  passes nor an exact compile found it. Each one located later moves to
  `shared` or `differs`.
- **Ambiguous matches.** Several tiny functions (`bx lr` and the like) match
  many places; with no unique address they stay unplaced and are never
  credited.

**Feeding the catalogue.** Exact builds at a unique address become pairs
(`paired_by = compile`). They are the only rows the catalogue marks
`matched`, and `tools/versions.py tables` fails a `matched` row without such
a build. The iPad report shows **175 matched game functions**: verified
EXACT builds of committed source, reproducible with `tools/ipad_reuse.py`.

**Completed units.** Until Phase 7 there was no iPad data table, so no iPad
unit was reported complete. With it, completion follows the Android rule (see
Phase 7).

## Phase 4: the Mach-O checker (done)

`tools/ipad_check.py` compares a compiled function with the iPad binary,
relocation-aware:
- every byte outside a relocated field must be equal;
- a call (`BR24`) must reach the function or symbol stub of the name the
  object calls;
- a PC-relative literal (`SECTDIFF` with its `PAIR`) must reach the same
  string, imported pointer or function;
- sizes must agree.

References into data are reported `REFS` and never credited until Phase 7
gives the iPad a data catalogue.

**Assembler adapter, extended.** `tools/ipad_asm.py` now covers every
pre-UAL spelling GCC 4.2 prints:
- conditional sized loads and stores;
- conditional block transfers;
- VFP arithmetic, compares, conversions and block transfers.

The proof is 1,816 distinct rewritten instructions, assembled in both
spellings (GNU `as` on the original, `llvm-mc` on the respelling), with
identical bytes (`tests/data/ipad_pre_ual.s`, run by the unit tests wherever
both assemblers exist).

## Phase 7: data catalogue, matching and linking (tooling done)

    python -B tools/version_data.py --version ipad    # needs the binary and build/ipad-reuse
    python -B tools/versions.py tables                # checks the committed table (CI)
    python -B tools/bytematch.py --version ipad       # reports it

`tools/version_data.py` writes `config/versions/ipad/data.tsv` with the
columns of `config/data.tsv`, so the report reads it like the Android table.

### What is catalogued

| Section | Rows |
| --- | --- |
| `__TEXT,__cstring` | one row per string; a run of NULs stays with the string before it |
| `__TEXT,__const` | read-only objects; unnamed ranges split into strings and binary literals (`split_anonymous`) |
| `__DATA,__mod_init_func` | one row per initializer pointer, named after the initializer |
| `__DATA,__const` | vtables, typeinfo and other relocated constants |
| `__DATA,__data` | writable globals and statics, guards |
| `__DATA,__common`, `__DATA,__bss` | zero-fill storage, kind `bss`, reported apart |

Rows tile each section without gaps or overlaps. The section ranges are fixed
in `SECTIONS`. The generator checks them against the binary, and the table
check uses them to prove the tiling without it.

| Excluded | Reason |
| --- | --- |
| `__text`, `__symbolstub1`, `__stub_helper` | code, and import stubs the static linker generates |
| `__nl_symbol_ptr`, `__lazy_symbol` | pointer slots the static linker generates, one per indirect symbol. Code reaches the objects through them, and those objects are catalogued. |
| `__gcc_except_tab` | compiler-generated exception tables (as `.ARM.extab` on Android) |
| `__program_vars` | C runtime startup data (`crt1.o`) |
| `__objc_*`, `__cfstring`, `__ustring` | Objective-C metadata and CoreFoundation constant strings of the iOS platform layer, which has no Android source. Their pointers still count as references, so a string only they use is platform data, not game data. |

### Row boundaries

The executable keeps no symbol sizes and no relocations, so objects are
bounded by what the binary shows:
- named symbols (exported and weak: vtables, typeinfo, guards); extra names
  at the same address become aliases;
- addresses the code loads. The code is position-independent (17,120
  PC-relative literal references): `ldr rT, [pc, #n]` followed by `add rD,
  pc, rT` or `ldr rD, [pc, rT]`, either directly or through a local
  non-lazy pointer slot;
- addresses that data words point to.

The binary has no relocations, so a data word counts as a pointer whenever
its value lies in a catalogued section. A rare integer of that value adds a
boundary, but never a match.

### Ownership

Each row's `source_file`, `origin` and `area` come from the iPad functions
that refer to it. Their own origin and source come from `functions.tsv` (`pair`
or `neighbours`). The first rule that applies decides:

1. A named object whose name classifies as a library belongs to that
   library.
2. **Direct loads.** On Mach-O, a PC-relative literal reaches only an object
   of its own translation unit. Another unit's object is reached through a
   non-lazy pointer. If any game function loads the row, it is game data of
   the most frequent game source. Otherwise the most frequent library owns it.
3. **Code pointers.** For a row such as a vtable, the functions it points to
   decide, by majority.
4. **Pointing rows, then pointer slots.** The rows that point to it decide,
   and after them the functions that reach it through a non-lazy pointer.
   This step repeats until nothing changes.
5. **No owner.** Unreferenced rows, and rows that only unattributed functions
   use, get origin `-` and are not game data.

When one source's compiled object emitted an unnamed matched row, that source
owns it, as on Android. Data of an inline singleton is emitted by every unit
that uses it, and often not by its class's own file. The linker keeps the first
copy, so the first of those units in link order owns the row
(`assign_emitters`).

### Matching

Nothing is matched by similarity. A row is `matched` only when all three steps
hold.

**1. Placement.** A function gives evidence when `reuse.tsv` records it as
`shared` or `refs` and `tools/ipad_check.py` verifies it again, EXACT or
REFS, at that address. Each PC-relative literal it loads is a compiled
`SECTDIFF`/`PAIR`, which names the compiled object and offset. The same
literal in the retail function gives the retail address.

The compiled object is the atom around that offset:
- from the preceding non-temporary symbol to the next one, which is how
  `ld` splits a `.subsections_via_symbols` object;
- in `__cstring`, the whole string.

An `__mod_init_func` entry is placed where the retail entry holds the address
of the initializer verified from the same object.

**2. Comparison.** The atom's section must map to the retail section
(`COMPILED_SECTIONS`: coalesced sections go to their plain counterpart).
- Every byte outside a relocation must be equal.
- Every pointer word (`ARM_RELOC_VANILLA`) must hold the retail address of
  the same function, the same string, or the same compiled object placed by
  step 1, plus the same addend.
- Any other relocation rejects the atom, and so does a pointer whose target
  has no verified address.
- Strings compare by content. Zero-fill atoms compare by placement and size
  only.

**3. Coverage.** Verified atoms must cover the whole row, except at most 3
trailing zero bytes, as on Android.

The retail binary has no relocations to compare against. An integer in the
compiled object can therefore never pass as a pointer: it would have to equal
a retail absolute address, which an unlinked object cannot know.

### Guard slots

An inline singleton (`StateMachine::getInstance`) reaches its guard through a
pointer slot that GCC puts after the unit's own `__data`. The linker keeps one
copy of the function and drops the others, but keeps every unit's slot. So
retail's `__data` holds words that no code reads (0x4ee24c, for example).

Such a word gets a row of its own and counts as game data. `place_guard_slots`
places our slots by link order: between two units with placed variables, the
number of slots our objects emit must equal the number retail has. Each slot
must then hold its own guard's address, or its row stays pending.

GCC writes the slots only when the unit sees the singleton's definition before
other code. The units therefore include that header first on the iPad.

The order of two slots is the order of GCC's hash table of symbol pointers. It
depends on how many symbols the unit refers to and, when two names share a
bucket, on which one was used first. That follows the order of the unit's
definitions and of the inliner's work (GCC expands last the function that
received the newest inlined copy), so three units are arranged for it:
- `MenuManager_Map.cpp` holds the map code (0x91630-0x92668) on the iPad, as in
  retail. Android compiles the same headers inside `MenuManager.cpp`.
- `SideMission.cpp` has seven functions moved, and `enableCheckpoints` in a
  header that each version includes at its own place. The order that gives
  retail's slots is not known to be retail's own source order.
- `Vehicle.cpp` gives `CGameFactory::getInstance` 18 calls of a small helper
  that leave no code. They make GCC expand it after `Vehicle::step`. A large
  change in the unit's inlining can undo this; check the slots after one.

### Linking

Android counts a row as linked when its own unit's verification image no
longer reaches the retail copy through an absolute symbol. The iPad has no
verification link: no linker scripts and no absolute retail symbols. Nothing
binds a compiled object to a retail address except the evidence above.

So a matched row is `linked` exactly when one of the atoms that verified it
came from **its owning source's own compiled object** (`is_linked`; the table
check enforces it both ways). If only another unit's object verified it, as
with a shared string, the row stays `unlinked`.

### Report

`tools/bytematch.py --version ipad` reads the table when it exists:
- `total_data`, `matched_data` and `complete_data` come from the stored rows;
- `__bss` and `__common` go to the `bss` category;
- each unit lists its data sections.

A unit is complete when all its functions are matched and all its data rows
are linked, the Android rule. A unit whose functions are all matched and which
owns no data row is therefore complete. Ownership comes from references, so
data that only another unit or an unattributed function uses is not counted
against it. That is the same limitation as Android's anchor attribution.

### Numbers (current table, after the seventh wave)

31,316 rows. 1,200 rows (53,292 bytes) are game data: 39,152 stored bytes and
14,140 zero-fill bytes.

| Section | Rows | Bytes | Game rows | Game bytes | Matched | Linked |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `__TEXT,__cstring` | 4,391 | 98,268 | 554 | 10,436 | 5,166 | 5,146 |
| `__TEXT,__const` | 20,468 | 407,908 | 134 | 1,446 | 228 | 228 |
| `__DATA,__mod_init_func` | 259 | 1,036 | 0 | 0 | 0 | 0 |
| `__DATA,__const` | 3,218 | 231,172 | 274 | 15,644 | 4,388 | 4,388 |
| `__DATA,__data` | 262 | 14,956 | 141 | 11,626 | 727 | 647 |
| `__DATA,__common` | 121 | 1,876 | 58 | 592 | 184 | 184 |
| `__DATA,__bss` | 2,597 | 43,388 | 39 | 13,548 | 3,248 | 3,248 |

After the seventh wave the report counted 10,509 of 39,152 stored bytes matched (26.84%). Its
`complete_data` (1,352 bytes) counts only data in units whose every row is
linked. Most rows still have no origin because many functions are
unattributed; game data grows as attribution does.

**Why nothing was matched at first.** The objects `tools/ipad_reuse.py` builds
are not position-independent. `cc1plus` is invoked directly, so it does not
get the `-fPIC` that Apple's driver adds by default. The objects therefore
reach data through absolute literal words (`ARM_RELOC_VANILLA` in `__text`),
while the retail code uses PC-relative literals. Every compiled function that
touches data differs from the retail function, so no function gives placement
evidence.

The objects also put relocated constants (vtables) in `__TEXT,__const`, where
the retail binary has them in `__DATA,__const`.

An experiment with `-fPIC` added (`--experiment --work <objects> --output
<file>`, which never writes the committed table) gives:
- objects with `SECTDIFF` literals, and relocated constants in
  `__DATA,__const`;
- a pipeline that works end to end: 168 functions verify, their 4 data
  literals place 2 atoms, and 3 `__common` rows of `Achievements.cpp`
  (12 bytes) match and link.

Phase 1 has since settled it: the retail build is PIC (see "Settling the
compiler and flags" below).

## Settling the compiler and flags (2026-12-23)

All 184 units, exact (EXACT) and data-only (REFS) functions, with the checker
fixes below:

| Build and flags | Exact | REFS |
| --- | ---: | ---: |
| 5664, `-mfpu=vfp` | 203 | - |
| 5664, `-mfpu=neon` | 226 | - |
| 5659, `-mfpu=neon` | 277 | 369 |
| **5659, `-mfpu=neon -fPIC`** | **286** | **409** |
| 5659, `-mfpu=neon -fPIC -fvisibility-inlines-hidden` | lower | |

The non-PIC run's REFS are inflated: it masks absolute words where retail
has PC-relative code. Under PIC the sizes are retail's. For example,
`LevelObject::setup` is 84 bytes without PIC, 128 with it, and 132 in retail.

**Checker fixes this exposed (`tools/ipad_check.py`):**
- PC-relative literals add the ARM PC bias of 8. Without it, both sides
  resolved 8 bytes early and could agree on the wrong string.
- Stub and pointer names come from the assembly's `.indirect_symbol` lines.
  `llvm-mc` interleaves PIC stubs and lazy pointers in the indirect table,
  which shifted every name.
- Local pointer slots resolve to the function they hold.
- A call to a function the catalogue has not located is an unverified
  reference (REFS, never credited), not a difference.
- Compile-proven pairs are keyed by symbol, because Android aliases C1/C2
  to one address while the iPad has a body and a branch thunk. Before this,
  the catalogue dropped both pairs, which made it oscillate.
- `tools/version_catalogue.py` re-verifies every matched row against the
  table it writes and demotes any that no longer check EXACT.

**State after integrating the first matching wave:**
- **Sources.** 33 iPad-specific blocks (bodies and layouts, in 13 files) are written under
  `#if defined(__APPLE__)`. The Android build is byte-identical (full gate
  5,700 OK).
- **Code.** 350 functions are matched (15,140 bytes).
- **Data.** 460 bytes are matched: 200 bytes of strings, 260 of `__data`,
  and 20 of zero-fill storage.

The workers' main findings, for the next waves:
- **Class layouts.** The iPad's layouts differ in `LevelObject` (rewritten
  in `LevelObject.h`), `PlayerTest` (+0x1c), `Vehicle` (+0x18),
  `MenuManager` (reordered), `EventManager` (lists instead of arrays) and
  `SoundManager` (+0xc).
- **`double` alignment.** Darwin ARM aligns `double` to 4 bytes, so Android
  padding inserted for 8-byte alignment is wrong on the iPad
  (`TouchScreenBase.h` fixed).
- **Unlocated callees.** Many functions are byte-identical except for calls
  to iPad functions the catalogue has not located. Their names come from
  exact compilation of the callee.

## Naming the stripped binary by solving

The iPad binary keeps 1,816 symbols, so most of its functions have no name.
The catalogue's heuristics (strings, order, calls, vtables) pair only part
of them, and a correct body still fails when the catalogue misnames a callee.
`tools/ipad_reuse.py` now names functions by solving before it checks them
(`tools/ipad_check.py`):

1. **Loose matches** (`loose_matches`). For each compiled function, these
   are the iPad functions of the same size whose bytes are equal apart from
   call targets and relocated data words.
2. **Solving** (`solve`). Each function's loose matches are narrowed to
   those that agree with every name known so far. A match agrees when no
   other name holds its address and each call reaches the callee's known
   address, or an address no other name holds. A function with one match
   left is placed, and its unknown callees are placed at the function
   starts it calls. This repeats until nothing changes.
   - Only the image's own symbols are trusted, so every run solves the same
     way; names from an earlier run would feed back.
   - A callee is never placed at a stub or mid-function target: there, the
     call differs.
3. **Callee-only names** (`callee_names`). These are callees with no
   compiled body, such as inline library methods. Such a name counts only
   when two or more placed callers call it at one address. A caller is
   never verified by a name derived from its own call.
4. **Checking.** Every function is then checked by `check_function` against
   the solved names; only EXACT is credited.
   - The catalogue takes solved pairs (`found_by = solve`) without marking
     them matched.
   - It re-verifies every matched row against the table it writes.

Solving reproduces the corrections made by hand in the first wave
(`PlayerTest::GetPlayer` at 0x32af0, `Application::GetInstance` at 0x1fce8,
`GameSetting::SetValue`/`SetTitle` swapped).

| | Before solving | After |
| --- | ---: | ---: |
| Functions placed by solving | - | 765 |
| Functions matched | 350 (15,140 bytes) | 577 (29,040 bytes) |
| Data matched | 460 bytes | 984 bytes |

## Second matching wave (2026-12-23)

**Flags.** `-fvisibility=hidden` is adopted. Retail exports no weak game
symbols and calls inline and weak functions with a direct `bl`. With default
visibility, Darwin GCC calls a weak function through a non-lazy pointer
(`ldr`, `ldr [pc, r]`, `blx`). Over all units the flag gives 655 exact
functions against 624, and 150 REFS against 134.

Three units keep default visibility (`DEFAULT_VISIBILITY` in
`tools/ipad_reuse.py`): `menufx.cpp`, `AnimatedButton.cpp` and
`VirtualButton.cpp`. In them, GCC 5659 takes a hidden weak destructor's
address through a pointer to its own local stub, which no assembler accepts.

Explicit `__attribute__((weak))` declarations in the Android source refer to
retail imports. Six iPad sources drop them with an Apple-only `#define weak`
(`Vehicle.cpp`, `CameraManager.cpp`, `SoundManager.cpp` and the three sound
decoders). The flag alone does not do this: Vehicle has 31 exact functions
without the define and 41 with it.

**The game's own allocator.** On the iPad, `Memory.cpp` defines
`operator delete` (0xe238, `if (p) free(p)`) and `operator delete[]`
(0xe250, a branch to it). Game code frees through them, while the image
also imports `_ZdlPv` for its libraries. The solver therefore ignores import
stubs for names our sources define. `CustomAlloc` calls `malloc` directly.

**Checker fixes.**
- A retail local pointer to data that no table names yet is an unverified
  reference (REFS), not a difference.
- A pointer to the image's Mach header is `__dso_handle`.
- Catalogue placeholders (`func_I_<address>`) are not names, so a call to an
  unnamed function is an unlocated callee.

**Sources.** Four workers added iPad layouts and bodies under
`#if defined(__APPLE__)` in 44 files:
- UI: `MenuManager` layout, `IGMenu` as the iPad map menu, the 8-item
  `Shop`;
- characters and weapons: `PlayerTest` +4, the new `Character` virtual
  slot 40, 11 weapons and the new projectile weapon type 9;
- vehicles and audio: the `Vehicle` and `SoundManager` layouts, and the
  sound decoders;
- world: the `CHudManager` and `ScriptManager` layouts, `DataStream::Swap32`
  and the iPad NPC metatypes.

Four Android-only layout assertions (`sizeof` checks in `Rocket.cpp`,
`Race.cpp`, `Achievements.cpp` and `GS3DStuff.cpp`) are guarded off on the
iPad. Every unit now builds for the iPad. `NativeStdio.h` declares
`memcpy`/`memset`/`fread`/`fwrite` with `__SIZE_TYPE__`, so Darwin GCC
expands them as builtins.

| | After solving | After wave 2 |
| --- | ---: | ---: |
| Functions matched | 577 (29,040 bytes) | 927 (55,668 bytes) |
| Data matched | 984 bytes | 1,944 bytes |

Android is unchanged: the full gate gives 5,700 OK.

**Leads for the next wave:**
- `IrrlichtDevice`'s iPad vtable is one slot lower (`getVideoDriver` 0x14,
  `getSceneManager` 0x20, `getTimer` 0x34).
- A shared SoundManager helper at 0x316fc (about 95 callers) is inlined
  on Android.
- `EventManager` uses STLport maps and lists on the iPad.
- `VirtualButton` is 140 bytes on the iPad.

## Third matching wave (2026-12-23)

**The prefix header.** The iPad build includes `src/game/core/IPadPrefix.h`
before every unit (`-include`, like an Xcode prefix header).
- Retail's `delete[]` sites test the pointer and call the game's
  `operator delete` (0xe238) directly. So `operator delete[]` is inline
  everywhere except `Memory.cpp`, whose out-of-line copy is 0xe250.
- The prefix defines it inline, forwarding to `operator delete`. No `delete`
  replaces a `delete[]`, so nothing frees `new[]` storage the wrong way.
- `Memory.cpp` builds with `WCH_MEMORY_UNIT`, so it keeps its own
  definition.

**Weak functions are checked.** Inline and weak definitions go to
`__TEXT,__textcoal_nt`, which the linker places in `__text`. `ObjectFile`
now reads both sections, so weak functions are checked and credited like
the others. For example, Vehicle's single-source exact count went from 41
to 51.

**Shared headers:**
- **IrrlichtDevice.** The iPad vtable is one slot shorter (`getVideoDriver`
  0x14, `getSceneManager` 0x20, `getTimer` 0x34).
- **SoundManager.**
  - The iPad's out-of-line helper at 0x316fc is `unknown316fc`, named by
    its address. It sets +0x98, calls `playEx`, then clears +0x98. Android
    writes this sequence out at each caller.
  - `getInstance` is a weak out-of-line definition, called at 0x20a48.
- **HudElement.** 120 bytes, with three more virtual slots (17-19).
- **VirtualButton.** 140 bytes.

**Bodies.**
- UI: `MenuState`, `MenuWidget`, `Shop`, `GotoFrame`.
- Gameplay: `Vehicle`, `Character`, `WeaponManager`, `PlayerTest`.
- World: `CHudManager`, `ScriptManager`, `Item`, `GameObjectManager`,
  `SideMission`, `WantedLevelManager`.
- Recurring iPad shifts: text ids +7, script opcodes +5 from 64, NPC
  metatypes +2 from 69, weapon types from 9 +1, HudElement-derived fields
  +0x40.

**Android-only constants.** An iPad/Android constant must be a macro, not a
`static const`. GCC 4.2 emits a `static const` into `.rodata` on Android,
which moved the `weapon` unit's data.

| | After wave 2 | After wave 3 |
| --- | ---: | ---: |
| Functions matched | 927 (55,668 bytes) | 1,141 (71,372 bytes, 14.08%) |
| Data matched | 1,944 bytes | 2,616 bytes |

Android is unchanged: the full gate gives 5,700 OK.

**Open questions for the next wave:**
- **Loop rotation.** Retail rotates some loops (test at the bottom; for
  example `VehicleController::onEvent` and `NPCController::onEvent`). No
  source shape tried yet makes GCC 5659 do this.
- **`vcmp` and `vcmpe`.** Retail compares with `vcmp.f32` where GCC 5659
  emits `vcmpe` for `>` and `<=` (`Checkpoint::Update`, `Item::Update`).
- **EventManager.** The iPad version uses a `std::map` of `std::list`s,
  read from the constructor at 0x28df8.
- **Objective-C calls.** `FileSystemWin32`'s `_FileHandle` methods call
  `objc_msgSend`, so they belong to the Objective-C layer (built since the
  fourteenth wave as Objective-C++).

## Fourth matching wave (2026-12-23)

### Tool fixes

**Literal targets in the data tool.** `literal_pairs` in
`tools/version_data.py` left out the ARM PC bias (+8), so every literal
resolved 8 bytes early. The matcher therefore checked the atom just before
each real target. With the bias added, 350 data rows match instead of 172.

**iPad-only builds are credited.** Some functions build EXACT at a unique
address but have no Android row of their name: iPad-only helpers, and weak
or inline copies such as `operator delete` (0xe238). The catalogue now
names and matches them from their own source, with `attributed_by compile`
and no counterpart. Their callers no longer fail on an unnamed callee.

**References settled by verified data.** A REFS function equals retail
apart from its references. `confirmed_references` (version_data) settles
each reference in one of two ways:
- **Literals:** the compiled atom it reaches is placed at the matching
  retail address and verified byte for byte, pointers included. Zerofill
  atoms are checked by placement and size.
- **Local pointer slots:** the variable the slot holds is such a verified
  atom, in whichever object defines it, at the address retail's slot holds.
  A verified function's slot is itself placement evidence for that variable.

When every reference is settled, the function is exact: `ipad_reuse.py`
records it shared and the catalogue's reverify accepts it. Unlocated
callees and absolute words still keep a function REFS.

**Explicit zero initializers.** Retail keeps about 25 class statics in
`__data` with zero values, where our objects put them in common storage.
The iPad source defined them `= 0`, and they are now defined that way under
`__APPLE__`.

### Bodies (four sub-agents)

**Vehicles:**
- door, animation and horn getters (the catalogue rows were shifted by one);
- `playSiren` (sound 242);
- the C1 constructor, `Stop`, `clearOnAlert`;
- `CopVehicleController::pursue`, `PhysicInfo::Reset`.

**Menus:**
- `MenuManager::push`, `pop`, `switchTo` and `popAll` through the 0x316fc
  sound helper, which now returns the channel;
- Tutorial, Achievement and Options focus and show methods;
- five `OnEvent` handlers;
- `Shop::Update` through `Character::isInVehicle`.

**Characters and AI:**
- `Character::isInVehicle` (0x2f5f8) and `groundHeight`, both weak inline;
- `shooted`, which uses `rand` because the iPad calls `_rand`;
- weapon sound methods with the iPad's sound ids;
- `WeaponManager::setWeapon`;
- `NPC::lockTarget`, weak inline.

**World:**
- the GameObject readers;
- `Script::rewind`, where the iPad map is libstdc++'s;
- `Mission::message`, `AnalogStick::switchMode`;
- SpawnPoint's iPad metatypes.

### Results

| | After wave 3 | After wave 4 |
| --- | ---: | ---: |
| Game functions matched | 1,141 (14.08%) | 1,506 (119,684 bytes, 23.57%) |
| Data matched | 2,616 bytes | 9,034 bytes |

Android is unchanged: the full gate gives 5,700 OK.

The data denominator fell from 48,627 to 39,795 game bytes. About 160
`__const` rows (mostly vtables) are no longer credited to game code. Some
are now attributed to Irrlicht (for example `CGUITTFont`); about 3,900
bytes have no owner. Most of this follows from naming the engine's own
functions instead of leaving them unnamed.

### For the next wave

**Out-of-line helpers the iPad calls where Android inlines them:**
- `PlayerTest` context armour (0x609b8);
- the cross product (0x2f62c), used by 32 callers;
- the StateMachine vector's `size`, `back` and `push_back`;
- `Transition::begin`;
- the `b2BodyDef` and `PhysicsBodyData` constructors;
- `ObservedString` default constructor and `operator=`;
- `quaternion::operator*=`.

**Platform layouts:**
- `sizeof(Weapon)` is 212 on the iPad (Android 148), `sizeof(Rocket)` 152
  (Android 140);
- the control-manager vtable is one slot longer (0x50 where Android uses
  0x4c).

**Large rewrites:** `Script::executeCommand` (15,964 bytes against 15,888;
opcodes up to 122) and `ScriptManager::update`.

**Catalogue mispairings** found this wave (Vehicle getters, CarSounds,
Preferences and Menus structors, Trail) are listed in the wave reports.

## Fifth matching wave (2026-12-23)

This wave builds from shared source the iPad's out-of-line helpers, its
libstdc++ containers and its new members.

**Weak math helpers** (`Vector3.h`):
- the vector cross product (0x2f62c) and `vector3d::operator/` (0x2f928)
  are weak out-of-line functions on the iPad;
- every `crossProduct` caller now calls 0x2f62c, as retail does.

**libstdc++ containers.** The iPad's containers are GNU libstdc++, not
STLport. Two are now local definitions with out-of-line members:
- `StateMachine.h`: the state vector's `size`, `back`, `push_back` and
  `_M_insert_aux`;
- `TouchIDListSupport.h`: the touch list, a `std::list<long>`. The node
  `hook`, `transfer` and `swap` functions are imported from the system
  library, as in retail.

**New iPad members:**
- `TouchScreenBase::getPreviousTouchPoint`, the out-of-line
  `regionContainsPoint`, and the 1024x768 coordinate conversion;
- `AnalogStick`'s overrides of HudElement slots 17-19;
- the out-of-line camera transition `begin` (0x64720);
- `ObservedString`'s default constructor (0x3e92c) and
  `operator=(const char*)` (0x2b00);
- `ServiceWeaponShop`'s availability helpers (`GetEntryIndex`,
  `UpdateAvailability`).

**Bodies:**
- Vehicle: `collision` and `shoot`;
- PhysicAttributes: `Init`, `GetHeight`;
- PlayerTest: `orientTowards`, `photo`, `updateAnim` and its structors;
- StateMachine: `update`, `draw`, `_switchState`, `popState`;
- CameraManager: `enterMode`, `goToSide`, `goBehind`;
- the remaining menu `Notify` and `GotFocus` handlers;
- AchievementManager: `recordDeath`, `evaluateRule`;
- LevelObject: the constructor, `Load`, `showHighlight`.

`Script::executeCommand` now has a full iPad copy:
- opcodes below 22 stay; 22 to 42 move up 1; 43 and up move up 5;
- the copy is 15,996 bytes against retail's 15,888;
- the remaining gaps are per-case layout and register allocation, listed in
  the wave report.

| | After wave 4 | After wave 5 |
| --- | ---: | ---: |
| Game functions matched | 1,506 (23.57%) | 1,575 (129,972 bytes, 26.22%) |
| Data matched | 9,034 bytes | 9,481 bytes |

Android is unchanged: the full gate gives 5,700 OK. A third
reuse/catalogue pass leaves both tables unchanged: they reach a fixed
point.

**Still open:**

*Calls to unnamed iPad helpers.* These sites declare the helpers as
`extern` placeholders, so they stay unverified until the helpers are named:
- the Objective-C wrappers 0x210b8 and 0x210f4;
- the armour setter 0x609b8;
- the Weapon flag setters 0x803a8, 0x803c8 and 0x803e8. They need
  `Weapon.h`'s +0x74 word split into two bools.

*Out-of-line helpers still needed:*
- the `PhysicsBodyData` and `b2BodyDef` constructors;
- `array::clear` and `~array`;
- the packed `SColor(u32)` constructor (0x20510);
- `CControlManager::unknown4ccfc`.

*Register-allocation gaps* where a single swap remains:
- `BlockingTutorial::Notify`;
- `CopController::switchState`;
- `AnalogStick::processTouchRelease`.

## Sixth matching wave (2026-12-23)

This wave follows the original Android coordinator rules: scopes recorded
in `DECOMP_TASKS.md` before assignment, a six-iteration budget per target,
an early stop when three different candidates give the same bytes, and a
report of every stalled candidate. Ghidra was verified against
`libsanangeles.so` before use; it holds only the Android image.

**Named iPad helpers.** These replace earlier `extern` placeholders:
- `PlayerTest::setArmor` (0x609b8, out of line);
- `Weapon::setSilverSkin`, `setGoldSkin`, `clearSkin` (0x803a8, 0x803c8,
  0x803e8), `reloadSkin` (0x80244) and `replaceScene` (0x7f328). The
  Weapon flag word at +0x74 is two skin flags;
- `CControlManager::unknown4ccfc` (0x4ccfc);
- `SColor(u32)` (0x20510);
- the Box2D and math helpers `b2BodyDef` (0x2f4c0), `PhysicsBodyData`
  (0x2f508, 0x2f550), `b2Mul` (0x2f3ec), `quaternion::operator*=`
  (0x7bb74), `quaternion::operator=(matrix4)` (0x30e50),
  `CMatrix4::rotateVect(out, in)` (0x2f734) and `array::clear` (0x38808).

**Layouts.** On the iPad `sizeof(Weapon)` is 212 and `sizeof(Rocket)` is
152; both are asserted. `MissionConditionStayBetween` takes a second
object. `ObservedString.h` gains the iPad's string editing members.

**Menus.** The iPad's menu destructors are weak inline functions, so each
D1 clone is a full body. `IGControlsMenu` is a new iPad menu class, and
`OptionControls` gains a `Refresh`.

**Bodies:**
- Vehicle: `CreateBody`, `CreateWheels`, `ResetBodyPosition`,
  `resetPreviousPos`, `SetRotation`;
- GS3DStuff: `SetColor`, `SetAlpha`, `CleanNode`;
- `NPC::attackTarget`, `CHudManager::switchWeapon`,
  `setSteeringMode`, `SoundManager::isLowFpsMusicPlaying`.

`Script::executeCommand` is now 15,836 bytes against retail's 15,888.
Every case block except 69/110 and 90 has retail's size.

**Tool fix.** `version_data.py` voted on a row's parents in set order. The
set mixes row indices with the string `objc`, whose hash changes per run,
so a tie flipped on every run. Parents are now taken in a fixed order.

| | After wave 5 | After wave 6 |
| --- | ---: | ---: |
| Game functions matched | 1,575 of 2,927 (26.22%) | 1,619 of 2,954 (135,368 bytes, 27.14%) |
| Data matched | 9,481 bytes | 10,165 of 39,699 bytes (25.61%) |

The function total grew because mispaired catalogue rows were split. The
Android gate gives 5,700 OK.

**Still open:**
- `Menus::Infos` D1 (0xcdf24) became differs: retail inlines `Infos` D2
  into D1 only, which `noinline` prevents. The change makes about 20 other
  destructors match.
- The iPad's three-argument `AnimatedButton::setWeaponAnim` (0x55e6c) is
  not built; the Android one-argument body is Android only.
- `~array` (0x38838) stays a placeholder: a destructor on the general
  template would change every iPad user of `array`.
- Placeholders `unknown4ee140` (a GS3DStuff byte) and `unknown21060` (an
  Objective-C helper).
- Single-operand or register-order stalls: `reallocate` (0x80738),
  `InfoHelp::Notify`, `VehicleRepairVisualState::setValue12/20`,
  `PlayerTest::getAttackableTarget`, `AIManager::removeAI`,
  `LevelObject::canGoToPoint`, `SpawnPoint::CreateAllSpawnInstances`.
- Catalogue mispairings from the reports: 0x49ac4 is
  `Vehicle::CreateWheels`, not `setSpeed`; 0x54ed4 is not
  `getLockTarget` (0x38510 is); 0x2a988 is not `SetMaterialTexture`;
  0x7bb74 holds two functions; many menu structor rows are shifted.

## Seventh matching wave (2026-12-23)

This wave targets rows that match apart from references and are held back
by calls to functions not yet located.

**Named helpers and bodies:**
- Vehicle: `stepPhysic` (0x48ad8), `setChasing` (0x5c82c, used by
  `Script.cpp` in place of a local helper), `_setYaw`, and the weak
  `vector3d::rotateXYBy` (0x4b9ec) and `reciprocal` (0x255d0);
- `SoundManager::playRadio` is a weak inline on the iPad (0x4b84c);
- RadioStationController: the three queue refill members (0x8bc14,
  0x8bc68, 0x8bcbc) and the three `selectRandom` members;
- `array<T>::reallocate` and `push_back` with the fork's growth step, and
  `array<LevelObject*>` and `array<NPC*>` instances;
- `LevelObject::canSeeLevelObject`, `GameObjectManager::getAttackableTarget`
  and `getDistanceFromAttackableTarget`;
- `MissionConditionStayBetween::evaluate` and `onEvent`, `Trail::AddPoint`
  and `BuildPoint`, `GS3DStuff::loadCityPart` and `AddXRef`,
  `ScriptManager::resetGame`;
- menus: the `ConfirmPayment` constructor, `RenderFX::Event::GetCharacterPath`,
  `AnimatedButton::setWeaponAnim(int, bool, bool)` (0x55e6c) and the
  `ServiceWeaponShop::Refresh` rewrite (same size, two differences left).

`Script::executeCommand` is 15,852 bytes against 15,888. Case 90 now
matches, with its shared tail in the cold area.

**Cold blocks.** Under `-Os`, GCC 4.2 jump-threads only empty blocks with
several predecessors. A flag tested in such a block, entered first from
the path that stays in place (a switch whose `default:` is the test),
moves the following block to the function's end, as retail's cold area
does. A float ternary written as an if/else statement gives retail's
`vcmpe`.

**Tool changes:**
- `version_catalogue.py`: a `b` from one function into another, landing
  right after a terminator, starts a function. This finds functions only
  tail-called, such as a C2 after a leaf; 42 starts were missing.
- `ipad_reuse.py`: a caller the catalogue names, whose bytes check EXACT
  or REFS there, places its unknown callees when two or more callers agree
  and the callee's own bytes check there too. This places the menu `D2`
  destructors.
- `ipad_reuse.py`: `MenuState.cpp` builds with `-fno-builtin-strcpy
  -fno-builtin-strcat`. Retail calls both where GCC would fold them inline.

| | After wave 6 | After wave 7 |
| --- | ---: | ---: |
| Game functions matched | 1,619 of 2,954 (27.14%) | 1,724 of 2,978 (145,708 bytes, 29.27%) |
| Data matched | 10,165 of 39,699 bytes | 10,509 of 39,152 bytes (26.84%) |

The Android gate gives 5,700 OK. Three passes of the pipeline give the
same tables.

**Still open:**
- placeholders: `unknownd49dc` (radio helper), `unknown9d458` (scene
  manager helper), `unknowna3190` (achievement stats reset),
  `unknown7f290` and `unknown7f2dc` (weapon skin animations);
- `GSMainMenu` and `GSInGameMenu` constructors (iPad: vtable only, and a
  C1 branching to C2);
- the `CHudManager` constructor needs an iPad rewrite with new
  constructor arguments;
- stalls: `isDoorClear` and `_processAIFlags` (one late block each),
  `quaternion::slerp` (operand order), `switchAnim` (two registers),
  `Character::shoot`, `initPhysic` (store order), `OptionControls::Notify`,
  `Infos` D1, `ASprite::PaintFrame`, `CameraManager::processTouch` (a dead
  store).

## Eighth matching wave (2026-12-23)

Four workers took the unnamed `func_I` rows file by file: vehicles and
physics; menus and HUD; characters, AI and combat; and scripting, world and
rendering.

**Names found by analysis.** Many compiled functions were byte-identical
to a row the catalogue left unnamed or named wrongly: destructors filed
under another class, a C2 catalogued as C1, rows holding two or three
functions. `config/versions/ipad/names.tsv` lists 84 such names, each with
its evidence. A listed address inside a row splits it (`postExplosion` and
`VehicleExplosionAnimCallback`, `SoundFade::Update` and the `CarSounds`
constructor, `GSInGameMenu::skipFadeIn` and its destructors). Pass 1 gave
1,882 functions; once the catalogue took the names, 1,932.

**New iPad code** (all under `__APPLE__`):
- vehicles and physics: `Vehicle::Load`, `setupSceneNode`, the
  `PhysicAttributes` world setup and height-map helpers;
- menus: `MainMenu::Update` and `GotFocus`, `Confirm::Notify` and
  `GotFocus`, `Achievement::SetAchievement`, `IGMenu::Show`,
  `Shop::Disable`, the menu C2s, `GSInGameMenu` and `GSMainMenu`
  constructors, three new `CHudManager` members, `AnalogStick` touch
  release;
- `AchievementManager` lists and `reset` (0xa3190, which replaces the
  `unknowna3190` placeholder in `ScriptManager::resetGame`);
- characters: `Character::startTurn`, `hitByCar`, `punched`, `hijacked`,
  `PlayerTest::switchAnim` (558 instructions), `NPC::isCop`, `freeze`,
  `flee`, the `CControlManager` car and sniper transitions, camera
  updates, `WantedLevelManager::resetWantedLevel`;
- combat: `Weapon::shootProjectile`, `getSilverAnimation` and
  `getGoldAnimation` (which replace the `unknown7f290` and `unknown7f2dc`
  placeholders in `AnimatedButton.cpp`), `WeaponManager::ownsWeapon`;
- scripting and data: libstdc++ forms of the `Script` action map and the
  `StringManager` style vector, `Mission::draw`, `SideMission` checkpoint
  and money helpers, `Item` pickup helpers, `ASprite` frame lookups (packed
  structs for byte loads), the scene node CRC.

**Tried without result.** `menufx.cpp` with `-mfpu=vfp` instead of
`-mfpu=neon`: retail uses scalar `vmul.f32 s` where we emit NEON forms, but
the flag changes no verdict, so the flags stay.

| | After wave 7 | After wave 8 |
| --- | ---: | ---: |
| Game functions matched | 1,724 of 2,978 (29.27%) | 1,932 of 3,004 (171,052 bytes, 34.19%) |
| Data matched | 10,509 of 39,152 bytes (26.84%) | 12,218 of 39,304 bytes (31.09%) |

The Android gate gives 5,700 OK. Passes 2 and 3 of the pipeline give the
same tables.

**Still open:**
- placeholders: `unknownd49dc` (radio helper), `unknown9d458` (scene
  manager helper), `unknown4ea0c` in `Item::add`;
- iPad layouts: `CDrivingControlHandler` (44 bytes) and
  `SniperControlHandler` (12), `MenuManager::WeaponShopData` (24),
  `SceneNodeManager` pools;
- three iPad-only widget classes made by `MenuManager::setup`;
- stalls: `Character::switchCombatAnimation` (branch sense in four cases),
  `checkForWeaponReload`, `Item::add` (scheduling), the libstdc++ map
  `find` (a temporary register), `IGMenu::ShowButtons` (4 bytes),
  `FPSCamera::scroll`, `TouchIDList` merge and sort;
- not started: `GS3DStuff`, `SoundManager`, `Application`, `CSound`,
  `SpawnPoint`, `FileSystemWin32`, `CustomSkyBoxSceneNode`, most of
  `MenuManager.cpp` and `menufx.cpp`.

## Ninth matching wave (2026-12-23)

The same four areas, now with every unmatched row of each file in scope.

**Names.** Workers listed 221 more names, each with its evidence;
`names.tsv` now holds 305. Names a worker invented or only guessed are left
out. Pass 1 gave 2,050 functions; once the catalogue took the names,
2,087.

**New iPad code** (all under `__APPLE__`):
- input: the 12-byte `SniperControlHandler` and 44-byte
  `CDrivingControlHandler` layouts (fixing the `CControlManager`
  constructor), the on-foot attack handlers;
- `Ammo`, `MissionConditionBeQuick`, `Race`, `AnimObject::Update`,
  `UpdateFrame` and `IsAnimOver(float)`, with `ASprite::GetAnimDuration`
  returning `float` on the iPad;
- menus: the iPad-only widgets `widgetSplash`, `widgetControlsBtns` and
  `widgetBGIngame`, `MenuManager::setup`, the 24-byte
  `MenuManager::WeaponShopData`, the libstdc++ menu texture vector,
  `AccelerometerBase` (double `atan2`), `GSFailure`;
- `SpawnPoint`, `GS3DStuff` state and unload helpers, `Application` update
  and drawing registration with its libstdc++ lists, `SoundManager`
  cutscene and low-FPS music members;
- `Vehicle` repair-state setters, Irrlicht 1.4.2's
  `CMatrix4::transformBoxEx`, `LODSceneNode::computeLODLevel`,
  `TrailMgr::Init`.

**Tool change.** `size_t` mangles as `unsigned long` on the iPad and
`unsigned int` on Android: `ipad_check.py` gives the catalogue's
`operator new(size_t, MemHint)` and `new[]` names their iPad spelling too.

| | After wave 8 | After wave 9 |
| --- | ---: | ---: |
| Game functions matched | 1,932 of 3,004 (34.19%) | 2,087 of 3,038 (187,376 bytes, 37.21%) |
| Data matched | 12,218 of 39,304 bytes (31.09%) | 12,760 of 39,404 bytes (32.38%) |

The Android gate gives 5,700 OK. Passes 2 and 3 of the pipeline give the
same tables.

**Still open:**
- placeholders: `unknownd49dc` and `unknownd49c0` (iPod resume and pause on
  the radio object), `unknown9d458`, `unknown73bac` (sound helper used by
  `GSFailure`); `ControlsButtons::s_okPressed` is declared but its
  defining unit is unknown;
- iPad layouts: `Cash` (192 bytes; the only difference in the `Revive`
  constructor), `SceneNodeManager` (about 30 libstdc++ instances);
- the `FileSystemWin32` rows are the Objective-C `FileSystemIPhone`, and
  `CSound` is a full OpenAL implementation on the iPad;
- the `vcmp`/`vcmpe` gap (`AnimObject::IsAnimOver`,
  `checkPickableProximity`) and libstdc++ `list::merge` operand order;
- not started: `ScriptManager`, `Script`, `StreamingSound`,
  `StringManager`, `RadioStationController`; large `Vehicle`,
  `CHudManager` and `MenuState` bodies.

## Tenth matching wave (2026-12-23)

The same four areas, on what the ninth wave left.

**New iPad code** (all under `__APPLE__`):
- the OpenAL audio classes: `CSound`, `CSoundData`, `StaticSound`,
  `StreamingSound` and the MS ADPCM decoder, with the `SoundManager` bodies
  that use them;
- the 192-byte `Cash` layout;
- `RenderFX` and `menufx`, `Rocket`, `CameraManager`, `FollowCamera`,
  `ASprite`, `LevelObject`, `CustomBillboardSceneNode`, `CarSounds` and
  smaller fixes in the units around them.

**`menufx.cpp` flags.** Retail built it apart from the game's files:
`-O3 -mcpu=arm1136jf-s -mfpu=vfp -ffixed-r9` (`UNIT_FLAGS` in
`ipad_reuse.py`) takes it from 17 to 30 exact functions. The one function
that is exact only without them, `tu_string(const char*)` (0x91004), was not
matched before this wave.

**Tool changes.**
- A call to a symbol the image both defines and imports (`operator delete`)
  may reach either the definition or its import stub.
- Several units emit an inline or template function and the linker keeps one
  copy. `ipad_reuse.py` used to judge only the first unit's copy; it now
  credits the first unit whose copy is exact at the address.
  `string::find` (0x4b670) needs this: retail kept `Vehicle.o`'s copy.
- Listed names get rows even when they are not game functions, so their
  callers can be checked.
- `find()` compares the bytes outside relocations first (same results) and
  units compile in parallel: about a minute per pass.

**Names.** `names.tsv` now holds 451. A listed name must be the symbol our
source really emits: 13 names written with an assumed iPad signature were
corrected to the compiled one.

**A local type can move code elsewhere.** Declaring a struct inside
`Weapon::photo()` swapped the operands of one compare in
`string::subString`, and `Weapon::reloadSkin` and its callers lost their
matches with it. An indexed access
gives the same bytes for `photo()` without it.

| | After wave 9 | After wave 10 |
| --- | ---: | ---: |
| Game functions matched | 2,087 of 3,038 (187,376 bytes, 37.21%) | 2,252 of 3,083 (204,516 bytes, 40.30%) |
| Data matched | 12,760 of 39,404 bytes (32.38%) | 13,400 of 39,384 bytes (34.02%) |

Every function matched after wave 9 is still matched. The Android gate gives
5,700 OK. The last three passes of the pipeline give the same tables.

**Still open:**
- the audio classes share the error variable at 0x4eebe4 (solved after this
  wave: an inline function's static, see below);
- an inline `IReferenceCounted::onDelete()` may fix the
  `CustomBillboardSceneNode` and `CCarMorphingMesh` constructors; its effect
  on other units is untested;
- `ControlsButtons::s_okPressed` (0x4eef50) has no defining unit; the
  placeholders `unknownd49dc`, `unknownd49c0` and `unknown9d458` remain;
- the `FileSystemWin32` rows are the Objective-C `FileSystemIPhone`, and the
  `vcmp`/`vcmpe` gap remains;
- not started: `ScriptManager`, `Script`, most of `GS3DStuff`,
  `StringManager`, `SceneNodeManager`, `PhysicAttributes`, `SaveGame`,
  `EventManager`, `WantedLevelManager` and the large `Vehicle`, `Character`,
  `PlayerTest`, `CHudManager` and `MenuState` bodies.

## References that held exact code back (2026-12-23)

After the tenth wave about 330 functions had exact code but stayed pending,
because something they refer to had no confirmed retail address. This pass
worked on those references instead of on bodies.

**Checker and data rules.** Every rule still needs equal bytes at the
address; they only decide what a reference is.
- *Imports in data.* The image's dyld binding records are read
  (`MachOFile.binds`). A vtable word that ours leaves to `__cxa_pure_virtual`
  is equal when retail binds the same name there.
- *Static destructor callbacks.* Every unit has its own `__tcf_0`, so the
  name proves nothing. The unit's own callback is checked at the address
  retail registers.
- *Hidden pointer slots.* The compiler reaches a hidden weak symbol (a
  guard, an inline function's static) through a word it puts at the end of
  `__data`. These words are now read as pointers, not as unit data.
- *Weak data.* A variable that several units define weakly is placed once.
- *Library variables* no unit of ours defines
  (`CColladaDatabase::DefaultFactory`) are located when two or more verified
  functions agree on one address that no other name holds.

**Naming rules** (`tools/ipad_reuse.py`).
- *Vtable slots.* A vtable that a verified function loads names the
  functions in its slots, when every slot already known agrees and our body
  checks at the address.
- *One caller.* A lone caller still cannot name its callee by itself. It can
  when our own compiled callee (16 bytes or more) checks there, or when we
  do not compile the callee and Android's build of the same caller calls the
  same function, of a fitting size.
- *Contradictions.* A unit's variable has one address. A function that is
  outvoted on all the data it shares with its unit is a lookalike and is not
  placed. This rejected `Persistence`'s C1 constructor, which had landed on
  a library function.

**Sources.**
- The audio classes' error variable is the static of an inline function
  (`checkAlError`, `CSound.h`), merged by the linker. The earlier view that
  retail built the four audio files as one unit was wrong.
- `localStartupEmptyText` is a plain `""` on the iPad.
- `CGameFactory::createNode` uses the literal `"billboard"` on the iPad.
- Statics that retail keeps in `__data` have an explicit zero: `SpawnPoint`,
  `Explosion::s_cameraShakeTimer`, `RenderFX::s_default_context`.
- 24 names were added to `names.tsv`, each with its evidence.

| | After wave 10 | After this pass |
| --- | ---: | ---: |
| Game functions matched | 2,252 of 3,083 (204,516 bytes, 40.30%) | 2,546 of 3,171 (251,636 bytes, 49.25%) |
| Game data matched | 13,400 of 39,384 bytes (34.02%) | 16,544 of 39,500 bytes (41.88%) |

The totals grow because newly named functions are attributed to the game.
Every function matched before is still matched, the Android gate gives 5,700
OK, and the last three passes give the same tables.

## Eleventh matching wave (2026-12-23)

Three of the wave's four scopes are in: characters, AI and missions;
scripting, audio and the application; menus, HUD and input. The fourth,
vehicles, physics and world, follows.

**Function starts** (`tools/version_catalogue.py`).
- An integer in the data can equal a code address (0x60004, for example).
  Such a value no longer starts a function when execution runs into that
  address. `ScriptManager::loadCommand` (6,000 bytes) had been cut into nine
  pieces that way.
- The callbacks of static objects (`__tcf_*`) are referred to only by code,
  PC-relatively. These addresses now start a function. An exception landing
  pad is taken the same way, but reads the frame first, and is left out.

**References.**
- A destructor whose only open reference is its vtable, and that vtable,
  settle each other: a body equal to retail apart from references is where
  its vtable must point.
- A library function that `names.tsv` identifies counts as located.
- `names.tsv` may also name a library variable that no source of ours
  defines (`irr::core::IdentityMatrix`, `Float::HALF_PI`). What Android's
  data table excludes as library data is excluded on the iPad too.
- A constant the compiler puts in `__literal4` or `__literal8` ends up in
  retail's `__const`.
- The `find` fallback no longer places a function on a named address, or
  where it contradicts its unit's data.

**Sources.**
- libstdc++ `list` and `map` (`LibstdcxxContainers.h`, with its licence
  notice) and the iPad's `array`, `list` and pointer vector (`IPad*.h`).
- The iPad spawns more characters and cars, further away
  (`SpawnPoint::s_*SpawnCst`).
- The order of local declarations can decide which value GCC assigns first,
  and declarations before an inline function can flip a compare in it.
  `string::subString` in `Weapon.cpp` and `GSFailure::draw2d` must be
  checked again whenever a shared header changes.

`Item::drop` (0x970e4) stayed open at this point: retail writes through a null
pointer there. It was matched after wave 16 (see its result below).

| | Before | After |
| --- | ---: | ---: |
| Game functions matched | 2,546 of 3,171 (251,636 bytes, 49.25%) | 3,163 of 3,428 (392,232 bytes, 73.54%) |
| Game data matched | 16,544 of 39,500 bytes (41.88%) | 23,912 of 39,995 bytes (59.79%) |

## Twelfth matching wave (2026-12-23)

**Data owners.** A data word counts as a pointer to a function only when it
holds that function's start. Integers that fell inside a function had given
21 library rows to the game: Irrlicht's built-in GUI font (8,268 bytes at
0x4ef3e4, a bitmap only engine code reads) to `CHudManager.cpp`, and
FreeType's module records, whose version numbers are 0x10000 and 0x20000, to
`Application.cpp`. They are excluded as library data now, as on Android. The
game's data is 31,146 bytes instead of 39,995; the 23,912 matched bytes are
the same, now 76.77%.

**Atoms reached through data.** A placed atom whose bytes all equal retail's,
pointers aside, now says where the atoms it points to are: the strings of a
table, for example. Each of them is still compared byte for byte.

**Earlier declarations.** Some template bodies change operand order with the
number of declarations ahead of them in the unit. `PlayerTest.cpp` and
`Achievements.cpp` declare six Box2D classes first on Apple; they emit
nothing, and `array<LevelObject*>::reallocate` (0x38590) and
`array<int>::reallocate` (0xa3ea4) are exact with them. `Script.cpp`,
`Character.cpp`, `Trail.cpp` and `GS3DStuff.cpp` include all 26 names from
`core/IPadBox2D.h`: `_Rb_tree<LevelObject*>::find` (0x5c590) is exact with
any count from 18 to 40, so retail's unit saw more headers than ours.
`GS3DStuff.cpp` has unused enumerators for the same reason.

**Prefix header.** `core/IPadPrefix.h` drops `long_call` and
`__builtin_prefetch` for the iPad: both exist for Android's Thumb code, and on
ARMv7 the hint would be a real `pld`.

**Engine virtuals.** 170 Irrlicht functions are named from the slots of the
vtables that hold them: each name has one address and each address one name
over every table. `0x2f8e1c` is `CColladaMeshSceneNode::setVisible`, not
`notifyVisibilityChanged` (0x2f8f8c), and `0x26f28`/`0x26f40` are
`EvAcceleration`'s destructors, not `IUpdatable`'s.

**Result.**

| | After the eleventh wave | After the twelfth |
| --- | ---: | ---: |
| Game functions matched | 3,163 of 3,428 (392,232 bytes, 73.54%) | 3,421 of 3,537 (492,600 bytes, 89.36%) |
| Game data matched | 23,912 of 39,995 bytes (59.79%) | 34,024 of 37,154 bytes (91.58%) |
| Fully linked units | 77 | 106 of 163 |

**Code without an owner.** After this wave 1,330 functions (303,384 bytes)
below 0xd7000 had no owner. The thirteenth wave sorted them, see below.

## Thirteenth matching wave (2026-12-23)

**Owners below 0xd7000.** By vtables, Objective-C method lists, strings,
callers and link order the 1,330 rows are:

| Owner | Rows | Bytes |
| --- | ---: | ---: |
| Gameloft's IGP advertising SDK | 393 | 128,656 |
| Game code | 510 | 119,056 |
| Irrlicht templates and inline functions | 300 | 31,052 |
| Objective-C application shell | 98 | 18,300 |
| gameswf | 20 | 4,968 |
| libstdc++ templates | 9 | 1,352 |

**Static initialisers.** 0x29e0 to 0x1f0c4 is not gameswf, as this document
first said. It holds one static initialiser per unit, in link order: 206 of
game, IGP and shell units, 42 of Irrlicht, 11 of gameswf. On the iPad every
game unit builds the engine's empty string, the half vector and all ten AI
transition lists (`core/IPadSdkStartup.h`); Android's units keep only some.
Their bodies are the same in most units, so bytes cannot name the unit. Text
and `__mod_init_func` are laid out in the same unit order:
`config/versions/ipad/initializers.tsv` lists the 102 units whose place follows
from that order, with no gap between two units of a distinctive size.
`tools/ipad_reuse.py` stops if a unit's own functions contradict the order.
The entries still without a unit are 1-7, 9-21, 23-25, 27, 56-62, 101-108 and
191-205; 159-178 belong to the IGP SDK.

**Names of unit-local functions.** `__tcf_N` and
`__static_initialization_and_destruction_0` exist in every unit, so their names
now carry the unit (`__tcf_0@World`). An atexit callback is placed only
through a verified function that registers it, never by its few bytes.

**iPad-only units.** `config/versions/ipad/units.tsv` lists the sources that
Android does not have: the radio's volume slider, the sound thread and its
thread wrapper, the in-game controls state, `DestTargetMarker`. Names of the
form `Unknown<address>` are placeholders: the class is proven, its name is not.

**Result so far.** 3,857 of 3,936 game functions (588,644 of 623,120 bytes,
94.47%) and 173,108 of 176,212 data bytes (98.24%). Both totals grew: about
70,000 bytes of code have an owner now, most of them initialisers, and so do
138,000 bytes of data, most of them the AI transition tables these refer to.

**Corrected pairings.** 0x388ae8 is gameswf's `ref_counted` constructor, not
`GameObjectList`'s. 0x332d38 to 0x332e28 is a library class, not
`GSGameloftLogo`. 0x395060 is a library allocation callback, not `irr_free`.

## Fourteenth to sixteenth matching waves (2026-12-23 and 24)

**Objective-C++.** `cc1objplus`, built from the same source, compiles the `.mm`
units (`OBJC_FLAGS` in `tools/ipad_reuse.py`: exceptions on, the 2.0 ABI,
constant CFStrings). `FileSystemIPhone`'s file methods and the calls into the
application object (`IPadApplication.mm`) match this way. The checker compares
selectors, classes, CFStrings and exception tables by content.

**One more flag set.** `Irrlicht.cpp` holds the engine's allocation functions.
Retail built it for armv6 with VFPv2, like `menufx.cpp`: it loads 0xffff from
the literal pool where armv7 code uses `movw`.

**Tables of the ADPCM decoder.** `AdpcmState.cpp` defines them on the iPad.
They follow its constants, and the decoder reaches them through
`__nl_symbol_ptr`, as another unit's variables.

**What decided the last functions.** Each was solved from the compiler's dumps:

| Function | Deciding pass | Source form |
| --- | --- | --- |
| `OptionControls::Notify` 0xcc7f0 | if-conversion (ce3) turned retail's branch into a predicated move | a restore of the unchanged stack pointer: no code, but not predicable |
| `OptionGameSettings::Notify` 0xcc1d4 | tail duplication, then crossjumping kept the wrong `return true` | one shared block the tree passes cannot copy |
| `TargetMarker::draw` 0x864b0 | `update_equiv_regs` doubled the live length of a load | named reads before a store to the matrix |
| `AddCollisionShapes` 0x6e46c | loop-invariant motion ordered the reloads | a one-pass outer loop that VRP2 removes |
| `GetHeight` 0x6fe60 | out-of-SSA shared a temporary | a named buffer index |
| `Vehicle::isDoorClear` 0x4263c | `update_equiv_regs` doubled the live length of 1.0f | the segment tests written in both branches; cross-jumping merges them |
| `Vehicle::_adjustEnginePitch` 0x3ebec | out-of-SSA moved a constant, then cross-jumping merged its two copies | the numbers held in unions, which SRA does not split |
| `PreloadGlyphs(char const*, ...)` 0x3e092c | SSA version numbers ordered an address's operands | a chain of struct copies that emits no code; an end flag rotates the loop |
| `PreloadGlyphs(unsigned short*, ...)` 0x3e0614 | loop optimisation merged two offsets | a dead store that reads the code a second time |
| `InvokeASCallback` 0x3e0c38 | branch prediction ordered the blocks | zero tests hidden in one-member structs, which fold away later |
| `UpdateCursor` 0x3e3490 | branch probabilities ordered the blocks and registers; locals are packed into the stack by size | the same tests with their probability set (`CURSOR_TEST_*`), and spare bytes in two locals |

Retail's own source for `OptionControls::Notify` probably lacked a return
statement. That is undefined behaviour, so it is not used here.

**Result.** All 4,072 functions (653,492 bytes, 100%) and all 235,924 stored
data bytes match and are linked. Android is unchanged: 5,700 OK.

**The last function: `Item::drop` 0x970e4** (304 bytes). For type 70 retail
stores 0 through a null pointer, a deliberate crash. That is undefined
behaviour, which the project otherwise does not use to match. The maintainer
allowed this one exception, for the iPad only: Android's `Item::drop` has no
such store. The new case label moved the declaration numbers and flipped a
compare in `array<Item*>::reallocate` (0x97700); three unused enumerators
before the function restore it.

## Phase 5: source layout (done)

The iPad builds from the shared source, following rac1-decomp's rule for
versions ([VERSIONS.md](VERSIONS.md), "Shared and version-specific source").
Where its bytes differ, the first form that reads clearly is used:
1. a per-version value or type in a header (iPad layouts, text ids, sound
   ids, script opcodes);
2. an `#if defined(__APPLE__)` branch in the shared file, with a comment on
   what differs. Android keeps its code in the `#else` branch, untouched;
3. an own definition under `src/versions/ipad/`, built in its own
   translation unit. None is needed yet.

Every iPad unit is compiled with `-include src/game/core/IPadPrefix.h`, the
Xcode prefix. Per-unit flags (`DEFAULT_VISIBILITY`, `PREFIX_DEFINERS`,
`UNIT_FLAGS` in `tools/ipad_reuse.py`) are used only where they give exact
bytes and cost no other verdict, and each is documented there. Every
integration runs the full Android gate, so the shared source keeps every
Android match.

## Phases 6 and 7: code and data (done)

6. **Code matching** to 100% of the iPad's game functions: done (4,072 of
   4,072).
7. **Data matching and linking** to 100% of the iPad's game data: done
   (235,924 stored bytes matched and linked). The tooling is done;
   rows match as the functions that reference them verify.

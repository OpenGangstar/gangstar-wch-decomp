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
| Compiler: Apple GCC 4.2, build 5664 | Proven below: compiled functions match byte for byte |
| Flags: `-Os` (Xcode's Release default), `-marm -mcpu=cortex-a8 -mfloat-abi=softfp -mfpu=vfp -fno-rtti -fno-exceptions` | Only `-Os` inlines `AnimObject::ChangeAnim`/`Restart` into `SetAnim(int)` without inlining `SetAnim` into `SetAnim(int,int)`, the iPad's pattern; `-O2`/`-O3` differ elsewhere |

`-Os` and the CPU flags are the best evidence so far, not final. They will be
confirmed across many functions, as the Android flags were.

## Phase 2: the toolchain (done)

Apple published GCC 4.2's source under the GPL. `tools/ipad_toolchain.sh`
builds it as a cross compiler for `arm-apple-darwin10` in MSYS2. It also
fetches `llvm-mc` (LLVM 19.1.7) as the Mach-O assembler, because Apple's
`cctools as` is not available. Both are pinned by SHA-256 and land in
`toolchain/ipad/` (git ignored, never committed).

**Host patches.** `config/toolchain/ipad/gcc-5664-msys2-host.patch` makes two
host fixes in `config/arm/arm.c`: it removes a `<ctype.h>` include that
clashes with GCC's `safe-ctype.h` on newlib, and uses `TOLOWER`/`ISDIGIT`
instead of `tolower`/`isdigit`. Neither changes code generation.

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

**No completed units.** There is no iPad data catalogue yet, so no iPad unit
is reported complete (`complete_units` 0). Code-only completion stays
reported, as for Android.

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

## Phases still to do

5. **Source layout.** Darwin-correct shared headers, plus iPad translation
   units under `src/versions/ipad/` that reuse the Android function bodies.
   Only where the bytes require it does a body get its own iPad definition.
6. **Code matching** to 100% of the iPad's game functions. Unattributed
   functions are attributed as matching proves which file they belong to.
7. **Data.** A Mach-O data catalogue (`__const`, `__data`, `__cstring`,
   `__bss`, `__common`, `__mod_init_func`), relocation-aware data matching,
   and linking, reported to ByteMatch like Android's (docs/DATA.md).

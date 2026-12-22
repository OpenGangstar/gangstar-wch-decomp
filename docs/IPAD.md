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

## Phase 3: what can be reused from Android (in progress)

**Pairing.** `config/versions/ipad/functions.tsv` pairs 2,708 iPad functions
with Android ones by evidence: symbols, string literals and imported calls,
source order, call order and vtables. 495 of the pairs are game code, and
another 717 game functions are placed in their source file by paired
neighbours: 1,212 game functions in all, in the iPad report.

**Error found and fixed.** Order alone can mistake a function for its
neighbour when one side inlined a function the other kept. The iPad inlines
`ChangeAnim`/`Restart`, and `SetPosition` was paired with `Restart`. Runs now
need both the ARM/Thumb size band and a similar count of memory stores, and
that pair is gone.

**What reuse means here.** A pair says the iPad function corresponds to the
Android one; whether the Android source can be reused is answered only by
compiling it. The evidence so far:

- **Reusable as-is.** `setCash` compiles from the Android body to the iPad bytes.
- **Same source, different TU structure.** The iPad defines
  `AnimObject::ChangeAnim` and `Restart` where they inline (most likely in the
  class body), so they have no functions of their own.
- **Different source.** `SetAnim(int)` has a different condition on the iPad,
  so that body needs its own definition.
- **Not reusable as files.** The Android translation units carry
  retail-Android scaffolding: startup storage, GOT ordering, declaration
  pads, `size_t` as `unsigned int`. They do not compile for Darwin
  (`size_t` is `unsigned long`).

The investigation sorts every paired game function into one of three
classes, by compiling its Android body inside an iPad translation unit:
1. **shared**: the Android body builds the iPad bytes;
2. **same structure, different details**: sizes, constants or inlining differ;
3. **different code**.

Its result is a per-function `reuse` column and a summary in this document.

## Phases still to do

4. **Verification build.** A Mach-O checker that compiles an iPad translation
   unit, places each function at its catalogued address, and compares bytes
   and relocations. `BR24` calls must name the counterpart function or stub;
   literal and string references are checked by target, as the Android
   checker does. Then function-level matching starts, unit by unit.
5. **Source layout.** Darwin-correct shared headers, plus iPad translation
   units under `src/versions/ipad/` that reuse the Android function bodies.
   Only where the bytes require it does a body get its own iPad definition.
6. **Code matching** to 100% of the iPad's game functions. Unattributed
   functions are attributed as matching proves which file they belong to.
7. **Data.** A Mach-O data catalogue (`__const`, `__data`, `__cstring`,
   `__bss`, `__common`, `__mod_init_func`), relocation-aware data matching,
   and linking, reported to ByteMatch like Android's (docs/DATA.md).

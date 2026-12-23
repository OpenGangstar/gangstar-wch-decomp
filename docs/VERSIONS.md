# Versions

This repository covers more than one release of the game. Each release is a
**version**: its own retail binary, its own function catalogue and its own
ByteMatch report. All versions share one C++ source. The model follows
[OpenRAC's rac1-decomp](https://github.com/OpenRAC/rac1-decomp)
(`docs/build/versions.md` there), adapted to a native library and an iOS
executable instead of PlayStation 2 discs.

| Key | Report id | Release | Binary (`baselib/`, yours, never committed) | Format | Status |
| --- | --- | --- | --- | --- | --- |
| `android` | `android-arm` | Android, the **primary** | `libsanangeles.so` | ELF, ARM EABI, Thumb | Code and data 100% byte-matched |
| `ipad` | `ipad-hd-1.0.0` | iPad HD 1.0.0 (iOS 3.2) | `ipad/GangstariPadUS` | Mach-O, armv7, ARM mode | Code 4,067 of 4,072 functions matched (99.18% of bytes); data 235,908 of 235,924 bytes matched ([IPAD.md](IPAD.md)) |

`tools/versions.py` is the table of versions. A new release slots in with one
more `Version` row there: its key, report id, binary path, SHA-256, format and
the prefix for names of code only it has (`func_<tag>_<address>`). Every
version tool takes `--version KEY`.

    python tools/versions.py            # the table
    python tools/versions.py check      # each local binary against its SHA-256
    python tools/versions.py tables     # each committed catalogue is consistent (CI)

The primary keeps every path it always had: `baselib/libsanangeles.so`,
`config/functions.tsv`, `config/data.tsv` and `build/android-arm/report.json`.
Another version keeps its tables in `config/versions/<key>/` and its report in
`build/<id>/report.json`. Its binary goes in `baselib/<key>/`.

## iPad HD 1.0.0

`GangstariPadUS` from the 1.0.0 iPad package
(SHA-256 `d094744044ff7ea110b081ab5cdd25d6f033e259cf41b568768499e32e2bdf4d`):

- **Format.** A 32-bit Mach-O executable for armv7. The App Store encryption
  is removed (`LC_ENCRYPTION_INFO` cryptid 0), so the code reads directly.
- **Code.** `__text` is 4,391,552 bytes of **ARM-mode** code: all 1,123 code
  symbols are ARM, and the data's pointers into code are word-aligned. The
  Android library is Thumb, so the same function is about 1.44 times larger
  here.
- **Symbols.** The binary is stripped to 1,816 exported and weak symbols:
  mostly templates, Irrlicht and gameswf inline code. No game function keeps
  its name.
- **RTTI.** Almost none, on either side (`-fno-rtti`), so vtables cannot be
  named by their classes.
- **Toolchain.** Apple GCC 4.2, build 5659, rebuilt from Apple's published
  source by `tools/ipad_toolchain.sh` and proven against iPad functions
  ([IPAD.md](IPAD.md)). A row is `matched` only when its compiled function
  is EXACT at its address (`tools/ipad_reuse.py`, `tools/ipad_check.py`).

### The catalogue (`config/versions/ipad/functions.tsv`)

    python tools/version_catalogue.py --version ipad   # both retail binaries needed

Function starts come from the code itself:
- defined symbols;
- pointers in `__DATA` into `__text` (vtables, initializers, callbacks),
  unless execution runs into that address (then it is an integer);
- addresses only code takes, PC-relatively (callbacks of static objects);
- `BL` targets;
- `push {..., lr}` prologues that follow the end of a function or literal
  data;
- a `b` into the middle of another function, landing right after a
  terminator;
- the addresses in `config/versions/ipad/names.tsv`.

**Names found by analysis (`names.tsv`).** The iPad binary is stripped.
Where a function's identity is shown by evidence the pairing rules cannot
use (its callers, its vtable slot, the fields it reads, its strings), its
name is listed with that evidence. The tools trust a listed name like a
symbol, but the name credits nothing: the row is matched only when its
compiled bytes check EXACT there. `versions.py tables` checks that each
listed address starts a row, has evidence and names one function. A listed
address in the data names a library variable that no source of ours defines.

Each function ends at the next start. The result is 14,518 functions.

Each function is then paired with an Android function where the evidence
allows, and the row's `paired_by` says how:

| `paired_by` | Evidence |
| --- | --- |
| `symbol` | the same mangled name is defined in both binaries |
| `string` | the only function on each side that loads a string literal, or the mutual best match of the literal and imported-call sets two functions use |
| `order` | translation units keep source order in both binaries: between two neighbouring pairs whose counterparts are neighbours too, unpaired runs pair in order (equal runs whole, unequal runs from each end while the sizes stay in the ARM/Thumb band) |
| `call` | the same rule applied to the ordered calls of a paired function |
| `vtable` | vtables of the same length whose paired slots agree pair their remaining slots |

**Conflicts.** A proposal that conflicts with another is dropped, so every
function is paired at most once.

**Size checks.** Pairs outside a 0.25 to 4 size ratio are refused. Across
every method the median ratio is about 1.44, the ARM/Thumb factor.

`attributed_by` says where a row's origin, gameplay area and source file come
from:

| `attributed_by` | Meaning |
| --- | --- |
| `pair` | its Android counterpart |
| `neighbours` | an unpaired run between two paired functions of the same source file; the file is known, the name is not (`func_I_<address>`) |
| `symbol` | a library name the binary keeps (Irrlicht, gameswf, STLport) |
| `-` | unknown |

On 2026-12-22, before pairs needed a matching store count (see IPAD.md),
it attributed 5,821 functions:

| Origin | Paired | By neighbours | By symbol |
| --- | ---: | ---: | ---: |
| game | 684 | 714 | |
| Irrlicht | 1,123 | 1,341 | 127 |
| gameswf | 695 | 265 | 1 |
| FreeType | 505 | 92 | |
| libpng, libjpeg, zlib, Box2D, STLport | 212 | 58 | 4 |

The other 8,573 functions are still unattributed.

**Why game pairing is low.** Pairing is weakest where code uses few strings
(Vehicle, Character, CarSounds). The iPad release is also two years older than
the Android port, so some of its game code differs. More evidence, such as
constants, data references and the call graph between unpaired functions,
will raise the count. Rerun the generator and commit the table when it does.

### The report (`build/ipad-hd-1.0.0/report.json`)

    python tools/bytematch.py --version ipad

It uses the same rules as the primary's report (docs/BYTEMATCH.md), with these
differences:
- **Scope.** Only game-attributed functions (`pair` and `neighbours`) are in
  units and totals. Units carry the Android names (`game/<area>/<File>`), so
  the two versions can be compared unit by unit.
- **Unattributed functions** are reported in an `unattributed` category and
  counted in no total. Counting them would add engine code to the game's
  size; hiding them would hide how much is still unidentified.
- **Data.** The data measures come from `config/versions/ipad/data.tsv`
  (`tools/version_data.py`, docs/IPAD.md Phase 7), with the primary's rules:
  zero-fill rows (`__bss`, `__common`) in the `bss` category, and a unit
  complete only when its code is matched and its data rows are linked.
  Without that table every data measure is 0 and no unit is complete.

CI validates the table (`tools/versions.py tables`), writes this report,
checks it with objdiff 3.8.1, and uploads it as `ipad-hd-1.0.0_report` next to
`android-arm_report`. On ByteMatch it is the version `ipad-hd-1.0.0`.

## Shared and version-specific source

Every function has one C++ source for every version: its file in `src/game/`.
Where a version's bytes differ, the first of these forms that reads clearly is
used (the rule of OpenRAC's rac1-decomp):

1. a per-version value or type in a header (a layout, a constant, an id);
2. a branch in the shared file, with a comment on what differs. The iPad's
   test is `#if defined(__APPLE__)`; the primary defines no version macro;
3. the version's own definition:

       src/versions/<key>/<path of the shared file without .cpp>/<function>.cpp

   That file holds the one function, under the counterpart's name, built
   inside its own translation unit the way retail built it.

An own definition that the shared source makes needless is a copy and is
deleted. So far every iPad difference fits the first two forms, so
`src/versions/` does not exist yet. Every iPad unit also gets the prefix
header `src/game/core/IPadPrefix.h`, the Xcode prefix.

A match for another version needs:
1. that version's compiler, for the iPad Apple's GCC 4.2 in ARM mode, set up
   like the Android NDK (proprietary, never committed);
2. a verification build that places the function at its address in the
   version's binary;
3. the same exact-byte comparison the primary uses. Approximate similarity is
   never credited.

For the iPad all three exist: Apple GCC 4.2 build 5659
(`toolchain/ipad/`), the Mach-O checker that places each function at its
retail address (`tools/ipad_check.py`), and its exact comparison.

## Keeping the versions in step

- Regenerate a version's catalogue when the primary's names or provenance
  change (`tools/catalogue.py`), or when pairing improves.
- CI fails if a catalogue is inconsistent: overlaps, a counterpart used
  twice, unknown pairing or attribution values, or a row marked matched
  without verification.
- `python tools/progress.py` writes the versions table in the README, and
  `--check` fails when it is out of date.

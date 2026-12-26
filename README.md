# Gangstar: West Coast Hustle — decompilation

[![Code](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp)
[![Functions](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp.svg?mode=shield&label=Functions&measure=matched_functions)](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp)

<p align="center">
A matching decompilation of Gangstar: West Coast Hustle (2009) for Android/iOS.<br>
The game code, rebuilt as readable C/C++ that compiles back to the retail bytes.
</p>

## Documentation

* [docs/BUILDING.md](docs/BUILDING.md) — the toolchain, the flags and how a match is verified
* [docs/COMMAND-BUILD-PLAN.md](docs/COMMAND-BUILD-PLAN.md) — the staged plan for setup, one-command verification and a complete library build
* [docs/PORTING-REFERENCES.md](docs/PORTING-REFERENCES.md) — AndroidRecomp, BackStabRecomp and local Vita reference findings
* [docs/ENGINE.md](docs/ENGINE.md) — what is in the library and where it came from
* [docs/LAYOUT.md](docs/LAYOUT.md) — the original file layout and the gameplay areas
* [docs/WORK-ORDER.md](docs/WORK-ORDER.md) - reuse-first family selection and bounded matching attempts
* [CONTRIBUTING.md](CONTRIBUTING.md) — how to land a change
* [AGENTS.md](AGENTS.md) — the rules, for human and AI contributors alike

## Supported versions

The Android library is the primary version. Other releases share its C++
source and are catalogued, paired and reported on their own (see
[docs/VERSIONS.md](docs/VERSIONS.md)).

<!-- versions:start -->
| Release | Plaform | Boot executable | Code | Notes |
| --- | --- | --- | --- | --- |
| v3.5.0 | Android | `libsanangeles` | [![Code](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp) | Primary version |
| v1.0.0 | iOS | `GangstariPadUS` | [![Code](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp.svg?mode=shield&label=Code&measure=matched_code_percent)](https://bytematch.dev/OpenGangstar/gangstar-wch-decomp/ipad-hd-1.0.0) | Shares the Android 3.5.0 source, with its own code where the bytes differ |
<!-- versions:end -->

## Running the game

Use the [OpenGangstar launcher](https://github.com/OpenGangstar/OpenGangstar#run-the-launcher)
to run the game.

## Getting started with decompilation

```sh
# 1. Put your own copy of the retail library where the tools expect it.
cp libsanangeles.so baselib/

# 2. Look at the work queue.
python3 tools/catalogue.py     # regenerate config/functions.tsv
python3 tools/progress.py     # how far along are we?

# 3. Pick a function.
python3 tools/progress.py     # the table lists every area
cat asm/vehicles/_ZN7Vehicle11getSkinMeshEv.s

# 4. Write the C++ in the matching source file.
#    src/game/vehicles/Vehicle.cpp

# 5. Delete the assembly file.  That is what marks the function as matched.
```

The assembly files are the queue: a function is decompiled when its `.s` file
is gone and a C++ definition has taken its place.

## Requirements

* Python 3.9 or newer. Nothing else — the tooling has no dependencies.
* GNU `objdump` for ARM and `c++filt`, or Docker to get them:

```sh
docker build -t gangstar-wch-decomp/toolchain:latest config/toolchain
```

The tooling finds `c++filt` and `objdump` on `PATH`, and falls back to the
toolchain image automatically.

## Related work

This project follows the conventions of the modern matching-decompilation
scene, and of the mobile decompilations that came before it:

* [decomp.me](https://decomp.me) and [asm-differ](https://github.com/decompals/asm-differ) — the diffing workflow
* [pret/pokecrystal](https://github.com/pret/pokecrystal) — the reference for a symbol map, a file manifest and a progress report
* [RSDKModding/RSDKv4-Decompilation](https://github.com/RSDKModding/RSDKv4-Decompilation) — a mobile game decompiled from its ARM binary
* [banteg/snail](https://github.com/banteg/snail) — a matching decompilation of a mobile game, with a modern toolchain
* [MetalSyntax/Gangstar-Miami-Vindication-Vita](https://github.com/MetalSyntax/Gangstar-Miami-Vindication-Vita) — a sibling Gameloft title, ported from Android
* [SubmitGame/awesome-decomp-games](https://github.com/SubmitGame/awesome-decomp-games) — the wider list of decompilation projects

## Legal

No game data is distributed here. The retail library is git ignored and must
come from your own copy of the game. See [LICENSE](LICENSE).

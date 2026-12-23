"""Phase 3: which Android code builds the iPad's bytes (docs/IPAD.md).

    python tools/ipad_reuse.py

Compiles every Android translation unit with the iPad compiler and flags,
assembles it, and checks every function it defines against the iPad binary
(tools/ipad_check.py): at its paired address when the catalogue has one, and
otherwise against every iPad function of the same size. Writes
``config/versions/ipad/reuse.tsv``, one row per compiled function:

``shared``     the Android body builds the iPad bytes (EXACT) at a unique place
``refs``       the same, except references into data not yet verifiable
``differs``    paired, but the bytes differ (the iPad needs its own definition)
``unplaced``   not paired, and found nowhere: no unique same-size iPad function
               matches it (inlined, absent or different on the iPad)
``callee``     no compiled body (source ``-``), but two or more solved callers
               call it at one address: a name for the catalogue, never credit

Before checking, the iPad's functions are named by solving: each compiled
function's loose matches (same bytes apart from call targets and data) are
narrowed to those whose calls agree with every name already known, until
one is left (``found_by = solve``; tools/ipad_check.py ``solve``). A function
found by compilation at a unique address that the catalogue had not paired
is reported with ``found_by = compile``. The catalogue takes both kinds of
pair on its next run (tools/version_catalogue.py).

Needs toolchain/ipad (tools/ipad_toolchain.sh) and both retail binaries.
"""

from __future__ import annotations

if __package__ in (None, ""):
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import os
import json
import subprocess
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from . import versions
from .ipad_asm import assemble
from .ipad_check import ObjectFile, check_function, find, callee_names, loose_matches, plain, retail, solve
from .project import ROOT, read_tsv, repo_path, write_tsv

CC1PLUS = Path(os.environ.get("WCH_IPAD_CC1PLUS", ROOT / "toolchain" / "ipad" / "cc1plus.exe"))
NDK_INCLUDE = ROOT / "toolchain" / "android-ndk-1.6_r1" / "build" / "platforms" / "android-4" / \
    "arch-arm" / "usr" / "include"
#: The iPad's flags (docs/IPAD.md, Phase 1).
FLAGS = ["-Os", "-marm", "-mcpu=cortex-a8", "-mfloat-abi=softfp", "-mfpu=neon", "-fPIC", "-fvisibility=hidden",
         "-fno-rtti", "-fno-exceptions"]
#: Units built with default visibility. Under -fvisibility=hidden, GCC 5659
#: takes the address of a hidden weak destructor (static-object cleanup)
#: through a non-lazy pointer to its own local stub, which no assembler
#: accepts (``.indirect_symbol L..$stub``).
DEFAULT_VISIBILITY = {"menufx.cpp", "AnimatedButton.cpp", "VirtualButton.cpp"}
#: The iPad's prefix header, included before every unit (an Xcode prefix).
PREFIX = ROOT / "src" / "game" / "core" / "IPadPrefix.h"
#: Units that define what the prefix declares inline: they build without its
#: inline definitions (WCH_MEMORY_UNIT), as their own out-of-line copies.
PREFIX_DEFINERS = {"Memory.cpp"}
#: Extra flags for one unit. MenuState.cpp: retail calls strcpy and strcat
#: where GCC would fold strcpy(p, "") and strcat(p, ".") inline
#: (RenderFX::Event::GetCharacterPath, 0xcd420).
#: menufx.cpp: retail's RenderFX/MenuFX code was built apart from the game,
#: at -O3 for armv6 with VFPv2 and r9 reserved (scalar vmul.f32 s, no NEON);
#: it also reaches operator delete through the import stub.
UNIT_FLAGS = {"MenuState.cpp": ["-fno-builtin-strcpy", "-fno-builtin-strcat"],
              "menufx.cpp": ["-O3", "-mcpu=arm1136jf-s", "-mfpu=vfp", "-ffixed-r9"]}
#: Flags for an experiment (--flags); the committed table always uses FLAGS.
FLAGS_OVERRIDE: list[str] = []
#: Translation units that did not build, and why.
FAILURES: dict[str, str] = {}
HEADER = ["symbol", "source", "size", "reuse", "address", "found_by", "detail"]


def compile_unit(source: Path, work: Path) -> Path | None:
    work.mkdir(parents=True, exist_ok=True)
    assembly = work / (source.stem + ".s")
    obj = work / (source.stem + ".o")
    flags = FLAGS_OVERRIDE or FLAGS
    if source.name in DEFAULT_VISIBILITY:
        flags = [f for f in flags if f != "-fvisibility=hidden"]
    flags = [*flags, *UNIT_FLAGS.get(source.name, ()), "-include", str(PREFIX)]
    if source.name in PREFIX_DEFINERS:
        flags.append("-DWCH_MEMORY_UNIT")
    run = subprocess.run([str(CC1PLUS), "-quiet", *flags, "-isystem", str(NDK_INCLUDE),
                          str(source), "-o", str(assembly)], capture_output=True, text=True)
    if run.returncode != 0:
        FAILURES[source.name] = "compile: " + next(
            (l for l in run.stderr.splitlines() if "error" in l), run.stderr[:200])
        return None
    try:
        assemble(assembly, obj)
    except subprocess.CalledProcessError as error:
        FAILURES[source.name] = f"assemble: exit {error.returncode}"
        return None
    return obj


def sources() -> list[Path]:
    names = {json.loads(p.read_text(encoding="utf-8"))["source"]
             for p in repo_path("config", "matches").glob("*.json")}
    return sorted(ROOT / n for n in names if n.startswith("src/"))


def paired_callees(units: list[tuple[str, ObjectFile]], candidates: dict[str, list],
                   target, known: dict[str, int]) -> dict[str, int]:
    """Callees placed through callers the catalogue already pairs.

    ``solve`` places a function only by its own unique loose match, so a
    caller whose shape many functions share (the menu destructors) never
    places its callees. Here a caller counts when the catalogue names it
    and its bytes check EXACT or REFS at that address; it reaches its
    unknown callees at their retail addresses. A callee is placed when two
    or more such callers agree on one function start that no other name
    holds, and, where we compile the callee, its own bytes check EXACT or
    REFS there too.
    """
    paired = {row["symbol"]: int(row["address"], 16)
              for row in read_tsv(versions.get("ipad").functions)
              if not row["symbol"].startswith("func_")}
    held = set(known.values())
    bodies: dict[str, tuple[ObjectFile, int]] = {}
    votes: dict[str, dict[int, set[str]]] = {}
    for _, obj in units:
        for index, (_, name) in enumerate(obj.functions):
            bodies.setdefault(name, (obj, index))
            address = paired.get(name)
            if address is None or name in known:
                continue
            for found, calls in candidates.get(name, ()):
                # A callee the catalogue already names stays a candidate (it was
                # named by this rule on an earlier run), but only where it is.
                unknown = [(c, t) for c, t in calls
                           if c not in known and paired.get(c, t) == t]
                if found != address or not unknown:
                    continue
                if check_function(obj, index, target, address).verdict not in ("EXACT", "REFS"):
                    continue
                for callee, where in unknown:
                    votes.setdefault(callee, {}).setdefault(where, set()).add(name)
    located: dict[str, int] = {}
    for callee, targets in sorted(votes.items()):
        if len(targets) != 1:
            continue
        (where, callers), = targets.items()
        if len(callers) < 2 or where not in target.sizes or where in held \
                or paired.get(callee, where) != where:
            continue
        if callee in bodies:
            obj, index = bodies[callee]
            if check_function(obj, index, target, where).verdict not in ("EXACT", "REFS"):
                continue
        located[callee] = where
    taken = list(located.values())
    return {n: a for n, a in located.items() if taken.count(a) == 1}


def investigate(work: Path, only: str | None = None) -> tuple[list[list[object]], Counter]:
    rows: list[list[object]] = []
    stats: Counter = Counter()
    target = retail()
    game_names = {r["symbol"] for r in read_tsv(repo_path("config", "functions.tsv"))
                  if r["origin"] == "game"}
    units: list[tuple[str, ObjectFile]] = []
    selected = [s for s in sources()
                if not only or only in (s.relative_to(ROOT).as_posix(), s.name)]
    # Each unit writes only its own files; the results keep the source order.
    with ThreadPoolExecutor(8) as pool:
        objects = list(pool.map(lambda source: compile_unit(source, work), selected))
    for source, obj_path in zip(selected, objects):
        if obj_path is None:
            stats["unit does not build"] += 1
            continue
        units.append((source.relative_to(ROOT).as_posix(),
                      ObjectFile(obj_path, obj_path.with_suffix(".ual.s"))))
    # Name the iPad's functions first: loose matches that agree on every call.
    candidates: dict[str, list] = {}
    # Only the image's own symbols are trusted: names from an earlier run are
    # derived from this same solve, and trusting them would feed back.
    trusted = {plain(s.name): s.value & ~1 for s in target.image.defined_symbols()}
    # Names identified by analysis (names.tsv, with their evidence) are
    # trusted like the image's own; their bytes are still checked.
    listed = {name: address for address, name in versions.names(versions.get("ipad")).items()}
    trusted.update(listed)
    for _, obj in units:
        for index, (_, name) in enumerate(obj.functions):
            if name not in trusted and name not in candidates:
                candidates[name] = loose_matches(obj, index, target)
    # A name our sources define binds to its own definition (hidden
    # visibility), even where the image also imports it for its libraries:
    # the game's operator delete, for one.
    defined = {name for _, obj in units for _, name in obj.functions}
    imports = {n: a for n, a in target.stubs.items() if n not in defined}
    placed, callees = solve(candidates, trusted, imports, target.sizes)
    located = callee_names(placed, callees, candidates)
    located.update(paired_callees(units, candidates, target, {**trusted, **placed, **located}))
    solved = {**placed, **located}
    target.place(solved)
    seen: set[str] = set()
    copies: dict[str, list[tuple[str, ObjectFile, int]]] = {}
    for relative, obj in units:
        for index, (_, name) in enumerate(obj.functions):
            copies.setdefault(name, []).append((relative, obj, index))
    for relative, obj in units:
        for index, (_, name) in enumerate(obj.functions):
            # Solved callees and listed names outside the game's functions get
            # rows too, so the catalogue names them and callers check against
            # the same names.
            if name in seen or (name not in game_names and name not in solved
                                and name not in listed):
                continue
            seen.add(name)
            result = check_function(obj, index, target)
            found_by = "solve" if name in solved else "name" if name in listed else "pair"
            address = target.by_name.get(name)
            if result.verdict in ("UNPLACED", "DIFFERS") and name not in solved:
                # A solved name's address is taken: it cannot be found again.
                matches = [m for m in find(obj, index, target)
                           if target.names.get(m) in (None, name) or target.names.get(m) not in solved]
                if len(matches) == 1 and matches[0] != address:
                    address, found_by = matches[0], "compile"
                    result = check_function(obj, index, target, address)
            origin = relative
            if result.verdict in ("DIFFERS", "REFS") and address is not None:
                # Several units emit an inline or template function and the
                # linker kept one copy, not always the first unit's: the row
                # names the first unit whose copy is exact at the address.
                for other, other_obj, other_index in copies[name]:
                    copy = check_function(other_obj, other_index, target, address)
                    if copy.verdict == "EXACT":
                        result, origin = copy, other
                        break
            reuse = {"EXACT": "shared", "REFS": "refs", "DIFFERS": "differs",
                     "UNPLACED": "unplaced"}[result.verdict]
            stats[reuse] += 1
            rows.append([name, origin, result.size, reuse,
                         f"0x{address:08x}" if address is not None and reuse != "unplaced" else "-",
                         found_by if reuse != "unplaced" else "-",
                         result.detail.replace("\t", " ")[:160] or "-"])
    # Callees placed only through their callers' calls (no compiled body:
    # inline library methods) get rows too, so the catalogue names them.
    for name, address in sorted(located.items()):
        if name not in seen:
            stats["located as callee"] += 1
            rows.append([name, "-", 0, "callee", f"0x{address:08x}", "solve",
                         "placed by the calls of solved callers; no compiled body"])
    rows.sort(key=lambda r: (r[1], r[0]))
    stats["placed by solving"] = len(solved)
    return rows, stats


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--work", type=Path, default=ROOT / "build" / "ipad-reuse")
    parser.add_argument("--flags", help="experiment: replace the flags (the table is not written)")
    parser.add_argument("--source", help="one source (path or file name): print each function's "
                        "verdict; the table is not written")
    args = parser.parse_args(argv)
    if args.flags:
        FLAGS_OVERRIDE[:] = args.flags.split()
    if not CC1PLUS.exists():
        raise SystemExit("missing toolchain/ipad/cc1plus.exe: run tools/ipad_toolchain.sh")
    rows, stats = investigate(args.work, args.source)
    if args.source:
        for row in rows:
            print(f"{row[3]:9} {row[4]:12} {row[2]:6} {row[0]}  {row[6] if row[6] != '-' else ''}")
        print(dict(stats))
        return 0
    if args.flags:
        print(f"experiment {args.flags}: {len(rows)} game functions compiled")
    else:
        output = versions.get("ipad").config / "reuse.tsv"
        write_tsv(output, HEADER, rows, command="python tools/ipad_reuse.py")
        # A REFS function whose references all reach data verified in place
        # (tools/version_data.py) is exact: record it shared.
        from .version_data import confirmed_references
        confirmed = confirmed_references(versions.get("ipad"), args.work)
        for row in rows:
            if row[3] == "refs" and confirmed.get(row[0]) == int(row[4], 16):
                row[3], row[6] = "shared", f"data verified in place; {row[6]}"
                stats["refs settled by verified data"] += 1
        write_tsv(output, HEADER, rows, command="python tools/ipad_reuse.py")
        print(f"wrote {output} ({len(rows)} game functions compiled)")
    for key, count in stats.most_common():
        print(f"  {key:24} {count}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

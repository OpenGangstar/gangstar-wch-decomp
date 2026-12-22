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

A function found by compilation at a unique address that the catalogue had
not paired is reported with ``found_by = compile``; the catalogue takes those
pairs on its next run (tools/version_catalogue.py).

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
from pathlib import Path

from . import versions
from .ipad_asm import assemble
from .ipad_check import ObjectFile, check_function, find, retail
from .project import ROOT, read_tsv, repo_path, write_tsv

CC1PLUS = Path(os.environ.get("WCH_IPAD_CC1PLUS", ROOT / "toolchain" / "ipad" / "cc1plus.exe"))
NDK_INCLUDE = ROOT / "toolchain" / "android-ndk-1.6_r1" / "build" / "platforms" / "android-4" / \
    "arch-arm" / "usr" / "include"
#: The iPad's flags (docs/IPAD.md, Phase 1).
FLAGS = ["-Os", "-marm", "-mcpu=cortex-a8", "-mfloat-abi=softfp", "-mfpu=neon", "-fPIC",
         "-fno-rtti", "-fno-exceptions"]
#: Flags for an experiment (--flags); the committed table always uses FLAGS.
FLAGS_OVERRIDE: list[str] = []
#: Translation units that did not build, and why.
FAILURES: dict[str, str] = {}
HEADER = ["symbol", "source", "size", "reuse", "address", "found_by", "detail"]


def compile_unit(source: Path, work: Path) -> Path | None:
    work.mkdir(parents=True, exist_ok=True)
    assembly = work / (source.stem + ".s")
    obj = work / (source.stem + ".o")
    run = subprocess.run([str(CC1PLUS), "-quiet", *(FLAGS_OVERRIDE or FLAGS), "-isystem", str(NDK_INCLUDE),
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


def investigate(work: Path, only: str | None = None) -> tuple[list[list[object]], Counter]:
    rows: list[list[object]] = []
    stats: Counter = Counter()
    target = retail()
    game_names = {r["symbol"] for r in read_tsv(repo_path("config", "functions.tsv"))
                  if r["origin"] == "game"}
    seen: set[str] = set()
    for source in sources():
        if only and source.relative_to(ROOT).as_posix() != only and source.name != only:
            continue
        obj_path = compile_unit(source, work)
        relative = source.relative_to(ROOT).as_posix()
        if obj_path is None:
            stats["unit does not build"] += 1
            continue
        obj = ObjectFile(obj_path, obj_path.with_suffix(".ual.s"))
        for index, (_, name) in enumerate(obj.functions):
            if name in seen or name not in game_names:
                continue
            seen.add(name)
            result = check_function(obj, index, target)
            found_by = "pair"
            address = target.by_name.get(name)
            if result.verdict in ("UNPLACED", "DIFFERS"):
                matches = find(obj, index, target)
                if len(matches) == 1 and matches[0] != address:
                    address, found_by = matches[0], "compile"
                    result = check_function(obj, index, target, address)
            reuse = {"EXACT": "shared", "REFS": "refs", "DIFFERS": "differs",
                     "UNPLACED": "unplaced"}[result.verdict]
            stats[reuse] += 1
            rows.append([name, relative, result.size, reuse,
                         f"0x{address:08x}" if address is not None and reuse != "unplaced" else "-",
                         found_by if reuse != "unplaced" else "-",
                         result.detail.replace("\t", " ")[:160] or "-"])
    rows.sort(key=lambda r: (r[1], r[0]))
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
        print(f"wrote {output} ({len(rows)} game functions compiled)")
    for key, count in stats.most_common():
        print(f"  {key:24} {count}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

"""Report the decompilation progress and keep the README table up to date.

The progress is measured in bytes of game code that have been replaced by a
C++ definition, which is the only figure that means something for a matching
decompilation: a small function counts for less than a large one.

``python tools/progress.py`` prints the report and, unless ``--check`` is
given, rewrites the table in ``README.md``.
"""

from __future__ import annotations

if __package__ in (None, ""):  # allow "python tools/progress.py.py" as well
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import re
import sys
from pathlib import Path

from .project import read_tsv, repo_path

#: The markers that delimit the generated tables in the README.
TABLE_START = "<!-- progress:start -->"
TABLE_END = "<!-- progress:end -->"
DATA_START = "<!-- data-progress:start -->"
VERSIONS_START = "<!-- versions:start -->"
VERSIONS_END = "<!-- versions:end -->"
DATA_END = "<!-- data-progress:end -->"


def collect(functions_path: Path) -> dict:
    """Gather the progress figures from the function catalogue."""
    rows = read_tsv(functions_path)
    game = [row for row in rows if row["origin"] == "game"]

    total_bytes = sum(int(row["size"], 16) for row in game)
    done_bytes = sum(int(row["size"], 16) for row in game if row["status"] == "matched")
    done_count = sum(1 for row in game if row["status"] == "matched")

    areas: dict[str, dict[str, int]] = {}
    for row in game:
        area = areas.setdefault(row["area"], {"total": 0, "done": 0, "count": 0})
        size = int(row["size"], 16)
        area["total"] += size
        area["count"] += 1
        if row["status"] == "matched":
            area["done"] += size

    return {
        "functions": len(game),
        "done_functions": done_count,
        "total_bytes": total_bytes,
        "done_bytes": done_bytes,
        "areas": areas,
        "vendored_functions": len(rows) - len(game),
    }


def render(report: dict) -> str:
    """Render the progress table."""
    lines = ["| Area | Functions | Bytes | Matched |", "| --- | ---: | ---: | ---: |"]
    for area in sorted(report["areas"]):
        data = report["areas"][area]
        lines.append(
            "| %s | %d | %d | %.2f%% |"
            % (area, data["count"], data["total"], 100.0 * data["done"] / max(1, data["total"]))
        )
    total = report["total_bytes"]
    lines.append(
        "| **total** | **%d** | **%d** | **%.2f%%** |"
        % (
            report["functions"],
            total,
            100.0 * report["done_bytes"] / max(1, total),
        )
    )
    return "\n".join(lines)


def collect_data(data_path: Path) -> dict:
    """Gather the data progress figures from the data catalogue."""
    rows = [r for r in read_tsv(data_path) if r["origin"] == "game" and r["status"] != "excluded"]
    sections: dict[str, dict[str, int]] = {}
    for row in rows:
        entry = sections.setdefault(row["section"], {"rows": 0, "total": 0, "matched": 0, "linked": 0})
        size = int(row["size"], 16)
        entry["rows"] += 1
        entry["total"] += size
        entry["matched"] += size if row["status"] == "matched" else 0
        entry["linked"] += size if row["link"] == "linked" else 0
    return {"sections": sections}


def render_data(report: dict) -> str:
    """Render the data progress table: stored sections, a total, then .bss."""
    lines = ["| Data section | Objects | Bytes | Matched | Linked |",
             "| --- | ---: | ---: | ---: | ---: |"]
    order = (".rodata", ".init_array", ".data.rel.ro", ".data")
    sections = report["sections"]
    total = {"rows": 0, "total": 0, "matched": 0, "linked": 0}

    def line(name: str, entry: dict, bold: bool = False) -> str:
        cells = [name, str(entry["rows"]), str(entry["total"]),
                 "%.2f%%" % (100.0 * entry["matched"] / max(1, entry["total"])),
                 "%.2f%%" % (100.0 * entry["linked"] / max(1, entry["total"]))]
        if bold:
            cells = [f"**{c}**" for c in cells]
        return "| " + " | ".join(cells) + " |"

    for name in order:
        if name in sections:
            lines.append(line(f"`{name}`", sections[name]))
            for key in total:
                total[key] += sections[name][key]
    lines.append(line("stored data", total, bold=True))
    if ".bss" in sections:
        lines.append(line("`.bss` (placement only)", sections[".bss"]))
    return "\n".join(lines)


def replace_block(text: str, start: str, end: str, table: str) -> str:
    if start not in text or end not in text:
        return text
    pattern = re.compile(re.escape(start) + r".*?" + re.escape(end), re.DOTALL)
    return pattern.sub(lambda _: f"{start}\n{table}\n{end}", text)


def render_versions() -> str:
    """One row per release: functions found, attributed to the game, matched."""
    from .versions import VERSIONS

    lines = ["| Version | Report id | Functions | Game functions | Game code | Matched |",
             "| --- | --- | ---: | ---: | ---: | ---: |"]
    for version in VERSIONS:
        rows = read_tsv(version.functions)
        game = [r for r in rows if r["origin"] == "game"]
        total = sum(int(r["size"], 16) for r in game)
        done = sum(int(r["size"], 16) for r in game if r["status"] == "matched")
        lines.append("| %s | `%s` | %d | %d | %d | %.2f%% |"
                     % (version.label, version.id, len(rows), len(game), total,
                        100.0 * done / max(1, total)))
    return "\n".join(lines)


def update_readme(readme: Path, table: str, data_table: str | None = None,
                  versions_table: str | None = None) -> bool:
    """Rewrite the generated tables in *readme*.  Returns True when it changed."""
    if not readme.exists():
        return False
    text = readme.read_text(encoding="utf-8")
    updated = replace_block(text, TABLE_START, TABLE_END, table)
    if data_table is not None:
        updated = replace_block(updated, DATA_START, DATA_END, data_table)
    if versions_table is not None:
        updated = replace_block(updated, VERSIONS_START, VERSIONS_END, versions_table)
    if updated == text:
        return False
    readme.write_text(updated, encoding="utf-8", newline="\n")
    return True


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--functions",
        type=Path,
        default=repo_path("config", "functions.tsv"),
        help="the function catalogue to report on",
    )
    parser.add_argument(
        "--data",
        type=Path,
        default=repo_path("config", "data.tsv"),
        help="the data catalogue to report on",
    )
    parser.add_argument(
        "--readme",
        type=Path,
        default=repo_path("README.md"),
        help="the README whose table is kept up to date",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="fail when the README table is out of date",
    )
    args = parser.parse_args(argv)

    report = collect(args.functions)
    table = render(report)
    data_report = collect_data(args.data)
    data_table = render_data(data_report)
    versions_table = render_versions()

    print("Gangstar: West Coast Hustle -- decompilation progress")
    print(
        "  game functions : %d / %d matched"
        % (report["done_functions"], report["functions"])
    )
    print(
        "  game code      : %d / %d bytes (%.2f%%)"
        % (
            report["done_bytes"],
            report["total_bytes"],
            100.0 * report["done_bytes"] / max(1, report["total_bytes"]),
        )
    )
    print(f"  vendored code  : {report['vendored_functions']} functions (not in scope)")
    stored = [v for k, v in data_report["sections"].items() if k != ".bss"]
    total = sum(v["total"] for v in stored)
    print("  game data      : %d / %d bytes matched (%.2f%%), %d linked (%.2f%%)"
          % (sum(v["matched"] for v in stored), total,
             100.0 * sum(v["matched"] for v in stored) / max(1, total),
             sum(v["linked"] for v in stored),
             100.0 * sum(v["linked"] for v in stored) / max(1, total)))
    print()
    print(table)
    print()
    print(data_table)
    print()
    print(versions_table)

    if args.check:
        current = args.readme.read_text(encoding="utf-8") if args.readme.exists() else ""
        if (table not in current or f"{DATA_START}\n{data_table}\n{DATA_END}" not in current
                or f"{VERSIONS_START}\n{versions_table}\n{VERSIONS_END}" not in current):
            print(f"\n{args.readme} is out of date", file=sys.stderr)
            return 1
        return 0

    if update_readme(args.readme, table, data_table, versions_table):
        print(f"\nupdated the table in {args.readme}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

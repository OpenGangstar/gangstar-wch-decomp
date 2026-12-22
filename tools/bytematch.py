"""Export verified catalogue progress in objdiff's version-2 report format.

This is an adapter for our linked byte checker, not an objdiff build. CI needs
only the public catalogues. Unmatched functions and data have no partial-match
credit.

Code: ``matched_code`` counts verified functions. ``complete_code`` sums the
code of source units whose functions are all matched.

Data (``config/data.tsv``): ``total_data`` counts the stored bytes of every
counted game data row; ``.bss`` has no stored bytes and is reported in its own
``bss`` category instead. ``matched_data`` counts rows whose bytes and
relocations were verified; ``complete_data`` sums the stored data of source
units whose data rows (including ``.bss``) are all linked.

A unit is ``complete`` (objdiff's "linked") only when both its code and its
data are complete. See docs/DATA.md.
"""

from __future__ import annotations

if __package__ in (None, ""):
    import sys
    from pathlib import Path
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import json
from collections import defaultdict
from pathlib import Path

from .project import read_tsv, repo_path


def size_of(row: dict) -> int:
    return int(row["size"], 16)


def is_counted(row: dict) -> bool:
    """Counted game data: excluded rows (padding, other origins) never count."""
    return row["origin"] == "game" and row["status"] != "excluded"


#: Zero-fill sections: Android's ``.bss``; the iPad's ``__bss`` and ``__common``
#: (docs/IPAD.md, Phase 7). They have no stored bytes.
BSS_SECTIONS = (".bss", "__DATA,__bss", "__DATA,__common")


def stored(rows) -> list[dict]:
    return [r for r in rows if is_counted(r) and r["section"] not in BSS_SECTIONS]


def measures(rows: list[dict], units: int, *, complete_code: int = 0,
             complete_units: int = 0, data=(), complete_data: int = 0) -> dict:
    total = sum(size_of(r) for r in rows)
    matched = [r for r in rows if r["status"] == "matched"]
    done = sum(size_of(r) for r in matched)
    percent = 100 * done / total if total else 0
    data = stored(data)
    total_data = sum(size_of(r) for r in data)
    matched_data = sum(size_of(r) for r in data if r["status"] == "matched")
    return {
        "fuzzy_match_percent": percent,
        "total_code": total, "matched_code": done,
        "matched_code_percent": percent,
        "total_data": total_data, "matched_data": matched_data,
        "matched_data_percent": 100 * matched_data / total_data if total_data else 0,
        "total_functions": len(rows), "matched_functions": len(matched),
        "matched_functions_percent": 100 * len(matched) / len(rows) if rows else 0,
        "complete_code": complete_code,
        "complete_code_percent": 100 * complete_code / total if total else 0,
        "complete_data": complete_data,
        "complete_data_percent": 100 * complete_data / total_data if total_data else 0,
        "total_units": units, "complete_units": complete_units,
    }


def data_unit_key(row: dict, function_areas: dict) -> tuple:
    """The report unit of a data row: its source file under the file's area."""
    areas = function_areas.get(row["source_file"])
    area = row["area"]
    if areas and area not in areas:
        area = sorted(areas)[0]
    return area, row["source_file"]


def section_items(data: list[dict]) -> list[dict]:
    """One report item per retail data section of a unit."""
    by_section = defaultdict(list)
    for row in data:
        if is_counted(row):
            by_section[row["section"]].append(row)
    items = []
    for name in sorted(by_section, key=lambda n: min(int(r["address"], 16) for r in by_section[n])):
        members = by_section[name]
        total = sum(size_of(r) for r in members)
        matched = sum(size_of(r) for r in members if r["status"] == "matched")
        items.append({"name": name, "size": total,
                      "fuzzy_match_percent": 100 * matched / total if total else 0,
                      "metadata": {"virtual_address": min(int(r["address"], 16) for r in members)}})
    return items


def report(rows: list[dict], data_rows: list[dict] | None = None,
           data_verified: bool = True) -> dict:
    game = [r for r in rows if r["origin"] == "game"]
    if not game:
        raise ValueError("catalogue has no game functions")
    game_data = [r for r in (data_rows or []) if is_counted(r)]
    groups = defaultdict(list)
    sources = defaultdict(list)
    function_areas = defaultdict(set)
    for row in game:
        groups[(row["area"], row["source_file"])].append(row)
        sources[row["source_file"]].append(row)
        function_areas[row["source_file"]].add(row["area"])
    data_groups = defaultdict(list)
    data_sources = defaultdict(list)
    for row in game_data:
        data_groups[data_unit_key(row, function_areas)].append(row)
        data_sources[row["source_file"]].append(row)
    # An original source can have startup helpers attributed to another area.
    # Keep existing viewer unit names, but never finish a fragment while any
    # function or data object from that same source remains unfinished
    # elsewhere in the report.
    code_complete = {source for source, functions in sources.items()
                     if all(r["status"] == "matched" for r in functions)}
    # Without a data catalogue (data_verified False) no source's data is
    # verified, so no unit can be complete.
    data_complete = set() if not data_verified else {
        source for source in set(sources) | set(data_sources)
        if all(r["link"] == "linked" for r in data_sources.get(source, ()))}
    units = []
    for area, source in sorted(set(groups) | set(data_groups)):
        functions = groups.get((area, source), [])
        data = data_groups.get((area, source), [])
        code_done = source in code_complete or not sources.get(source)
        data_done = source in data_complete
        complete = code_done and data_done
        code = sum(size_of(r) for r in functions)
        units.append({
            "name": f"game/{area}/{Path(source).stem}",
            "measures": measures(functions, 1, complete_code=code if code_done else 0,
                                 complete_units=int(complete), data=data,
                                 complete_data=sum(size_of(r) for r in stored(data)) if data_done else 0),
            "sections": section_items(data),
            "functions": [{
                "name": r["symbol"], "size": size_of(r),
                "fuzzy_match_percent": 100 if r["status"] == "matched" else 0,
                "metadata": {"demangled_name": r["demangled"],
                             "virtual_address": int(r["address"], 16)},
            } for r in sorted(functions, key=lambda r: (int(r["address"], 16), r["symbol"]))],
            "metadata": {"complete": complete, "source_path": f"src/game/{area}/{source}",
                         "progress_categories": ["game", area]},
        })

    def aggregate(functions, members, data) -> dict:
        return measures(functions, len(members),
                        complete_code=sum(u["measures"]["complete_code"] for u in members),
                        complete_units=sum(u["measures"]["complete_units"] for u in members),
                        data=data,
                        complete_data=sum(u["measures"]["complete_data"] for u in members))

    categories = [{"id": "game", "name": "Game code",
                   "measures": aggregate(game, units, game_data)}]
    for area in sorted({u["metadata"]["progress_categories"][1] for u in units}):
        members = [u for u in units if area in u["metadata"]["progress_categories"]]
        subset = [r for r in game if r["area"] == area]
        subset_data = [r for key, members_ in data_groups.items() if key[0] == area for r in members_]
        categories.append({"id": area, "name": area,
                           "measures": aggregate(subset, members, subset_data)})
    bss = [r for r in game_data if r["section"] in BSS_SECTIONS]
    if bss:
        # Uninitialized storage has no bytes to compare. Its rows are verified
        # by placement and size only, so they get a category of their own and
        # never enter total_data.
        total = sum(size_of(r) for r in bss)
        matched = sum(size_of(r) for r in bss if r["status"] == "matched")
        linked = sum(size_of(r) for r in bss if r["link"] == "linked")
        bss_measures = measures([], 0)
        bss_measures.update(total_data=total, matched_data=matched,
                            matched_data_percent=100 * matched / total,
                            complete_data=linked, complete_data_percent=100 * linked / total)
        categories.append({"id": "bss", "name": "Uninitialized storage (.bss, placement only)",
                           "measures": bss_measures})
    return {"version": 2, "measures": aggregate(game, units, game_data),
            "units": units, "categories": categories}


def validate(result: dict) -> None:
    """Fail on any internally inconsistent measure."""
    def check(m: dict, where: str) -> None:
        for kind in ("code", "data"):
            total, matched, complete = m[f"total_{kind}"], m[f"matched_{kind}"], m[f"complete_{kind}"]
            if not 0 <= matched <= total:
                raise ValueError(f"{where}: matched_{kind} {matched} outside 0..{total}")
            if kind == "data" and complete > matched:
                raise ValueError(f"{where}: complete_data {complete} exceeds matched_data {matched}")
            if not 0 <= complete <= total:
                raise ValueError(f"{where}: complete_{kind} {complete} outside 0..{total}")
        if not 0 <= m["complete_units"] <= m["total_units"]:
            raise ValueError(f"{where}: complete_units outside 0..total_units")

    check(result["measures"], "report")
    for unit in result["units"]:
        check(unit["measures"], unit["name"])
        if unit["metadata"]["complete"] != bool(unit["measures"]["complete_units"]):
            raise ValueError(f"{unit['name']}: complete flag disagrees with complete_units")
    for category in result["categories"]:
        check(category["measures"], f"category {category['id']}")
    totals = result["measures"]
    for key in ("total_code", "matched_code", "complete_code", "total_data", "matched_data",
                "complete_data", "total_functions", "matched_functions", "complete_units",
                "total_units"):
        if key == "total_units":
            if len(result["units"]) != totals[key]:
                raise ValueError("total_units differs from the number of units")
            continue
        if sum(u["measures"][key] for u in result["units"]) != totals[key]:
            raise ValueError(f"units do not sum to the report total for {key}")


def add_unattributed(result: dict, rows: list[dict]) -> None:
    """Another version's functions of unknown origin, as a category of their own.

    They are in no unit and no total: counting them as game code would
    inflate the game's size with engine code, and leaving them out silently
    would hide how much of the binary is still unidentified.
    """
    unknown = [r for r in rows if r["origin"] == "-"]
    if unknown:
        result["categories"].append({
            "id": "unattributed",
            "name": "Unattributed functions (origin not yet identified; in no total)",
            "measures": measures(unknown, 0)})


def main() -> int:
    from . import versions

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", help="a version key or report id (default: the primary)")
    parser.add_argument("--functions", type=Path)
    parser.add_argument("--data", type=Path, default=repo_path("config/data.tsv"))
    parser.add_argument("-o", "--output", type=Path)
    args = parser.parse_args()
    version = versions.get(args.version)
    functions = read_tsv(args.functions or version.functions)
    if version.primary:
        data = read_tsv(args.data)
        if not data:
            raise SystemExit(f"{args.data} is missing or empty")
        data_verified = True
    else:
        # Another version's data table (tools/version_data.py). Without one,
        # no data is verified and no unit can be complete.
        path = version.config / "data.tsv"
        data = read_tsv(path) if path.exists() else []
        data_verified = bool(data)
    result = report(functions, data, data_verified=data_verified)
    if not version.primary:
        add_unattributed(result, functions)
    validate(result)
    output = args.output or version.report
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
    m = result["measures"]
    print(f"ByteMatch {version.id}: {m['matched_functions']}/{m['total_functions']} functions; "
          f"{m['matched_code']}/{m['total_code']} bytes ({m['matched_code_percent']:.2f}%); "
          f"Fully Linked {m['complete_code']}/{m['total_code']} bytes "
          f"({m['complete_code_percent']:.2f}%, {m['complete_units']}/{m['total_units']} units); "
          f"Fuzzy Matched {m['fuzzy_match_percent']:.2f}%")
    print(f"ByteMatch {version.id} data: matched {m['matched_data']}/{m['total_data']} bytes "
          f"({m['matched_data_percent']:.2f}%); linked {m['complete_data']}/{m['total_data']} bytes "
          f"({m['complete_data_percent']:.2f}%)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

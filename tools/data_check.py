"""Validate the checked-in data catalogue without the retail library.

CI cannot regenerate ``config/data.tsv``; this check makes sure the table it
publishes progress from is internally consistent:

* the header is the generator's header;
* rows are sorted, non-empty and never overlap;
* rows tile each catalogued section without gaps, so nothing is left out;
* every kind, status and link value is known;
* rows are excluded exactly when they are padding or not game-owned;
* ``.bss`` rows are exactly the ``bss`` kind;
* ``linked`` rows are ``matched``, and every matched row names existing
  verification units with a linker script as its evidence;
* the ByteMatch report built from the catalogues passes ``validate``.
"""

from __future__ import annotations

if __package__ in (None, ""):
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import json
import sys
from pathlib import Path

from .project import read_tsv, repo_path

DATA_SECTIONS = (".rodata", ".init_array", ".data.rel.ro", ".data", ".bss")
KINDS = {"object", "vtable", "typeinfo", "typeinfo_name", "vtt", "guard", "string",
         "literal", "padding", "init_array", "bss"}
STATUSES = {"pending", "matched", "excluded"}
LINKS = {"linked", "unlinked", "excluded"}


def check_rows(header: list[str], rows: list[dict], units: dict[str, dict]) -> list[str]:
    """Every inconsistency in the catalogue, as messages."""
    from .data_catalogue import HEADER

    errors: list[str] = []
    if header != HEADER:
        errors.append(f"header {header} differs from {HEADER}")
        return errors
    if not rows:
        return ["the data catalogue is empty"]
    previous_end = None
    previous_section = None
    for row in rows:
        where = f"{row['address']} {row['symbol']}"
        try:
            address, size = int(row["address"], 16), int(row["size"], 16)
        except ValueError:
            errors.append(f"{where}: bad address or size")
            continue
        if size <= 0:
            errors.append(f"{where}: empty row")
        if row["section"] not in DATA_SECTIONS:
            errors.append(f"{where}: unknown section {row['section']}")
        if row["kind"] not in KINDS:
            errors.append(f"{where}: unknown kind {row['kind']}")
        if row["status"] not in STATUSES or row["link"] not in LINKS:
            errors.append(f"{where}: unknown status {row['status']}/{row['link']}")
        if previous_end is not None:
            if address < previous_end:
                errors.append(f"{where}: overlaps the previous row")
            elif address > previous_end and row["section"] == previous_section:
                errors.append(f"{where}: gap of {address - previous_end} bytes after the previous row")
            if row["section"] != previous_section and previous_section is not None \
                    and DATA_SECTIONS.index(row["section"]) < DATA_SECTIONS.index(previous_section):
                errors.append(f"{where}: sections out of order")
        previous_end, previous_section = address + size, row["section"]
        excluded = row["origin"] != "game" or row["kind"] == "padding"
        if excluded != (row["status"] == "excluded") or excluded != (row["link"] == "excluded"):
            errors.append(f"{where}: excluded status disagrees with origin/kind")
        in_bss = row["section"] == ".bss"
        if (in_bss and row["kind"] not in ("bss", "padding")) or (not in_bss and row["kind"] == "bss"):
            errors.append(f"{where}: .bss rows must be exactly the bss kind (or padding)")
        if row["section"] == ".init_array" and (size != 4 or address % 4):
            errors.append(f"{where}: init_array entries are aligned words")
        if row["link"] == "linked" and row["status"] != "matched":
            errors.append(f"{where}: linked but not matched")
        evidence = [] if row["evidence"] == "-" else row["evidence"].split(",")
        if row["status"] == "matched":
            if not evidence:
                errors.append(f"{where}: matched without evidence")
            for unit in evidence:
                manifest = units.get(unit)
                if manifest is None or not manifest.get("linker_script"):
                    errors.append(f"{where}: evidence unit {unit} has no linked verification")
        elif evidence:
            errors.append(f"{where}: evidence on a row that is not matched")
    return errors


def load_units() -> dict[str, dict]:
    return {path.stem: json.loads(path.read_text(encoding="utf-8"))
            for path in sorted(repo_path("config", "matches").glob("*.json"))}


def read_header(path: Path) -> list[str]:
    with path.open(encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("#"):
                return line.rstrip("\n").split("\t")
    return []


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", type=Path, default=repo_path("config", "data.tsv"))
    parser.add_argument("--functions", type=Path, default=repo_path("config", "functions.tsv"))
    args = parser.parse_args(argv)
    if not args.data.exists():
        print(f"{args.data} is missing", file=sys.stderr)
        return 1
    rows = read_tsv(args.data)
    errors = check_rows(read_header(args.data), rows, load_units())
    if not errors:
        from .bytematch import report, validate

        try:
            validate(report(read_tsv(args.functions), rows))
        except ValueError as error:
            errors.append(f"ByteMatch report: {error}")
    for error in errors[:50]:
        print(error, file=sys.stderr)
    if errors:
        print(f"{len(errors)} data catalogue error(s)", file=sys.stderr)
        return 1
    print(f"data catalogue: {len(rows)} rows consistent")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

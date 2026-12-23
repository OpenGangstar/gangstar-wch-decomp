"""The releases of the game this repository covers (docs/VERSIONS.md).

    python tools/versions.py            # the table of versions
    python tools/versions.py check      # every local binary against its SHA-256
    python tools/versions.py tables     # every version's committed tables are consistent (CI)

Each version is one retail binary that the user provides under ``baselib/``
(never committed). The primary version keeps the paths the project always
had: ``baselib/libsanangeles.so``, ``config/functions.tsv`` and
``build/android-arm/report.json``. Every other version keeps its tables in
``config/versions/<key>/`` and its report in ``build/<id>/report.json``.

A new release slots in with one more ``Version`` row below: its key, its
ByteMatch report id, the binary's name under ``baselib/<key>/``, its SHA-256,
its format and the prefix for names of code only it has.
"""

from __future__ import annotations

if __package__ in (None, ""):
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import argparse
import hashlib
import sys
from dataclasses import dataclass
from pathlib import Path

from .project import BASE_LIB_SHA256, ROOT, read_tsv


@dataclass(frozen=True)
class Version:
    key: str        # --version KEY, config/versions/<key>/, src/versions/<key>/
    id: str         # the report's version id: ByteMatch artifact <id>_report
    label: str      # for people
    platform: str
    binary: str     # path under baselib/
    sha256: str
    format: str     # "elf" or "macho"
    tag: str        # prefix of names for code only this version has: func_<tag>_<address>
    toolchain: str  # the compiler the retail build used, as far as it is known
    primary: bool = False

    @property
    def binary_path(self) -> Path:
        return ROOT / "baselib" / self.binary

    @property
    def config(self) -> Path:
        return ROOT / "config" if self.primary else ROOT / "config" / "versions" / self.key

    @property
    def functions(self) -> Path:
        return self.config / "functions.tsv"

    @property
    def report(self) -> Path:
        return ROOT / "build" / self.id / "report.json"


VERSIONS = (
    Version("android", "android-arm", "Android", "Android, ARM EABI (armv5te, Thumb)",
            "libsanangeles.so", BASE_LIB_SHA256, "elf", "",
            "GCC 4.2.1, Android NDK 1.6", primary=True),
    Version("ipad", "ipad-hd-1.0.0", "iPad HD 1.0.0", "iOS 3.2, Mach-O armv7 (ARM mode)",
            "ipad/GangstariPadUS",
            "d094744044ff7ea110b081ab5cdd25d6f033e259cf41b568768499e32e2bdf4d", "macho", "I",
            "Apple GCC 4.2 build 5664 for iOS 3.2, rebuilt by tools/ipad_toolchain.sh"),
)
PRIMARY = next(v for v in VERSIONS if v.primary)
BY_KEY = {v.key: v for v in VERSIONS}
OTHERS = tuple(v for v in VERSIONS if not v.primary)


def get(key: str | None) -> Version:
    """The version named KEY (a key or a report id), or the primary one."""
    if key is None:
        return PRIMARY
    for version in VERSIONS:
        if key in (version.key, version.id):
            return version
    raise SystemExit(f"unknown version {key!r}: one of " + ", ".join(v.key for v in VERSIONS))


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1 << 20), b""):
            digest.update(block)
    return digest.hexdigest()


def binary(version: Version) -> Path:
    """The version's local binary, after checking its SHA-256."""
    path = version.binary_path
    if not path.is_file():
        raise SystemExit(f"missing baselib/{version.binary}: place your own copy of the "
                         f"{version.label} binary there (docs/VERSIONS.md)")
    actual = sha256(path)
    if actual != version.sha256:
        raise SystemExit(f"baselib/{version.binary} is not the {version.label} binary "
                         f"(SHA-256 {actual})")
    return path


# -- committed tables -------------------------------------------------------

CATALOGUE_HEADER = ["address", "size", "origin", "area", "source_file", "status",
                    "counterpart", "paired_by", "attributed_by", "symbol", "demangled"]
PAIRINGS = {"compile", "symbol", "string", "order", "call", "vtable", "-"}
ATTRIBUTIONS = {"pair", "neighbours", "symbol", "compile", "-"}


def check_catalogue(rows: list[dict], header: list[str],
                    verified: dict[str, tuple[int, str]] | None = None) -> list[str]:
    """Every inconsistency in a version's function catalogue."""
    errors: list[str] = []
    if header != CATALOGUE_HEADER:
        return [f"header {header} differs from {CATALOGUE_HEADER}"]
    if not rows:
        return ["the catalogue is empty"]
    previous_end = 0
    counterparts: dict[str, str] = {}
    for row in rows:
        where = row["address"]
        try:
            address, size = int(row["address"], 16), int(row["size"], 16)
        except ValueError:
            errors.append(f"{where}: bad address or size")
            continue
        if size <= 0:
            errors.append(f"{where}: empty function")
        if address < previous_end:
            errors.append(f"{where}: overlaps the previous function")
        previous_end = address + size
        if row["status"] not in ("matched", "pending"):
            errors.append(f"{where}: unknown status {row['status']}")
        if row["paired_by"] not in PAIRINGS:
            errors.append(f"{where}: unknown pairing {row['paired_by']}")
        if (row["counterpart"] == "-") != (row["paired_by"] == "-"):
            errors.append(f"{where}: counterpart and pairing disagree")
        if row["counterpart"] != "-" and row["paired_by"] != "compile":
            if row["counterpart"] in counterparts:
                errors.append(f"{where}: counterpart {row['counterpart']} is also paired with "
                              f"{counterparts[row['counterpart']]}")
            counterparts[row["counterpart"]] = where
        if row["attributed_by"] not in ATTRIBUTIONS:
            errors.append(f"{where}: unknown attribution {row['attributed_by']}")
        if (row["attributed_by"] == "pair") != (row["paired_by"] != "-"):
            errors.append(f"{where}: attributed_by pair needs a counterpart")
        if (row["attributed_by"] == "-") != (row["origin"] == "-"):
            errors.append(f"{where}: an unattributed row has an origin, or the reverse")
        if row["origin"] == "game" and row["area"] in ("", "-"):
            errors.append(f"{where}: game function without an area")
        if row["status"] == "matched" and (verified is None or verified.get(row["symbol"])
                                            != (address, "shared")):
            errors.append(f"{where}: matched without an EXACT build recorded in reuse.tsv")
    return errors


def verified_builds(version: Version) -> dict[str, tuple[int, str]]:
    """Android symbol -> (address, reuse) from the version's reuse.tsv."""
    return {r["symbol"]: (int(r["address"], 16), r["reuse"])
            for r in read_tsv(version.config / "reuse.tsv") if r["address"] != "-"}


def read_header(path: Path) -> list[str]:
    with path.open(encoding="utf-8") as handle:
        for line in handle:
            if not line.startswith("#"):
                return line.rstrip("\n").split("\t")
    return []


def names(version: Version) -> dict[int, str]:
    """Address -> symbol for functions identified by analysis (``names.tsv``).

    A stripped binary keeps no game names. Where a function's identity is
    established by evidence the solver cannot use (its callers, strings,
    vtable slot or behaviour, recorded in the ``evidence`` column), the
    name is listed here. A listed address also starts a function, or names
    a library variable that no source of ours defines. The name
    alone credits nothing: the row is matched only when its compiled bytes
    check EXACT there.
    """
    path = version.config / "names.tsv"
    if not path.exists():
        return {}
    return {int(row["address"], 16): row["symbol"] for row in read_tsv(path)}


def check_names(version: Version, rows: list[dict]) -> list[str]:
    path = version.config / "names.tsv"
    if not path.exists():
        return []
    errors, seen = [], {}
    starts = {int(row["address"], 16) for row in rows}
    data = version.config / "data.tsv"
    if data.exists():       # library variables
        starts |= {int(row["address"], 16) for row in read_tsv(data)}
    for row in read_tsv(path):
        where = f"names.tsv {row['address']}"
        if not row.get("evidence", "").strip() or row["evidence"] == "-":
            errors.append(f"{where}: no evidence")
        if int(row["address"], 16) not in starts:
            errors.append(f"{where}: no row of functions.tsv or data.tsv starts there")
        if row["symbol"] in seen:
            errors.append(f"{where}: {row['symbol']} also listed at {seen[row['symbol']]}")
        seen[row["symbol"]] = row["address"]
    return errors


def check_tables() -> int:
    failed = False
    for version in OTHERS:
        path = version.functions
        if not path.exists():
            print(f"{version.key}: {path.relative_to(ROOT)} is missing", file=sys.stderr)
            failed = True
            continue
        rows = read_tsv(path)
        errors = check_catalogue(rows, read_header(path), verified_builds(version)) \
            + check_names(version, rows)
        for error in errors[:30]:
            print(f"{version.key}: {error}", file=sys.stderr)
        failed = failed or bool(errors)
        if not errors:
            print(f"{version.key}: {path.relative_to(ROOT)} consistent")
        failed = check_data_table(version) or failed
    return 1 if failed else 0


def check_data_table(version: Version) -> bool:
    """Check a version's data table (tools/version_data.py), if it has one. True on failure."""
    from . import version_data

    path = version.config / "data.tsv"
    if not path.exists():
        return False
    if version.key not in version_data.SECTIONS:
        print(f"{version.key}: {path.relative_to(ROOT)} exists, but tools/version_data.py "
              f"has no sections for this version", file=sys.stderr)
        return True
    rows = read_tsv(path)
    errors = version_data.check_rows(version.key, read_header(path), rows,
                                     version_data.verified_sources(version))
    if not errors:
        from .bytematch import add_unattributed, report, validate

        functions = read_tsv(version.functions)
        try:
            result = report(functions, rows, data_verified=True)
            add_unattributed(result, functions)
            validate(result)
        except ValueError as error:
            errors.append(f"ByteMatch report: {error}")
    for error in errors[:30]:
        print(f"{version.key}: {error}", file=sys.stderr)
    if not errors:
        print(f"{version.key}: {path.relative_to(ROOT)} consistent ({len(rows)} rows)")
    return bool(errors)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", nargs="?", choices=("list", "check", "tables"), default="list")
    args = parser.parse_args(argv)
    if args.command == "tables":
        return check_tables()
    status = 0
    for version in VERSIONS:
        line = (f"{version.key:8} {version.id:16} {version.label:16} baselib/{version.binary}"
                f"{'  (primary)' if version.primary else ''}")
        if args.command == "check":
            path = version.binary_path
            if not path.is_file():
                line += "  MISSING"
            elif sha256(path) != version.sha256:
                line += "  WRONG SHA-256"
                status = 1
            else:
                line += "  OK"
        print(line)
    return status


if __name__ == "__main__":
    raise SystemExit(main())

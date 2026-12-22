# ByteMatch progress tracking

The project is tracked at https://bytematch.dev/Virjoinga/gangstar-wch-decomp.
CI uploads `build/android-arm/report.json` as `android-arm_report` after the
catalogue and README checks. Successful push runs on main become history;
pull request artifacts can support comparisons. No upload token is needed.

Run `python tools/bytematch.py` to reproduce the report locally. This exports
the checked-in game function and data catalogues into objdiff's version-2
report schema. It does not run objdiff or reverify retail bytes in CI. Match
evidence remains the linked comparisons recorded in docs/matches and pull
requests. Regenerate both catalogues after verifying functions or data,
following CONTRIBUTING.md. CI runs `tools/data_check.py` first, and the
exporter validates every measure before it writes the report.

The report uses the same game-only scope and symbol accounting as
`tools/progress.py`, including constructor/destructor aliases. Units are grouped
by gameplay area and original source file, with repository source paths for
the viewer. Engine and dependency code are excluded. Pending functions earn
zero credit; near matches have no partial or functional-C claim. Fuzzy progress
therefore equals exact progress. These are distinct measures even when their
values coincide: matched code counts individually verified functions; fuzzy
code would additionally count measured partial matches if those were tracked.

Fully Linked code follows OpenRAC's complete-unit convention. An original
`source_file` qualifies only when every game function attributed to it has
`status == matched`. Its report units then receive their entire code size as
`complete_code`. They receive `metadata.complete = true` and
`complete_units = 1` only when the source's data is also complete. Totals and
categories sum those unit contributions; they are not all-or-nothing tests of
the entire project. Existing area/source unit names remain stable. Startup
helpers sometimes appear under another area, so a fully matched fragment is
still incomplete if any function from the same source file is pending elsewhere.

Data comes from `config/data.tsv`.

- `total_data`, `matched_data` and `complete_data` count verified bytes. Linked
  data counts only units whose data is fully linked.
- Unit `sections` items give each retail data section's match percentage.
- A `bss` category reports uninitialized storage, which is verified by
  placement only and never enters `total_data`.
- `metadata.complete` and `complete_units` now need both code and data to be
  complete. `complete_code` keeps its code-only meaning and history.
- `fuzzy_match_percent` stays code-based.
- Linked and matched measures overlap, so their percentages must not be
  added.

See [DATA.md](DATA.md) for the definitions, exclusions and limitations.

See [Fully Linked investigation](BYTEMATCH-LINKED-AUDIT.md) for upstream source
references, qualification checks and the before/after report. CI validates the
generated report with pinned objdiff 3.8.1 before uploading the existing artifact.

The version label `android-arm` identifies the single library selected by
`BASE_LIB_SHA256` in tools/project.py; it does not invent an unverified release
number. The original objects are unavailable, so an objdiff.json with fabricated
target/base object paths is deliberately not provided.

ByteMatch polls successful main push runs periodically. If ingestion stalls,
use Poll now on the project's manage page and inspect its ingest error. See
https://bytematch.dev/docs/getting-started for artifact requirements and
https://github.com/encounter/objdiff/blob/main/objdiff-core/protos/report.proto
for the report schema. Source links depend on ByteMatch's C++ symbol resolver;
report metadata supplies the original demangled names and source files.

## Other versions

Each release has its own report id (docs/VERSIONS.md). CI writes
`build/ipad-hd-1.0.0/report.json` with `python tools/bytematch.py --version ipad`,
validates it with objdiff, and uploads it as `ipad-hd-1.0.0_report`, next to
`android-arm_report`. That report counts only game-attributed functions; the
rest are listed in its `unattributed` category and counted in no total.

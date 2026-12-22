"""Assemble Apple GCC 4.2 ARM assembly into a Mach-O object with llvm-mc.

    python tools/ipad_asm.py in.s out.o

Apple's own assembler (cctools ``as``) is not available, so llvm-mc assembles
the compiler's output. GCC 4.2 prints conditional block loads and stores in
the pre-UAL order (``ldmgtfd``) even under ``.syntax unified``, which llvm-mc
rejects. Those, and only those, are respelled in UAL order (``ldmfdgt``):
the same instruction with the same encoding. No other line is changed, so the
object holds exactly the code the compiler chose (docs/IPAD.md).
"""

from __future__ import annotations

if __package__ in (None, ""):
    import pathlib
    import sys

    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
    __package__ = "tools"

import re
import subprocess
import sys
from pathlib import Path

from .project import ROOT

LLVM_MC = ROOT / "toolchain" / "ipad" / "llvm-mc.exe"
CONDITIONS = "eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le"
PRE_UAL = re.compile(r"^(\s*)(ldm|stm)(" + CONDITIONS + r")(fd|fa|ed|ea|ia|ib|da|db)\b")


def to_ual(text: str) -> tuple[str, int]:
    """The assembly with pre-UAL block transfers respelled, and how many."""
    count = 0

    def respell(match: re.Match) -> str:
        nonlocal count
        count += 1
        return f"{match[1]}{match[2]}{match[4]}{match[3]}"

    lines = [PRE_UAL.sub(respell, line) for line in text.splitlines(keepends=True)]
    return "".join(lines), count


def assemble(source: Path, output: Path) -> None:
    text, _ = to_ual(source.read_text(encoding="utf-8"))
    ual = output.with_suffix(".ual.s")
    ual.write_text(text, encoding="utf-8")
    if not LLVM_MC.exists():
        raise SystemExit(f"missing {LLVM_MC.relative_to(ROOT)}: run tools/ipad_toolchain.sh")
    subprocess.run([str(LLVM_MC), "-triple", "armv7-apple-ios", "-filetype=obj", str(ual),
                    "-o", str(output)], check=True)


def main(argv: list[str] | None = None) -> int:
    args = argv if argv is not None else sys.argv[1:]
    if len(args) != 2:
        raise SystemExit(__doc__)
    assemble(Path(args[0]), Path(args[1]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

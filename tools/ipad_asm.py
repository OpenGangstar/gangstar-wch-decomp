"""Assemble Apple GCC 4.2 ARM assembly into a Mach-O object with llvm-mc.

    python tools/ipad_asm.py in.s out.o

Apple's own assembler (cctools ``as``) is not available, so llvm-mc assembles
the compiler's output. GCC 4.2 prints some instructions in pre-UAL spelling
even under ``.syntax unified``, which llvm-mc rejects:

* conditional block transfers ``ldmgtfd`` -> ``ldmfdgt``;
* conditional sized loads and stores ``strneb`` -> ``strbne``;
* VFP compares ``fcmpes``/``fcmpezd`` -> ``vcmpe.f32``/``vcmpe.f64 ..., #0``;
* VFP conversions ``fcvtds``/``fcvtsd`` -> ``vcvt.f64.f32``/``vcvt.f32.f64``,
  and ``fsito``/``fuito``/``ftosiz``/``ftouiz`` -> ``vcvt`` with the types;
* VFP arithmetic ``f<op><s|d><cond>`` -> ``v<op><cond>.f32/.f64`` (``fcpys`` is
  ``vmov.f32``, ``fnmacs`` is ``vmls.f32``, ``fmscs`` is ``vnmls.f32``);
* VFP block transfers ``fldmfdd``/``fstmfdd`` -> ``vldmia``/``vstmdb``.

Each is the same instruction with the same encoding:
``tests/test_versions.py`` assembles both spellings and compares them. No
other line is changed, so the object holds exactly the code the compiler
chose (docs/IPAD.md).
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
#: ldr<cond>b and friends: the condition before the size in pre-UAL order.
PRE_UAL_SIZE = re.compile(r"^(\s*)(ldr|str)(" + CONDITIONS + r")(sb|sh|bt|b|h|d|t)\b")
#: VFP compares and conversions whose pre-UAL names llvm-mc misreads as flag-setting.
VFP_COMPARE = re.compile(r"^(\s*)fcmp(e?)(z?)([sd])(" + CONDITIONS + r")?\b([^@\n]*)")
VFP_CONVERT = re.compile(r"^(\s*)fcvt(ds|sd)(" + CONDITIONS + r")?\b")
#: Pre-UAL VFP data processing: f<op><s|d><cond> -> v<op><cond>.f32/.f64.
VFP_ARITH_OPS = {"add": "vadd", "sub": "vsub", "mul": "vmul", "div": "vdiv", "neg": "vneg",
                 "abs": "vabs", "cpy": "vmov", "sqrt": "vsqrt", "nmul": "vnmul", "mac": "vmla",
                 "nmac": "vmls", "msc": "vnmls", "nmsc": "vnmla"}
VFP_ARITH = re.compile(r"^(\s*)f(" + "|".join(sorted(VFP_ARITH_OPS, key=len, reverse=True))
                       + r")([sd])(" + CONDITIONS + r")?(?=\s)")
#: Integer conversions: fsito/fuito (to float) and ftosiz/ftouiz (truncating to int).
VFP_INT = re.compile(r"^(\s*)f(sito|uito|tosiz|touiz)([sd])(" + CONDITIONS + r")?(?=\s)")
VFP_INT_TYPES = {"sito": ".{f}.s32", "uito": ".{f}.u32", "tosiz": ".s32.{f}", "touiz": ".u32.{f}"}
#: Block transfers of double registers: fldm/fstm<mode>d -> vldm/vstm<ia|db>.
VFP_BLOCK = re.compile(r"^(\s*)f(ld|st)m(fd|ea|ia|db)([dsx])(" + CONDITIONS + r")?(?=\s)")
VFP_BLOCK_MODE = {("ld", "fd"): "ia", ("ld", "ia"): "ia", ("ld", "ea"): "db", ("ld", "db"): "db",
                  ("st", "fd"): "db", ("st", "db"): "db", ("st", "ea"): "ia", ("st", "ia"): "ia"}


def to_ual(text: str) -> tuple[str, int]:
    """The assembly with the pre-UAL spellings respelled, and how many lines changed."""
    count = 0

    def line_to_ual(line: str) -> str:
        new = PRE_UAL.sub(lambda m: f"{m[1]}{m[2]}{m[4]}{m[3]}", line)
        new = PRE_UAL_SIZE.sub(lambda m: f"{m[1]}{m[2]}{m[4]}{m[3]}", new)

        def compare(m: re.Match) -> str:
            kind = ".f32" if m[4] == "s" else ".f64"
            operands = m[6].rstrip()
            if m[3]:
                operands += ", #0"
            return f"{m[1]}vcmp{m[2]}{m[5] or ''}{kind}{operands}"

        new = VFP_COMPARE.sub(compare, new)
        new = VFP_CONVERT.sub(lambda m: f"{m[1]}vcvt{m[3] or ''}"
                              + (".f64.f32" if m[2] == "ds" else ".f32.f64"), new)
        new = VFP_ARITH.sub(lambda m: f"{m[1]}{VFP_ARITH_OPS[m[2]]}{m[4] or ''}"
                            + (".f32" if m[3] == "s" else ".f64"), new)
        new = VFP_INT.sub(lambda m: f"{m[1]}vcvt{m[4] or ''}"
                          + VFP_INT_TYPES[m[2]].format(f="f32" if m[3] == "s" else "f64"), new)
        new = VFP_BLOCK.sub(lambda m: f"{m[1]}v{m[2]}m{VFP_BLOCK_MODE[(m[2], m[3])]}{m[5] or ''}",
                            new)
        return new

    lines = []
    for line in text.splitlines(keepends=True):
        new = line_to_ual(line)
        count += new != line
        lines.append(new)
    return "".join(lines), count


def assemble(source: Path, output: Path) -> None:
    text, _ = to_ual(source.read_text(encoding="utf-8"))
    ual = output.with_suffix(".ual.s")
    ual.write_text(text, encoding="utf-8")
    if not LLVM_MC.exists():
        raise SystemExit(f"missing {LLVM_MC.relative_to(ROOT)}: run tools/ipad_toolchain.sh")
    run = subprocess.run([str(LLVM_MC), "-triple", "armv7-apple-ios", "-filetype=obj", str(ual),
                          "-o", str(output)], capture_output=True, text=True)
    if run.returncode:
        (output.with_suffix(".err")).write_text(run.stderr, encoding="utf-8")
        raise subprocess.CalledProcessError(run.returncode, "llvm-mc", run.stdout, run.stderr)


def main(argv: list[str] | None = None) -> int:
    args = argv if argv is not None else sys.argv[1:]
    if len(args) != 2:
        raise SystemExit(__doc__)
    assemble(Path(args[0]), Path(args[1]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

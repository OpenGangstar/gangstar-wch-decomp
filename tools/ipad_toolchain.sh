#!/usr/bin/bash
# Build the iPad HD 1.0.0 compiler: Apple GCC 4.2 (build 5659) cc1/cc1plus/cc1objplus for
# arm-apple-darwin10, from Apple's published GPL source, plus llvm-mc as the
# Mach-O assembler (docs/IPAD.md).
#
# Run it in MSYS2's MSYS environment (gcc, g++, make, flex, bison, perl):
#
#     C:\msys64\usr\bin\env MSYSTEM=MSYS C:\msys64\usr\bin\bash.exe -lc \
#         "cd /c/path/to/gangstar-wch && tools/ipad_toolchain.sh"
#
# Everything lands in toolchain/ipad/ (git ignored, never committed).
set -euo pipefail

ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=$ROOT/toolchain/ipad
# The Apple GCC build: V=5659 by default (docs/IPAD.md); others for comparison.
V=${V:-5659}
case $V in
    5659) GCC_SHA256=f13a6971c5beb56bbec9be9e7c380b40a03b7b6ce6dd1bec8b21990c0fd97699 ;;
    5664) GCC_SHA256=72df8643eeae1269d4bea5e730e522c34edf77a15edd444271d33e2d41c4620b ;;
    5646.1) GCC_SHA256=8e3f2bf24e3f2739f980bfcff5e666dad726ba12994d89cbf40743626018dba8 ;;
    *) echo "unknown Apple GCC build $V" >&2; exit 2 ;;
esac
GCC_URL=https://github.com/apple-oss-distributions/gcc/archive/refs/tags/gcc-$V.tar.gz
LLVM_URL=https://github.com/llvm/llvm-project/releases/download/llvmorg-19.1.7/clang+llvm-19.1.7-x86_64-pc-windows-msvc.tar.xz
LLVM_MC_SHA256=29951b303c50b4883c7aa3c865035cb870ab1b639c7816be1f7c995f308fd15c

mkdir -p "$OUT"
cd "$OUT"

if [ ! -d "src32-$V" ]; then
    [ -f "gcc-$V.tar.gz" ] || curl -fL --retry 3 -o "gcc-$V.tar.gz" "$GCC_URL"
    echo "$GCC_SHA256  gcc-$V.tar.gz" | sha256sum --check
    rm -rf "src32-$V.part"
    mkdir "src32-$V.part"
    tar xzf "gcc-$V.tar.gz" -C "src32-$V.part" --strip-components=1
    # Host fixes only (newlib's ctype.h against GCC's safe-ctype.h); no code generation change.
    patch -d "src32-$V.part" -p1 < "$ROOT/config/toolchain/ipad/gcc-msys2-host.patch"
    # Apple's compiler ran on i386, where HOST_WIDE_INT is 32 bits for this target
    # (config.gcc sets no need_64bit_hwint for arm*-*-darwin*); it shows in the
    # generated code (docs/IPAD.md).
    patch -d "src32-$V.part" -p1 < "$ROOT/config/toolchain/ipad/gcc-hwi32.patch"
    mv "src32-$V.part" "src32-$V"
fi

# The Objective-C++ front end (cc1objplus) comes from a second object directory:
# the first keeps the C and C++ compilers as they were proven.
build() {   # object directory, languages, compilers
mkdir -p "$OUT/$1"
cd "$OUT/$1"
export CC=gcc CXX=g++
if [ ! -f config.status ]; then
    # GCC 4.2 predates MSYS2: describe the host as the LP64 Linux it resembles.
    CFLAGS="-O1 -g0 -std=gnu89 -fcommon -w -fno-strict-aliasing" CXXFLAGS="-O1 -g0 -w" \
        "../src32-$V/configure" --build=x86_64-unknown-linux-gnu --host=x86_64-unknown-linux-gnu \
        --target=arm-apple-darwin10 --enable-languages="$2" --disable-nls --disable-bootstrap \
        --disable-multilib --disable-libssp --disable-libgomp --disable-checking --without-headers \
        > configure.log 2>&1
fi
make -j8 configure-gcc configure-libcpp > make-configure.log 2>&1
# libcpp's configure measures the host's long; give it the compiler's type.
sed -i 's/^#define HOST_WIDE_INT .*/#define HOST_WIDE_INT int/' libcpp/config.h
grep -q '^#define HOST_WIDE_INT int$' libcpp/config.h
make -j8 all-build-libiberty all-libiberty all-libcpp all-libdecnumber > make-libs.log 2>&1
# The generators need the default C dialect (newlib's inline stdio); the
# compiler itself needs GNU89 inline semantics (toplev.h's floor_log2).
(cd gcc && make -j8 CFLAGS='-O1 -g0 -fcommon -w -fno-strict-aliasing' s-check s-genrtl > ../make-gen.log 2>&1 || true)
(cd gcc && make -j8 CFLAGS='-O1 -g0 -fcommon -w -fno-strict-aliasing -fgnu89-inline' $3 > ../make-cc1.log 2>&1)
}

build "obj32-$V" c,c++ "cc1 cc1plus"
mkdir -p "$OUT/$V-hwi32" && cp gcc/cc1.exe gcc/cc1plus.exe "$OUT/$V-hwi32/"
# toolchain/ipad/cc1plus.exe is the build the iPad used.
[ "$V" != 5659 ] || cp gcc/cc1.exe gcc/cc1plus.exe "$OUT/"
if [ "$V" = 5659 ]; then
    build "objcxx32-$V" c,c++,objc,obj-c++ cc1objplus
    cp gcc/cc1objplus.exe "$OUT/"
fi
cd "$OUT"

if [ ! -f llvm-mc.exe ]; then
    curl -fL --retry 3 -o llvm.tar.xz "$LLVM_URL"
    tar xJf llvm.tar.xz --wildcards --strip-components=2 '*/bin/llvm-mc.exe' '*/bin/llvm-objdump.exe'
    rm llvm.tar.xz
fi
echo "$LLVM_MC_SHA256  llvm-mc.exe" | sha256sum --check
echo "toolchain/ipad: cc1plus.exe (Apple GCC 4.2 build $V, arm-apple-darwin10) and llvm-mc.exe ready"

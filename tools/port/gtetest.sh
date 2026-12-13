#!/bin/sh
# Compare the PC version of libgte, libgs and others (port/libgte.c, libgs.c, ...) with the game's original code, with random input:
#   sh tools/port/gtetest.sh [rounds]
# Needs build/scus_943.58.elf (run `make` first).
set -e
cd "$(dirname "$0")/../.."
CC=${CC:-$HOME/.local/share/retcomm/toolchains/cmake-clang-v1/latest/bin/clang}
CC="$CC --target=i686-w64-mingw32"
D=build/gtetest
mkdir -p $D
if [ ! -f $D/orig_table.c ] || [ build/scus_943.58.elf -nt $D/orig_table.c ] || [ tools/recomp/recomp.py -nt $D/orig_table.c ]; then
    rm -f $D/orig_*.c
    python tools/recomp/recomp.py build/scus_943.58.elf $D/orig --ptr-from disc/[A-Z]*.BIN > /dev/null
fi
python tools/port/gtetest.py $D/funcs.c tools/port/gtetest.txt $D/orig_[0-9]*.c
$CC -O1 -w -Iport -Itools/port -c $D/funcs.c -o $D/funcs.o
$CC -O2 -Wall -Iport -c port/libgte.c -o $D/libgte.o
$CC -O2 -Wall -Iport -c port/libgs.c -o $D/libgs.o
$CC -O2 -w -Iport -Itools/port -c tools/port/gtetest.c -o $D/gtetest.o
# the small functions of the other files
$CC -O2 -w -Iport -Itools/port -c tools/port/gtetest_misc.c -o $D/misc.o
$CC $D/funcs.o $D/misc.o $D/libgte.o $D/libgs.o $D/gtetest.o -o $D/gtetest.exe \
    -Wl,--large-address-aware -Wl,--image-base=0x60000000 -Wl,--disable-dynamicbase
$D/gtetest.exe build/scus_943.58.elf ${1:-100000}

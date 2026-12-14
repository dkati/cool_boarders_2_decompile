#!/bin/sh
# Compare the PC version of libgte, libgs and others (port/libgte.c, libgs.c, ...) with the game's original code, with random input:
#   sh tools/port/gtetest.sh [rounds]      as in the game (GCC, full optimization)
#   sh tools/port/gtetest.sh [rounds] ps1  with pointers of 4 bytes as on the PS1 (clang): only so can the functions
#                                          that take something with pointers in it be compared
# Needs build/scus_943.58.elf (run `make ps1` first).
set -e
cd "$(dirname "$0")/../.."
if [ "$2" = ps1 ]; then
    CC="${CC:-$HOME/.local/share/retcomm/toolchains/cmake-clang-v1/latest/bin/clang} --target=i686-w64-mingw32"
    D=build/gtetest_ps1
    OPT=-O2
    LDFLAGS=-Wl,--large-address-aware
else
    CC=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe
    D=build/gtetest
    OPT=-O3
    LDFLAGS=-Wl,--disable-high-entropy-va
fi
LIST=tools/port/gtetest.txt
mkdir -p $D
if [ "$2" != ps1 ]; then
    # not those that take something with pointers in it
    LIST=$D/list.txt
    grep -vE "fast(N|T|F|G)|^Clip3|GsTMDdiv|SortObject4|LinkObject|ClearOt|SortClear|SetRefView2|SortObject3|DrawOt|WorkBase" \
        tools/port/gtetest.txt > $LIST
fi
if [ ! -f $D/orig_table.c ] || [ build/scus_943.58.elf -nt $D/orig_table.c ] || [ tools/recomp/recomp.py -nt $D/orig_table.c ]; then
    rm -f $D/orig_*.c
    python tools/recomp/recomp.py build/scus_943.58.elf $D/orig --ptr-from disc/[A-Z]*.BIN > /dev/null
fi
python tools/port/gtetest.py $D/funcs.c $LIST $D/orig_[0-9]*.c
$CC -O1 -w -Iport -Itools/port -c $D/funcs.c -o $D/funcs.o
$CC $OPT -Wall -Iport -c port/libgte.c -o $D/libgte.o
$CC $OPT -Wall -Iport -c port/libgs.c -o $D/libgs.o
$CC $OPT -Wall -Iport -c port/settings.c -o $D/settings.o
$CC $OPT -w -Iport -Itools/port -c tools/port/gtetest.c -o $D/gtetest.o
# the small functions of the other files
$CC $OPT -w -Iport -Itools/port -c tools/port/gtetest_misc.c -o $D/misc.o
$CC $D/funcs.o $D/misc.o $D/libgte.o $D/libgs.o $D/settings.o $D/gtetest.o -o $D/gtetest.exe \
    $LDFLAGS -Wl,--image-base=0x60000000 -Wl,--disable-dynamicbase
$D/gtetest.exe build/scus_943.58.elf ${1:-100000}

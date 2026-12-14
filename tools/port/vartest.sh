#!/bin/sh
# Test the game's variables in the PC program, without playing: sh tools/port/vartest.sh, after port/build.sh. "0 wrong".
set -e
cd "$(dirname "$0")/../.."
GCC="${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe"
D=build/vartest
O=build/port/obj
mkdir -p $D
for f in vartest vartest_runtime; do "$GCC" -std=gnu17 -O2 -g -w -Iport -Ibuild/recomp -c tools/port/$f.c -o $D/$f.o; done
"$GCC" $O/vars_s.o $D/vartest.o $D/vartest_runtime.o $(ls $O/*.o | grep -v '/vars_s.o\|/vars.o\|/runtime.o') -o $D/vartest.exe \
    $(cat build/port/ldflags.txt) -lgdi32 -luser32 -lwinmm -lhid -lsetupapi
CB2_HEADLESS=1 ./$D/vartest.exe

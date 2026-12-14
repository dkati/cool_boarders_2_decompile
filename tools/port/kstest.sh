#!/bin/sh
# Test the second disc, Killing Session, without the game: sh tools/port/kstest.sh. Prints "0 wrong" and
# leaves pictures in build/kstest.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build/kstest
"${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe" -O2 -g -Wall -Wextra -Wno-unused-function -Wno-unused-parameter -Iport \
    tools/port/kstest.c port/discs.c port/settings.c -o build/kstest/kstest.exe -Wl,--image-base=0x60200000 -Wl,--disable-dynamicbase
./build/kstest/kstest.exe

#!/bin/sh
# Test how the player's discs are found (port/discs.c), and the window of the first start: sh tools/port/disctest.sh. Prints "0 wrong". Needs all three discs
# and, for a while, 800 MB in build/disctest.
set -e
cd "$(dirname "$0")/../.."
mkdir -p build/disctest
"${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe" -O2 -g -Wall -Wextra \
    tools/port/disctest.c port/discs.c port/first_start.c -o build/disctest/disctest.exe -lgdi32 -luser32
cd build/disctest
PATH="/usr/bin:$PATH" ./disctest.exe

#!/bin/sh
# Test the rivals as riders without the game: sh tools/port/rivaltest.sh. Needs the folder disc.
# Prints "0 wrong".
set -e
cd "$(dirname "$0")/../.."
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
mkdir -p build/rivaltest
"$BIN/gcc" -O2 -g -Wall -Wextra -Iport tools/port/rivaltest.c port/clothes.c port/cloth_picture.c -o build/rivaltest/rivaltest.exe \
    -Wl,--image-base=0x60200000 -Wl,--disable-dynamicbase
./build/rivaltest/rivaltest.exe

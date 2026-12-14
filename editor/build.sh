#!/bin/sh
# Build the workshop (boards, settings, guide): sh editor/build.sh -> build/editor/cb2workshop.exe
# or `make workshop`, with the same GCC as the game
set -e
cd "$(dirname "$0")/.."
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
[ -x "$BIN/gcc.exe" ] || { echo "no GCC in $BIN: run make setup (or sh tools/port/get_gcc.sh)"; exit 1; }
O=build/editor
mkdir -p $O
sh tools/resource.sh editor/cb2workshop.ico "Cool Boarders 2 workshop" $O/icon.res
"$BIN/gcc" -O2 -Wall -Wextra -Iport editor/*.c $(sh editor/shared.sh) $O/icon.res -o $O/cb2workshop.exe -mwindows \
    -lcomdlg32 -lshell32 -lgdi32 -luser32 -lole32 -lwindowscodecs -luuid -lwinmm -lhid -lsetupapi
echo "built $O/cb2workshop.exe"

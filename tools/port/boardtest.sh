#!/bin/sh
# Test the workshop (editor/) without the game: sh tools/port/boardtest.sh [A-PICTURE]
# Prints "0 wrong". Leaves build/boardtest/*.bmp, pictures of its window.
set -e
cd "$(dirname "$0")/../.."
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
D=build/boardtest
rm -rf $D
mkdir -p $D
"$BIN/gcc" -O2 -g -Wall -Wextra -Iport tools/port/boardtest.c $(ls editor/*.c | grep -v main.c) $(sh editor/shared.sh) port/own_boards.c \
    -o $D/boardtest.exe -Wl,--image-base=0x60200000 -Wl,--disable-dynamicbase \
    -lcomdlg32 -lshell32 -lgdi32 -luser32 -lole32 -lwindowscodecs -luuid -lwinmm -lhid -lsetupapi
[ -z "$1" ] || cp "$1" $D/photo.png
# its own settings, the player's do not matter
echo "disc=$(pwd -W)/original_rom/usa/Cool Boarders 2 (Track 01).bin" > $D/cb2.ini
for d in original_rom/japan original_rom/europe; do # only looked for, not read
    ls $d/*.cue > /dev/null 2>&1 && mkdir -p $D/$d && cp $d/*.cue $D/$d/
done
for f in original_rom/japan/*"(Track 01).bin" original_rom/europe/*"(Track 01).bin"; do # these are read, for the pictures in the settings
    [ -f "$f" ] && ln "$f" "$D/$f"
done
cd $D
./boardtest.exe

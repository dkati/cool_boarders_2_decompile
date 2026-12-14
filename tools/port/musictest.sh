#!/bin/sh
# Test the playlist without the game: sh tools/port/musictest.sh MUSIC-FILES...
# Leaves build/musictest/playlist.m3u8.
set -e
cd "$(dirname "$0")/../.."
CC=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe
D=build/musictest
mkdir -p $D
rm -f $D/playlist.m3u8
$CC -O2 -Wall -Wextra -Iport tools/port/musictest.c port/music.c port/settings.c -o $D/musictest.exe -lgdi32 -luser32
cd $D
./musictest.exe "$@"

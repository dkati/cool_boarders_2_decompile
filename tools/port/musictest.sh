#!/bin/sh
# Test the playlist without the game: sh tools/port/musictest.sh MUSIC-FILES...
# (64 first: the 64-bit program's compiler). Leaves build/musictest/window.bmp and playlist.m3u8.
set -e
cd "$(dirname "$0")/../.."
CC="${CC:-$HOME/.local/share/retcomm/toolchains/cmake-clang-v1/latest/bin/clang} --target=i686-w64-mingw32"
if [ "$1" = 64 ]; then
    CC=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe
    shift
fi
D=build/musictest
mkdir -p $D
rm -f $D/playlist.m3u8
$CC -O2 -Wall -Wextra -Iport tools/port/musictest.c port/music.c port/music_window.c port/settings.c -o $D/musictest.exe -lgdi32 -luser32
cd $D
./musictest.exe "$@"

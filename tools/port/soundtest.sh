#!/bin/sh
# Test the sound without the game: sh tools/port/soundtest.sh [SECONDS]   Prints "0 wrong"; plays only silence.
set -e
cd "$(dirname "$0")/../.."
D=build/soundtest
mkdir -p $D
"${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe" -O2 -Wall -Wextra -Wno-unused-function -municode -Iport \
    tools/port/soundtest.c -o $D/soundtest.exe -Wl,--image-base=0x60200000 -Wl,--disable-dynamicbase -lwinmm
$D/soundtest.exe "original_rom/usa/Cool Boarders 2 (Track 01).bin" "original_rom/usa/Cool Boarders 2 (Track 05).bin" "${1:-10}"

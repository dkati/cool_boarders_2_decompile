#!/bin/sh
# Save and load state without playing: sh tools/port/statetest.sh   Prints "0 wrong" twice. After port/build.sh.
set -e
cd "$(dirname "$0")/../.."
GCC="${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe"
D=build/statetest
O=build/port/obj
mkdir -p $D
"$GCC" -O2 -g -Wall -Wextra -Wno-unused-parameter -Iport -Ibuild/recomp -c tools/port/statetest.c -o $D/statetest.o
"$GCC" -O3 -g -Dovr_main=test_main -Iport -Ibuild/recomp -c port/runtime.c -o $D/runtime.o
# in the order of port/build.sh
own=""
game=""
for o in $O/*.o; do
    case $(basename "$o") in
        state_begin.o|state_end.o|vars_s.o|runtime.o) ;;
        state.o|platform.o|video.o|music.o|disc.o|controller.o|settings.o|memcard.o) own="$own $o" ;;
        *) game="$game $o" ;;
    esac
done
"$GCC" $O/state_begin.o $O/vars_s.o $game $D/runtime.o $D/statetest.o $O/state_end.o $own -o $D/statetest.exe \
    -Wl,--image-base=0x60200000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va -lgdi32 -luser32 -lwinmm -lhid -lsetupapi
rm -f $D/state.bin $D/card.mcd
export CB2_HEADLESS=1 CB2_STATE=$D/state.bin CB2_CARD=$D/card.mcd CB2_VERBOSE=0
./$D/statetest.exe
CB2_STATETEST=load ./$D/statetest.exe

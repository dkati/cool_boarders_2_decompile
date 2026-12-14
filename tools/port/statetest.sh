#!/bin/sh
# Save and load state without playing: sh tools/port/statetest.sh [MODE COURSE [4-9: Jicchi to Snowman]]   "0 wrong" in each line. After port/build.sh.
set -e
cd "$(dirname "$0")/../.."
GCC="${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin/gcc.exe"
D=build/statetest
O=build/port/obj
mkdir -p $D
"$GCC" -O2 -g -Wall -Wextra -Wno-unused-parameter -Iport -Ibuild/recomp -c tools/port/statetest.c -o $D/statetest.o
LINK="-Wl,--wrap=port_run_overlay -Wl,--wrap=port_state_point -Wl,--wrap=plat_frame -Wl,--wrap=gm_Pad_Read
    $(cat build/port/ldflags.txt) -lgdi32 -luser32 -lwinmm -lhid -lsetupapi"
others=$(ls $O/*.o | grep -v '/vars_s.o$')
"$GCC" $O/vars_s.o $D/statetest.o $others -o $D/first.exe $LINK
# the same with other code before it, and the files in the opposite order: everything but the game's variables moves
echo 'int more[5000] = {1}; char space[70000]; __asm__(".text\n.space 123456, 0xCC\n");' > $D/more.c
"$GCC" -c $D/more.c -o $D/more.o
"$GCC" $O/vars_s.o $D/more.o $(ls -r $O/*.o | grep -v '/vars_s.o$') $D/statetest.o -o $D/second.exe $LINK
export CB2_HEADLESS=1 CB2_CARD=$D/card.mcd CB2_VERBOSE=1
bad=0
one() {
    export CB2_STATE=$D/state$1.bin
    rm -f $D/state$1.bin
    CB2_TEST="save $1 $2 $3" CB2_NOTES=$D/notes$1.bin ./$D/first.exe 2>$D/log$1.txt && CB2_TEST="load $1 $2 $3" CB2_NOTES=$D/notes$1.bin ./$D/second.exe 2>$D/log$1b.txt || bad=1
}
if [ -n "$2" ]; then
    one $1 $2 $3
else
    # competition, free ride, two players, big air, its contest, half pipe, board park
    for r in "0 0" "1 0" "1 0 7" "2 0" "2 3 5" "3 1" "5 10" "6 13" "7 14" "8 15"; do one $r; done
fi
exit $bad

#!/bin/sh
# Play tests for the PC build (run from the repository root after
# sh port/build.sh). Each writes a strip of 4 screenshots to build/port/.
#   sh port/playtest.sh results   scripted Big Air event up to the results
#                                 screen (needs build/port/card_saved.mcd)
#   sh port/playtest.sh demo      no input: intro movie, title, then the 3D
#                                 demo race (rider, course, trick names)
#   sh port/playtest.sh park      the menus, then a run in Board Park with jumps
#   sh port/playtest.sh pipe      a run in the half-pipe, the judges, the replay, the ranking
#   sh port/playtest.sh comp      a new competition: two Big Air jumps, Boarder
#                                 Cross until the time is over, game over
#   sh port/playtest.sh all       all of them
# A crash prints "CRASH: ... at ADDR"; find the function with
#   llvm-addr2line -f -e build/port/cb2.exe ADDR
set -e
strip() { # out frames...
    out=$1; shift
    python -c "
import sys
from PIL import Image
fs=[f'build/port/shot_{n}.bmp' for n in sys.argv[2:]]
ims=[Image.open(f).convert('RGB').resize((320,240)) for f in fs]
o=Image.new('RGB',(320*len(ims),240))
for i,im in enumerate(ims): o.paste(im,(i*320,0))
o.save(sys.argv[1])" "$out" "$@"
}
run() { # frames-to-shoot last-frame input
    rm -f build/port/shot_*
    CB2_HEADLESS=1 CB2_INPUT="$3" CB2_SHOT="$1" CB2_FRAMES="$2" timeout 900 ${CB2_EXE:-./build/port/cb2.exe} 2>&1 \
        | grep -iE "CRASH|FATAL" | head -3 || true
}
what=${1:-all}
if [ "$what" = results ] || [ "$what" = all ]; then
    mkdir -p saves
    cp build/port/card_saved.mcd saves/card1.mcd
    run 5400,5500,5600,5700 5700 1650:start,1900:start,2150:cross,2300:cross,2500:cross,2700:cross,2900:cross,4100:down,4200:down,4300:cross,4500:cross,5100:start
    strip build/port/test_results.png 5400 5500 5600 5700
    echo "results: build/port/test_results.png"
fi
if [ "$what" = demo ] || [ "$what" = all ]; then
    run 7500,8500,9500,10500 10500 ""
    strip build/port/test_demo.png 7500 8500 9500 10500
    echo "demo: build/port/test_demo.png"
fi
if [ "$what" = park ] || [ "$what" = all ]; then
    mkdir -p saves
    cp build/port/card_saved.mcd saves/card1.mcd
    run 2350,3540,5800,7000 7000 1650:start,1900:start,2150:down,2200:down,2250:down,2300:down,2400:cross,3400:down,3480:down,3560:cross,5200:cross,5400:cross,5600:cross,5800:cross,6000:cross,6200:cross
    strip build/port/test_park.png 2350 3540 5800 7000
    echo "park: build/port/test_park.png"
fi
if [ "$what" = pipe ] || [ "$what" = all ]; then
    mkdir -p saves
    cp build/port/card_saved.mcd saves/card1.mcd
    run 6500,7500,8000,9500 9500 1650:start,1900:start,2150:down,2200:down,2250:down,2400:cross,3400:down,3480:down,3560:cross,5200:left,5300:cross,5500:cross,5700:cross
    strip build/port/test_pipe.png 6500 7500 8000 9500
    echo "pipe: build/port/test_pipe.png"
fi
if [ "$what" = comp ] || [ "$what" = all ]; then
    mkdir -p saves
    cp build/port/card_saved.mcd saves/card1.mcd
    run 9800,11500,17300,17400 17400 1650:start,1900:start,2400:cross,2600:cross,2900:cross,4200:down,4280:down,4360:cross,4900:start,5400:start,5900-5982:cross,5984-6010:up,5984-6010:r1,6800:start,7200:start,7700-7782:cross,7784-7810:up,7784-7810:r1,8600:start,9000:start,9900:start
    strip build/port/test_comp.png 9800 11500 17300 17400
    echo "comp: build/port/test_comp.png"
fi

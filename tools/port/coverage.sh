#!/bin/sh
# Which hand-decompiled functions do the play tests really run?
#   sh port/build.sh && sh tools/port/coverage.sh
# Builds build/port/cb2_cov.exe (the C compiled with -finstrument-functions),
# runs the play tests and writes build/port/cover_results.txt,
# cover_demo.txt, cover_park.txt, cover_pipe.txt and cover_comp.txt: "overlay function calls".
set -e
cd "$(dirname "$0")/../.."
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
CC=$BIN/gcc.exe
G=build/port/game; O=build/port/objcov
mkdir -p $O
FL="-std=gnu89 -O2 -g -DM2CTX -DNON_MATCHING -DPORT -Wno-error=incompatible-pointer-types -fwrapv -fno-strict-aliasing -fno-builtin -fno-aggressive-loop-optimizations -fno-inline -finstrument-functions -Iinclude -Isrc -w"
objs=build/port/obj/vars_s.o # first, as in port/build.sh
for o in build/port/obj/*.o; do
    b=$(basename $o)
    case $b in
        game.o) $CC $FL -include $G/game_rename.h -Iport -Ibuild/recomp -c src/game.c -o $O/$b; objs="$objs $O/$b" ;;
        ovl_*.o) u=${b#ovl_}; u=${u%.o}; $CC $FL -include $G/${u}_rename.h -Iport -Ibuild/recomp -c src/ovl/$u.c -o $O/$b; objs="$objs $O/$b" ;;
        *) n=${b%.o} # skip stale objects whose source is gone
           for d in build/recomp port $G; do [ ! -f $d/$n.c ] || objs="$objs $o"; done ;;
    esac
done
$CC -O2 -c tools/port/cover.c -o $O/cover.o
$CC $objs $O/cover.o -o build/port/cb2_cov.exe -Wl,--image-base=0x60200000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va -Wl,--nxcompat -lgdi32 -luser32 -lwinmm -lhid -lsetupapi
$BIN/nm.exe build/port/cb2_cov.exe > $O/nm.txt
for t in results demo park pipe comp; do
    CB2_COVER=build/port/cover_raw.txt CB2_EXE=./build/port/cb2_cov.exe sh port/playtest.sh $t
    python - $O/nm.txt build/port/cover_raw.txt > build/port/cover_$t.txt <<'PY'
import sys
nm={}
for l in open(sys.argv[1]):
    p=l.split()
    if len(p)==3 and p[1] in "tT": nm.setdefault(int(p[0],16),p[2])
for l in open(sys.argv[2]):
    a,n=l.split(); print(nm.get(int(a,16),a),n)
PY
    sort -o build/port/cover_$t.txt build/port/cover_$t.txt
    echo "$t: $(wc -l < build/port/cover_$t.txt) functions run"
done

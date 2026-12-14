#!/bin/sh
# make test: the tests that need no playing. Each one prints "0 wrong". Needs the programs (make) and the discs.
cd "$(dirname "$0")/.."
[ -f build/port/ldflags.txt ] || { echo "run make first"; exit 1; }
bad=0
for t in "boardtest:original_rom/usa" "disctest:original_rom/europe" "kstest:original_rom/japan" "vartest:disc" "rivaltest:original_rom/usa"; do
    name=${t%%:*}
    [ -d "${t#*:}" ] || { echo "$name: not run, there is no ${t#*:}"; continue; }
    mkdir -p build
    sh tools/port/$name.sh > build/$name.txt 2>&1 || true
    last=$(grep "wrong$" build/$name.txt | tail -1)
    echo "$name: ${last:-did not end, see build/$name.txt}"
    [ "$last" = "0 wrong" ] || bad=1
done
exit $bad

#!/bin/sh
# make release: release/Cool Boarders 2/ with only what a player needs, and the same as a zip. Run it after `make`.
set -e
cd "$(dirname "$0")/.."
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
D="release/Cool Boarders 2"
[ ! -e "$D/saves" ] && [ ! -e "$D/cb2.ini" ] || { echo "\"$D\" has been played in (saves, cb2.ini). Move it away first."; exit 1; }
rm -rf release
mkdir -p "$D/original_rom/usa" "$D/original_rom/japan" "$D/original_rom/europe"
"$BIN/strip.exe" -g build/port/cb2.exe -o "$D/cb2.exe" # what only a debugger reads is most of it
"$BIN/strip.exe" -g build/editor/cb2workshop.exe -o "$D/cb2workshop.exe"
sed 's/$/\r/' tools/release_readme.txt > "$D/README.txt"
echo "Put the .cue and all .bin files of Cool Boarders 2, US version (SCUS-94358), here. The game needs it." > "$D/original_rom/usa/put the US disc here.txt"
echo "Not needed. The .cue and all .bin files of Cool Boarders 2 - Killing Session, for more boards, voices and pictures." > "$D/original_rom/japan/put the Japanese disc here.txt"
echo "Not needed. The .cue and all .bin files of the European version, for its music and title screen." > "$D/original_rom/europe/put the European disc here.txt"
cd release
"$(cygpath -u "$SYSTEMROOT")/System32/tar.exe" -a -cf cool_boarders_2.zip "Cool Boarders 2"
echo "release/:"
find . -type f | sort

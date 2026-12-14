#!/bin/sh
# make release: a folder in release/ with only what a player needs, and the same as a zip to upload to GitHub.
# The version comes from the file VERSION. The folder for the discs is empty: disc images must never go in.
set -e
cd "$(dirname "$0")/.."
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
version=$(tr -d ' \r\n' < VERSION)
name="Cool Boarders 2 v$version"
D="release/$name"
[ ! -e "$D/saves" ] && [ ! -e "$D/cb2.ini" ] || { echo "\"$D\" has been played in (saves, cb2.ini). Move it away first."; exit 1; }
rm -rf "$D" "release/cool_boarders_2_v$version.zip"
mkdir -p "$D/original_rom"
"$BIN/strip.exe" -g build/port/cb2.exe -o "$D/cb2.exe" # what only a debugger reads is most of it
"$BIN/strip.exe" -g build/editor/cb2workshop.exe -o "$D/cb2workshop.exe"
sed "s/VERSION/$version/; s/\$/\r/" tools/release_readme.txt > "$D/README.txt"
sed 's/$/\r/' > "$D/original_rom/put your discs here.txt" <<'TXT'
Put the .cue and all .bin files of your own discs into this folder, just as they are. Folders in it are fine too.
The game sees by itself which version each one is:

Cool Boarders 2, US version (SCUS-94358)              needed
Cool Boarders 2 - Killing Session, Japan (SLPS-00967)  not needed: more boards, voices, pictures and videos
Cool Boarders 2, European version (SCES-00992)        not needed: more music, another title screen
TXT
cd release
"$(cygpath -u "$SYSTEMROOT")/System32/tar.exe" -a -cf "cool_boarders_2_v$version.zip" "$name"
find "$name" -type f | sort
echo
echo "to upload: release/cool_boarders_2_v$version.zip"

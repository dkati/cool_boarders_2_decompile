#!/bin/sh
# Get the compiler of the PC build: GCC 16.2.0 for Windows, the WinLibs build
# (https://github.com/brechtsanders/winlibs_mingw). 112 MB to download, about 1 GB on the disk;
# nothing is installed in Windows. Run it once:  sh tools/port/get_gcc.sh
# (port/build.sh looks for it in the same place; to delete it, delete that folder.)
set -e
DIR=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}
NAME=winlibs-x86_64-posix-seh-gcc-16.2.0-mingw-w64ucrt-14.0.0-r3.7z
URL=https://github.com/brechtsanders/winlibs_mingw/releases/download/16.2.0posix-23.1.3-14.0.0-ucrt-r3/$NAME
SHA256=db014a73b71907c6c778fd1c938056cddcae9023f89f8dfff7783d9e45baf975

if [ -x "$DIR/mingw64/bin/gcc.exe" ]; then
    echo "already there: $DIR"
    exit 0
fi
mkdir -p "$DIR"
cd "$DIR"
curl -fL --retry 3 -o "$NAME" "$URL"
echo "$SHA256 *$NAME" | sha256sum -c - || { rm -f "$NAME"; echo "wrong checksum, deleted"; exit 1; }
"$(cygpath -u "$SYSTEMROOT")/System32/tar.exe" -xf "$NAME" # Windows' own tar can read 7z
rm -f "$NAME"
mingw64/bin/gcc.exe --version | head -1

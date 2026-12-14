#!/bin/sh
# The icon and the version (from the file VERSION) for an exe: sh tools/resource.sh ICON "WHAT IT IS" OUT.res
# Windows shows both, the version under Properties, Details.
set -e
BIN=${CB2_GCC_DIR:-$HOME/.local/share/winlibs-gcc-16.2.0}/mingw64/bin
version=$(tr -d ' \r\n' < VERSION)
numbers=$(echo "$version.0.0.0" | sed 's/[^0-9.]//g' | cut -d. -f1-4 | tr . ,) # four of them, for Windows
cat > "$3.rc" <<RC
1 ICON "$1"
1 VERSIONINFO
FILEVERSION $numbers
PRODUCTVERSION $numbers
BEGIN
    BLOCK "StringFileInfo"
    BEGIN
        BLOCK "040904B0"
        BEGIN
            VALUE "FileDescription", "$2"
            VALUE "ProductName", "Cool Boarders 2 decompilation"
            VALUE "FileVersion", "$version"
            VALUE "ProductVersion", "$version"
        END
    END
    BLOCK "VarFileInfo"
    BEGIN
        VALUE "Translation", 0x409, 1200
    END
END
RC
PATH="$BIN:$PATH" windres "$3.rc" "$3" -O coff

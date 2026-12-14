#!/bin/sh
# make ps1: ps1.mk, in WSL when this is Windows. CB2_WSL = how to start it
cd "$(dirname "$0")/.."
run='make -f ps1.mk -k -j8 check'
if command -v wsl.exe > /dev/null 2>&1 && [ -n "$SYSTEMROOT" ]; then
    MSYS_NO_PATHCONV=1 ${CB2_WSL:-wsl.exe -d Ubuntu -u root} -- sh -c "$run"
else
    sh -c "$run"
fi

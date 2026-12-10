#!/bin/sh
# First-draft C for one or more not-yet-decompiled functions, via m2c.
# Usage (inside WSL, repo root): tools/m2c.sh func_8001728C [func_... ...]
# Looks in asm/nonmatchings/<unit>/ for each name.
PY="${PYTHON:-$HOME/.venvs/cb2/bin/python}"
for name in "$@"; do
    f=$(find asm/nonmatchings -name "$name.s" | head -1)
    if [ -z "$f" ]; then
        echo "/* $name: not found in asm/nonmatchings */"
        continue
    fi
    echo "/* ===== $name ($f) ===== */"
    "$PY" third_party/m2c/m2c.py --target mipsel-gcc-c "$f"
    echo
done

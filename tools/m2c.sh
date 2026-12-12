#!/bin/sh
# First-draft C for one or more not-yet-decompiled functions, via m2c.
# Usage (inside WSL, repo root): tools/m2c.sh func_8001728C [func_... ...]
# Looks in asm/nonmatchings/<unit>/ and asm/ovl/*/nonmatchings/ for each name.
# Overlay functions share names across overlays: use OVL=init to pick one.
PY="${PYTHON:-$HOME/.venvs/cb2/bin/python}"
for name in "$@"; do
    if [ -n "$OVL" ]; then f=$(find asm/ovl/$OVL/nonmatchings -name "$name.s" | head -1)
    else f=$(find asm/nonmatchings asm/ovl/*/nonmatchings -name "$name.s" | head -1); fi
    if [ -z "$f" ]; then
        echo "/* $name: not found in asm/nonmatchings */"
        continue
    fi
    echo "/* ===== $name ($f) ===== */"
    if grep -q "jtbl_" "$f"; then
        "$PY" tools/m2c_jtbl.py "$f" > /tmp/m2c_jt.s
        "$PY" third_party/m2c/m2c.py --target mipsel-gcc-c /tmp/m2c_jt.s
    else
        "$PY" third_party/m2c/m2c.py --target mipsel-gcc-c "$f"
    fi
    echo
done

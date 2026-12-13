#!/usr/bin/env python3
"""Join the hand-decompiled C (src/game.c, src/ovl/NAME.c) to the recompiled code
in the PC port.

    gen_game_glue.py NM PASS1.o ELF SRC OUTDIR                 main exe (src/game.c)
    gen_game_glue.py NM PASS1.o OVL.elf SRC OUTDIR NAME MAIN.elf   overlay NAME

For an overlay, every name gets the prefix NAME_c_ (overlays share one address
range, so two overlays can have functions or variables of the same name), the
files are called NAME_*.{h,c,txt,s} and the skip list says NAME:function.

Input: a first compile of src/game.c for the PC (only its symbol table is used),
the matching build's ELF (addresses of every function and variable) and
src/game.c itself (return types). Output, in the given directory:

  game_rename.h   #define NAME gm_NAME for every function the C file defines or
                  calls, so names like open/read/rand cannot clash with the PC's
                  C library. Included before src/game.c in the real compile.
  game_glue.c     - a bridge gm_NAME for every function the C code calls that is
                    still recompiled MIPS (or PsyQ library): it runs that code,
                    or pc_NAME of port/ if port/native.txt lists the function.
                    An overlay's call of a C function in src/game.c is a direct call;
                  - a wrapper ovr_NAME for every function the C code defines:
                    recompiled callers reach the C function through it.
  game_funcs.txt  names of the functions now in C (the recompiler skips them).
  game_syms.s     every variable the C code uses, with its PS1 address (for gen_vars.py).
"""
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "recomp"))
from elf import Elf  # noqa: E402

BITS = int(os.environ.get("CB2_BITS", "32"))  # 64: the 64-bit program
P = "" if BITS == 64 else "_"  # C names in the object files

NARROW = {"s8": "(s32)(s8)", "char": "(s32)(s8)", "u8": "(u8)", "u_char": "(u8)",
          "s16": "(s32)(s16)", "short": "(s32)(s16)", "u16": "(u16)", "u_short": "(u16)"}


def nm_symbols(nm, obj):
    defined, undefined = set(), set()
    for line in subprocess.check_output([nm, obj], text=True).splitlines():
        parts = line.split()
        kind, name = parts[-2], parts[-1]
        if BITS == 64:
            if name.startswith(".") or name == "@feat.00":
                continue
        elif name.startswith("_"):
            name = name[1:]
        else:
            continue  # section/local helper symbols
        if kind == "T":
            defined.add(name)
        elif kind == "U":
            undefined.add(name)
    return defined, undefined


def return_types(src):
    """name -> return type of each function defined in the C file"""
    types = {}
    pat = re.compile(r"^(?:static\s+)?([A-Za-z_][\w\s]*?\**)\s*\b(\w+)\s*\([^;]*\)\s*\{?\s*$")
    for line in open(src, encoding="utf-8", errors="replace"):
        part = re.match(r'#include "((?:game|ovl/shared)/\w+\.c)"', line)
        if part:
            types.update(return_types("src/" + part.group(1)))
        m = pat.match(line.rstrip())
        if m and m.group(2) not in ("if", "while", "for", "switch", "return"):
            types[m.group(2)] = m.group(1).strip()
    return types


def main():
    nm, obj, elf_path, src, out = sys.argv[1:6]
    unit = sys.argv[6] if len(sys.argv) > 6 else "game"
    ovl = unit != "game"
    defined, undefined = nm_symbols(nm, obj)
    addr = {}
    ranges = []
    for path, stem in ([(elf_path, unit), (sys.argv[7], "main")] if ovl else [(elf_path, "main")]):
        own = {}
        for s in Elf(path).symbols:
            if s["name"] and s["value"]:
                own.setdefault(s["name"], s["value"])
        ranges.append((own[f"{stem}_TEXT_START"], own[f"{stem}_TEXT_END"]))
        for k, v in own.items():
            addr.setdefault(k, v)

    def is_func(name):
        return name in addr and any(a <= addr[name] < b for a, b in ranges)

    pre = f"{unit}_c_" if ovl else "gm_"     # C names in the PC build
    wrap = f"ovr_{unit}_" if ovl else "ovr_"  # what the recompiled code calls
    files = unit

    # compiler helpers the PC C library provides (__alloca, ...) and the functions of port/
    # that the game's code calls under #ifdef PORT (port_...) are left alone
    helpers = {n for n in undefined if n not in addr and n.startswith(("_", "port_"))}
    undefined -= helpers
    missing = sorted(n for n in (defined | undefined) if n not in addr)
    if missing:
        sys.exit("gen_game_glue: no PS1 address for: " + " ".join(missing))

    # functions of port/ that take ordinary arguments
    native = {l.split("#")[0].strip() for l in open("port/native.txt")} - {""}
    # functions of src/game.c, for an overlay (game_funcs.txt is written before the overlays' files)
    game = {l.strip() for l in open(os.path.join(out, "game_funcs.txt"))} if ovl else set()
    game_types = return_types("src/game.c") if ovl else {}
    bridged = sorted(n for n in undefined if is_func(n))
    data = sorted(n for n in undefined if not is_func(n))
    rtypes = return_types(src)

    dpre = pre if ovl else ""  # variables: renamed only in overlays
    with open(os.path.join(out, f"{files}_rename.h"), "w", newline="\n") as f:
        f.write("/* generated by tools/port/gen_game_glue.py */\n")
        for n in sorted(defined | set(bridged)):
            f.write(f"#define {n} {pre}{n}\n")
        if ovl:
            for n in data:
                f.write(f"#define {n} {dpre}{n}\n")

    with open(os.path.join(out, f"{files}_funcs.txt"), "w", newline="\n") as f:
        for n in sorted(defined):
            f.write((f"{unit}:" if ovl else "") + n + "\n")

    with open(os.path.join(out, f"{files}_syms.s"), "w", newline="\n") as f:
        f.write("# generated by tools/port/gen_game_glue.py: variables at their PS1 addresses\n")
        for n in data:
            f.write(f"    .globl {P}{dpre}{n}\n    .set {P}{dpre}{n}, 0x{addr[n]:08X}\n")

    with open(os.path.join(out, f"{files}_glue.c"), "w", newline="\n") as f:
        f.write("/* generated by tools/port/gen_game_glue.py: joins src/game.c to the\n"
                "   recompiled code (see the script) */\n#include \"runtime.h\"\n\n"
                "u32 rt_c_to_guest(u32 addr, const uptr *args);\n"
                "u32 rt_c_to_pc(void *fn, u32 addr, const uptr *args);\n"
                "void rt_c_to_c(u32 addr);\n"
                "u32 rt_enter_c(void *fn, const uptr *args);\n\n"
                "typedef uptr (*CFuncN)(uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr,\n"
                "                        uptr, uptr, uptr, uptr);\n\n"
                "/* C code -> recompiled code */\n")
        for n in bridged:
            if n in game:
                ext = NARROW.get(game_types.get(n, "s32").replace("static", "").strip(), "")
                names = [f"a{i}" for i in range(16)]
                f.write(f"void gm_{n}(void);\n"
                        f"uptr {pre}{n}({', '.join('uptr ' + a for a in names)})\n"
                        f"{{\n    rt_c_to_c(0x{addr[n]:08X}u);\n"
                        f"    return {ext}((CFuncN)(void *)gm_{n})({', '.join(names)});\n}}\n")
                continue
            if n in native:
                f.write(f"void pc_{n}(void);\n")
                call = f"rt_c_to_pc((void *)pc_{n}, 0x{addr[n]:08X}u, a)"
            else:
                call = f"rt_c_to_guest(0x{addr[n]:08X}u, a)"
            f.write(f"uptr {pre}{n}(uptr a0, uptr a1, uptr a2, uptr a3, uptr a4, uptr a5, uptr a6, uptr a7,\n"
                    f"          uptr a8, uptr a9, uptr a10, uptr a11, uptr a12, uptr a13, uptr a14, uptr a15)\n"
                    f"{{\n    uptr a[16] = {{a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}};\n"
                    f"    return {call};\n}}\n")
        f.write("\n/* recompiled code -> C code */\n")
        for n in sorted(defined):
            rt = rtypes.get(n, "s32")
            ext = NARROW.get(rt.replace("static", "").strip(), "")
            f.write(f"void {pre}{n}(void);\n"
                    f"void {wrap}{n}(CPU *c)\n{{\n    u32 sp = c->r[29];\n"
                    f"    uptr a[16] = {{c->r[4], c->r[5], c->r[6], c->r[7], MEM_LW(sp + 16), MEM_LW(sp + 20),\n"
                    f"                 MEM_LW(sp + 24), MEM_LW(sp + 28), MEM_LW(sp + 32), MEM_LW(sp + 36),\n"
                    f"                 MEM_LW(sp + 40), MEM_LW(sp + 44), MEM_LW(sp + 48), MEM_LW(sp + 52),\n"
                    f"                 MEM_LW(sp + 56), MEM_LW(sp + 60)}};\n"
                    f"    u32 r = rt_enter_c((void *){pre}{n}, a);\n"
                    f"    c->r[2] = {ext}r; /* return type: {rt} */\n}}\n")
    print(f"{os.path.basename(src)}: {len(defined)} functions in C, {len(bridged)} called through bridges, "
          f"{len(data)} variables")


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Static recompiler: PS1 (MIPS R3000) machine code -> C.

Every function in the input becomes a C function `void f_XXXXXXXX(CPU *c)` that does
exactly what the MIPS code does, using the register file in `c` and the emulated
RAM in the runtime (port/). The output is not meant to be read; it is a stand-in
until a function is decompiled by hand.

Usage:
    python3 tools/recomp/recomp.py build/scus_943.58.elf build/recomp/main [--per-file N]

Writes main_funcs.h, main_table.c and main_NN.c into the output prefix's folder.
"""
import argparse
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elf import Elf  # noqa: E402

REG = ["ZERO", "AT", "V0", "V1", "A0", "A1", "A2", "A3",
       "T0", "T1", "T2", "T3", "T4", "T5", "T6", "T7",
       "S0", "S1", "S2", "S3", "S4", "S5", "S6", "S7",
       "T8", "T9", "K0", "K1", "GP", "SP", "FP", "RA"]


def sx16(v):
    return v - 0x10000 if v & 0x8000 else v


class Insn:
    """One decoded R3000 instruction."""

    def __init__(self, addr, word):
        self.addr = addr
        self.word = word
        self.op = word >> 26
        self.rs = (word >> 21) & 31
        self.rt = (word >> 16) & 31
        self.rd = (word >> 11) & 31
        self.sa = (word >> 6) & 31
        self.funct = word & 63
        self.imm = word & 0xFFFF
        self.simm = sx16(self.imm)
        self.target = (addr & 0xF0000000) | ((word & 0x3FFFFFF) << 2)
        self.btarget = (addr + 4 + (self.simm << 2)) & 0xFFFFFFFF

    # --- classification -------------------------------------------------
    def kind(self):
        """'branch', 'j', 'jal', 'jr', 'jalr', 'bal' (branch-and-link) or None."""
        op = self.op
        if op == 0:
            if self.funct == 8:
                return "jr"
            if self.funct == 9:
                return "jalr"
            return None
        if op == 1:
            if self.rt in (0x10, 0x11):
                return "bal"
            return "branch"
        if op == 2:
            return "j"
        if op == 3:
            return "jal"
        if op in (4, 5, 6, 7):
            return "branch"
        return None

    def branch_cond(self):
        rs, rt = REG[self.rs], REG[self.rt]
        op = self.op
        if op == 4:
            return f"{rs} == {rt}"
        if op == 5:
            return f"{rs} != {rt}"
        if op == 6:
            return f"(s32){rs} <= 0"
        if op == 7:
            return f"(s32){rs} > 0"
        if op == 1:
            if self.rt in (0, 0x10):
                return f"(s32){rs} < 0"
            if self.rt in (1, 0x11):
                return f"(s32){rs} >= 0"
        raise ValueError(f"bad branch {self.word:08X} at {self.addr:08X}")


def set_reg(r, expr):
    if r == 0:
        return f"/* write to $zero dropped: {expr} */"
    return f"{REG[r]} = {expr};"


def translate(i):
    """C statement(s) for a non-control-flow instruction."""
    op, rs, rt, rd, sa = i.op, REG[i.rs], REG[i.rt], i.rd, i.sa
    w = i.word
    if w == 0:
        return "/* nop */"
    if op == 0:
        f = i.funct
        RS, RT = REG[i.rs], REG[i.rt]
        table = {
            0x00: lambda: set_reg(rd, f"{RT} << {sa}"),
            0x02: lambda: set_reg(rd, f"{RT} >> {sa}"),
            0x03: lambda: set_reg(rd, f"(u32)((s32){RT} >> {sa})"),
            0x04: lambda: set_reg(rd, f"{RT} << ({RS} & 31)"),
            0x06: lambda: set_reg(rd, f"{RT} >> ({RS} & 31)"),
            0x07: lambda: set_reg(rd, f"(u32)((s32){RT} >> ({RS} & 31))"),
            0x0C: lambda: f"rt_syscall(c, 0x{i.addr:08X});",
            0x0D: lambda: f"rt_break(c, 0x{i.addr:08X}, 0x{(w >> 6) & 0xFFFFF:X});",
            0x10: lambda: set_reg(rd, "c->hi"),
            0x11: lambda: f"c->hi = {RS};",
            0x12: lambda: set_reg(rd, "c->lo"),
            0x13: lambda: f"c->lo = {RS};",
            0x18: lambda: f"rt_mult(c, {RS}, {RT});",
            0x19: lambda: f"rt_multu(c, {RS}, {RT});",
            0x1A: lambda: f"rt_div(c, {RS}, {RT});",
            0x1B: lambda: f"rt_divu(c, {RS}, {RT});",
            0x20: lambda: set_reg(rd, f"{RS} + {RT}"),
            0x21: lambda: set_reg(rd, f"{RS} + {RT}"),
            0x22: lambda: set_reg(rd, f"{RS} - {RT}"),
            0x23: lambda: set_reg(rd, f"{RS} - {RT}"),
            0x24: lambda: set_reg(rd, f"{RS} & {RT}"),
            0x25: lambda: set_reg(rd, f"{RS} | {RT}"),
            0x26: lambda: set_reg(rd, f"{RS} ^ {RT}"),
            0x27: lambda: set_reg(rd, f"~({RS} | {RT})"),
            0x2A: lambda: set_reg(rd, f"(s32){RS} < (s32){RT}"),
            0x2B: lambda: set_reg(rd, f"{RS} < {RT}"),
        }
        if f in table:
            return table[f]()
        return f"rt_bad_insn(c, 0x{i.addr:08X}, 0x{w:08X});"
    s, u = i.simm, i.imm
    ea = f"{rs} + {s}" if s else rs
    if op in (8, 9):
        return set_reg(i.rt, f"{rs} + {s}")
    if op == 0xA:
        return set_reg(i.rt, f"(s32){rs} < {s}")
    if op == 0xB:
        return set_reg(i.rt, f"{rs} < 0x{s & 0xFFFFFFFF:X}u")
    if op == 0xC:
        return set_reg(i.rt, f"{rs} & 0x{u:X}")
    if op == 0xD:
        return set_reg(i.rt, f"{rs} | 0x{u:X}")
    if op == 0xE:
        return set_reg(i.rt, f"{rs} ^ 0x{u:X}")
    if op == 0xF and i.addr in VARS:
        return set_reg(i.rt, VARS[i.addr])
    if op == 0xF:
        return set_reg(i.rt, f"0x{u << 16:X}u")
    loads = {0x20: "(u32)(s32)(s8)MEM_LB", 0x21: "(u32)(s32)(s16)MEM_LH", 0x23: "MEM_LW",
             0x24: "MEM_LB", 0x25: "MEM_LH"}
    if op in loads:
        return set_reg(i.rt, f"{loads[op]}({ea})")
    if op == 0x22:
        return set_reg(i.rt, f"rt_lwl({rt}, {ea})")
    if op == 0x26:
        return set_reg(i.rt, f"rt_lwr({rt}, {ea})")
    stores = {0x28: "MEM_SB", 0x29: "MEM_SH", 0x2B: "MEM_SW"}
    if op in stores:
        return f"{stores[op]}({ea}, {rt});"
    if op == 0x2A:
        return f"rt_swl({ea}, {rt});"
    if op == 0x2E:
        return f"rt_swr({ea}, {rt});"
    if op == 0x32:
        return f"gte_write_data(c, {i.rt}, MEM_LW({ea}));"
    if op == 0x3A:
        return f"MEM_SW({ea}, gte_read_data(c, {i.rt}));"
    if op == 0x10:  # COP0
        if i.rs == 0:
            return set_reg(i.rt, f"rt_cop0_read(c, {rd})")
        if i.rs == 4:
            return f"rt_cop0_write(c, {rd}, {rt});"
        if i.rs == 0x10 and i.funct == 0x10:
            return "rt_rfe(c);"
    if op == 0x12:  # COP2 = GTE
        if i.rs & 0x10:
            return f"gte_command(c, 0x{w & 0x1FFFFFF:07X});"
        if i.rs == 0:
            return set_reg(i.rt, f"gte_read_data(c, {rd})")
        if i.rs == 2:
            return set_reg(i.rt, f"gte_read_ctrl(c, {rd})")
        if i.rs == 4:
            return f"gte_write_data(c, {rd}, {rt});"
        if i.rs == 6:
            return f"gte_write_ctrl(c, {rd}, {rt});"
    return f"rt_bad_insn(c, 0x{i.addr:08X}, 0x{w:08X});"


class Func:
    def __init__(self, name, start, end):
        self.name = name
        self.start = start
        self.end = end


# address of an instruction that loads the upper half of a variable's address -> what to load
VARS = {}


def find_vars(folder, value, own, start):
    """The variables are not at their PS1 addresses in the PC program (tools/port/gen_vars.py).
    The disassembly says which "lui" belongs to which of them; the lower half, which other
    instructions add, stays."""
    for path in glob.glob(os.path.join(folder, "**", "*.s"), recursive=True):
        for m in re.finditer(r"/\* \w+ (\w{8}) \w{8} \*/\s+lui\s+\$\w+, %hi\((\w+)(?: \+ (\w+))?\)", open(path).read()):
            a = value[m[2]] + int(m[3] or "0", 0)
            low = (a & 0xFFFF) - (a & 0x8000) * 2
            if a >= start:
                VARS[int(m[1], 16)] = f"(u32)(uintptr_t){own}_vars + 0x{a - start:X}u - {low}"
            elif 0x80010000 <= a < 0x8005AB68:
                VARS[int(m[1], 16)] = f"(u32)(uintptr_t)main_vars + 0x{a - 0x80010000:X}u - {low}"


class Recompiler:
    def __init__(self, base, blob, funcs, data_words):
        self.base = base
        self.blob = blob
        self.funcs = funcs                       # sorted list of Func
        self.starts = {f.start: f for f in funcs}
        self.data_words = data_words             # every aligned word in the image
        self.warnings = []
        self.prefix = ""
        self.extern = set()  # function addresses of the main executable (for overlays)

    def word(self, a):
        return struct.unpack_from("<I", self.blob, a - self.base)[0]

    def cname(self, a):
        return f"f_{self.prefix}{a:08X}"

    def callee(self, target):
        if target in self.starts:
            return f"{self.cname(target)}(c);"
        if target in self.extern:
            return f"f_{target:08X}(c);"
        return f"rt_call(c, 0x{target:08X});"

    def reach(self, f):
        """Addresses a function's code can get to without calling: branch and jump
        targets may lie past the next symbol (PsyQ code shares tails between
        functions), so the extent comes from following the code, not the symbols."""
        targets = {f.start}
        reached = set()
        table_jumps = False
        changed = True
        while changed:
            changed = False
            for t in sorted(targets):
                a = t
                while self.text_lo <= a < self.text_hi and a not in reached:
                    if a != f.start and a in self.starts and a not in targets:
                        break  # falls through into the next function
                    reached.add(a)
                    i = Insn(a, self.word(a))
                    k = i.kind()
                    if k == "branch" and i.btarget not in targets:
                        targets.add(i.btarget)
                        changed = True
                    elif k == "j" and (i.target not in self.starts or i.target == f.start) \
                            and i.target not in targets:
                        targets.add(i.target)
                        changed = True
                    elif k == "jr" and i.rs != 31:
                        table_jumps = True
                    if k in ("j", "jr"):
                        reached.add(a + 4)
                        break
                    a += 4
            if table_jumps:
                lo, hi = min(reached), max(max(reached) + 4, f.end)
                for w in self.data_words:
                    if lo <= w < hi and w & 3 == 0 and w not in targets and w != f.start:
                        targets.add(w)
                        changed = True
        return reached, targets, table_jumps

    def gen(self, f):
        reached, targets, table_jumps = self.reach(f)
        lo, hi = min(reached), max(reached) + 4
        insns = [Insn(a, self.word(a)) for a in range(lo, hi, 4)]
        inside = lambda a: lo <= a < hi  # noqa: E731
        labels = {t for t in targets if inside(t)}
        jt = sorted(t for t in targets if inside(t) and t != f.start) if table_jumps else []
        self.jintra = lambda t: inside(t) and (t not in self.starts or t == f.start)  # noqa: E731

        out = [f"void {self.cname(f.start)}(CPU *c) /* {f.name} */", "{", "    int bc; u32 jt;",
               "    (void)bc; (void)jt;", f"    FN_ENTER(0x{f.start:08X});"]
        if lo != f.start:
            out.append(f"    goto L_{f.start:08X};")
        f = Func(f.name, f.start, hi)
        emit = lambda s: out.append("    " + s)  # noqa: E731
        n = len(insns)
        idx = 0
        falls = False  # does the code just emitted continue into the next address?

        def fall_into(a):
            if a in self.starts or a in self.extern:
                emit(f"{self.callee(a)} return; /* falls through */")
            else:
                emit(f"rt_fell_off(c, 0x{a:08X}); return;")

        while idx < n:
            i = insns[idx]
            if i.addr not in reached:
                if falls:
                    fall_into(i.addr)
                falls = False
                idx += 1
                continue
            if i.addr in labels:
                out.append(f"L_{i.addr:08X}:;")
            k = i.kind()
            falls = k not in ("j", "jr")
            if k is None:
                emit(translate(i))
                idx += 1
                continue
            # control flow with a delay slot
            if idx + 1 < n:
                d = insns[idx + 1]
                dk = d.kind()
                if dk is not None:
                    self.warnings.append(f"{f.name}: branch in delay slot at {d.addr:08X}")
                    dtext = f"rt_bad_insn(c, 0x{d.addr:08X}, 0x{d.word:08X});"
                else:
                    dtext = translate(d)
            else:
                dtext = "/* delay slot past end of function */"
                self.warnings.append(f"{f.name}: delay slot past end at {i.addr:08X}")
            ret = i.addr + 8
            if k == "branch":
                emit(f"bc = {i.branch_cond()};")
                emit(dtext)
                if inside(i.btarget):
                    # a backward branch closes a loop: let time pass and
                    # interrupts in, so busy-wait loops see callbacks happen
                    loop = f"LOOP_TICK(0x{i.addr:08X}); " if i.btarget <= i.addr else ""
                    emit(f"if (bc) {{ {loop}goto L_{i.btarget:08X}; }}")
                else:
                    emit(f"if (bc) {{ {self.callee(i.btarget)} return; }}")
            elif k == "bal":
                emit(f"bc = {i.branch_cond()};")
                emit(f"RA = 0x{ret:08X};")
                emit(dtext)
                emit(f"if (bc) {{ {self.callee(i.btarget)} }}")
            elif k == "j":
                emit(dtext)
                if self.jintra(i.target):
                    loop = f"LOOP_TICK(0x{i.addr:08X}); " if i.target <= i.addr else ""
                    emit(f"{loop}goto L_{i.target:08X};")
                else:
                    emit(f"{self.callee(i.target)} return;")
            elif k == "jal":
                emit(f"RA = 0x{ret:08X};")
                emit(dtext)
                emit(self.callee(i.target))
            elif k == "jr":
                emit(f"jt = {REG[i.rs]};")
                emit(dtext)
                if i.rs == 31:
                    emit("return;")
                else:
                    emit("switch (jt) {")
                    for t in jt:
                        emit(f"case 0x{t:08X}: goto L_{t:08X};")
                    emit("default: rt_call(c, jt); return;")
                    emit("}")
            elif k == "jalr":
                emit(f"jt = {REG[i.rs]};")
                if i.rd:
                    emit(f"{REG[i.rd]} = 0x{ret:08X};")
                emit(dtext)
                emit("rt_call(c, jt);")
            # the delay slot is also a normal instruction if something jumps to it
            if idx + 1 < n and insns[idx + 1].addr in labels:
                d = insns[idx + 1]
                emit(f"goto L_{ret:08X};")
                out.append(f"L_{d.addr:08X}:;")
                emit(dtext)
                labels.add(ret)
            idx += 2
        # falling off the end of the range
        if falls:
            fall_into(f.end)
        out.append("}")
        # a label may have been asked for at the end address
        text = "\n".join(out)
        if f"goto L_{f.end:08X};" in text:
            text = text[:-1] + f"L_{f.end:08X}:;\n    rt_fell_off(c, 0x{f.end:08X});\n}}"
        return text


def collect_functions(elf, text_start, text_end):
    syms = [s for s in elf.symbols
            if text_start <= s["value"] < text_end and s["type"] in (0, 2)
            and not s["name"].startswith(".") and not s["name"].endswith(".NON_MATCHING")
            and not s["name"].startswith("main_")]
    by_addr = {}
    for s in syms:
        cur = by_addr.get(s["value"])
        if cur is None or (cur["type"] != 2 and s["type"] == 2) or s["size"] > cur["size"]:
            by_addr[s["value"]] = s
    starts = sorted(by_addr)
    funcs = []
    for n, a in enumerate(starts):
        s = by_addr[a]
        nxt = starts[n + 1] if n + 1 < len(starts) else text_end
        end = nxt
        if s["size"] == 0:
            # alternate entry inside another function: run to the end of that one
            for b in reversed(starts[:n]):
                o = by_addr[b]
                if o["size"] and b + o["size"] > a:
                    end = b + o["size"]
                    break
        else:
            end = max(nxt, a + s["size"]) if a + s["size"] > nxt else nxt
            end = max(end, a + s["size"])
        funcs.append(Func(s["name"], a, end))
    return funcs


def add_pointer_targets(funcs, base, blob, ts, te, more=()):
    """Functions without a symbol that are reached only through pointer tables
    (for example the libgs packet routines): a word in the section that points
    into the code at an 'addiu sp, sp, -N' (a function prologue) is a start."""
    starts = sorted(f.start for f in funcs)
    have = set(starts)
    words = struct.unpack_from(f"<{len(blob) // 4}I", blob)
    cands = list(words)
    called = set()
    for path in more:  # other binaries (overlays) that hold pointers into this code
        raw = open(path, "rb").read()
        ws = struct.unpack_from(f"<{len(raw) // 4}I", raw)
        cands += ws
        # their direct calls (jal) into this code are function starts too
        for w in ws:
            if w >> 26 == 3:
                t = 0x80000000 | (w & 0x3FFFFFF) << 2
                if ts <= t < te:
                    called.add(t)
    extra = {t for t in called if t not in have}
    for w in cands:
        if ts <= w < te and not (w & 3) and w not in have:
            ins = words[(w - base) // 4]
            if ins >> 16 == 0x27BD and ins & 0x8000:
                extra.add(w)
    if not extra:
        return funcs
    out = []
    allstarts = sorted(have | extra)
    nxt = {a: (allstarts[i + 1] if i + 1 < len(allstarts) else te) for i, a in enumerate(allstarts)}
    for f in funcs:
        out.append(f)
    for a in sorted(extra):
        out.append(Func(f"func_{a:08X}", a, nxt[a]))
    out.sort(key=lambda f: f.start)
    print(f"{len(extra)} functions found through pointers and overlay calls", file=sys.stderr)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("out_prefix")
    ap.add_argument("--section", default=".main")
    ap.add_argument("--text-start", default="main_TEXT_START")
    ap.add_argument("--text-end", default="main_TEXT_END")
    ap.add_argument("--per-file", type=int, default=150)
    ap.add_argument("--no-code", action="store_true",
                    help="write no code: only the functions left to the runtime can be called")
    ap.add_argument("--vars", default="", help="folder with the disassembly: variables are in the PC program")
    ap.add_argument("--skip", default="", help="file with function names left to the runtime")
    ap.add_argument("--prefix", default="", help="C name prefix (overlays: 'init_')")
    ap.add_argument("--extern", default="", help="ELF whose functions are called directly")
    ap.add_argument("--overlay", default="", help="emit an OverlayInfo with this name")
    ap.add_argument("--ptr-from", nargs="*", default=[],
                    help="other binaries whose words may point at functions here")
    a = ap.parse_args()

    elf = Elf(a.elf)
    base, blob = elf.section_bytes(a.section)
    symval = {s["name"]: s["value"] for s in elf.symbols}
    ts = symval.get(a.text_start, base)
    te = symval.get(a.text_end, base + len(blob))
    funcs = collect_functions(elf, ts, te)
    funcs = add_pointer_targets(funcs, base, blob, ts, te, a.ptr_from)
    skip = set()
    if a.skip and os.path.exists(a.skip):
        # "name" replaces a main-executable function, "overlay:name" one in an overlay
        names = {l.split("#")[0].strip() for l in open(a.skip)} - {""}
        if a.overlay:
            skip = {n.split(":", 1)[1] for n in names if n.startswith(a.overlay + ":")}
        else:
            skip = {n for n in names if ":" not in n}
    data_words = set(struct.unpack_from(f"<{len(blob) // 4}I", blob))
    rc = Recompiler(base, blob, funcs, data_words)
    rc.text_lo, rc.text_hi = ts, te
    rc.prefix = a.prefix
    if a.extern:
        ee = Elf(a.extern)
        ev = {s["name"]: s["value"] for s in ee.symbols}
        rc.extern = {f.start for f in collect_functions(
            ee, ev.get("main_TEXT_START"), ev.get("main_TEXT_END"))}

    if a.vars:
        find_vars(a.vars, symval, a.overlay, te)

    outdir = os.path.dirname(a.out_prefix) or "."
    stem = os.path.basename(a.out_prefix)
    os.makedirs(outdir, exist_ok=True)
    if a.no_code:
        funcs = [f for f in funcs if f.name in skip]
    gen = [f for f in funcs if f.name not in skip]
    with open(f"{a.out_prefix}_funcs.h", "w", newline="\n") as h:
        h.write("/* generated by tools/recomp/recomp.py - do not edit */\n#pragma once\n"
                "#include \"runtime.h\"\n")
        if a.extern:
            h.write("#include \"main_funcs.h\"\n")
        if a.vars:
            h.write(f"extern u8 main_vars[], {a.overlay}_vars[];\n")
        for f in funcs:
            h.write(f"void {rc.cname(f.start)}(CPU *c); /* {f.name} */\n")
    with open(f"{a.out_prefix}_table.c", "w", newline="\n") as t:
        t.write(f"/* generated - address -> function table */\n#include \"{stem}_funcs.h\"\n"
                f"const FuncEntry {stem}_func_table[] = {{\n")
        for f in funcs:
            t.write(f"    {{0x{f.start:08X}u, {rc.cname(f.start)}, \"{f.name}\"}},\n")
        t.write(f"}};\nconst int {stem}_func_count = {len(funcs)};\n")
        if a.overlay:
            # three 64-byte windows of the code tell which overlay is in RAM
            span = te - ts
            offs = [ts, ts + (span // 2 & ~3), te - 64]
            t.write(f"const OverlayInfo {stem}_overlay = {{\n    \"{a.overlay}\", 0x{ts:08X}u, "
                    f"0x{te:08X}u, {stem}_func_table, {len(funcs)},\n    {{"
                    + ", ".join(f"0x{o:08X}u" for o in offs) + "},\n    {\n")
            for o in offs:
                b = blob[o - base:o - base + 64]
                t.write("        {" + ",".join(str(x) for x in b) + "},\n")
            t.write("    }\n};\n")
    with open(f"{a.out_prefix}_ovr.c", "w", newline="\n") as o:
        o.write(f"/* generated: functions replaced by the runtime (port/native.txt) */\n"
                f"#include \"{stem}_funcs.h\"\n\n")
        for f in funcs:
            if f.name in skip:
                oname = f"ovr_{a.prefix}{f.name}"
                o.write(f"void {oname}(CPU *c);\n"
                        f"void {rc.cname(f.start)}(CPU *c) {{ FN_ENTER(0x{f.start:08X}); "
                        f"{oname}(c); }}\n")
    nfiles = 0
    for k in range(0, len(gen), a.per_file):
        with open(f"{a.out_prefix}_{nfiles:02d}.c", "w", newline="\n") as o:
            o.write(f"/* generated by tools/recomp/recomp.py - do not edit */\n"
                    f"#include \"{stem}_funcs.h\"\n\n")
            for f in gen[k:k + a.per_file]:
                o.write(rc.gen(f) + "\n\n")
        nfiles += 1
    print(f"{stem}: {len(funcs)} functions ({len(skip & {f.name for f in funcs})} left to the "
          f"runtime), {sum((f.end - f.start) // 4 for f in gen)} instructions, {nfiles} files, "
          f"{len(rc.warnings)} warnings")
    for w in rc.warnings[:30]:
        print("  warning:", w)


if __name__ == "__main__":
    main()

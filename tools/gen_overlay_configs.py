#!/usr/bin/env python3
"""Generate one splat config per overlay (ovl/<name>.yaml) and checksums.

All Cool Boarders 2 overlays load at 0x8005AB68 (the end of the main exe's BSS).
Word 0 is an overlay ID, code starts at +4 (main calls 0x8005AB6C).
Code ends 8 bytes after the last `jr $ra` (0x03E00008); data follows. Some overlays
(MODE_SEL, ENDING) have hand-written asm with an inline constant word inside the
code, so "first invalid instruction" is NOT a reliable text end; the last return is.

Usage (from repo root): python3 tools/gen_overlay_configs.py disc
"""
import hashlib
import os
import sys

OVERLAY_VRAM = 0x8005AB68
GP = 0x80050274

OVERLAYS = [
    "INIT", "MODE_SEL", "MAIN_SEL", "BDEDIT", "BP", "COMB", "ENDING",
    "FREE", "HP", "OMT", "SBC1", "SBC2", "TM", "VS",
]

TEMPLATE = """\
name: {NAME}.BIN
sha1: {sha1}
options:
  basename: {name}
  target_path: disc/{NAME}.BIN
  elf_path: build/ovl/{name}.elf
  base_path: ..
  platform: psx
  compiler: PSYQ

  asm_path: asm/ovl/{name}
{src_path}  data_path: data
  build_path: build
  ld_script_path: ovl/{name}.ld
  ld_dependencies: False
  ld_align_section_vram_end: False
  ld_align_segment_vram_end: False

  find_file_boundaries: False
  gp_value: {gp:#x}

  o_as_suffix: True
  use_legacy_include_asm: False
  section_order: [".rodata", ".text", ".data", ".bss"]

  symbol_addrs_path:
    - symbol_addrs.txt
    - symbols_psyq.txt
    - ovl/{name}.symbols.txt
  reloc_addrs_path: []
  undefined_funcs_auto_path: ovl/{name}.undefined_funcs_auto.txt
  undefined_syms_auto_path: ovl/{name}.undefined_syms_auto.txt

  subalign: 2
  string_encoding: ASCII
  data_string_encoding: ASCII
  rodata_string_guesser_level: 2
  data_string_guesser_level: 2

segments:
  - name: {name}
    type: code
    start: 0x0
    vram: {vram:#x}
    subsegments:
      - [0x0, rodata]  # overlay ID word (must stay first)
{code_line}
      - [{text_end:#x}, data]
{tail}  - [{size:#x}]
"""

JR_RA = 0x03E00008

# Overlays whose code is split into functions for decompiling: their C file is
# src/ovl/<name>.c (functions not yet in C are INCLUDE_ASM'd from
# asm/ovl/<name>/nonmatchings/<name>/). The others stay one assembly file.
C_OVERLAYS = {"INIT", "MODE_SEL", "MAIN_SEL", "BDEDIT", "BP", "COMB", "ENDING", "FREE", "HP", "OMT", "SBC1", "SBC2", "TM", "VS"}


def tail_bytes(data, name):
    # splat drops a final partial word; carry it as raw bytes (MAIN_SEL.BIN ends +2)
    if len(data) % 4 == 0:
        return ""
    return f"      - [{len(data) & ~3:#x}, bin, {name}_tail]\n"


def text_end(data):
    last = max(i for i in range(0, len(data) - 3, 4)
               if int.from_bytes(data[i:i + 4], "little") == JR_RA)
    return last + 8  # jr + delay slot


def main():
    disc = sys.argv[1]
    os.makedirs("ovl", exist_ok=True)
    sums = []
    for NAME in OVERLAYS:
        data = open(os.path.join(disc, NAME + ".BIN"), "rb").read()
        sha1 = hashlib.sha1(data).hexdigest()
        name = NAME.lower()
        with open(f"ovl/{name}.yaml", "w", newline="\n") as f:
            f.write(TEMPLATE.format(NAME=NAME, name=name, sha1=sha1, gp=GP,
                                    vram=OVERLAY_VRAM, entry=OVERLAY_VRAM + 4,
                                    text_end=text_end(data), size=len(data),
                                    tail=tail_bytes(data, name),
                                    src_path="  src_path: src/ovl\n" if NAME in C_OVERLAYS else "",
                                    code_line=(f"      - [0x4, c, {name}]  # entry point = {OVERLAY_VRAM + 4:#x}; C in src/ovl/{name}.c"
                                               if NAME in C_OVERLAYS else
                                               f"      - [0x4, asm]     # entry point = {OVERLAY_VRAM + 4:#x}")))
        sym = f"ovl/{name}.symbols.txt"
        if not os.path.exists(sym):
            with open(sym, "w", newline="\n") as f:
                f.write(f"// Symbols local to {NAME}.BIN (loaded at {OVERLAY_VRAM:#x})\n"
                        f"ovl_{name}_entry = {OVERLAY_VRAM + 4:#x}; // type:func\n")
        sums.append(f"{sha1}  build/ovl/{NAME}.BIN")
    with open("ovl/overlays.sha1", "w", newline="\n") as f:
        f.write("\n".join(sums) + "\n")
    print(f"wrote {len(OVERLAYS)} overlay configs")


if __name__ == "__main__":
    main()

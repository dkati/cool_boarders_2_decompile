# Native PC port plan

Goal: build the game as a normal PC program that runs, so it can later be changed
and optimized. Byte-matching the PS1 binary is a side goal. It remains useful as a
safety check, but it no longer comes first. 2-player and sound wait until later.

## Why not "decompile everything first"

About 215k unique MIPS instructions are left: the main executable plus 14 overlays,
with duplicate overlay code counted once. That is ~10x what has been hand-decompiled
so far. Nothing would run for a very long time.

## Chosen path: static recompilation + hand-written C replacing it over time

1. **Recompiler** (`tools/recomp/`): turns every MIPS function in the game
   (main exe + overlays) into plain C automatically. The output is ugly and
   register-based (`r.a0 = r.s1 + 0x10;`), but it is real C that a PC compiler
   builds. Delay slots, overlays, jump tables and GTE instructions are handled.
2. **Runtime** (`port/`): the parts of the PS1 that the game talks to,
   written for PC:
   - memory: a 2 MB RAM array plus the scratchpad
   - GTE (3D math coprocessor): software implementation
   - GPU: draw the PS1's primitive lists (polygons, sprites) with SDL2 + OpenGL,
     or a software rasterizer first
   - CD: read the files straight from the user's disc image (`original_rom/`)
   - pad: keyboard / gamepad through SDL2
   - PsyQ library calls (`LoadImage`, `DrawOTag`, `CdRead`, `VSync`, ...):
     replaced with C versions that use the pieces above instead of being recompiled
   - sound/SPU: silent stubs for now
3. **Swap-in**: every function in `src/game.c`, including the ones inside
   `#ifdef NON_MATCHING` (see below), replaces its recompiled version, so
   readable C gradually takes over. Decompiling continues, but the game runs the whole time.

## How hand-decompiled C joins the port (done, step 96)

`src/game.c` (the matching decompilation) is compiled for the PC as it is and
replaces the recompiled versions of its functions. Every function decompiled
from now on is used by the PC build automatically.

- The port is 32-bit with PS1 RAM at its real address (0x80000000), so the C
  code's pointers and struct layouts are the PS1 ones. The PC program and its
  stack live at 0x6xxxxxxx, outside every PS1 address range.
- `tools/port/gen_game_glue.py` reads the symbols of a first compile and the
  matching ELF and generates (in `build/port/game/`):
  game variables as absolute symbols at their PS1 addresses; `gm_` names for
  all functions (so `open`, `read`, `rand` never clash with the PC C library);
  bridges from C into still-recompiled functions; wrappers from recompiled code
  into C functions; the list of functions the recompiler skips.
- A C function passed as a callback (a PC address) is called directly by
  `rt_call`; C code calling a PS1 code address through a pointer faults on the
  non-executable PS1 RAM and is redirected to the recompiled code.
- `GAME_C=0 sh port/build.sh` builds with recompiled code only, to compare.
- Policy (step 97): a function is first decompiled to match byte for byte. If
  it doesn't match after a reasonable effort, the working C is kept inside
  `#ifdef NON_MATCHING ... #else INCLUDE_ASM(...) #endif`: the PC build
  (`-DNON_MATCHING`) uses the C, the matching build keeps the assembly, and the
  function can be made exact later. These are checked by playing the PC build.
- Up to 12 arguments cross the glue (a0-a3 plus 8 stack words).
- C functions called from game code run on the game's own stack in PS1 RAM
  (step 102), so their local buffers have PS1 addresses the GPU can follow.
- Overlays (step 103): an overlay listed in `C_OVERLAYS` of
  `tools/gen_overlay_configs.py` is split into functions, with its C in
  `src/ovl/<name>.c` (INIT so far). The same generator makes its glue; there
  every name gets the prefix `<name>_c_` (overlays share one address range,
  so names repeat between them) and the skip list says `<name>:function`.
- `CB2_VSYNC1=n` fixes the value of `VSync(1)`: games seed random effects with
  it, and the C and recompiled builds count emulated time differently, so
  comparing them needs it fixed.
- Not handled yet: busy-wait loops written in C (no calls inside) do not let
  emulated time pass; none found so far.

## Milestones

- M1: recompiler builds the main executable to C, and it compiles on PC
- M2: runtime boots to the first `VSync` loop (nothing drawn yet)
- M3: title screen draws
- M4: menus work with keyboard input
- M5: a race is playable

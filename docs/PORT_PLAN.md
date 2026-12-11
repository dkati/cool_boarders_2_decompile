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
3. **Swap-in**: every function already in `src/game.c` (and every
   `docs/nonmatching` draft) replaces its recompiled version, so readable C
   gradually takes over. Decompiling continues, but the game runs the whole time.

## Milestones

- M1: recompiler builds the main executable to C, and it compiles on PC
- M2: runtime boots to the first `VSync` loop (nothing drawn yet)
- M3: title screen draws
- M4: menus work with keyboard input
- M5: a race is playable

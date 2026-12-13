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
- Busy-wait loops written in C (no calls inside) call `PORT_WAIT()` each
  round so emulated time passes (step 119).

## Milestones

- M1: recompiler builds the main executable to C, and it compiles on PC
- M2: runtime boots to the first `VSync` loop (nothing drawn yet)
- M3: title screen draws
- M4: menus work with keyboard input
- M5: a race is playable

## Final goal: a PS1-independent modern Windows game (set 2026-12-12)

The user's goal is a source tree that builds a normal modern Windows .exe.
The game plays as it did on the console, but it no longer depends on the
PS1 so it can be improved: a modern compiler, shaders, higher resolution,
60 fps, new features. Rebuilding the original disc byte for byte is NOT a
goal. The matching PS1 build stays only as a free regression check (the
`INCLUDE_ASM` fallback costs nothing), and functions go straight to
NON_MATCHING unless a match comes quickly.

The game data still comes from the user's own disc at runtime.

Where we are (step 120): the game runs on PC, but most code is still
recompiled MIPS running on emulated PS1 hardware (RAM at 0x80000000, GPU,
GTE, MDEC, CD, DMA, interrupts). Hand-written C runs 1226 of the 4610
function copies the PC build has (the overlays repeat shared code). The
main executable has 146 in C out of 1178, and many of those 1178 are PsyQ
library code.

Step 208: stage 1 is done for single player. All game code that is not sound,
movie player or two-player mode is C. Those three wait for the end; until then
the recompiler covers them and the PsyQ libraries. Stage 2 has begun: libgpu's
system functions are native (step 210, port/libgpu.c), and so are
all libgte functions the game calls (steps 214 to 216, port/libgte.c) and
all libgs functions it calls (steps 217 and 218, port/libgs.c). Disc
reading and the memory card had PC versions already; the program now also comes
from the disc image (step 219). The small set-up functions of
libgpu, libcd, libapi, libetc and libc are native too, and so are the movies
(port/movie.c; the emulated MDEC chip is gone, so a `GAME_C=0` build cannot play
them). Still original: sound (Spu*, and the movies' sound), a step of its own; the link cable
(func_8003D714, func_8003D0D4, func_8003D10C: two-player); debug text
(FntPrint, FntFlush) and the dev kit's PC files (PCcreat...).

Stages, each leaving the game playable:

1. **All game code in C.** Finish the overlays (shared functions first,
   then each overlay's own ones) and the main executable. Then the
   recompiler is needed only for the PsyQ libraries.
2. **Native PsyQ replacements.** Replace the library layer at its API, not
   the hardware under it:
   - libgpu: primitive lists → a renderer
   - libgte: C fixed-point maths (later float)
   - libcd and streaming: read files straight from the disc image
   - libpress: MDEC movies → a software decoder (or FFmpeg)
   - libetc/libpad: SDL input
   - libspu: later, with sound
   After this the emulated MIPS CPU, DMA and interrupts can go.
3. **Leave the PS1 memory map.** Remove fixed addresses: overlay variables
   become normal globals, the heap uses malloc, and pointers stop being
   stored as 32-bit integers. Then build 64-bit with a current GCC, Clang or
   MSVC, with warnings on.
4. **Modern renderer.** Draw the game's polygons with OpenGL or Direct3D:
   - higher internal resolution, widescreen, texture filtering, shaders
   - keep the PS1 look as an option
5. **60 fps and features.** Separate game logic from drawing: run the logic
   at its original rate and interpolate positions when drawing, or retune
   the logic for 60 Hz. Then new features, sound (stage 2's libspu) and
   2-player.

## Future plans

Ideas for after the port is finished, in no fixed order. Most of them are easier once the
game has left the PS1 memory map (stage 3), because the PS1's limits on memory and
picture size no longer apply then.

| Idea | Notes |
|---|---|
| Better graphics | Higher resolution, widescreen, texture filtering and shaders are stage 4 above. Beyond that: replacement textures and more detailed models |
| All NPCs playable | Every rider the game has can be chosen in the menu |
| Extra clothes from *Killing Session* | The clothes that only the Japanese version (*Cool Boarders 2: Killing Session*) has. They must be read from the player's own disc of that version; this repository contains no game data |
| Music from MP3 files | The player's own files instead of the disc's tracks. Needs sound first (stage 5) |
| Board editor as a program of its own | A Windows `.exe` that makes boards, imports pictures and exports boards to the game. It replaces the game's own board editor, which will be removed |
| Course (stage) builder | Maybe. Needs the course format to be understood completely |
| More boards and board types | Can use the board editor's files |
| More NPCs and players | New riders with their own models, clothes and abilities |
| New tricks | New moves with their button commands, animations and points |

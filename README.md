# Cool Boarders 2 decompilation

A work-in-progress decompilation of **Cool Boarders 2** (PlayStation, 1997, UEP Systems),
US release **SCUS-94358**. The goals:

1. A **matching** decompilation: C source that compiles to the original executable
   byte for byte.
2. A **native PC port** (Windows): every MIPS function is statically recompiled to C
   and runs on a small PC runtime (software GPU, GTE, MDEC, CD from your disc image).
   The hand-decompiled C in `src/` is compiled into the PC build directly and
   replaces the recompiled version of each function it contains, so the port
   turns into real source code as decompilation goes on.

This repository contains **no game data**. You need your own copy of the game.

## Status

- [x] Disc extraction tool
- [x] Initial split of the main executable (798 functions, all still assembly)
- [x] Matching rebuild of the main executable (all assembly)
- [x] Identify PsyQ library functions (PsyQ 3.7, 978 names from signatures)
- [x] Split and rebuild all 14 code overlays (3428 functions), all matching
- [x] C toolchain: GCC 2.7.2 + maspsx (ASPSX 2.56), `-O2 -G0`
- [x] Single-player game code in C: main program and all 14 overlays (most of it written to
      work, not to match byte for byte; the newest parts are not play-tested yet)
- [ ] Still assembly: sound and music, the movie player, two-player mode, and the PsyQ libraries
- [x] Native port: boots, title screen, menus with keyboard, demo race and competition events play
- [x] Native port: intro movie (CD streaming + MDEC)
- [x] Native port: memory card saves (`saves/card1.mcd`, standard 128 KB card image)
- [ ] Native port: sound and 2-player (deferred)

## Native port (Windows)

Needs the matching build's ELFs (`make`, see Setup) and a clang that targets Windows
(llvm-mingw). Build with `sh port/build.sh`, then run `build/port/cb2.exe`.
It needs only your own disc image of the US version (`.cue`, or the raw `.bin` of track 1): it takes
the one in `original_rom/`, or asks for it once and keeps the answer in `cb2.ini`. You can also drop
the image on the exe. There is no waiting
for the disc; `skip_loading=false` in `cb2.ini` brings back the PS1's loading times.
`skip_intro=true` and `skip_uep_systems=true` leave out the opening video and the UEP Systems logo.

Keys: arrows = d-pad, Z = cross, X = circle, A = square, S = triangle,
Enter = Start (also skips the intro movie), Space = Select, Q/W = L1/R1, 1/2 = L2/R2, Esc = quit.
Game controllers work too (d-pad or left stick; PS4/PS5 pads as labelled, Xbox pads with A = cross).
Keyboard and controller work at the same time; the window title names the one pressed last.
Controllers can be plugged in while the game runs.
If the buttons of another kind of pad are mixed up, make a file `controller.txt` where you start the game:
`show 1` prints the number of each button pressed, and lines like `cross 2` set them.
A crash writes `crash_log.txt` there.

Testing options (environment variables): `CB2_HEADLESS=1` (no window),
`CB2_FRAMES=n` (stop after n frames), `CB2_SHOT=n,n` (screenshots),
`CB2_INPUT=frame:button,...` (scripted presses), `CB2_POKE=frame:addr=value,...` (hex, writes to PS1 memory), `CB2_PROBE=x,y,frame` (log what draws
a pixel), `CB2_VRAM=file` (dump VRAM at the end), `CB2_VERBOSE=1..3`, `CB2_FASTCD=n`,
`CB2_COUNT=addr,...` (count calls), `CB2_CARD=file` (another memory card image).

## Setup

Requirements: WSL Ubuntu (or Linux), `binutils-mips-linux-gnu`, `make`, Python 3.

1. Put your disc image in `original_rom/` (the BIN/CUE set; Track 01 is the data track).
2. Extract the disc:
   ```
   python3 tools/extract_disc.py "original_rom/Cool Boarders 2 (Track 01).bin" disc
   ```
   `disc/SCUS_943.58` must have SHA1 `0f49672190fead08b59abdcb0122a83864fefe32`.
3. Get the PsyQ signatures (only needed to regenerate `symbols_psyq.txt`):
   ```
   git clone --depth 1 https://github.com/lab313ru/psx_psyq_signatures.git third_party/psx_psyq_signatures
   python3 tools/match_psyq_sigs.py match disc/SCUS_943.58 --version 370 --out symbols_psyq.txt
   ```
4. Get the C toolchain (git-ignored, into `third_party/`):
   ```
   gh release download 0.17 -R decompals/old-gcc -p gcc-2.7.2-psx.tar.gz -D third_party
   mkdir -p third_party/gcc-2.7.2-psx && tar -xzf third_party/gcc-2.7.2-psx.tar.gz -C third_party/gcc-2.7.2-psx
   git clone --depth 1 https://github.com/mkst/maspsx.git third_party/maspsx
   ```
   and the host preprocessor: `sudo apt install cpp`.
5. Install splat (inside Linux/WSL) and split:
   ```
   python3 -m venv ~/.venvs/cb2
   ~/.venvs/cb2/bin/pip install -r requirements.txt
   make split PYTHON=~/.venvs/cb2/bin/python
   ```
6. Build and verify (prints `OK` for the main exe and each overlay when they match):
   ```
   make PYTHON=~/.venvs/cb2/bin/python
   ```

## Decompiling a function

Inside WSL, from the repo root (tools need `third_party/m2c` and `third_party/asm-differ`):

1. `sh tools/m2c.sh func_XXXXXXXX`: first-draft C from the function's assembly
   (an overlay function: `OVL=init sh tools/m2c.sh func_XXXXXXXX`).
2. Replace its `INCLUDE_ASM(...)` line in `src/game.c` (or `src/ovl/<name>.c`)
   with the cleaned-up C.
3. `make`, then `python3 tools/check_funcs.py` (or `python3 tools/check_funcs.py ovl/init`)
   lists any function that doesn't match; `python3 tools/diff_func.py [--ovl init] NAME`
   compares one function even when later code has moved.
4. `~/.venvs/cb2/bin/python third_party/asm-differ/diff.py --format plain func_XXXXXXXX`
   shows original vs ours side by side.

## Project log

What is different from the original game: [DIFF.md](DIFF.md). The steps up to 219 are described in
[docs/WORKLOG.md](docs/WORKLOG.md); later ones are in the git history.

## Third-party code

- `port/libgte_atan.h`: arc tangent table from [PsyCross](https://github.com/OpenDriver2/PsyCross)
  (MIT licence, copyright 2020 REDRIVER2 Project; the notice is in the file).

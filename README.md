# Cool Boarders 2 decompilation

A work-in-progress decompilation of **Cool Boarders 2** (PlayStation, 1997, UEP Systems),
US release **SCUS-94358**. The goals:

1. A **matching** decompilation: C source that compiles to the original executable
   byte for byte.
2. A **native PC port** (Windows): every MIPS function is statically recompiled to C
   and runs on a small PC runtime (software GPU, GTE, movies and data from your disc image).
   The hand-decompiled C in `src/` is compiled into the PC build directly and
   replaces the recompiled version of each function it contains, so the port
   turns into real source code as decompilation goes on.

This repository contains **no game data**. You need your own copy of the game.

## What the PC version has

- ✅ Runs on Windows from your own disc image (`.cue` or `.bin`), no emulator needed
- ✅ Single player: free ride, competitions, Big Air, Halfpipe, Board Park
- ✅ Effects, voices, music and movies with sound
- ✅ Keyboard, PS4/PS5, Xbox and other Windows controllers, also plugged in while playing
- ✅ Left stick works as the d-pad
- ✅ Saves in `saves/card1.mcd`, a memory card file that emulators can read
- ✅ Window of any size
- ✅ Optional: no loading times
- ✅ Optional: skip the Sony screen, the UEP Systems logo and the intro video
- ❌ Two-player mode (not yet)

Keyboard: arrows = d-pad, Z = cross, X = circle, A = square, S = triangle, Enter = Start,
Space = Select, Q/W = L1/R1, 1/2 = L2/R2, Esc = quit. If a controller's buttons are mixed up,
change their numbers in `controller.txt`.

## Status

- [x] Disc extraction tool
- [x] Initial split of the main executable (798 functions, all still assembly)
- [x] Matching rebuild of the main executable (all assembly)
- [x] Identify PsyQ library functions (PsyQ 3.7, 978 names from signatures)
- [x] Split and rebuild all 14 code overlays (3428 functions), all matching
- [x] C toolchain: GCC 2.7.2 + maspsx (ASPSX 2.56), `-O2 -G0`
- [x] Single-player game code in C: main program and all 14 overlays (most of it written to
      work, not to match byte for byte; the newest parts are not play-tested yet)
- [ ] Still assembly: two-player mode, and the parts of the PsyQ libraries that only it or debugging uses
- [x] Native port: boots, title screen, menus with keyboard, demo race and competition events play
- [x] Native port: movies, read and decoded by the PC
- [x] Native port: memory card saves (`saves/card1.mcd`, standard 128 KB card image)
- [x] Native port: sound effects, voices, music (from the disc image's audio tracks) and movie sound
- [ ] Native port: 2-player (deferred)

## Settings (`cb2.ini`)

`cb2.ini` is a text file in the game's folder: the one with `original_rom/` or `saves/`, otherwise the
one with the exe. The game makes it at the first start and adds settings that are missing. Change it
with a text editor and restart the game.

| Setting | Values | Default | What it does |
|---|---|---|---|
| `disc` | path of a `.cue` or `.bin` file | not set | Your disc image (US version). Not needed if it is in `original_rom/`; otherwise the game asks for it once and writes it here |
| `skip_loading` | `true` / `false` | `false` | `true`: no waiting for the disc. `false`: the loading screens stay about as long as on a PS1, so you can read the tricks on them |
| `skip_intro` | `true` / `false` | `false` | `true`: no snowboard video before the title screen |
| `skip_uep_systems` | `true` / `false` | `false` | `true`: no UEP Systems logo at the start |
| `skip_sony_presents` | `true` / `false` | `false` | `true`: no "Sony Computer Entertainment America Presents" screen at the start |

## Development

Building and running the native port, setup and decompiling: [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).
The plan for the port: [docs/PORT_PLAN.md](docs/PORT_PLAN.md).

## Project log

The steps up to 219 are described in [docs/WORKLOG.md](docs/WORKLOG.md); later ones are in the
git history.

## Third-party code

- `port/libgte_atan.h`: arc tangent table from [PsyCross](https://github.com/OpenDriver2/PsyCross)
  (MIT licence, copyright 2020 REDRIVER2 Project; the notice is in the file).

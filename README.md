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

## What this Cool Boarders 2 version has

- ✅ Runs on Windows from your own disc image (`.cue` or `.bin`), no emulator needed
- ✅ Single player is 100% playable
- ✅ Effects, voices, music and movies with sound
- ✅ Keyboard, PS4/PS5, Xbox and other Windows controllers, also plugged in while
  playing; the left stick works as the d-pad
- ✅ Saves in `saves/card1.mcd`, a memory card file that emulators can read
- ✅ Window of any size, or full screen (F11)
- ✅ Sharper picture: drawn by the graphics card at the window's resolution; the PS1 look is one key away (F5)
- ✅ Widescreen in races (F8); menus and movies stay 4:3
- ✅ Smooth textures (F6), and scanlines or an old television as screen effects (F7)
- ✅ All single-player game code is C
- ✅ The PS1's graphics, 3D maths, disc, video, controller and sound libraries are replaced with PC code
- ✅ Custom settings, such as no loading times ([read below](#custom-settings-cb2ini))

---

- ❌ **1.** Real names for functions, variables and files, so that the code is readable (done: sound, menus, riders, tricks, courses, saves,
  start screens, ending and their variables; left: the two-player mode and the board editor)
- ❌ **2.** Independent of the PS1's memory layout, as a 64-bit program (done: no converted PS1 code outside two-player
  mode, no PS1 system or hardware emulation behind the library functions, variables have their own storage in the
  PC program, the game's data are proper C structures, and the 64-bit program can be built next to the 32-bit one;
  left: playing through the 64-bit program, the two-player mode, then dropping the 32-bit one)
- ❌ **3.** Built with the latest GCC, with full optimization and all warnings on (done: the 64-bit program, with no
  warnings left in the single-player code; left: playing it, then the two-player mode and the board editor)
- ❌ **4.** Better graphics with OpenGL or Direct3D: higher resolution, widescreen, texture filtering,
  shaders; the PS1 look stays as an option (done;
  left: playing it)
- ❌ **5.** 60 fps
- ❌ **6.** Extra clothes for some riders, without the cheat code
- ❌ **7.** All NPCs playable
- ❌ **8.** Music from your own MP3 files
- ❌ **9.** Board editor as a program of its own, with picture import and export to the game
- ❌ **10.** More boards and board types
- ❌ **11.** New tricks
- ❌ **12.** More NPCs and players
- ❌ **13.** Two-player mode (not yet)
- ❌ **14.** Course builder (maybe)

### Keyboard

Arrows = d-pad, Z = cross, X = circle, A = square, S = triangle, Enter = Start,
Space = Select, Q/W = L1/R1, 1/2 = L2/R2, Esc = quit.
F5 = modern or PS1 graphics, F6 = smooth textures, F7 = screen effect, F8 = widescreen, F11 = full screen. If a controller's buttons are mixed up,
change their numbers in `controller.txt`.

### Custom settings (`cb2.ini`)

`cb2.ini` is a text file in the game's folder: the one with `original_rom/` or `saves/`, otherwise the
one with the exe. The game makes it at the first start and adds settings that are missing. Change it
with a text editor and restart the game.

| Setting | Values | Default | What it does |
|---|---|---|---|
| `disc` | path of a `.cue` or `.bin` file | not set | Your disc image (US version). Not needed if it is in `original_rom/`; otherwise the game asks for it once and writes it here |
| `graphics` | `modern` / `ps1` | `modern` | `modern`: drawn by the graphics card (Direct3D 11) in high resolution. `ps1`: 320x240 pixels, as on a PS1. F5 changes it while playing |
| `resolution` | `auto` / `1` to `12` | `auto` | For `modern`: how many times finer than on a PS1. `auto` follows the window's size |
| `smooth_textures` | `true` / `false` | `true` | For `modern`: `false` shows the textures' pixels. F6 changes it |
| `screen_effect` | `none` / `scanlines` / `crt` | `none` | `scanlines`: dark lines as on an old television; `crt`: also its bent glass and coloured dots. F7 changes it |
| `widescreen` | `true` / `false` | `true` | For `modern`: in a window wider than 4:3 (or full screen), races show more of the course on the left and right, up to 16:9. F8 changes it |
| `fullscreen` | `true` / `false` | `false` | F11 changes it |
| `skip_loading` | `true` / `false` | `false` | `true`: no waiting for the disc. `false`: the loading screens stay about as long as on a PS1, so you can read the tricks on them |
| `skip_intro` | `true` / `false` | `false` | `true`: no snowboard video before the title screen |
| `skip_uep_systems` | `true` / `false` | `false` | `true`: no UEP Systems logo at the start |
| `skip_sony_presents` | `true` / `false` | `false` | `true`: no "Sony Computer Entertainment America Presents" screen at the start |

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

## Development

Building and running the native port, setup and decompiling: [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).
The steps up to 219 are described in [docs/WORKLOG.md](docs/WORKLOG.md); later ones are in the
git history.

## Third-party code

- `port/libgte_atan.h`: arc tangent table from [PsyCross](https://github.com/OpenDriver2/PsyCross)
  (MIT licence, copyright 2020 REDRIVER2 Project; the notice is in the file).

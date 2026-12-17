# Development

How to build the PC game, where things are, how to test, and how to decompile and name functions.
Run every command from the repository's main folder.

**Contents**

1. [Quick start](#quick-start)
2. [Make commands](#make-commands)
3. [Where things are](#where-things-are)
4. [How the port works](#how-the-port-works)
5. [Rules for the code](#rules-for-the-code)
6. [Tests](#tests)
7. [HD pictures](#hd-pictures)
8. [Making a release](#making-a-release)
9. [Setup for the decompilation](#setup-for-the-decompilation) (PS1 files, only if you decompile)
10. [Decompiling a function](#decompiling-a-function)
11. [Giving things real names](#giving-things-real-names)
12. [Name guide](#name-guide)

## Quick start

You need Windows, [Git](https://git-scm.com/download/win) (for its shell) and `make` (`choco install make`). In PowerShell
or Git Bash:

```
make setup
make
```

- `make setup` gets the compiler, once (see [The compiler](#the-compiler)).
- `make` builds the game and the workshop and puts `cb2.exe` and `cb2workshop.exe` into the main folder.

No Linux, no PS1 tools and no disc are needed to build. To **play**, the game needs your own disc image of the US
version (`.cue` with `.bin` files of 2352 bytes a sector):

- `port/discs.c` finds the discs of all three versions by the program on them: anywhere in `original_rom/`, or beside
  the game and in the folders there.
- Without one, `port/first_start.c` asks for it. You can also drop the image on the exe; that one is kept in `cb2.ini`.
- The settings in `cb2.ini` are explained in the workshop's Settings tab.

Without `make`, the same is done by `sh tools/port/get_gcc.sh`, `sh port/build.sh` and `sh editor/build.sh`; the
programs are then in `build/`.

## Make commands

`make help` lists them. None of them touches your discs, saves, boards, settings or playlist.

| Command | What it does |
| --- | --- |
| `make setup` | Get the compiler (once, 112 MB) |
| `make` | Build the game and the workshop |
| `make game` / `make workshop` | Only `cb2.exe` / only `cb2workshop.exe` |
| `make test` | Test without playing (needs the discs in `original_rom/`) |
| `make release` | A zip for players, in `release/` |
| `make clean` | Delete what was built |
| `make ps1` | Build the PS1 files and compare them with the disc (WSL) |
| `make check` | Everything: both compilers, the PS1 files, all tests |
| `make distclean` | `make clean`, plus the PS1 build and the split assembly |

## Where things are

| Folder | What is in it |
| --- | --- |
| `src/` | The game, decompiled to C. `src/game.c` and `src/game/` the main program, `src/ovl/` the overlays, `src/ovl/shared/` the race code (one file per function) |
| `include/` | Headers shared by the PS1 and PC builds (`common.h`) |
| `port/` | The PC side: Windows, graphics, sound, discs, and the new features |
| `port/generated/` | Generated C: function addresses and variable sizes ([below](#the-generated-code)) |
| `editor/` | The workshop (`cb2workshop.exe`): boards, clothes, settings, controls, guide |
| `tools/` | Build scripts, the recompiler (`tools/recomp/`), tests (`tools/port/`), the HD picture tool (`tools/hd/`), decompilation helpers |
| `asm/`, `assets/`, `build/` | Made by the build and by splat; not in git |
| `original_rom/`, `disc/` | Your disc images and their files; never in git |
| `textures/` | HD pictures made from your discs ([below](#hd-pictures)); never in git |

The main files of `port/`:

| File | What it does |
| --- | --- |
| `platform.c` | Window, keyboard, frame timing, test options |
| `gpu.c` | The PS1's GPU in software (always runs) |
| `video.c`, `video_shaders.h` | The same primitives drawn by Direct3D 11 in high resolution |
| `hd_pictures.c` | HD versions of the game's pictures from the folder `textures` |
| `sound.c`, `music.c` | Voices, CD music and movie sound; the player's playlist |
| `discs.c`, `disc.c`, `cdrom.c` | Finding the discs and reading them |
| `settings.c` | `cb2.ini`, shared with the workshop |
| `state.c` | Save and load state of a paused race |
| `own_boards.c`, `board_file.h` | The player's boards |
| `clothes.c`, `own_clothes.c` | The player's clothes: their files and painting; putting them on the riders |
| `rivals.c`, `rival_*.h` | Jicchi, Nick, Kelly, Boss, Gray and Snowman as riders to choose |
| `killing_session.c` | The Japanese and European discs |
| `units.c` | Feet or metres |
| `suits.c` | The extra suits of Cindy and Irin |
| `new_grabs*.c` | The new tricks |

## How the port works

Static recompilation, with hand-written C replacing it over time:

1. **Recompiler** (`tools/recomp/`) turns every MIPS function of the game (main program and overlays) into plain C.
   That C is ugly and register-based (`r.a0 = r.s1 + 0x10;`), but a PC compiler builds it. Delay slots, overlays,
   jump tables and GTE instructions are handled.
2. **Runtime** (`port/`) is the PS1 hardware the game talks to, written for the PC:
   - **Memory:** 2 MB of RAM at the PS1's addresses, for what the game loads and allocates, and the scratchpad. The
     game's variables are not in it: the main program and every overlay have a block of their own
     (`tools/port/gen_vars.py`), filled from the disc when they start (`port/vars.c`).
   - **GTE** (3D maths) and **GPU** (polygons, sprites): in software; `video.c` draws the same with Direct3D.
   - **Disc:** files, music and movies are read straight from the disc image.
   - **Controllers, window, sound output:** Windows functions. Sound is mixed in `port/sound.c`.
   - **Library functions** listed in `port/native.txt` (`LoadImage`, `DrawOTag`, `CdRead`, `VSync`, `strlen`, ...):
     ordinary C functions that use the pieces above.
   - **Other discs:** Killing Session's sectors come after those of the game's disc, and `ks_name` says which files
     are read from it. Its graffiti menu pictures are not used: their main menu has no room for the competition's
     two rows. The European disc gives its songs (the game's tunes 26 to 40) and its title screen. Both are in `port/killing_session.c`.
3. **Swap-in:** every function in `src/`, including those inside `#ifdef NON_MATCHING`, replaces its recompiled
   version. All of the game is C now, so no converted PS1 code is in the program; the recompiler still makes the
   tables of the functions. The PS1's board editor (`src/ovl/bdedit.c`) is only in the PS1 build: `editor/` replaces it.

The program is 64-bit, but it keeps all the game's memory below 4 GB, because files, some of the game's data and the
GPU's lists hold addresses in 4 bytes. Variables with pointers in them are larger than on the PS1 and get places of
their own (`tools/port/ptrvars.py`, `gen_vars.py`, `port/vars.c`), so give arrays of pointers their length in the C
declaration.

### The generated code

`port/generated/` holds the addresses of the PS1's functions and the sizes of its variables, no game data. You can
change code without making it again, but **not** after you add or rename a function or a variable in `src/`, or change a
structure with pointers. Then:

1. Do the [Setup for the decompilation](#setup-for-the-decompilation) once.
2. Run `make ps1`, then `make`. With the PS1 files (`build/*.elf`), Python and a clang for Windows (llvm-mingw,
   `CLANG=path`) there, the build makes these files again.
3. Commit them with your change.

### The compiler

`make setup` downloads the [WinLibs](https://winlibs.com/) GCC 16 build (112 MB, checked with its SHA256) and unpacks it
to `~/.local/share/winlibs-gcc-16.2.0` (about 1 GB; set `CB2_GCC_DIR` for another place). It is not in this repository
because GitHub takes no files over 100 MB. Nothing is installed in Windows: to remove it, delete the folder.
`sh port/build.sh clang` builds with clang instead (`build/portclang/`), to see whether a problem comes from the compiler.

## Rules for the code

- GCC builds with `-O3 -Wall -Wextra` and prints **no warnings**; keep it so. Only generated files are compiled with
  warnings off.
- `AROUND(p)` (`include/common.h`) is for code that reaches an array from its last element, or the variable before it:
  a modern compiler assumes nothing is there. Two names for the same memory are just as dangerous, so there are none.
- "function called through a non-compatible type" means GCC turns that call into a crash.
- The PS1 has memory at address 0, so the original sometimes goes on with a NULL pointer; the PC version must check.
- **A new setting** goes in the table in `port/settings.c` and gets its text in `editor/settings_page.c`.
- **Save states** (`port/state.c`) hold the PS1's memory and the game's variables when the race began and at the pause;
  loading starts the race again and puts back the second. A state has no code addresses, so it survives new builds,
  but not changes to the game's variables or to structures in memory (`src/`, `include/`): then old states are
  refused, or raise `STATE_VERSION` if the sizes stay the same. A new variable of `Race_Loop` that lives longer than
  one picture goes into its list of `STATE_VAR`; a choice that `port/` remembers about the player goes into
  `state_start`.
- **Rivals:** `port/rivals.c` makes Jicchi, Nick and Kelly from the competition's files. The game has each of them as
  one of its first riders, with `port_rival(player)` for the look, name and abilities. `port/rival_clothes.h` paints
  their new clothes; `port/rival_guests.h` does the same for Boss, Gray and Snowman in the competition.
- **Workshop:** `editor/editor.h` says what is where. It shares `port/settings.c` (cb2.ini), `port/music.c` and
  `port/clothes.c` with the game. A board's file format is in `port/board_file.h`.

## Tests

`make test` runs the tests; `make check` runs them with everything else. Each can also run alone, after
`sh port/build.sh`. They need no window and no player, and most print `0 wrong`.

| Command | What it tests |
| --- | --- |
| `sh tools/port/videotest.sh` | Direct3D (`video.c`) against the software GPU (`gpu.c`): they must agree at the PS1's size. Sample pictures in `build/videotest/` |
| `sh tools/port/soundtest.sh` | The mixed music against the disc's, and how often the sound card runs out of data |
| `sh tools/port/musictest.sh FILES...` | Plays music files through the playlist's code |
| `sh tools/port/disctest.sh` | Finding the discs: other names, other places, one big `.bin` |
| `sh tools/port/kstest.sh` | What is taken from the other discs |
| `sh tools/port/boardtest.sh [PICTURE]` | The workshop; pictures of its window in `build/boardtest/` |
| `sh tools/port/statetest.sh` | Every kind of race: save, then load with a second program whose code is at other places |
| `sh tools/port/rivaltest.sh` | The rivals as riders to choose |
| `sh tools/port/vartest.sh` | The game's variables in the PC program |
| `sh tools/port/windowtest.sh` | Minimizing the game's window again and again |
| `sh tools/port/gtetest.sh 20000` | The library functions against the PS1's, with random input; `... 20000 ps1` also those that take pointers |

### Test options

Environment variables for running the game in tests:

| Variable | What it does |
| --- | --- |
| `CB2_HEADLESS=1` | No window, no sound, no waiting |
| `CB2_MODERN=1` | With `CB2_HEADLESS`: draw with Direct3D in a hidden window (`CB2_WIDE=1`: 1280 x 720) |
| `CB2_FRAMES=n` | Stop after n frames |
| `CB2_SHOT=n,n` | Screenshots at those frames, in `build/port/` |
| `CB2_INPUT=frame:button,...` | Scripted presses (`frame-frame:button` holds it) |
| `CB2_POKE=frame:addr=value,...` | Write to PS1 memory (hex) |
| `CB2_PROBE=x,y,frame` | Log what draws that pixel |
| `CB2_VRAM=file` | Dump VRAM at the end |
| `CB2_WAV=file` | Record the sound (with `CB2_HEADLESS`) |
| `CB2_COUNT=addr,...` | Count calls |
| `CB2_CARD=file` | Another memory card image |
| `CB2_STATE=file` | Another save state file |
| `CB2_VERBOSE=1..3`, `CB2_FASTCD=n` | More log; faster disc |

### Controllers

The keys are in the [README](../README.md#keyboard). Keyboard and controllers work at the same time and can be plugged in
while the game runs; the window title names the one pressed last. With two players each has their own
(`share_controllers` in `port/platform.c`); with one controller player 1 has the keyboard. Programs that show one
controller as two (a PS4 pad also as an Xbox pad) confuse this: close them. If the buttons of another kind of pad are
mixed up, make a file `controller.txt` where you start the game: `show 1` prints the number of each button pressed, and
lines like `cross 2` set them. A crash writes `crash_log.txt` there.

## HD pictures

The game draws finer versions of its pictures when they are in `textures/` next to it (setting `high_quality`, on by
default). They are made from the player's own discs by an AI, [Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN), so
they are game data: **never commit them or put them into a release**. Only the tool that makes them is in the repository.

```
pip install -r tools/hd/requirements.txt
python tools/hd/make_hd.py [menus] [riders] [rivals] [courses] [dump]
```

Without a part it makes all of them. A picture that is there already is not made again, so it can be stopped and run
again, and a hand-made picture with the same name wins. The two AI models (85 MB) go into `build/hd/models` the first
time; the disc's files are extracted into `build/hd/<version>/disc/`.

| File | What it does |
| --- | --- |
| `make_hd.py` | The command: finds the discs, skips what is there, runs the parts |
| `ai.py` | The AI: `anime` model for words, menus and riders, `photo` model for courses and photos |
| `psx.py` | Discs, VRAM, FBD sheets, TIM pictures, models, and the fingerprints the game uses |
| `menus.py` | The main menu (`MODE_SEL.FBD`, also the Japanese one) and the race panel (`EFCT_FR.FBD`) → `textures/ai` |
| `riders.py` | The riders in a race, in the menus, the guests and the podium → `ai riders`, `ai menu riders` |
| `rivals.py`, `rival_sheets.c` | The rivals' clothes, put together by the game's own code (`port/rivals.c`) → `ai rivals` |
| `courses.py` | Every course sheet, cut into the pieces the courses use → `ai courses` |
| `dump.py` | The pictures the game saved in `textures/dump` → `ai dump` |

How the game finds them (`port/hd_pictures.c`, `port/video.c`):

- **Names:** each PNG's name begins with a 16-digit fingerprint (`picture_key` in `video.c`: FNV-1a 64 of the size, the
  depth and the colours as drawn). The rest of the name is free. A course piece adds `@page_clut_u0_v0_u1_v1` (hex),
  where it sits on its sheet, so the whole piece is drawn even when a polygon uses only part of it.
- **Riders and clothes** have their own fingerprint, of the points and the palette in VRAM (`port/own_clothes.c`).
- **Anything else:** turn on `save_pictures` (the workshop's **Save the game's pictures**) and play. Each new picture the
  game draws goes into `textures/dump` once, named by its fingerprint; `make_hd.py dump` makes the AI versions. A
  picture the game builds while running (not from a disc file) can only be found this way.
- A course's pieces are read while it loads, not when they first come into view, so the race does not stutter.

## Making a release

Close both programs, then:

```
make publish V=1.1.0
```

It checks that everything is committed and on main, writes the number into `VERSION`, builds both programs and the zip
(`make release`), runs `make test`, writes the release notes (the commits since the last release and the list of
features in the README), then commits "Version 1.1.0", tags it `v1.1.0`, pushes both and makes the release on GitHub
with the zip. `make publish V=1.1.0 DRY=1` stops before the commit: the zip and the notes are in `release/` to look at.
It needs `gh` logged in (`gh auth login`, once).

The number goes into both programs (Properties, Details), the read-me and the file names. The zip has the two programs
and empty folders for the discs. **Never put disc images or anything made from the game's files into it**: they are
not ours to give away.

## Setup for the decompilation

Only for work on the PS1 files; the PC game does not need it. Requirements: WSL Ubuntu (or Linux),
`binutils-mips-linux-gnu`, `make`, Python 3.

1. Put your disc image in `original_rom/usa/` (the BIN/CUE set; Track 01 is the data track).
2. Extract the disc:
   ```
   python3 tools/extract_disc.py "original_rom/usa/Cool Boarders 2 (Track 01).bin" disc
   ```
   `disc/SCUS_943.58` must have SHA1 `0f49672190fead08b59abdcb0122a83864fefe32`.
3. Get the C toolchain (into `third_party/`, not in git):
   ```
   gh release download 0.17 -R decompals/old-gcc -p gcc-2.7.2-psx.tar.gz -D third_party
   mkdir -p third_party/gcc-2.7.2-psx && tar -xzf third_party/gcc-2.7.2-psx.tar.gz -C third_party/gcc-2.7.2-psx
   git clone --depth 1 https://github.com/mkst/maspsx.git third_party/maspsx
   sudo apt install cpp
   ```
4. Install splat (inside Linux/WSL) and split:
   ```
   python3 -m venv ~/.venvs/cb2
   ~/.venvs/cb2/bin/pip install -r requirements.txt
   make -f ps1.mk split
   ```
5. Build and verify. It prints `OK` for the main program and each overlay when they match (in Windows: `make ps1`):
   ```
   make -f ps1.mk
   ```
6. Only to make `symbols_psyq.txt` again, get the PsyQ signatures:
   ```
   git clone --depth 1 https://github.com/lab313ru/psx_psyq_signatures.git third_party/psx_psyq_signatures
   python3 tools/match_psyq_sigs.py match disc/SCUS_943.58 --version 370 --out symbols_psyq.txt
   ```

## Decompiling a function

Inside WSL, from the repository's folder (the tools need `third_party/m2c` and `third_party/asm-differ`):

1. `sh tools/m2c.sh func_XXXXXXXX` makes a first draft in C from the function's assembly
   (for an overlay: `OVL=init sh tools/m2c.sh func_XXXXXXXX`).
2. Replace its `INCLUDE_ASM(...)` line in `src/game.c` (or `src/ovl/<name>.c`) with the cleaned-up C.
3. `make -f ps1.mk`, then `python3 tools/check_funcs.py` (or `python3 tools/check_funcs.py ovl/init`) lists every
   function that does not match. `python3 tools/diff_func.py [--ovl init] NAME` compares one function even when later
   code has moved.
4. `~/.venvs/cb2/bin/python third_party/asm-differ/diff.py --format plain func_XXXXXXXX` shows the original and ours side
   by side.

A function that works but does not match yet goes inside `#ifdef NON_MATCHING`; the PC build uses it all the same.

## Giving things real names

Names like `func_80015E18` or `D_80057FBA` are addresses. To rename:

1. Write lines `OLD NEW` into a file and run `python3 tools/rename.py names.txt`. It changes the C code, the symbol
   lists and the assembly at once.
2. Run `make ps1` before `make`, because the PC build takes the addresses from the matching build.

Overlays are loaded over each other, so the same address is something else in each of them: a line `OLD NEW OVERLAY`
(for example `func_8005B6C8 RaceMenu_Input main_sel`) renames it in that overlay only.

Functions are named `Topic_Action`, variables `g_Name`. If it is not clear what something does, it keeps its address
name. A number or `2` at the end of a name means the same thing for another overlay.

## Name guide

Where to look for what, by name prefix.

**Main program**

| Where | What |
| --- | --- |
| `src/game/state.c` | What comes next: menus, race, ending |
| `src/game/sound.c` | Sound |
| `src/game/race_files.c` | Loading the files of a race |
| `src/game/files.c` | CD files, pictures and the heap |
| `src/game/saves.c` | The save file and what is where in it: `Card_` (memory card), `Save_` (settings and records), `AutoSave_`, `ChampSave_` (a championship; partly in `src/ovl/sbc2.c`), `GhostSave_`, `BoardSave_` |
| `src/game/pads.c`, `link.c` | Controllers; link cable |

**Overlays**

| Where | What |
| --- | --- |
| `src/ovl/init.c` | Runs once at the start: a new game's settings and records (`Setup_SetDefaults`), the memory card warning, the logos (`Logos_Show`) |
| `src/ovl/mode_sel.c` | Title, main menu, options, records |
| `src/ovl/main_sel.c` | Rider, course, board and music before a race |
| `src/ovl/ending.c` | End of the competition: awards (`End_`, `EndScene_`, `EndRider_`), the scrolling list of points (`EndList_`), what has been won (`End_ShowPrize`) |
| `src/ovl/shared/` | The race, one file per function |

**Race code** (`src/ovl/shared/`)

| Prefix | What |
| --- | --- |
| `Race_`, `Rider_`, `Camera_` | The race, the riders, the camera |
| `Ground_`, `Wall_`, `Rail_` | What the riders touch |
| `Figure_` | Moving models |
| `Computer_` | Computer riders |
| `RunRecord_` | Ghosts and replays |
| `Trick_`, `ShTrick` | Tricks and points; one jump with its points is a `ShTrick` |
| `Hud_`, `Text_`, `Font_` | What is drawn over the race |
| `Run_`, `AfterRun_`, `MatchPanel_` | The menus after a run |
| `Judges_`, `Contest_`, `Park_`, `Champ_` | Half pipe, big air, board park, championship |
| `TrickPanel_`, `Combo_` | Practice |
| `Course_` | A course: loading, pieces, mirroring, drawing |
| `Scenery_`, `Waterfall_`, `Flyer_`, `Sky_`, `Snowfall_` | Moving pictures, waterfalls, the object that flies past, sky, snowfall |
| `TrackCamera_` | The cameras beside the course |
| `NearModel_` | Models that reach past the edges of the view |

A rider's data is laid out a little differently in some overlays, so many of these functions exist twice:
`Rider_Grind2` is `Rider_Grind` for the other layouts. `src/ovl/rider.h` names the places in that data (`RIDER_SPEED`,
`RIDER_FALL`, ...) and in a `ShTrick` (`TRICK_SPIN`, ..., named after the game's own debug display). They are right for
every layout, so use them instead of numbers.

**Library variables:** `g_Gs...` belong to the graphics library (screen settings, the camera's matrix, a model's options),
`g_Mdec...` to its movie decoder. Nine variables in the race and menu code keep their address names: they are only set
and never used.

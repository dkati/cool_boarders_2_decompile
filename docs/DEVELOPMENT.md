# Development

Building and running the native port, setting up the tools, and decompiling a function.
Run all commands from the repository's main folder.

## Native port (Windows)

You need Windows, [Git](https://git-scm.com/download/win) (for its shell) and `make` (`choco install make`). Then, in the
repository's folder, in PowerShell or Git Bash:

```
make setup
make
```

`make setup` gets the compiler, once. `make` builds the game and the workshop and puts `cb2.exe` and `cb2workshop.exe` into the
main folder. No Linux, no PS1 tools and no disc are needed for that. `make help` lists the rest: `make release` makes a clean folder
and a zip for players, `make clean` deletes what was built, `make test` runs the tests. None of them touches your discs, saves, boards or settings.
Without `make`, the same is done by `sh tools/port/get_gcc.sh`, `sh port/build.sh` and `sh editor/build.sh`; the programs are then in `build/`.

To play, the game needs only your own disc image of the US version (`.cue` with `.bin` files of 2352 bytes a sector). `port/discs.c`
finds the discs of all three versions by the program on them: anywhere in `original_rom/`, or beside the game and in the folders there. Without one,
`port/first_start.c` asks for it. You can also drop the image on the exe; that one is kept in `cb2.ini`. The settings in `cb2.ini` are explained in the workshop's Settings tab.

### Making a release

1. Change the number in the file `VERSION`.
2. Run `make release`.
3. Upload `release/cool_boarders_2_v….zip` to a new release on GitHub.

The number goes into both programs (Properties, Details), the read-me and the names. The zip has the two programs and empty
folders for the discs. Never put disc images into it: they are not ours to give away.

### The generated code

Part of the program is generated C, in `port/generated/`: the addresses of the PS1's functions and the sizes of its variables, no
game data. You can change code without making it again, but not after adding or renaming a function or a variable
in `src/`, or changing a structure with pointers. Then do the Setup below once and run `make ps1`, then `make`: with the PS1
files (`build/*.elf`), Python and a clang for Windows (llvm-mingw, `CLANG=path`) there, the build makes these files
again. Commit them with your change. `make check` runs everything there is.

The program is 64-bit, but it keeps all the game's memory below
4 GB, because files, some of the game's data and the GPU's lists hold addresses in 4 bytes. Variables with pointers
in them are larger than on the PS1 and get places of their own (`tools/port/ptrvars.py`, `gen_vars.py`,
`port/vars.c`), so give arrays of pointers their length in the C declaration.

`make setup` downloads the [WinLibs](https://winlibs.com/) build (112 MB, checked with its SHA256) and unpacks it to
`~/.local/share/winlibs-gcc-16.2.0` (about 1 GB; `CB2_GCC_DIR` = another place). It is not in this repository because
GitHub takes no files over 100 MB. Nothing is installed in Windows: to remove it, delete the folder.
`sh port/build.sh clang` makes the program with clang (`build/portclang/`), to see whether a problem comes from the compiler.

GCC builds with `-O3 -Wall -Wextra` and the build prints no warnings; keep it so. Only
generated files are compiled with warnings off. Things to know when a warning or a difference appears:

- `AROUND(p)` (`include/common.h`) is for code that reaches an array from its last element, or the variable before it:
  a modern compiler takes it that nothing is there. Two names for the same memory are just as dangerous, so there are none.
- "function called through a non-compatible type" means that GCC makes a crash of that call.
- The PS1 has memory at address 0, so the original sometimes goes on with a NULL pointer; the PC version must check.
- The picture: `port/gpu.c` is the PS1's GPU in software and always runs; `port/video.c` draws the same primitives with
  Direct3D 11 in high resolution. `sh tools/port/videotest.sh` compares the two without starting the game (they must
  agree at the PS1's size) and saves sample pictures in `build/videotest/`
- `sh tools/port/soundtest.sh` compares the mixed music with the disc's and counts how often the sound card runs out of
  data (it plays silence).
- `sh tools/port/musictest.sh FILES...` plays music files through the playlist's code without the game
- `sh tools/port/disctest.sh` tests how the discs are found, with other names, in other places and as one big `.bin`
- `sh tools/port/kstest.sh` tests what is taken from the other discs without the game
- `sh editor/build.sh` builds the workshop (boards, settings with the playlist, guide: `build/editor/cb2workshop.exe`) with the same GCC. It
  shares `port/settings.c` (cb2.ini) and `port/music.c` with the game; a new setting goes in the
  table in `port/settings.c` and gets its text in `editor/settings_page.c`. `editor/editor.h` says
  what is where; the format of a board's file is in `port/board_file.h`, and `port/own_boards.c` finds them for the game.
  Clothes are the same: `port/clothes.c` has their files and paints them, for the workshop and for the game, and
  `port/own_clothes.c` finds them and puts them on the riders.
  `sh tools/port/boardtest.sh [PICTURE]` tests all of it without the game and leaves pictures of the window in
  `build/boardtest/`
- `port/state.c` saves and loads a paused race of one player. A state has the PS1's memory and the game's variables when the race's
  program began and at the pause; loading starts the race again and then puts back the second. It has no address of code,
  so it stays good when the program changes. It does not when the game's variables or the structures in memory change
  (`src/`, `include/`): then old states are refused, or raise `STATE_VERSION` if the sizes stay the same. A new variable
  of `Race_Loop` that lives longer than one picture goes into its list of `STATE_VAR`; a choice that `port/` remembers
  about the player goes into `state_start`. `sh tools/port/statetest.sh` starts every kind of race without a window,
  saves, and loads with a second program whose code is at other places
- `port/rivals.c` makes Jicchi, Nick and Kelly from the files of the competition. The game has each of them as one of its
  first riders, with `port_rival(player)` for the look, name and abilities; `port/rival_clothes.h` paints their new
  clothes; `port/rival_guests.h` does the same for Boss, Gray and Snowman in the competition;
  `sh tools/port/rivaltest.sh` tests it without the game
- `sh tools/port/gtetest.sh 20000` compares the library functions with the PS1's; `... 20000 ps1` also those that
  take something with pointers in it (a test program with pointers of 4 bytes, as on the PS1).

Keys: arrows = d-pad, Z = cross, X = circle, A = square, S = triangle,
Enter = Start (also skips the intro movie), Space = Select, Q/W = L1/R1, 1/2 = L2/R2. Alt+F4 = quit.
Game controllers work too (d-pad or left stick; PS4/PS5 pads as labelled, Xbox pads with A = cross).
Keyboard and controller work at the same time; the window title names the one pressed last.
Controllers can be plugged in while the game runs.
With two players each has his own (`share_controllers` in `port/platform.c`); with one controller player 1 has the
keyboard. Programs that show one controller as two (a PS4 pad also as an Xbox pad) confuse this: close them.
If the buttons of another kind of pad are mixed up, make a file `controller.txt` where you start the game:
`show 1` prints the number of each button pressed, and lines like `cross 2` set them.
A crash writes `crash_log.txt` there.

Testing options (environment variables): `CB2_HEADLESS=1` (no window),
`CB2_FRAMES=n` (stop after n frames), `CB2_SHOT=n,n` (screenshots),
`CB2_INPUT=frame:button,...` (scripted presses), `CB2_POKE=frame:addr=value,...` (hex, writes to PS1 memory), `CB2_PROBE=x,y,frame` (log what draws
a pixel), `CB2_VRAM=file` (dump VRAM at the end), `CB2_VERBOSE=1..3`, `CB2_FASTCD=n`,
`CB2_WAV=file` (record the sound, with `CB2_HEADLESS`), `CB2_COUNT=addr,...` (count calls), `CB2_CARD=file` (another memory card image).

### How the port works

Static recompilation, with hand-written C replacing it over time:

1. **Recompiler** (`tools/recomp/`): turns every MIPS function in the game (main exe and overlays)
   into plain C automatically. The output is ugly and register-based (`r.a0 = r.s1 + 0x10;`), but a
   PC compiler builds it. Delay slots, overlays, jump tables and GTE instructions are handled.
2. **Runtime** (`port/`): the parts of the PS1 that the game talks to, written for PC:
   - memory: 2 MB of RAM at the PS1's addresses, for what the game loads and allocates, and the
     scratchpad. The game's variables are not in it: the main program and every overlay have a block
     of their own (`tools/port/gen_vars.py`), filled from the disc when they start (`port/vars.c`)
   - GTE (3D maths) and GPU (polygons, sprites): in software
   - disc: files, music and movies are read straight from the disc image
   - controllers, window and sound output: Windows functions
   - sound: voices, CD music and movie sound, mixed in `port/sound.c`
   - the player's playlist in place of the CD music: `port/music.c`, its window is in the workshop: `editor/music_window.c`
   - the second disc, Killing Session: `port/killing_session.c`. Its sectors come after those of the game's disc, and
     `ks_name` says which files are read from it. Its menu pictures have their titles at other places: the tables for
     them are next to the game's own in `mode_sel.c` and `main_sel.c` (`port_other_menus`)
   - the European disc: its songs and its title screen, in `port/killing_session.c` too. They are the game's tunes 26 to 40
   - the units (feet or metres): `port/units.c` changes the parts of the pictures that name them
   - the library functions listed in `port/native.txt` (`LoadImage`, `DrawOTag`, `CdRead`, `VSync`,
     `strlen`, ...): ordinary C functions that use the pieces above
3. **Swap-in**: every function in `src/`, including those inside `#ifdef NON_MATCHING`, replaces its
   recompiled version. All of the game is C now, so no
   converted PS1 code is in the program; the recompiler still makes the tables of the functions.
   The PS1's board editor (`src/ovl/bdedit.c`) is only in the PS1 build: `editor/` replaces it.

## Setup for the decompilation

Only for work on the PS1 files; the PC game does not need it.

Requirements: WSL Ubuntu (or Linux), `binutils-mips-linux-gnu`, `make`, Python 3.

1. Put your disc image in `original_rom/usa/` (the BIN/CUE set; Track 01 is the data track).
2. Extract the disc:
   ```
   python3 tools/extract_disc.py "original_rom/usa/Cool Boarders 2 (Track 01).bin" disc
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
   make -f ps1.mk split
   ```
6. Build and verify (in Windows also `make ps1`; prints `OK` for the main exe and each overlay when they match):
   ```
   make -f ps1.mk
   ```

## Decompiling a function

Inside WSL, from the repo root (tools need `third_party/m2c` and `third_party/asm-differ`):

1. `sh tools/m2c.sh func_XXXXXXXX`: first-draft C from the function's assembly
   (an overlay function: `OVL=init sh tools/m2c.sh func_XXXXXXXX`).
2. Replace its `INCLUDE_ASM(...)` line in `src/game.c` (or `src/ovl/<name>.c`)
   with the cleaned-up C.
3. `make -f ps1.mk`, then `python3 tools/check_funcs.py` (or `python3 tools/check_funcs.py ovl/init`)
   lists any function that doesn't match; `python3 tools/diff_func.py [--ovl init] NAME`
   compares one function even when later code has moved.
4. `~/.venvs/cb2/bin/python third_party/asm-differ/diff.py --format plain func_XXXXXXXX`
   shows original vs ours side by side.

## Giving things real names

Names like `func_80015E18` or `D_80057FBA` are addresses. Write lines `OLD NEW` into a file and run
`python3 tools/rename.py names.txt`; it changes the C code, the symbol lists and the assembly at once.
Then run `make ps1` before `make`, because the PC build takes the addresses from the matching build.
Functions are named `Topic_Action`, variables `g_Name`. If it isn't clear what something does, it keeps
its address name. Overlays are loaded over each other, so the same address is something else in each of
them: a line `OLD NEW OVERLAY` (for example `func_8005B6C8 RaceMenu_Input main_sel`) changes the name
in that overlay only. `src/game/` holds the parts of `src/game.c` by topic: `sound.c` and `state.c` (what
comes next: menus, race, ending). The menus are `src/ovl/mode_sel.c` (title, main menu, options, records)
and `src/ovl/main_sel.c` (rider, course, board and music before a race).

The race code is in `src/ovl/shared/`, one file per function: `Race_`, `Rider_`, `Camera_`, `Ground_`,
`Wall_`, `Rail_`, `Figure_` (the moving models), `Computer_`, `RunRecord_` (ghosts and replays) and so on.
A rider's data is laid out a little differently in some overlays, so many of these functions exist twice:
`Rider_Grind2` is `Rider_Grind` for the other layouts. `src/ovl/rider.h` names the places in that data
(`RIDER_SPEED`, `RIDER_FALL`, ...); they are right for every layout, so use them instead of numbers.

Tricks and points are `Trick_`, what is drawn over the race `Hud_` (and `Text_`, `Font_`), the menus after a
run `Run_`, `AfterRun_`, `MatchPanel_`. The events have their own: `Judges_` (half pipe), `Contest_` (big air),
`Park_` (board park), `TrickPanel_` and `Combo_` (practice), `Champ_` (championship). One jump with its points is a
`ShTrick`; its places are also in `rider.h` (`TRICK_SPIN`, ...), named after the game's own debug display.

A course is `Course_` (loading its file, its pieces, mirroring, drawing), with `Scenery_` (pictures that move),
`Waterfall_`, `Flyer_` (the object that flies past), `Sky_`, `Snowfall_` and `TrackCamera_` (the cameras beside the
course). `NearModel_` draws models that reach past the edges of the view. In the main program, `src/game/race_files.c`
loads the files of a race and `src/game/files.c` has the CD files, pictures and the heap.

Saving is in `src/game/saves.c`, which also says what is where in the save file: `Card_` (the memory card itself),
`Save_` (settings and records), `AutoSave_`, `ChampSave_` (a championship, in the same file; partly in `src/ovl/sbc2.c`),
`GhostSave_` and `BoardSave_`. `src/game/pads.c` has the controllers and `src/game/link.c` the link cable.

`src/ovl/init.c` runs once at the start: the settings and records of a new game (`Setup_SetDefaults`), the memory card
warning and the logos (`Logos_Show`). `src/ovl/ending.c` is the end of the competition: the awards (`End_`, `EndScene_`,
`EndRider_`), the scrolling list of points (`EndList_`) and what has been won (`End_ShowPrize`).

Variables that begin with `g_Gs` belong to the graphics library (its screen settings, the camera's matrix, the options
of a model), `g_Mdec` to its movie decoder. Nine variables in the race and menu code keep their address: they are only
set and never used. A number or `2` at the end of a name means the same thing for another overlay.

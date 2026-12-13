# Cool Boarders 2 decompilation

**Cool Boarders 2** (PlayStation, 1997, UEP Systems; US release **SCUS-94358**) as a Windows program, made from
C source code that was written from the original game by decompiling it.

- The game is ordinary C code in `src/`, with no emulator under it.
- What the PS1 did (graphics, sound, disc, controllers, memory card) is done by PC code in `port/`.
- A second build makes the PS1 files again, byte for byte the same as the original. It uses the C that matches exactly,
  and the original's assembly for the rest (much of the C is written to work, not to match).

This repository contains **no game data**. You need your own copy of the game.

## What this Cool Boarders 2 version has

- ✅ Runs on Windows from your own disc image (`.cue` or `.bin`), no emulator needed
- ✅ Single player is 100% playable
- ✅ Effects, voices, music and movies with sound
- ✅ Fast forward: everything but the music goes three times faster while you hold the touchpad button (PS4/PS5 controller), the right
  stick's button (others) or Tab; `fast_forward` in `cb2.ini` sets how fast
- ✅ Keyboard, PS4/PS5, Xbox and other Windows controllers, also plugged in while
  playing; the left stick works as the d-pad
- 🟡 Two players on one PC with a split screen, also in widescreen: with two controllers, or one on the keyboard
  ([how](#two-players)). Written, not played yet
- 🟡 Your own music in a playlist together with the game's songs ([how](#your-own-music)). Written, not played yet
- ✅ A board editor: draw your board or make it from any picture, then ride it
- 🟡 The workshop, one program for your boards, the settings and your music ([how](#the-workshop)). Not used yet
  ([how](#your-own-boards)). Written, not tried in the game yet
- 🟡 Jicchi, Nick and Kelly, the three rivals nobody could choose, as riders in every race mode: after the last rider in the
  menu, once you have won the competition in hard mode in first place. Each rides with their own look and abilities from the competition, and the voice and moves of
  Yaggi, Jin or Cindy; their records show their own face. Written, not played yet
- 🟡 Cindy's and Irin's three extra suits each without the cheat code and next to their normal clothes, where the PS1 has
  one or the other: in the clothes window, after the third jacket. Not in competition. Written, not played yet
- ✅ Saves in `saves/card1.mcd`, a memory card file that emulators can read
- ✅ Window of any size, or full screen (F11)
- ✅ Sharper picture: drawn by the graphics card at the window's resolution; the PS1 look is one key away (F5)
- ✅ Widescreen in races (F8); menus and movies stay 4:3
- ✅ Smooth textures (F6), and scanlines or an old television as screen effects (F7)
- ✅ All game code is C, single player and two players, in a 32-bit and a 64-bit program
- ✅ The PS1's graphics, 3D maths, disc, video, controller and sound libraries are replaced with PC code
- ✅ Custom settings, such as no loading times ([read below](#custom-settings-cb2ini))

---

The core (🟡 = not finished or not played yet):

- ✅ **1.** Real names, so that the code is readable: functions, variables, structures and files of the
  game. Structure members that are set but never read are called `unused..`
- 🟡 **2.** Independent of the PS1's memory layout, as a 64-bit program. Done: variables and the game's data are normal
  C variables and structures, and the 64-bit program builds. Left: playing it through, then dropping the 32-bit one. Loaded files and the game's
  own memory are still in one block at the PS1's addresses, with 4-byte pointers inside the files; this works in 64 bit
- 🟡 **3.** Built with the latest GCC (16.2), full optimization and all warnings on. Done: the 64-bit program, without
  warnings. Left: playing it through
- 🟡 **4.** Better graphics with Direct3D 11: high resolution, widescreen, smooth textures, shaders, and the PS1 look
  as an option. Done: all of it. Left: playing it

New things:

- ❌ **5.** 60 fps
- ❌ **10.** More boards and board types
- ❌ **11.** New tricks
- ❌ **12.** More NPCs and players
- ❌ **13.** Online play for two, in place of the PS1's link cable (two players on one PC is written, see above)
- ❌ **14.** Course builder (maybe)

### Keyboard

Arrows = d-pad, Z = cross, X = circle, A = square, S = triangle, Enter = Start,
Space = Select, Q/W = L1/R1, 1/2 = L2/R2, Esc = quit. Hold Tab = fast forward.
F5 = modern or PS1 graphics, F6 = smooth textures, F7 = screen effect, F8 = widescreen, F11 = full screen. If a controller's buttons are mixed up,
change their numbers in `controller.txt`.

### Two players

Connect a controller and choose the two-player mode in the menu. With two controllers each player has one, and
player 1 can use the keyboard too. With one controller, player 1 plays on the keyboard and player 2 with the
controller. The window's title says who has what. Select puts the two views side by side or one above the other.

### The workshop

`cb2workshop.exe` (build it with `sh editor/build.sh`) is a program beside the game, with three tabs:

- **Boards**: make [your own boards](#your-own-boards).
- **Settings**: everything in [`cb2.ini`](#custom-settings-cb2ini) without a text editor, and your disc image.
- **Music**: the list of [your own music](#your-own-music). A running game keeps its old list: close it and start it again.

Settings and music are kept at once; the game uses them the next time it starts. Ctrl+Tab goes to the next tab.

### Your own music

Choose it in the workshop's Music tab, before you start the game: the game takes the list when it starts. "Add songs..." picks music files (MP3, M4A, WMA, FLAC,
WAV), or drop them on the window. The game's own songs are in the list too. Only ticked songs are played, in the list's
order or shuffled, and they replace the music chosen in the game's menu as long as "Play this list in races" is ticked.
Without that tick everything is as on the PS1. The short tunes at a finish, for records and in the ending always stay.
The list is kept in `playlist.m3u8`; your music files stay where they are.

### Your own boards

The workshop's Boards tab takes the place of the PS1's board editor, which is no longer in the game's options.

- Draw with the mouse on the top and the bottom of the board, or "Import picture..." (PNG, JPG and others; dropping it on
  the window works too) and move it into place. "Start from a design..." has the 32 pictures of the PS1's editor.
- The board turns in the corner as it will look. The style gives it its outline and, with the type, how it rides.
- "Save for the game" puts it in the folder `boards`. The game may be running; go back to the menu and into the mode again.
- In the game, in every race mode and for both players: choose the board, go down to CUSTOM (under TYPE-3), and left and
  right go through all your boards. In the race menu itself, L1 with left and right also reaches them, after the last of
  the game's boards. In the half pipe they all ride as free style boards.
- Boards that you made on a PS1 or in an emulator can be opened from the memory card file (`.mcd`, `.mcr`).

### Custom settings (`cb2.ini`)

`cb2.ini` is a text file in the game's folder: the one with `original_rom/` or `saves/`, otherwise the
one with the exe. The game makes it at the first start and adds settings that are missing. Change it
in the workshop's Settings tab or with a text editor, and restart the game.

| Setting | Values | Default | What it does |
|---|---|---|---|
| `disc` | path of a `.cue` or `.bin` file | not set | Your disc image (US version). Not needed if it is in `original_rom/`; otherwise the game asks for it once and writes it here |
| `graphics` | `modern` / `ps1` | `modern` | `modern`: drawn by the graphics card (Direct3D 11) in high resolution. `ps1`: 320x240 pixels, as on a PS1. F5 changes it while playing |
| `resolution` | `auto` / `1` to `12` | `auto` | For `modern`: how many times finer than on a PS1. `auto` follows the window's size |
| `smooth_textures` | `true` / `false` | `true` | For `modern`: `false` shows the textures' pixels. F6 changes it |
| `screen_effect` | `none` / `scanlines` / `crt` | `none` | `scanlines`: dark lines as on an old television; `crt`: also its bent glass and coloured dots. F7 changes it |
| `widescreen` | `true` / `false` | `true` | For `modern`: in a window wider than 4:3 (or full screen), races show more of the course on the left and right, up to 16:9. F8 changes it |
| `fullscreen` | `true` / `false` | `false` | F11 changes it |
| `fast_forward` | `2` to `6` | `3` | How many times faster the game runs while you hold the touchpad button, the right stick's button or Tab |
| `playlist` | `true` / `false` | `false` | `true`: races play your list of songs. This and the next two are in the workshop's Music tab |
| `playlist_in_menus` | `true` / `false` | `false` | `true`: the main menus play it too |
| `playlist_shuffle` | `true` / `false` | `false` | `true`: in a random order |
| `extra_clothes` | `true` / `false` | `true` | `true`: Cindy and Irin can also choose their extra suits, but not in competition. `false`: only after the cheat code |
| `unlock_players` | `true` / `false` | `false` | `true`: the Boss, Gray, the Snowman, Jicchi, Nick and Kelly can be chosen from the start (the first three not in competition, as on the PS1). `false`: each has to be won. Your save keeps only what you have won |
| `skip_loading` | `true` / `false` | `false` | `true`: no waiting for the disc. `false`: the loading screens stay about as long as on a PS1, so you can read the tricks on them |
| `skip_intro` | `true` / `false` | `false` | `true`: no snowboard video before the title screen |
| `skip_uep_systems` | `true` / `false` | `false` | `true`: no UEP Systems logo at the start |
| `skip_sony_presents` | `true` / `false` | `false` | `true`: no "Sony Computer Entertainment America Presents" screen at the start |

## Status

| Part | State |
|---|---|
| The game (main program and 13 of the 14 other parts) | in C, runs on the PC; the newest changes are not play-tested ([list](docs/TO_TEST.md)) |
| Two-player mode | in C, in both programs; not played yet. The link cable mode has no cable: online play comes later |
| The PS1's board editor | not in the PC program; `editor/` has a new one |
| PS1 build for comparison | all 15 files are the same as the original |

## Development

Building and running the native port, setup and decompiling: [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).
The steps up to 219 are described in [docs/WORKLOG.md](docs/WORKLOG.md); later ones are in the
git history.

## Third-party code

- `port/libgte_atan.h`: arc tangent table from [PsyCross](https://github.com/OpenDriver2/PsyCross)
  (MIT licence, copyright 2020 REDRIVER2 Project; the notice is in the file).

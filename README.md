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
- ✅ Fast forward: the game goes three times faster, with all sound at its normal speed, while you hold the touchpad button (PS4/PS5 controller), the right
  stick's button (others) or Tab; `fast_forward` in `cb2.ini` sets how fast
- ✅ Keyboard, PS4/PS5, Xbox and other Windows controllers, also plugged in while
  playing; the left stick works as the d-pad
- ✅ Two players on one PC with a split screen, also in widescreen: with two controllers, or one on the keyboard
  ([how](#two-players))
- ✅ Your own music in a playlist together with the game's songs
- ✅ A board editor: draw your board or make it from any picture, then ride it
- ✅ [The workshop](#the-workshop), one program for your boards, the settings and your music
- 🟡 Jicchi, Nick and Kelly, the three rivals nobody could choose, as riders in every race mode: after the last rider in the
  menu, once you have won the competition in hard mode in first place. Each rides with their own look and abilities from the competition, and the voice and moves of
  Yaggi, Jin or Cindy; their records show their own face. Written, not played yet
- ✅ Cindy's and Irin's three extra suits each without the cheat code and next to their normal clothes, where the PS1 has
  one or the other: in the clothes window, after the third jacket. Not in competition
- ✅ Saves in `saves/card1.mcd`, a memory card file that emulators can read
- ✅ Window of any size, or full screen (F11)
- ✅ Sharper picture: drawn by the graphics card at the window's resolution; the PS1 look is one key away (F5)
- ✅ Widescreen in races (F8); menus and movies stay 4:3
- ✅ Smooth textures (F6), and scanlines or an old television as screen effects (F7)
- ✅ All game code is C, single player and two players, in a 32-bit and a 64-bit program
- ✅ The PS1's graphics, 3D maths, disc, video, controller and sound libraries are replaced with PC code
- ✅ Custom settings, such as no loading times
- ✅ Reworked CUSTOM boards (supporting many boards per type) based on [The workshop](#the-workshop) tool

---

The core (🟡 = not finished or not played yet):

- ✅ **1.** Real names, so that the code is readable: functions, variables, structures and files of the
  game. Structure members that are set but never read are called `unused..`
- 🟡 **2.** Independent of the PS1's memory layout, as a 64-bit program. Done: variables and the game's data are normal
  C variables and structures, and the 64-bit program builds. Left: playing it through, then dropping the 32-bit one. Loaded files and the game's
  own memory are still in one block at the PS1's addresses, with 4-byte pointers inside the files; this works in 64 bit
- ✅ **3.** Built with the latest GCC (16.2), full optimization and all warnings on, without warnings
- ✅ **4.** Better graphics with Direct3D 11: high resolution, widescreen, smooth textures, shaders, and the PS1 look
  as an option

New things:

- ❌ **5.** 60 fps
- ❌ **10.** More boards and board types
- ❌ **11.** New tricks
- ❌ **12.** More NPCs and players
- ❌ **13.** Online play for two, in place of the PS1's link cable (two players on one PC works, see above)
- ❌ **14.** Course builder (maybe)

### Keyboard

Arrows = d-pad, Z = cross, X = circle, A = square, S = triangle, Enter = Start,
Space = Select, Q/W = L1/R1, 1/2 = L2/R2. Hold Tab = fast forward. Alt+F4 = quit.
F5 = modern or PS1 graphics, F6 = smooth textures, F7 = screen effect, F8 = widescreen, F11 = full screen. If a controller's buttons are mixed up,
change their numbers in `controller.txt`.

### Two players

Connect a controller and choose the two-player mode in the menu. With two controllers each player has one, and
player 1 can use the keyboard too. With one controller, player 1 plays on the keyboard and player 2 with the
controller. The window's title says who has what. Select puts the two views side by side or one above the other.

### The workshop

`cb2workshop.exe`, next to the game, has three tabs: **Boards**, **Settings** and **Music**. Restart the game after
changing settings or music. Your boards are under CUSTOM in the game's board choice, each in its own style.

## Problems?

If the game crashes, it writes `crash_log.txt` in its folder. Please send it to me: open an
[issue](https://github.com/dkati/cool_boarders_2_decompile/issues), attach the file and say what you were doing (mode, course,
rider).

## Development

Building and running the native port, setup and decompiling: [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

## Third-party code

- `port/libgte_atan.h`: arc tangent table from [PsyCross](https://github.com/OpenDriver2/PsyCross)
  (MIT licence, copyright 2020 REDRIVER2 Project; the notice is in the file).

# What is different from the original game

The PC version (`cb2.exe`) compared with the PlayStation disc, Cool Boarders 2 US (SCUS-94358).
Anything not listed here is meant to behave like the original; if it doesn't, it's a bug.

The disc image itself is never changed. All game data (courses, textures, movies) is read from it.

## New or changed on purpose

### Controls

| | PlayStation | PC version |
|---|---|---|
| Devices | PS1 controller | Keyboard, PS4/PS5 pads, Xbox pads and other Windows controllers |
| Using them | One controller for each player | Keyboard and controller both work at any time, and controllers can be plugged in while playing |
| Left stick | Not used | Works as the d-pad |
| Other pads | – | `controller.txt` changes the button numbers if a pad's buttons are mixed up |
| Quit | Switch off the console | Esc, or close the window |

Keyboard: arrows = d-pad, Z = cross, X = circle, A = square, S = triangle, Enter = Start,
Space = Select, Q/W = L1/R1, 1/2 = L2/R2.

### Loading

| | PlayStation | PC version |
|---|---|---|
| Waiting for the disc | Always | About as long as on a PS1: 150 sectors a second like its drive; the time it needs to find a file is an estimate |
| With `skip_loading=true` in `cb2.ini` | – | No waiting; the loading screens only flash by |

### Start of the game

All are off by default, so everything is shown as on the PlayStation.

| Setting in `cb2.ini` | With `true` |
|---|---|
| `skip_sony_presents` | No "Sony Computer Entertainment America Presents" screen |
| `skip_uep_systems` | No UEP Systems logo |
| `skip_intro` | No snowboard video before the title screen |

### Disc and saves

| | PlayStation | PC version |
|---|---|---|
| Disc | The CD | Your own disc image: `.cue`, or the raw `.bin` of track 1. It's found in `original_rom/`, dropped on the exe, or chosen once and remembered in `cb2.ini` |
| Memory card | Cards in two slots | One card, in slot 1: the file `saves/card1.mcd`, in the format emulators use. Slot 2 is empty |

### Window

| | PlayStation | PC version |
|---|---|---|
| Picture | TV | A window that can be resized; the picture stretches with it |
| Title | – | Names the device used last |
| Crashes | – | Written to `crash_log.txt` |

## Not working yet

| | State |
|---|---|
| Sound effects, voices and music | Silent |
| Two-player mode | Not worked on and not tested; nothing is connected as the second controller |

## Small differences in how it runs

| | Why |
|---|---|
| The same button presses can lead to a slightly different ride | The PC version needs less (simulated) time for the same work. It isn't known yet how that reaches the ride |
| The game never waits for the graphics chip | Drawing is finished at once on a PC |
| Empty data in some modes is checked first | The original reads memory address 0 there without harm; on a PC that would be a crash. The result is the same |

## Not differences

Things that look like changes, but are in the original too:

- Free ride starts with 3 courses; the championship opens the others.
- Titan's Toe has no finish banner.
- Big Air Master does end: its clock starts after the first 10 tricks, which are practice.

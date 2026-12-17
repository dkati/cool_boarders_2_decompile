# Cool Boarders 2 decompilation

**Cool Boarders 2** (PlayStation, 1997, UEP Systems; US release **SCUS-94358**) as a Windows program, made from
C source code that was written from the original game by decompiling it.

- The game is ordinary C code in `src/`, with no emulator under it.
- What the PS1 did (graphics, sound, disc, controllers, memory card) is done by PC code in `port/`.
- A second build makes the PS1 files again, byte for byte the same as the original. It uses the C that matches exactly,
  and the original's assembly for the rest (much of the C is written to work, not to match).

This repository contains **no game data**. You need your own copy of the game. Put the disc image of the
US version (the `.cue` and all `.bin` files) into the folder `original_rom` next to the game. Without a disc the
game shows a window that opens this folder, and begins when the disc is there. [How to copy your disc](docs/COPY_YOUR_DISC.md)

## What this Cool Boarders 2 version has

> **Disclaimer:** nothing of the core game is hacked or edited. The physics, the competition logic and all the other
> riding modes remain the same as in the original. Any unlockable is accessable from the workshop app.
> 
> **All Riders explanation:** When i say 'ALL RIDERS' i mean Yaggi, Jin, Cindy, Irin, Jicchi, Nick, Kelly, Boss, Snowman, Gray
> **All Boards explanation:** When i say 'ALL BOARDS' i mean, all customs, all types and specials
> **All outfits explanation:** When i say 'ALL OUTFITS' i mean, the stock ones+cheat code ones for Cindy and Irin+Boss skeleton

**Graphics**

- ✅ High resolution, widescreen and full screen
- ✅ Widescreen everywhere: time, speed and the other race panels at the real screen edges, and the award scenes of the ending wide too
- ✅ High quality (smooth textures and edges, HD pictures, smooth moves, half turn) and old television effects
- ✅ 60 FPS in races, with the same speed, physics and records as the PS1
- ✅ HD pictures, made by an AI from your own disc: menus, race screen, riders and courses ([how](#hd-pictures), [see the picture](#pictures))
- ✅ The original PS1 look, one key away
- ✅ Soft snow spray and soft shadows: clouds of powder with flakes that fade away instead of white blocks, and a bigger, blurred shadow
- ✅ Correct overlap: parts of a rider no longer show through each other, such as an arm through a jacket. The PlayStation only guesses what is in front
- ✅ Fix white lines spamming across sprites 
- ✅ Fix wrong blending of boots and board when you see the board from the bottom ([see the picture](#pictures))

**Features**

- ✅ Runs on Windows from your own disc image, no emulator
- ✅ Keyboard, PlayStation, Xbox and other controllers
- ✅ Fast forward
- ✅ Save state and load state in the pause menu
- ✅ Choice of title screen: American, Japanese or European
- ✅ No loading times (optional)
- ✅ Your own boards, up to 12 on screen for each style. Boards are sharable with other players!
- ✅ Your own jackets and pants for ALL RIDERS, also with your own pictures and logos, made in the workshop. They are sharable too ([see the picture](#pictures))
- ✅ Your own music, next to the game's songs
- ✅ [The workshop](#the-workshop): one program for boards, clothes, music and settings
- ✅ List of the tricks you made in the half pipe (Green text on latest one. Judges hurt your score for 2 same tricks in the row)
- ✅ Spins in the half pipe's list are FS (frontside) or BS (backside), two different tricks
- ✅ The FAKIE sign in every camera view, at the right side of the screen (the PS1 only had it through the eyes of the rider)
- ✅ Four new grabs for every rider, in races, big air and the half pipe: Japan Air (Up L1), Rocket Air (Up L2), Roast Beef (Down L1) and Crail (Up Up R2). The workshop's Guide shows them
- ✅ Tricks on the snow with Circle: Nose Press (Circle + Up), Tail Press (Circle + Down) and Butter 360 (Circle + Left/Right). Not in the half pipe
- ✅ Big air tricks prepared in the crouch like the Misty: Rodeo 540 (X + Circle + Down) and Cork 720 (X + Circle + Left/Right). As with the game's flips, the crouch sets how fast they turn and you must land upright: Double and Triple Rodeo, Cork 540 to Double Cork; grabs while turning multiply the points. 🟡 Now in the half pipe too ([see the picture](#pictures))
- ✅ Feet and miles, or metres and kilometres, for courses and speed
- 🟡 Jicchi, Nick and Kelly as riders: win the competition in hard mode to unlock them
- ✅ Trick contest: a new kind of competition on the same slopes, without the big airs, won by the most trick points. The computer riders grab, spin and flip in the air too, every trick shows "Good" and its points in the middle of the screen, and a list on the screen shows all eight riders by their points
- ✅ COMPETITION has two rows, TIME and TRICK, each with NEW and LOAD: a race for time and a trick contest are saved apart, one does not write over the other
- 🟡 Trick contest in mirror mode too (hold R1 on TRICK > NEW, as for the race for time). Win it in first place for gold clothes for every rider, or unlock them in the workshop
- 🟡 The OPTIONS sign of the main menu is RANKING: it opens the records at once
- ✅ All Riders/boards/outfits at all ride types (Competition,free ride,halfpipe,big air). Master is still Yaggi only
- ✅ Boards, music and sounds of the American, Japanese and European versions, all combined in one build

**Todo list, aka upcoming changes:** [here →](docs/TODO.md)

✅ done, 🟡 implemented but not tested

## Pictures

**In the game**

| Kelly as a rider | More boards |
| --- | --- |
| ![Kelly as a rider](images/rider_select_kelly.png) | ![More boards](images/board_select.png) |
| One of the three riders that you could not choose on the PS1 | Boards of the American and Japanese versions in one ring, and your own under CUSTOM |

| Gray wins | The ceremony |
| --- | --- |
| ![Gray wins](images/podium_gray_wins.png) | ![The ceremony](images/podium_riders_waiting.png) |
| Secret riders can ride in the competition too, here with Boss in the skeleton suit | The first three of the competition, about to step up |

**A Cork 720 wins the Big Air contest**

![A Cork 720 wins the Big Air contest](images/cork.png)

Held in the crouch with X + Circle + Left/Right, landed upright, with a Shifty to Mute Grab while it turned: 1072 points.

| Double Rodeo 1080 | Triple Rodeo 1620 |
| --- | --- |
| ![A Double Rodeo 1080 with a Japan Air](images/rodeo_japan.png) | ![A Triple Rodeo 1620 with a Japan Air](images/triple_rodeo.png) |
| A Double Rodeo with a Japan Air wins the Big Air contest on Titan's Toe: 1514 points | Then a Triple Rodeo with a Japan Air beats it: 2231 points |

**The workshop**

| Draw a board | Its other side |
| --- | --- |
| ![Draw a board](images/workshop_board_top.png) | ![Its other side](images/workshop_board_bottom.png) |
| Import a picture or draw it yourself. The board turns in 3D at the bottom right | Top and bottom each have their own drawing |

**Make clothes for any rider, and wear them in the game**

![Make clothes for any rider](images/clothes_editor.png)

Left: the Clothes tab of the workshop. Right: the same jacket and pants on Snowman in the game.

| Gameplay | Starting up |
| --- | --- |
| ![Gameplay](images/workshop_settings_gameplay.png) | ![Starting up](images/workshop_settings_starting_up.png) |
| Units, fast forward, riders and clothes | Skip the loading times, logos and videos |

**HD course pictures**

![Before and after](images/hd_course_before_after.png)

Top: the original course pictures. Bottom: the same moment with the HD pictures, made by an AI from your own disc.

![Riding with HD course pictures](images/hd_course_ride.png)

**Fixed graphics**

![Before and after](images/graphics_fixes_before_after.png)

Top: boots and legs no longer show through the board. Bottom: no more white lines between the rocks and the snow.

| A leg in front of the body | An arm in front of the shirt |
| --- | --- |
| ![A leg in front of the body](images/fix_graphics_1.png) | ![An arm in front of the shirt](images/fix_graphics_2.png) |
| Left: before. Right: the rider's parts now overlap in the right order, with soft snow spray and shadows | Left: before. Right: the arm stays in front instead of being cut by the shirt |

---

<a name="keyboard"></a>
<details>
<summary><b>Keyboard and controllers</b></summary>

**Playing** (change them in the workshop, under Controls)

| Key | PS1 button |
| --- | --- |
| Arrows | D-pad |
| Z | Cross |
| X | Circle |
| A | Square |
| S | Triangle (together with Circle: change the view) |
| Q / W | L1 / R1 |
| 1 / 2 | L2 / R2 |
| Enter | Start |
| Space | Select |

**Game window**

| Key | What it does |
| --- | --- |
| Tab (hold) | Fast forward |
| F2 | Save state (while a race is paused) |
| F3 | Load state |
| F5 | Modern or PS1 graphics |
| F6 | High quality |
| F7 | Screen effect |
| F8 | Widescreen |
| F9 | In the competition: straight to the finish line of Snow Ruins (for testing; the workshop can switch it off, under Controls) |
| F11 | Full screen |
| Alt+F4 | Quit |

**Controllers**

Fast forward: hold the touchpad button (PlayStation) or the right stick button (others). All buttons can be changed in the
workshop too; the left stick always steers.

</details>

<a name="two-players"></a>
<details>
<summary><b>Two players</b></summary>

Connect a controller and choose the two-player mode in the menu. With two controllers each player has one, and
player 1 can use the keyboard too. With one controller, player 1 plays on the keyboard and player 2 with the
controller. The window's title says who has what. Select puts the two views side by side or one above the other.

</details>

<a name="the-workshop"></a>
<details>
<summary><b>The workshop</b></summary>

`cb2workshop.exe`, next to the game, has five tabs: **Boards**, **Clothes**, **Settings**, **Controls** and **Guide**, which
explains all tricks and how to unlock riders and boards. Click a trick there to see a rider do it. Restart the game after
changing settings. For your own music choose **My playlist** under **Settings**, **Music and voices**. Your boards are in the folder `boards` (**File**, **Open boards folder**) and under CUSTOM in the game's board choice, each in its own style.

</details>

<a name="killing-session"></a>
<details>
<summary><b>Killing Session and the European version</b></summary>

Put your own disc image of Cool Boarders 2 - Killing Session (the `.cue` and all `.bin` files) into the folder
`original_rom` next to the game, like the US version; the game sees which is which. Its boards come after the game's own in each style. What else to take from
it is in the workshop, in the tab **Settings**.

The disc image of the European version goes into the same folder, for its music and
its title screen. The music then plays in place of the game's own; **Music and voices** in the same tab changes that. The title
screen of each version is under **Menus and videos**.

</details>

<a name="hd-pictures"></a>
<details>
<summary><b>HD pictures</b></summary>

The game uses finer versions of its pictures when they are in the folder `textures` next to it (setting **High quality**
in the workshop). They are made from your own disc, so they are not in the download: with
[Python](https://www.python.org/) and the disc images in `original_rom`, run in the repo's folder

```
pip install -r tools/hd/requirements.txt
python tools/hd/make_hd.py
```

An AI ([Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN)) makes the menus, the race screen and the riders sharp,
and the snow and rock of the courses finer. It takes about half an hour; its two models (85 MB) are downloaded the first
time. `python tools/hd/make_hd.py courses` makes only one part (`menus`, `riders`, `rivals`, `courses`, `dump`); pictures that are
there already are kept, so you can stop it and go on later, or put your own in their place.

The rest of the game's pictures (the menus before a race, the pause menu, the words of the tricks, the riders' faces)
are made from what you have seen: turn on **Save the game's pictures** in the workshop, play a while, turn it off, then
run `python tools/hd/make_hd.py dump`.

</details>

## Problems?

If the game crashes, it writes `crash_log.txt` in its folder. Please send it to me: open an
[issue](https://github.com/dkati/cool_boarders_2_decompile/issues), attach the file and say what you were doing (mode, course,
rider).

## Development

To build the game and the workshop in Windows you need [Git](https://git-scm.com/download/win) and `make`:

```
make setup
make
```

The first command gets the compiler and is needed once. `make help` lists the others.

More about building, and about decompiling: [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

## Third-party code

- `port/libgte_atan.h`: arc tangent table from [PsyCross](https://github.com/OpenDriver2/PsyCross)
  (MIT licence, copyright 2020 REDRIVER2 Project; the notice is in the file).
- `tools/hd/ai.py`: the network of [Real-ESRGAN](https://github.com/xinntao/Real-ESRGAN) (BSD 3-clause licence, copyright
  2021 Xintao Wang); its models are downloaded from there, not kept here.

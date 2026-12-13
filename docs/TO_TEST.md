# To test by playing

Changes that compile and pass the automatic checks, but that nobody has played yet. Play
`build/port64/cb2.exe`, the 64-bit program. If something is wrong, try the same in `build/port/cb2.exe`, the 32-bit
one. If the game stops, keep `crash_log.txt`. Delete a line here when it works.

## The arrow over the rider (2026-12-13)

Its place was missing in the 64-bit game, which ended the game as soon as a ride began. Fixed, not played yet.

- [ ] Free ride, competition and the races against others begin; when you are slow, the arrow grows over the rider
  and points down the course

## The workshop (2026-12-13)

`cb2workshop.exe`, boards, settings and music in one program:

- [ ] Settings: change some, start the game: they are as chosen; F5 to F8 in the game show here when one comes back to the window
- [ ] Music: add songs, listen to one of them and to one of the game's, then start the game: the list plays
- [ ] Boards: everything as before, also the menu, Ctrl+Z and Ctrl+S, dropping a picture, and the question when a board is not saved
- [ ] Music changed while the game runs: the Music tab says to start it again; the game goes on with its old list

## Library functions with ordinary arguments, no PS1 system or hardware emulation (2026-12-13)

- [ ] The game starts: logos, title, the demo race after a while
- [ ] Intro movie and the ending's movie: picture and sound
- [ ] Music without crackling at normal speed (the sound card ran out of data until 2026-12-13)
- [ ] Music and sound effects in the menus and in a race, also after several races
- [ ] Controller and keyboard
- [ ] Loading times with `skip_loading` false and true
- [ ] Memory card: save, load, format, the message without a card, automatic saving; no hang at "checking the card"

## Variables outside the PS1's memory (2026-12-13)

Every menu and race has its own variables now, so each needs one visit:

- [ ] Main menu, rider and board choice, course choice, records (MAIN_SEL)
- [ ] Options, name entry, ranking (MODE_SEL)
- [ ] Competition from the first stage to the next one
- [ ] Free riding (FREE), Big Air (OMT), half-pipe (HP), Board Park (BP), Boarder Cross (SBC1, SBC2), the two mountains' race (TM)
- [ ] In a race: rider, shadow, snow spray, course near the camera, race bar, trick names, replay
- [ ] The same race twice in a row: the second one starts fresh
- [ ] Waterfall, start sign, sky and falling snow are drawn
- [ ] Game over, the ending, credits

## Each variable has one name (2026-12-13)

Names that were parts of a larger variable are now its members. Worth a look:

- [ ] Options: volumes keep their values after saving and loading; controller settings
- [ ] Records are shown and entered: course times, Big Air, half-pipe, Board Park
- [ ] Unlocked riders, boards and modes are still there after loading
- [ ] Buttons in a race: jump, shoulder buttons, change view, start, the ghost switch (select)
- [ ] Sound of the board on snow and ice
- [ ] Board Park: the trick panel's colours; the two mountains' race: going from one part of the course to the next
- [ ] Replay: the cameras along the course

## The 64-bit program (2026-12-13)

`build/port64/cb2.exe`, started from the same folder as the 32-bit one (it uses the same settings and saves; copy
`saves/` first). If something is wrong, try the same in
`build/port/cb2.exe`: is it wrong there too?

It is now made by GCC 16 with full optimization, so anything odd that the 32-bit program does not do is worth a note.

- [ ] It starts: logos, intro movie, title, the demo race after a while
- [ ] The list of saved boards on the memory card (GCC would have crashed there before it was fixed)
- [ ] Figures: riders' hands, boards and other parts that change during tricks, the prize scenes and falls
- [ ] Start lights change from "ready" to "go"
- [ ] The rider on the ground: slopes, small drops, rails, falling off the course and being put back
- [ ] All menus, with rider, board and course pictures; names of courses and tricks
- [ ] Every mode once, to the end and back to the menu: free riding, competition, Big Air, half-pipe, Board Park, Boarder Cross, the two mountains' race
- [ ] Course close to the camera (triangles cut at the screen's edges), sky, snow, waterfall
- [ ] A race starts and the signs, numbers and menus over it are drawn (until 2026-12-13 the 64-bit races had no drawing table)
- [ ] Several races in a row: no stop with "out of memory" (a crash when a race starts)
- [ ] Saving, loading, replay, ghost, ending
- [ ] `crash_log.txt` is written if it stops

## Graphics with Direct3D (2026-12-13)

Only compared with the PS1 picture on test shapes, never with the game itself. Press F5 (PS1 look) when something looks
wrong: is it wrong there too?

- [ ] The picture appears in a window and in full screen (F11), and after changing the window's size
- [ ] F5, F6, F7 change the picture, and the choice is still there after a restart
- [ ] Menus and texts: no lines or wrong colours at the edges of letters and pictures (also with F6 off)
- [ ] Screens that are drawn only once stay whole when F5 is pressed or the window's size changes: logos, loading screens
- [ ] Movies; the change from a movie to the next screen
- [ ] In a race: snow, shadows, spray, see-through things, the sky, gaps between pieces of the course
- [ ] Places where a piece of the screen is copied: the pause, the mode menus' pictures
- [ ] Speed: 60 pictures a second as before

Widescreen (full screen or a wide window, F8 turns it on and off):

- [ ] In a race the course, sky and snow go on to the left and right edges, without holes or flicker, also close to the camera
- [ ] The screen gets dark over its whole width (pause, the end of a race)
- [ ] Nothing is seen at the sides that should be hidden: pictures and texts waiting to slide in
- [ ] From a race to a menu or a loading screen and back: the sides are black there, with nothing left over from the race
- [ ] The arrows towards the other riders

## Two players on one PC (2026-12-13)

The last 24 functions were converted PS1 code until now, and there was no second controller. Nobody has played this
mode in the new version. Try it in `build/port64/cb2.exe`.

Controllers:

- [ ] One controller and the keyboard: the mode can be chosen, player 1 has the keyboard, player 2 the controller
- [ ] Two controllers: one each; the window's title says which; both PS4/PS5, both Xbox, one of each
- [ ] Without any controller the mode cannot be chosen (a sound says no)
- [ ] Pulling out a controller during a race and plugging it in again: the same player gets it back
- [ ] Afterwards in single player every controller and the keyboard work again

The menus and the race:

- [ ] Both players choose rider, clothes and board; course and handicap
- [ ] Both views are drawn, side by side and one above the other; Select changes between them
- [ ] In each view: course, sky, snow, both riders, shadows, time, speed, place, jump points, the time at a checkpoint
- [ ] The bar with both riders' places, in both arrangements; the ten seconds' warning
- [ ] Each player can pause, go on, start again and leave
- [ ] The finish: the poses, who has won, the results and the menu after it; a second race starts fresh
- [ ] Falls, falling off the course, time running out for one of them
- [ ] Widescreen: side by side each view goes on to its own side with its rider in the middle; one above the other
  both are wide; nothing of one view is in the other
- [ ] Speed: as smooth as with one player

## Music window, extra clothes (2026-12-13)

The window is the workshop's Music tab now.

- [ ] F9 does nothing in the game any more
- [ ] Add songs, drop files, order, ticks, Remove, Listen and Stop; everything is still there after a restart
- [ ] In a race the list plays, one song after the other; the next race has the next song; shuffle
- [ ] A second try soon after the start goes on with the same song
- [ ] Pause and go on: the song goes on where it was; it fades out at the end of a race
- [ ] Your songs and the game's are about as loud; the music volume in the options works for both
- [ ] Without "Play this list in races" the music is the game's, as before
- [ ] In the menus (with that tick): the list plays there; trying a race's music in the menu plays that music
- [ ] Moving the game's window for longer than 5 seconds does not end the game (it did before)
- [ ] Cindy and Irin, clothes window: left and right go through three jackets and then three suits, and back to the first
  jacket. A suit has no trousers to choose; the body in 3D changes with it, without wrong spots
- [ ] The race shows what was chosen, jacket and trousers or suit, also for player 2; after the race it is still chosen
- [ ] From a suit to another rider, also with L1, and to Kelly: no wrong clothes. Circle brings the clothes from before back
- [ ] Two players with the same rider cannot have the same suit. In competition there are no suits
- [ ] `extra_clothes=false`: no suits until the code is entered

## Board editor (2026-12-13)

The editor's files, picture import and window were tried on their own, its boards never in the game.

The options in the game:

- [ ] There is no board editor any more; the name is at its place, with the four letters below it
- [ ] Up, down, left and right reach sound, name, records and auto save, and each opens what it should

The editor (`build/editor/cb2workshop.exe, tab Boards`):

- [ ] Drawing with every tool, pen sizes, Shift, taking a colour with the right button, undo and redo
- [ ] Import a photo: move, wheel, quarter turn, the four places, with and without mixed dots
- [ ] Save, close, open again; "Start from a design..."; a board from a PS1 memory card file

The boards in the game:

- [ ] In every mode (competition too): CUSTOM is under the last TYPE, also when the board with a sign is won and has its
  own line; the word looks right there and, small, in the race menu
- [ ] On CUSTOM left and right change the board (style, gauges and picture with it), also held down, also after cross in the
  second step; up goes back to the TYPE and style from before
- [ ] L1 with left and right in the race menu: after the last of the game's boards come the own ones, then the first again
- [ ] Two players: each has their own board in the menu and in the race, also both the same one
- [ ] Half pipe: every own board can be chosen and rides as free style
- [ ] Competition: the own board is still there in the next stage, and in a loaded competition
- [ ] The menu shows the right picture, the top and the bottom as in the editor, writing not mirrored
- [ ] The same board is seen in the race, with the rider standing on its top, also for a rider with the other foot in front
- [ ] Leaving the choice with circle keeps the board that was chosen before
- [ ] A board saved while the game runs is there when the menu before a race opens the next time
- [ ] Without the folder `boards` everything is as before

## The rivals as riders (2026-12-13)

Their models, clothes, names and portraits were looked at as pictures made from the disc's files, never in the game.

Unlocking (`unlock_players` in `cb2.ini`; `true` is the quick way to the tests below):

- [ ] `false`: Jicchi, Nick and Kelly are not in the menu before hard mode is won; second or third place there is not enough
- [ ] First place in hard mode: after the ending they are there, also after closing the game and loading
- [ ] `true`: the Boss, Gray and the Snowman (not in competition) and the three are there; back to `false`: only what was won

The menu before a race:

- [ ] Left and right go on from the last free rider to Jicchi, Nick and Kelly, then to Yaggi again, in every mode
- [ ] Name, portrait and gauges look right, in the window and in the race menu, also next to a game's own rider
- [ ] The rider in 3D: whole, no gaps or holes, light like the others', and the movement and voice after the choice
- [ ] No clothes are asked for. Going from a rival to Yaggi, Jin or Cindy: their clothes are right, also the changed ones
- [ ] L1 with left and right reaches the rivals too; circle goes back to the rider from before
- [ ] Two players: both can have a rival, also the same one; names right for both

In the race:

- [ ] Every mode: the right look from the front and the back, board and bindings in place, boots on the board; also with an
  own board, and for the second player
- [ ] They ride well (abilities of the competition) and make all tricks
- [ ] Race against your own ghost: the ghost looks like the rival who made it, also after saving and loading it; the card
  window has the rival's name
- [ ] After the demo, and after going back to the mode menu, the rider is an ordinary one again

Competition, with each of the three:

- [ ] You are the rival; the rider he or she counts as (Yaggi, Jin, Cindy) is among the other seven, and the rival not twice
- [ ] Their names in the tables after the jumps and the races are right, and your line is the one lit up
- [ ] In a later stage the rider button shows the rival without a choice; a saved competition has the rival after loading
- [ ] At the end the rival is on the podium.

Records (a best time, trick or total on a course, big air, half pipe):

- [ ] A record made by a rival shows his or her own small face: right after the run, in the menu before a race and in the
  main menu; also after saving, closing the game and loading
- [ ] Older records keep their faces, also when a new one moves them down; no other picture on those screens is spoiled

## Fast forward (2026-12-13)

- [ ] Holding the touchpad button (PS5, by cable and by Bluetooth), the right stick's button (Xbox) or Tab: menus, races and
  movies go about three times faster, and at the normal speed again at once when let go
- [ ] The music stays as it is, the game's and your own songs, and begins and ends where it should; effects and voices go
  faster and higher; in a movie sound and picture stay together
- [ ] The race clock runs faster too, so a record made with it is as hard or harder, not easier
- [ ] Held while the window is moved: nothing stays fast
- [ ] `fast_forward=6`: still that fast on this PC, also with two players

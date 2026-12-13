# To test by playing

Changes that compile and pass the automatic checks, but that nobody has played yet. Build:
`build/port/cb2.exe` (not the older `cb2.exe` in the main folder). If the game stops, keep
`crash_log.txt`. Delete a line here when it works.

## Library functions with ordinary arguments, no PS1 system or hardware emulation (2026-12-13)

- [ ] The game starts: logos, title, the demo race after a while
- [ ] Intro movie and the ending's movie: picture and sound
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

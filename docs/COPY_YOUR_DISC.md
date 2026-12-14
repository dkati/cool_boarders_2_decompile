# How to copy your disc

The game reads everything from your own Cool Boarders 2 disc, as two kinds of files: `.bin` and `.cue`. This is how to make
them from the disc. You need a PC with a CD or DVD drive; one for USB is fine.

1. Install [ImgBurn](https://www.imgburn.com/) (free). Say no to anything else that an installer offers.
2. Put the PS1 disc in the drive. If Windows opens a window for it, close that.
3. In ImgBurn, choose **Create image file from disc**.
4. Under **Destination**, choose the folder `original_rom` next to `cb2.exe`.
5. Press the large button at the bottom left and wait until it is done. It can take a while.
6. Start `cb2.exe`, or just wait, if it is already asking for the disc: it starts by itself.

You now have a `.cue` and a large `.bin` in `original_rom`. Any names are fine, but do not change them afterwards: the `.cue` has the
name of the `.bin` in it.

## Which disc?

| Disc | Number on it | |
| --- | --- | --- |
| Cool Boarders 2, US version | SCUS-94358 | The game needs this one |
| Cool Boarders 2 - Killing Session, Japan | SLPS-00967 | Not needed. More boards, voices, pictures and videos |
| Cool Boarders 2, European version | SCES-00992 | Not needed. More music and another title screen |

Put all of them into the same folder. The game sees which is which.

## If something is wrong

- **ImgBurn made an `.iso`.** That has no music in it, so this was not a PS1 disc with music, or it was saved in another way. Try again with
  the steps above.
- **It stops, or shows read errors.** Clean the disc, choose a low read speed (4x), or try another drive. Some drives cannot
  read some PS1 discs.
- **Is my copy good?** Start `cb2workshop.exe`, then **Settings**, **Game discs**, **Check discs**. For a copy that you made yourself it can say "An
  unknown copy": drives read music a tiny bit earlier or later, and you cannot hear that. If the game starts and its music
  plays, the copy is fine.

# How Cool Boarders 2 loads its code

The PlayStation has 2 MB of RAM, so the game keeps only one "mode" of code in memory
at a time. Each mode lives in its own file on the disc (an **overlay**) and is loaded
into the same place in memory, replacing the previous one.

## Memory layout

| Address | What |
|---|---|
| `0x80010000` | Main executable `SCUS_943.58`: rodata, then text from `0x800120FC` |
| `0x8004534C` | Main executable data |
| `0x80050278`–`0x8005AB68` | Main executable BSS (zeroed by crt0) |
| `0x8005AB68` | **Overlay load address** (`g_OverlayLoadAddr`) |
| overlay end → `0x801F1E00` | Free memory (heap) for the current mode |

Every overlay starts with a 4-byte word (its mode number), and its entry function
is at `+4` (`0x8005AB6C`).

## Boot sequence

1. `main` (`0x800121B8`) looks up `\INIT.BIN;1` with `CdSearchFile` and stores its
   disc position and size in entry 0 of `g_FileTable` (`0x800580A8`).
2. The main loop loads and runs the overlay for the current mode (mode 0 = INIT first).
3. INIT's entry calls `File_InitTable(g_InitFileNames, 0x144)`: it runs `CdSearchFile`
   on **324 file names** (all overlays, then movies, models, sounds…) and fills
   `g_FileTable[1..323]` with `{CdlLOC pos; u32 size}` (8 bytes each).
4. From then on, files are read **by index** into `g_FileTable`, never by name.
   That's why only `INIT.BIN` is named in the main executable.

## Main loop

```
for (;;) {
    Overlay_Load(state.mode, ...);            // read overlay file into 0x8005AB68
    LoadingScreen_Show(style);                 // loading screen effect
    ...
    style = ovl_entry(&state);                 // jal 0x8005AB6C: run the mode
    ...                                        // overlay writes the next mode into state
}
```

- `Overlay_Load` (`0x800123F8`) takes the file index for the mode from
  `g_OverlayFileIds` and the overlay's end address from `g_OverlayEnds` (used to place
  the heap after it), then calls `File_Read(fileIndex, g_OverlayLoadAddr, 0, 1)`.
- The overlay entry's **return value** selects the loading screen style for
  `LoadingScreen_Show` (`0x800142F0`): 3 → `LoadingScreen_ShowPicture`, 7 → `LoadingScreen_ShowRound`,
  anything else → `LoadingScreen_Wait`. INIT returns 6 (the default).
- The next mode is written by the overlay into the shared state structure passed to it.

## Modes

The mode number equals the file index and the overlay's first word.

| Mode | Overlay | End address | Likely purpose (from names, unconfirmed) |
|---|---|---|---|
| 0 | INIT.BIN | `0x8005F790` | One-time init, builds the file table |
| 1 | MODE_SEL.BIN | `0x80082C80` | Mode select menu |
| 2 | MAIN_SEL.BIN | `0x8007CDB4` | Main menu / character select |
| 3 | BDEDIT.BIN | `0x80063208` | Board editor |
| 4 | VS.BIN | `0x800A3660` | Versus (2 players) |
| 5 | SBC1.BIN | `0x80090DF0` | Snowboard Competition, part 1 |
| 6 | SBC2.BIN | `0x8009B990` | Snowboard Competition, part 2 |
| 7 | FREE.BIN | `0x800A3DC0` | Free ride |
| 8 | COMB.BIN | `0x800A5F08` | Combined event |
| 9 | OMT.BIN | `0x8009C128` | (unknown) |
| 10 | TM.BIN | `0x800A1DD0` | Time trial |
| 11 | HP.BIN | `0x8009BC70` | Half-pipe |
| 12 | BP.BIN | `0x8009FEC8` | Big air |
| 13 | ENDING.BIN | `0x800751F4` | Ending / credits |

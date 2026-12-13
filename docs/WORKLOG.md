# Work log

Every action taken on this project, in order. Newest entries go at the bottom.
Each entry: what was done, the exact commands, the result, and any problems hit.

---

## 2026-12-10 — Session 1: project bootstrap

### 1. Disc image inspected
- Source: user's own copy, `original_rom/Cool Boarders 2.cue` + 21 `.bin` tracks (not committed).
- Track 01 is `MODE2/2352` (data). Tracks 02–21 are CD audio (in-game music).

### 2. Disc filesystem extracted
- Wrote `tools/extract_disc.py`: reads raw 2352-byte sectors, takes the 2048-byte
  user data (offset 24, Mode 2 Form 1), walks the ISO9660 directory tree.
- Command:
  ```
  python -I tools/extract_disc.py "original_rom/Cool Boarders 2 (Track 01).bin" disc
  ```
- **Problem hit:** first run hung. `CDDA/*.DA` entries point at LBAs inside the
  audio tracks, past the end of Track 01, and the reader looped forever on empty reads.
  **Fix:** stop on empty reads; skip any file whose LBA is beyond the data track.
- **Known limitation:** `MOVIE/*.STR` use Mode 2 Form 2 sectors (2324-byte payload);
  the extractor reads them as Form 1, so the extracted movies are not valid.
  Not needed for code work.
- `SYSTEM.CNF`:
  ```
  BOOT=cdrom:\SCUS_943.58;1
  TBC=4
  EVENT=16
  STACK=801FFF00
  ```

### 3. Main executable identified
- `SCUS_943.58` (US release, SCUS-94358)
- SHA1 `0f49672190fead08b59abdcb0122a83864fefe32`
- PS-X EXE header: entry `0x800120FC`, text load `0x80010000`, size `0x40800`
  (ends `0x80050800`), header bss = 0.
- PsyQ library RCS stamps found (Dec 1996, suggests PsyQ SDK 4.0):
  - `$Id: sys.c,v 1.129 1996/12/25 03:36:20 noda Exp $`
  - `$Id: bios.c,v 1.81 1996/12/16 06:24:14 makoto Exp $`
  - `$Id: intr.c,v 1.74 1996/12/04 07:30:16 makoto Exp $`

### 4. Overlays identified
15 code overlays in the disc root, one per game mode. First word is a small ID,
then code starts immediately (no load-address header). Load addresses still TBD:
find the loader in the main exe.

| File | Size | First word |
|---|---|---|
| INIT.BIN | 19496 | 4 |
| MODE_SEL.BIN | 164120 | 5 |
| MAIN_SEL.BIN | 139850 | 6 |
| BDEDIT.BIN | 34464 | 7 |
| BP.BIN, COMB.BIN, ENDING.BIN, FREE.BIN, HP.BIN, OMT.BIN, SBC1.BIN, SBC2.BIN, TM.BIN, VS.BIN | various | 8 |

### 5. Python tooling installed (Windows)
```
python -m venv .venv
.venv/Scripts/python -m pip install "splat64[mips]"
```
Versions: splat64 0.50.1, spimdisasm 1.43.0, rabbitizer 1.16.2.

### 6. splat config generated and first split
```
.venv/Scripts/python -m splat create_config disc/SCUS_943.58
.venv/Scripts/python -m splat split scus_943.58.yaml
```
- Fixed `target_path` from `disc\SCUS_943.58` to `disc/SCUS_943.58`.
- Added `symbol_addrs.txt` with `main_entry = 0x800120FC`.
- splat found `gp = 0x80050274`.
- Result: **801 functions**, ~59k lines of asm in `asm/283C.s`.
- splat suggested rodata file splits at `0x1554`, `0x1A88`, `0x2024`, `0x22E0`
  (not yet applied).
- **Known issue:** the estimated text start (`0x283C`) is too early. `0x80012040`
  onward is a jump table being disassembled as `lb` instructions. Needs fixing.

### 7. Build system
- `Makefile`: assembles `asm/**/*.s` with `mips-linux-gnu-as`, links with the
  splat linker script, `objcopy -O binary`, then checks SHA1 against `scus_943.58.sha1`.
- `.gitignore` excludes `original_rom/`, `disc/` (copyrighted) and generated files.

### 8. Build environment decision
- Chose WSL Ubuntu (over Docker) for building.
- Status at end of this step: Ubuntu not yet installed in WSL; build not yet verified.

### 9. Version control
- `git init -b main`; added `.gitattributes` (`* text=auto eol=lf`) so Makefile and
  asm keep Unix line endings when built under WSL.
- Added `requirements.txt` pinning the splat/spimdisasm/rabbitizer versions above.
- Added `*.d` (splat dependency file) to `.gitignore`.
- Verified no game data is tracked.
- From here on, every step gets a WORKLOG entry and a commit.

### 10. Repository moved to GitHub
- Project moved to `cool_boarders_2_decompile/`, remote
  `https://github.com/dkati/cool_boarders_2_decompile.git` (commits `9dd4fa8`, `324202b`).
- Re-checked: only source/config files tracked, no game data.

### 11. WSL Ubuntu setup (blocked)
- `wsl --install -d Ubuntu --no-launch` → "Ubuntu is already installed" (app package
  present, distro not registered).
- `ubuntu.exe install --root` → registered distro `Ubuntu` (WSL 2) with root as default
  user, so packages can be installed without an interactive password.
- Next command (`apt-get install binutils-mips-linux-gnu make python3-venv`) failed before
  running: `Wsl/Service/E_UNEXPECTED` ("Catastrophic failure"). `wsl --shutdown` fails with
  the same error.
- Restarting `WslService` needs an elevated shell. Waiting on the user to restart it
  (or reboot).

### 12. WSL Ubuntu still failing after service restart
- User restarted `WslService`. `apt-get install` in Ubuntu still fails with `E_UNEXPECTED`.
- Diagnosis: `wsl --version` = WSL 2.3.24.0, kernel 5.15.153.1-2. The `docker-desktop`
  distro starts fine (`uname -r` works), so the WSL VM is OK; only the Ubuntu distro fails.
- `wsl --unregister Ubuntu` + `ubuntu.exe install --root` (empty distro, nothing lost),
  run both from the app and from a normal PowerShell terminal: registration logs
  `E_UNEXPECTED` twice, then "Installation successful", but the distro still can't start.
- Conclusion: creating/starting new distros is broken on this WSL version. Not yet resolved.

### 13. WSL updated, Ubuntu working
- User ran `wsl --update` (admin). Now WSL 3.0.5.0, kernel 6.18.58.1-1.
- The `Ubuntu` distro registered in step 12 now starts: Ubuntu 26.04.1 LTS.

### 14. Build tools installed in Ubuntu
```
wsl -d Ubuntu -u root -- apt-get install -y binutils-mips-linux-gnu make python3-venv python3-pip
```
- GNU assembler 2.45.90, GNU Make 4.4.1, Python 3.14.4.
- Python venv at `~/.venvs/cb2` *inside* Ubuntu (faster than on `/mnt/c`):
  ```
  python3 -m venv ~/.venvs/cb2
  ~/.venvs/cb2/bin/pip install -r requirements.txt
  ```
  Same versions as Windows: splat64 0.50.1, spimdisasm 1.43.0, rabbitizer 1.16.2.
- Note: when calling `wsl` from Git Bash, set `MSYS_NO_PATHCONV=1`, otherwise
  `/mnt/c/...` paths get rewritten and WSL reports `ERROR_PATH_NOT_FOUND`.

### 15. First build: mismatch, then matching ✅
- Re-ran `make split` under Linux (so generated files have LF endings), then `make`.
- **First result: FAILED.** Built exe was 266256 bytes vs 266240 (16 bytes larger).
  First differences at file offset ~0x1470 (rodata): code pointers off by exactly 4.
- **Cause:** splat's linker script put `. = ALIGN(., 16)` after each section. The
  original text section starts at `0x8001203C` (not 16-aligned), so padding shifted
  all code by 4 bytes, and later sections further.
- **Fix** in `scus_943.58.yaml`:
  ```yaml
  ld_align_section_vram_end: False
  ld_align_segment_vram_end: False
  ```
- Also added `--no-warn-rwx-segments` to `LD_FLAGS` (RWX warning is meaningless for a PS1 exe).
- **Result:** `build/SCUS_943.58: OK`. Clean rebuild is byte-identical to the original
  (SHA1 `0f49672190fead08b59abdcb0122a83864fefe32`).
- Build command used:
  ```
  wsl -d Ubuntu -u root -- bash -c 'cd "<repo>" && make split PYTHON=~/.venvs/cb2/bin/python && make PYTHON=~/.venvs/cb2/bin/python'
  ```
- Remaining harmless assembler warning: `include/macro.inc:14: Warning: missing .end`
  (around `main_entry`, which splat ends with `enddlabel`). To clean up later.

### Next steps (as of step 15)
1. Fix the code/data boundary (text really starts after the jump tables at `0x80012040`).
2. Apply splat's suggested rodata splits (`0x1554`, `0x1A88`, `0x2024`, `0x22E0`).
3. Identify PsyQ 4.0 library functions by signature and name them.
4. Find the overlay loader and the overlays' load addresses; add them as segments.
5. Pick the compiler (PsyQ 4.0 era GCC) and set up `maspsx` for C matching.

---

## 2026-12-10 — Session 1 (cont.): section boundaries

### 16. Startup code (crt0) analysed
The entry point `0x800120FC` is the PsyQ startup stub. Reading its instructions:
- Clears memory `0x80050278`–`0x8006AB68` → **BSS**, size `0x1A8F0` (the exe header
  says bss = 0; the startup code clears it itself).
- Sets `gp = 0x80050274`, stack top from `0x80050278`/`SYSTEM.CNF`.
- `jal 0x8003CA4C` → **InitHeap**, then `jal 0x800121B8` → **main**.
- Words at `0x800121A4`–`0x800121B4` (`0x4D`, `0x00200000` ×4) are crt0 data inside
  the stub, not instructions.

### 17. Real section boundaries
- `0x80012040`–`0x800120FC` is a jump table (entries point at `0x80044D08`… inside code),
  and `0x8001203C` is rodata padding. PsyQ's layout is rodata → text → data, so
  **text starts at the entry point** `0x800120FC` (file `0x28FC`), not `0x283C`.
- Last code: `func_80045300` returns at `0x80045344`; what follows is tables.
  **Data starts at `0x8004534C`** (file `0x35B4C`), not `0x35BA8`.

| Section | File offset | VRAM |
|---|---|---|
| rodata | `0x800` | `0x80010000` |
| text | `0x28FC` | `0x800120FC` |
| data | `0x35B4C` | `0x8004534C` |
| bss | (not in file) | `0x80050278`–`0x8006AB68` |

- File bytes `0x40A78`–`0x41000` are zero padding to a 2048-byte boundary that overlaps
  the start of BSS. Kept inside the data subsegment for now so the file still matches;
  `bss_size` not set yet.

### 18. Config changes
- `scus_943.58.yaml` subsegments now `[0x800 rodata] [0x28FC asm] [0x35B4C data]`.
- Applied splat's rodata file-split suggestions: `0x1554`, `0x1A88`, `0x2024`, `0x22E0`
  (rodata now in 5 files, matching source-file boundaries).
- `symbol_addrs.txt`: `main_entry` renamed `__SN_ENTRY_POINT`; added `main`
  (`0x800121B8`) and `InitHeap` (`0x8003CA4C`).
- Rebuilt after each change: `build/SCUS_943.58: OK` (still byte-identical).
- splat now notes "rodata segment may belong to the text segment 28FC" for all 5
  pieces; expected, since everything is still one big asm file. Resolves as text gets
  split into files.

### 19. BIOS call stubs named (47 functions)
- PsyQ BIOS wrappers have a fixed 3-instruction shape:
  `addiu $t2, $zero, 0xA0|0xB0|0xC0` / `jr $t2` / `addiu $t1, $zero, <n>`.
- Found all 47 with a regex over `asm/28FC.s` (one-off Python, run from the repo root).
- Named each from the table + function number (psx-spx BIOS function list), using
  PsyQ's library names: e.g. A0:39 `InitHeap`, A0:44 `FlushCache`, A0:3F `printf`,
  A0:2A `memcpy`, B0:08 `OpenEvent`, B0:15 `PAD_init`, B0:16 `PAD_dr`, B0:32–36
  `open/lseek/read/write/close`, B0:4A–4C `InitCARD2/StartCARD2/StopCARD2`,
  C0:02/03 `SysEnqIntRP/SysDeqIntRP`. Full list in `symbol_addrs.txt`.
- Library code region: the stubs sit between `0x8003CA4C` and `0x80045284`, so the
  PsyQ libraries are most likely linked from about `0x8003C000` to the end of text.
- Rebuilt: `build/SCUS_943.58: OK`.

### 20. Correction to step 16 (BSS size)
- Misread the crt0 end address: `lui $v1, 0x8006` + `addiu $v1, 0xAB68` sign-extends
  `0xAB68` (= -0x5498), so the end is **`0x8005AB68`**, not `0x8006AB68`.
- **BSS is `0x80050278`–`0x8005AB68` (size `0xA8F0`)**, and that end address is exactly
  where overlays are loaded (step 21).

### 21. Overlay load address found
- `main()` (`0x800121B8`) calls `func_800424DC(&file, "\INIT.BIN;1")` (looks like
  PsyQ `CdSearchFile`), stores the result in `D_800580A8`/`D_800580AC`, then loops:
  `func_800142F0(mode)` (probably loads the mode's overlay) and `jal 0x8005AB6C`.
- `0x8005AB6C` is past the end of the exe, i.e. inside a loaded overlay: **all overlays
  load at `0x8005AB68`**, ID word at +0, entry at +4.
- Verified by placing each overlay at `0x8005AB68` and checking every `jal`: they land
  inside the overlay itself or in main's text (a few "other" hits are data words).
- Only `INIT.BIN` is named in the main exe; the others are loaded some other way
  (by sector or from names inside overlays). To investigate.

### 22. Overlays added to the build
- `tools/gen_overlay_configs.py disc` writes `ovl/<name>.yaml` for all 14 overlays,
  `ovl/<name>.symbols.txt` (per-overlay symbols, created once, never overwritten) and
  `ovl/overlays.sha1`. Layout per overlay: `[0x0 rodata]` (ID word) `[0x4 asm]`
  `[text_end data]`.
- **Problems hit and fixes:**
  1. ID word came out after the code (data sections link last) → made it `rodata`.
  2. `data_path` is relative to `asm_path` → `data_path: data`.
  3. Data at the end of 10 overlays disassembled as 64-bit MIPS ops (`dsra32`, `daddu`),
     which the R3000 assembler rejects; also undefined `D_` symbols at link time.
     → split data off at **text end = last `jr $ra` + 8**. "First invalid instruction"
     is not reliable: `MODE_SEL` and `ENDING` contain hand-written asm with an inline
     constant (`0x00FFFFFF`) in the middle of code.
  4. `MAIN_SEL.BIN` is `0x2224A` bytes (not a multiple of 4); splat dropped the last 2
     bytes → added a raw `bin` subsegment for the partial word, plus a Makefile rule
     (`ld -r -b binary`) to link `assets/*.bin`.
- Makefile: `make split` splits main + all overlays; `make` builds and checks all 15.
- `.gitignore`: added `ovl/*.undefined_*_auto.txt` (generated).

### 23. Result: everything matches ✅
```
build/SCUS_943.58: OK
build/ovl/{INIT,MODE_SEL,MAIN_SEL,BDEDIT,BP,COMB,ENDING,FREE,HP,OMT,SBC1,SBC2,TM,VS}.BIN: OK
```
Function counts (all still asm): main 798; overlays 3428 (init 8, mode_sel 113,
main_sel 126, bdedit 82, bp 345, comb 349, ending 63, free 341, hp 334, omt 326,
sbc1 316, sbc2 330, tm 349, vs 346). The big race-mode overlays have very similar
counts, so they likely share most of their source files; unique code is much less than
the total.

### Next steps (as of step 23)
1. Identify the remaining PsyQ library functions (needs PsyQ 4.0 signatures).
2. Find shared code between overlays (same functions linked into several overlays).
3. Find how non-INIT overlays are loaded (`func_800142F0`).
4. Pick the compiler (PsyQ 4.0 era GCC) and set up `maspsx` for C matching.

---

## 2026-12-11 — Session 1 (cont.): PsyQ library identification

### 24. PsyQ signatures downloaded (user approved)
- Source: https://github.com/lab313ru/psx_psyq_signatures ("Signatures for Playstation 1
  PsyQ LIB/OBJ files in JSON form"), commit `e9e46e7`. Masked byte patterns per library
  object + label offsets; PsyQ versions 2.6 to 4.7.
  ```
  git clone --depth 1 https://github.com/lab313ru/psx_psyq_signatures.git third_party/psx_psyq_signatures
  ```
- `third_party/` added to `.gitignore` (not republished in this repo).

### 25. Signature matcher
- `tools/match_psyq_sigs.py`:
  - `score`: tries every PsyQ version on a binary, reports objects/bytes matched.
  - `match --out FILE`: writes symbol_addrs lines for one version.
- Rules: skip signatures with < 16 fixed bytes; matches must be 4-aligned and unique in
  the binary; on overlap keep the longer signature; equal-length different objects at
  one spot are skipped as ambiguous; `loc_*` labels ignored.
- Naming: file-static helpers (`text_B4`…) and duplicate names (`memclr` in three
  LIBETC objects, LIBCD's private `memcpy`, LIBGPU's `memset`) get the object name as
  prefix (`intr_vb_memclr`, `iso9660_memcpy`, `sys_memset`); LIBC keeps plain names.
  Object names starting with a digit get a `_` (`_2mbyte_text_B4`): first attempt
  produced `2mbyte_text_B4`, which the assembler rejects.
- crt0 aliases (`stup0/1/2`) dropped in favour of `__main` / `__SN_ENTRY_POINT`.

### 26. Library version: **PsyQ 3.7** (not 4.0)
Score on `SCUS_943.58` (rodata+text+data from file offset `0x800`):

| PsyQ | objects | bytes |
|---|---|---|
| 3.5 | 131 | 33160 |
| 3.6 | 137 | 35212 |
| **3.7** | **250** | **144076** |
| 4.0 | 232 | 115320 |
| 4.1–4.7 | 110–130 | ≤ 30620 |

- Every 4.0 match is also a 3.7 match (same place, same object), and 3.7 has 18 more
  (LIBCD 5, LIBGPU 3, LIBGTE/LIBGS/LIBAPI/LIBSPU/LIBCARD 2 each). → linked with **3.7**,
  consistent with the Dec 1996 RCS dates. Earlier "probably 4.0" guess was wrong.
- Matched by library (3.7): LIBGTE 100 objects (67 KB), LIBGS 38 (19 KB), LIBGPU 5
  (24 KB), LIBCD 16 (16 KB), LIBSPU 18, LIBAPI 36, LIBC 15, LIBCARD 11, LIBETC 6,
  LIBSN 3, LIBSND 1, 2MBYTE.OBJ (crt0).
- Overlays: almost no library code (INIT/MAIN_SEL/BDEDIT/BP: 0; MODE_SEL, ENDING:
  3 small objects each, the hand-written asm seen in step 22).

### 27. Names applied
- `symbols_psyq.txt` (generated, 978 symbols) added to `symbol_addrs_path` of the main
  config and every overlay config (overlay calls into the libraries get names too).
- Signatures agreed with 41 of the 49 hand-named symbols. 5 differed; took the library's
  real names: `ChangeClearPAD`, `InitPAD2`, `StartPAD2`, `StopPAD2`, `PAD_init2`.
  `func_800424DC` confirmed as `CdSearchFile` (guess in step 21).
- `symbol_addrs.txt` now only holds names the signatures don't cover: `main`,
  `CdRemove` (A0:72), `puts` (B0:3F).
- Rebuilt: main exe + all 14 overlays **OK**.

### 28. Map of the main executable
- splat now finds 1175 functions in main (signature labels split out file-static ones):
  980 named, 195 unnamed.
- **Game code: `0x8001228C`–`0x8001F5DC`, 163 functions (~53 KB).**
- **PsyQ libraries: `0x8001F5DC` (`rsin`, LIBGTE) to end of text.** ~32 unnamed functions
  sit between matched objects; likely library code not in the signature set.
- So the game's own logic is mostly in the overlays; the main exe is a small core
  (main loop, overlay loading, shared helpers) plus the SDK.

### 29. How overlays are loaded (written up in `docs/overlays.md`)
- `func_800142F0` (first guess for the loader) is a **loading screen** dispatcher:
  `VSync`, then style 3 → `func_80015508`, 7 → `func_800143E0`, else `func_80014388`
  (all draw with LIBGPU and call `rand`). Named `LoadingScreen_Show`.
- `func_80013C70`, shared by those three, works on a table of 32-byte records with
  `DrawSync`; a screen-effect helper, not a loader. Dead end.
- Worked back from the CD library instead: `CdSearchFile` callers are `main`,
  `func_80013AA0`, `func_80016EE4`, `func_8001E8E0`, `func_8001E968`, `func_8001EA54`.
- `INIT.BIN` data holds every overlay name, plus a 324-entry name pointer table at
  `0x8005F280`. INIT's entry calls `func_80013AA0(table, 0x144)`, which runs
  `CdSearchFile` on names 1..323 and stores `{pos, size}` at `0x800580A8 + i*8`.
  → `File_InitTable`, `g_FileTable`, `g_InitFileNames`.
- `func_800123F8(mode, …)` (first call in main's loop) copies two 14-word tables from
  rodata `0x80010078` / `0x800100B0`, then calls `func_80013B60(ids[mode],
  *(0x80010030) = 0x8005AB68, 0, 1)`. → `Overlay_Load`, `File_Read`,
  `g_OverlayFileIds`, `g_OverlayEnds`, `g_OverlayLoadAddr`.
- Decoded the tables (one-off Python reading `disc/`): mode n → file n → the overlay
  whose first word is n (0 INIT, 1 MODE_SEL, 2 MAIN_SEL, 3 BDEDIT, 4 VS, 5 SBC1, 6 SBC2,
  7 FREE, 8 COMB, 9 OMT, 10 TM, 11 HP, 12 BP, 13 ENDING). `g_OverlayEnds[n]` = load
  address + overlay size (matches the file sizes).
- **Correction:** the overlay entry's return value is the loading-screen style, not
  the next mode (INIT returns 6 = default style). The next mode goes through the
  state struct passed to the entry.
- Added the names to `symbol_addrs.txt` / `ovl/init.symbols.txt`. Rebuilt: all 15 OK.

### 30. Code shared between overlays
- `tools/find_shared_funcs.py`: normalises each function's asm (keeps mnemonics,
  registers, constants; replaces `func_`/`D_`/`jtbl_`/`.L` names and `%hi/%lo(...)`
  with a placeholder, since the same code lands at different addresses), hashes it,
  and groups identical bodies across main + all overlays. `--csv` lists every group.
- **Bug hit:** first run only read one overlay with a blank name (Windows `glob`
  returns backslash paths). Then branch labels were not masked: `\b` before `.L` never
  matches. Fixed with `(?<![\w.])`. Before the fix it reported only 89 shared bodies.
- **Result** (functions with ≥ 4 instructions):
  - 4422 functions → **2087 distinct bodies** (2335 are copies).
  - **312,040 distinct instructions** to decompile, out of 637,029 in total (49%).
  - 189 bodies are in all 9 race overlays (BP, COMB, FREE, HP, OMT, SBC1, SBC2, TM, VS).
  - Functions unique to each race overlay: OMT 15, SBC1 14, COMB 22, FREE 24, BP 32,
    VS 38, TM 58, HP 88, SBC2 97. The rest of each (~230–325) is shared.
  - Non-race binaries are mostly unique: main 1009/1022, BDEDIT 82/82, INIT 8/8,
    MAIN_SEL 104/126, MODE_SEL 70/112, ENDING 22/62.
- Takeaway: the race engine is one codebase linked into each race mode. Decompile it
  once (e.g. from COMB, which has the most shared bodies) and reuse the C for the rest.

### 31. Main exe text split into crt0 / game / psyq
- Correction to step 17: PsyQ's `__main` (`jr $ra; nop`, from 2MBYTE.OBJ) is at
  `0x800120F4`, so **text starts at `0x800120F4`** (file `0x28F4`), 8 bytes before the
  entry point. The jump table before it belongs to PsyQ `sprintf`.
- New text subsegments in `scus_943.58.yaml`:
  - `[0x28F4, asm, crt0]` → `asm/crt0.s` (2MBYTE.OBJ: `__main`, `__SN_ENTRY_POINT`)
  - `[0x29B8, asm, game]` → `asm/game.s` (game code, `main` … `0x8001F5DC`)
  - `[0xFDDC, asm, psyq]` → `asm/psyq.s` (PsyQ 3.7 libraries, from `rsin`)
- `tools/find_shared_funcs.py` updated to read the three files.
- Rebuilt: all 15 OK. Known harmless warning: `asm/crt0.s: missing .end` (crt0 ends
  with data words, see step 16).

### 32. C toolchain downloaded (user approved)
- **GCC 2.7.2 for PSX**: `gcc-2.7.2-psx.tar.gz` (3,424,149 bytes) from
  https://github.com/decompals/old-gcc release `0.17`, extracted to
  `third_party/gcc-2.7.2-psx/` (`cc1`, `cpp`, `gcc`, …; static i386 Linux binaries).
  sha256 of the archive `500a459b3485e885a8d302cac23c2a4632f3900e03a09153f6190699fd723571`.
  ```
  gh release download 0.17 -R decompals/old-gcc -p gcc-2.7.2-psx.tar.gz -D third_party
  mkdir -p third_party/gcc-2.7.2-psx && tar -xzf third_party/gcc-2.7.2-psx.tar.gz -C third_party/gcc-2.7.2-psx
  ```
  `cc1` banner: "GNU C 2.7.2 [AL 1.1, MM 40] Sony Playstation".
- **maspsx** (ASPSX emulation for GNU as): https://github.com/mkst/maspsx, commit `2ef6e9c`.
  ```
  git clone --depth 1 https://github.com/mkst/maspsx.git third_party/maspsx
  ```
- Both live in `third_party/` (git-ignored).

### 33. Toolchain settings
- **`-G0`**: neither `asm/game.s` nor the race overlays use `$gp` (0 hits), so no
  small-data section.
- **`--aspsx-version=2.56`**: the game loads small constants with `addiu` (`li`
  0..32767 → `addiu` starts at ASPSX 2.56 per the maspsx table); fits PsyQ 3.7.
  2.67 is the fallback if something won't match.
- cc1 flags: `-quiet -O2 -G0 -mcpu=3000 -mgas -msoft-float -fno-builtin`.
- No maspsx INCLUDE_ASM reordering hack needed (only matters with non-zero `-G`).

### 34. C build pipeline
- Makefile rule: `cpp | cc1 | maspsx | mips-linux-gnu-as` for `src/*.c`; C objects
  rebuild when any `include/*.h` changes.
- `scus_943.58.yaml`: game subsegment changed from `asm` to `c` → splat generated
  `src/game.c` (163 `INCLUDE_ASM` lines) and `asm/nonmatchings/game/*.s`.
- New `include/common.h`: PsyQ-style types (`s8`…`u32`, `u_char`…`u_long`) and
  `INCLUDE_ASM_USE_MACRO_INC`.
- **Problems hit and fixes:**
  1. `parse error before string constant` on every `INCLUDE_ASM` line. Cause: the 1997
     32-bit `cpp` can't stat files on `/mnt/c` ("Value too large for defined data
     type", EOVERFLOW from 64-bit inode numbers), so `common.h` was never read.
     → use the host `cpp` (GCC 15.2) with `-nostdinc -undef`; cc1 is still 2.7.2.
  2. Link errors: rodata jump tables reference `.L` labels inside functions that are
     now `INCLUDE_ASM`'d. `labels.inc` declares `jlabel` local, `macro.inc` global.
     → `#define INCLUDE_ASM_USE_MACRO_INC 1` in `common.h`.
  3. Stale `game.o` after editing `common.h` → added header dependency to the C rule.
- With every game function still `INCLUDE_ASM`: all 15 binaries OK.

### 35. First functions decompiled to C ✅
Eight small game functions written in C in `src/game.c`, all **matching on the first try**:

| Function | C |
|---|---|
| `func_8001EC68(s32)` | `D_8005802C = arg0;` |
| `func_80018264()` | `D_80047D10 = 0; D_80047D14 = 0;` (s16, s32) |
| `func_8001B59C()` | `D_80047D18[0] = 0; D_80047D18[1] = 0;` |
| `func_8001EC50(s32, s32)` | `D_80058B14 = arg0; D_80058B16 = arg1;` (s16 globals) |
| `func_8001B5B4(s32, s32)` | swap value into `D_80047D18[index]`, return the old one |
| `func_800178AC()` | `StopCARD();` |
| `func_8001E8C0()` | `CdInit();` |
| `func_8001C0D4(s32 *)` | `for (i = 15; i >= 0; i--) arg0[i] = 0;` |

- Checked the C really is compiled (not `INCLUDE_ASM`): 155 placeholders left, and
  cc1's output for `func_8001C0D4` is the original loop (`li 15`, `addu 60`, `bgez`).
- Clean rebuild: all 15 binaries OK.
- This confirms the toolchain guess: **GCC 2.7.2 + ASPSX 2.56 + `-O2 -G0`**.
- Progress: main game code 8 / 163 functions in C. Overlays: 0 (still asm).

### 36. m2c and asm-differ installed (user approved)
```
git clone --depth 1 https://github.com/matt-kempster/m2c.git third_party/m2c            # c632946
git clone --depth 1 https://github.com/simonlindholm/asm-differ.git third_party/asm-differ  # 0dd09af
~/.venvs/cb2/bin/pip install colorama watchdog levenshtein cxxfilt graphviz
```
(deps also added to `requirements.txt`; `expected/` added to `.gitignore`.)
- `diff_settings.py` (repo root): asm-differ compares `disc/SCUS_943.58` with
  `build/SCUS_943.58` using `build/scus_943.58.map`, arch `mipsel`, objdump
  `mips-linux-gnu-objdump`. Main exe only for now.
  `~/.venvs/cb2/bin/python third_party/asm-differ/diff.py --format plain <func>`
- `tools/m2c.sh <func>...`: m2c first draft for functions in `asm/nonmatchings/`.
- `tools/check_funcs.py [unit]`: compares every game function original vs built (bytes
  and address, via the map), lists mismatches and "N/163 in C". The first function
  reported as *moved* is the one whose size changed.
- Gotcha: `wsl -- bash -c "..."` passes through another shell that expands `$var`;
  loops go in a script file instead.

### 37. Workflow test: File_InitTable
- m2c draft was close. First C version used `CdlLOC` struct assignment → compiler
  emitted unaligned `lwl/lwr/swl/swr`; original uses `lw/sw`. → `FileEntry.pos` is a
  `u32` and the copy is `*(u32 *)&file.pos`. Then it matched.
- Added `include/psyq.h` (CdlLOC, CdlFILE, Cdl command numbers, libcd/libcard prototypes).

### 38. 11 more functions → 20/163 in C, all matching
- Batch from m2c drafts: `func_8001728C` (CdlPause), `func_80013B30` (seek to file
  `index`), `func_80015F68`/`func_80015F98` (set/clear a u16 flag), `func_80017044`
  (CdlSeekP), `func_8001787C` (InitCARD/StartCARD/_bu_init), `func_80018230`,
  `func_8001A3DC` (byte copy), `func_8001C0F4` (GameState init: clear 16 words, set
  `unk8` to -1/0, return 3), `func_8001DA98`/`func_8001DAD4` (search 3 records).
- First build FAILED. `check_funcs.py`: `func_80015F68` was 4 bytes short (compiler
  hoisted `li -1` into a delay slot). Tried 3 variants with a scratch compile script;
  the early-return form (`if (flag != 0) return -1; flag = 1; return 0;`) matches.
- Next: `func_8001DA98` moved. Diff showed the record is **12 bytes** (stride `0xC`,
  m2c's `+= 0xC` was bytes, I misread it as elements) and the original uses a
  `result = -1` variable with `break`, not `return` inside the loop. Fixed both.
- Result: `game: 20/163 functions in C, 0 mismatching`; all 15 binaries OK.
- `GameState` (main's struct passed to overlays) introduced with `mode`, `unk4`, `unk8`.
- Skipped `func_800166A4`: it writes a BSS array (`0x80058CC8`) that has no symbol yet
  (BSS isn't a splat segment). Needs `bss_size` / BSS symbols first.

### 39. BSS array named; func_800166A4 decompiled
- `func_800166A4` fills a 64-byte BSS array backwards from `0x80058D07` (its last byte,
  the only address the asm references), so the array start had no symbol.
  → `D_80058CC8 = 0x80058CC8; // size:0x40` in `symbol_addrs.txt`; splat then writes
  it to `undefined_syms_auto.txt`. (splat never overwrites an existing `src/*.c`.)
- Took 3 tries: indexing the array → address recomputed each pass; pointer walk →
  right instructions but wrong order/registers. Compiled 9 variants with a scratch
  script (cpp | cc1 | maspsx | as | objdump on a snippet). Match = a `u8 value = 0xFF`
  variable assigned first, and `for (i = 63, p = &arr[63]; ...)`.

### 40. 10 more functions → 31/163 in C, all matching
- `func_8001BF08`, `func_8001742C` (`x == 1 || x == 2` compiles to `(x - 1) < 2U`),
  `func_80015FC8` (all SPU voices off, `CdlSetmode` speed|size1),
  `func_80013C24` (retry `CdlSetmode` until it succeeds), `func_80017B18` (TestEvent ×4),
  `func_8001ADC8` (copy 256-colour CLUT + 8 KB of 8-bit pixels into an `Image8`),
  `func_8001E560` (copy a string up to 256 bytes), `func_8001F150` (**heap setup**:
  align start/end to 16, write the first `HeapBlock` header, size = end - start - 16),
  `func_8001C628` (GameState init for mode 3, reads file 0x56), `func_8001E414`.
- 9 matched first try. `func_8001F150` differed only in instruction order; 10 variants
  later: the original rounds in two statements, `start += 15; start &= ~15;`.
- `include/psyq.h` grew: `CdlSetmode`, `CdlModeSpeed`, `CdlModeSize1`, `CdControl`,
  `SpuSetKey`/`SpuOff`, `TestEvent`.
- Result: `game: 31/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 41. 9 more functions → 40/163 in C, all matching
- `func_80014388` (wait loop: rand + VSync until a counter runs out),
  `func_80016220` (returns the CD/sound busy flag), `func_80017A00` (close 8 events in a
  critical section), `func_80017AC0` / `func_80017A58` (first fired of 4 events / wait
  for one), `func_80016804` (reset 16 8-byte records), `func_800181D4` (**checksum**,
  seed `0x6B383658`, probably for memory card saves), `func_8001B64C`,
  `func_800166DC` (push a byte into the 64-slot ring buffer at `D_80058CC8`,
  `% 64` compiles to the sign-fixup sequence).
- Fixes found with asm-differ and scratch compiles:
  - `D_80050568` must be `volatile u16`: the original re-reads it with `lhu` + manual
    sign extension; non-volatile gets folded into `lh`. It's changed by an interrupt
    callback, so volatile is the true type.
  - `Unk8.unk0` is an `s32` (`sw` of 0xFF), not a byte.
  - `func_80017A58` is `for (;;) { for (i = 0; i < 4; i++) if (...) return i; }`.
  - Checksum masks both shift counts: `(c << (i & 31)) | (c << ((32 - i) & 31))`,
    with `c` an `s32` (a `u8` local adds an extra `andi 0xff`).
- Put back to `INCLUDE_ASM`: `func_800139C4` (swaps bytes to mirror two 4096-byte
  rows). Logic and instruction order match, but register allocation differs
  (target keeps the left pointer in `a0`, the counter in `a1`). 12 variants tried; later.
- Result: `game: 40/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 42. 8 more functions → 48/163 in C, all matching
- Found in rodata: `D_80010C44` = `"ORGBOARD"` (save-file magic), `D_80010200` =
  `"\LOAD\LOAD.DAT;1"`.
- `func_8001579C`: shows one of **11 random loading screens** from LOAD.DAT
  (`rand() % 11`, 0x26 sectors each) via `func_8001EA54(name, 0, sector, count)`.
- `func_8001B1AC`: **save check**: 0 = OK, -1 = no "ORGBOARD" header, -2 = checksum
  (`func_800181D4` over 0x2200 bytes from +0x10) differs from the word at +0xC.
- `func_80018604`: adds a black 320x240 `TILE` to an ordering table. Matched first try
  with the real PsyQ libgpu macros (`setTile`, `setRGB0`, `setXY0`, `setWH`, `addPrim`
  on the `P_TAG` bitfield struct), now in `include/psyq.h`.
- `func_800173C0` (when CD audio stops, `CdlPlay` again from `D_80050690`),
  `func_8001BFFC`, `func_8001C068` (count down one of two counters),
  `func_8001EB28`, `func_8001C67C`.
- Fixes: `func_8001579C` needs the `rand() % 11` result in a local; the save check
  matched only with `u8 *magic = D_80010C44; u8 *save = data;` locals;
  `func_8001E968` takes 3 args (arg0 passed straight through); `func_8001C6EC`
  takes the `GameState *`. Rule of thumb: if `a0` survives untouched to a call, the
  callee receives it.
- Gotcha: a `\"` inside a Python heredoc string broke the edit script; edit
  scripts now go in a scratch .py file.
- Result: `game: 48/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 43. 6 more functions → 54/163 in C, all matching
- `func_80012378`: **shutdown** (clear CD/draw callbacks, all SPU voices off, SpuQuit,
  close card files, ResetGraph(3), CdFlush, StopPAD, PadStop, StopCallback). Probably
  run before leaving the game / loading an executable.
- `func_8001E8E0`: **read a whole CD file** into a buffer (CdSearchFile, CdlSetloc,
  CdRead of `(size + 0x7FF) >> 11` sectors at double speed, retry until CdReadSync OK).
- `func_80018150`: open a memory card file for writing, creating it with `blocks`
  (`open(name, (blocks << 16) | 0x200)`) if it doesn't exist.
- `func_8001BA78`: close both card file handles (`D_80050698`/`D_8005069C`, -1 = closed).
- `func_80012AE8`: add a 16x16 sprite (`SPRT_16`, code 0x7C) shaded by one grey value.
  Colours are written b, g, r: `r0 = g0 = b0 = shade` (right to left).
- `func_8001B5D0`: per-player countdown in `D_80047D18[2]`.
- Fixes: delay slot in `func_80018150` matched with the structured
  `if (fd < 0) fd = create...; if (fd >= 0) { close; ... }` form.
- Parked `func_80013A20` (mirror of 4-bit pixel rows, nibbles swapped): the sibling of
  `func_800139C4` with the same register-allocation mismatch. Both stay asm for now.
- psyq.h: libcd read functions, callbacks, `SPRT_16`, `ResetGraph`, `SpuQuit`,
  `PadStop`/`StopPAD`/`StopCallback`, `open`/`close`.
- New scratch helper `d.sh <func>...` runs asm-differ through WSL without `$` quoting
  problems.

### 44. 7 more functions → 61/163 in C, all matching
- More save formats in rodata: `D_80010300` = "CB2ASAVE" (main save, 7 bytes compared),
  `D_80010A18` = "GHOSTDAT" (ghost replay), next to `"bu00:BASCUS-94358BOARDn"`.
  - `func_80018768`: check CB2ASAVE (checksum of 0x10 bytes at +0xC vs +8).
  - `func_8001A608`: check GHOSTDAT header (0xC bytes) and optionally the body
    (offset at +0xC, size at +0x10, checksum at +0x14).
- `LoadingScreen_Show(type)`: set CD mode, VSync(3), then type 3 → `func_80015508`,
  7 → `func_800143E0(0, D_80058090)`, anything else → default wait loop.
- `func_80012950`: free-size `SPRT` (code 0x64); `func_8001BF48`: wait up to `tries`
  frames for a display status, then enable the display.
- Sound (done before the user asked to skip sound): `func_80015D84` (voice volume)
  and `func_80015E18` (play sound effect `id`). Lessons: `x * 32` loads with `lh`
  where `x << 5` uses `lhu`; `right = left = left` copies through memory.
- Parked `func_80015EC8` (CdMix volumes): parameter register copies don't match.
- **User decision:** skip music/sound functions until the rest of the game is
  decompiled; sound gets done at the final (PC port) stage.
- Result: `game: 61/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 45. 2 more functions → 63/163; File_Read understood but parked
- Batch picker (scratch `pick.sh N`) now skips parked and sound functions (Spu*, Ss*,
  CdMix, the volume globals), per the user's decision.
- `func_80012B6C`: add a **texture-page change** (`DR_TPAGE`, GP0 `0xE1`). Mask is
  `0x27FF` if `GetGraphType()` is 1 or 2, else `0x9FF`, written as one `?:` expression;
  matched only with `DR_TPAGE *tp = p++; ... return p;`.
- `func_8001DD60`: semi-transparent 16x16 `TILE_16` at menu grid (col, row) at
  x = col*16 + 120, y = (row+1)*22 + 60, followed by a tpage prim.
- psyq.h: `TILE_16`, `DR_TPAGE`, `setTile16`, `getcode`, `setSemiTrans`, `GetGraphType`.
- **`File_Read` is a request queue**, not a direct read: 20 `FileRequest` slots of 32
  bytes at `D_800502EC` (dest, arg2, flags (0 = free), file index, size); the last
  used slot is `D_80045364`. It takes slot `(last + 1) % 20`, returns -1 if busy,
  else the file's size from `g_FileTable`. Same size as the original with direct
  `D_800502EC[next].x` indexing, but load/store order differs. Parked.
- Also parked (logic right, scheduling/registers differ): `func_8001A410` (check both
  memory card slots), `func_8001D8B4`, `func_8001EB94` (sets texture page/CLUT
  globals for 2D drawing).
- Result: `game: 63/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 46. 3 more functions → 66/163
- **Link cable found:** rodata `D_80010C50` = `"sio:"`. `func_8001B9A4` opens the serial
  port twice (read + write handles `D_80050698`/`D_8005069C`), sets it up through
  `func_8003D714` (looks like PsyQ `_sio_control(cmd, sub, arg)`: 2073600 and 8 as
  settings, and `func_8001C068` as a callback), and sets both timeout counters to
  500000. So 2-player VS over the PlayStation link cable is in the main executable.
- `func_8001507C`: **double-buffered display** setup, 320x240 buffers at VRAM y = 0 and
  y = 256, black background clear (`DRAWENV`/`DISPENV` now in psyq.h).
- `func_80019530`: check another "CB2ASAVE" block variant (`D_8001052C`) with a 0xC4-byte
  body checksum; next to it in rodata: `"bu00:BASCUS-94358GHOSTn"` (ghost save name).
- Skipped as sound: `func_80016860`, `func_80016A24` (push into the 16-slot sound queue
  at `D_80058C48`).
- Parked `func_8001AE14` (status of 7 card slots): same s1/s2 register swap as
  `func_8001A410`. Using `out[i]` instead of `*p++` fixes the swap but hoists `1` into
  `s3`. Solve the pair together later.
- Result: `game: 66/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 47. main and boot init → 72/163
- **`main`** is now C. Boot sequence: `func_8001228C` (hardware/graphics init),
  `func_80015814`, `func_80016EE4`, `func_8001B9A4` (link cable), then file 0 of the
  table is set to `\INIT.BIN;1` (rodata `D_8001006C`), `func_8001C0F4(&state, 1)`, and the
  game loop:
  `state.unk4 = Overlay_Load(state.mode, state.unk4); LoadingScreen_Show(next);
  ...; next = <overlay entry 0x8005AB6C>(&state); ...` until the overlay returns -1.
  The overlay's return value is the next loading-screen type.
- Gotcha: GCC inserts the `__main()` call into `main` by itself. Writing it out gave
  two calls.
- `func_8001228C`: EnterCriticalSection, SetVideoMode(NTSC), ResetCallback, pad/graphics
  reset, clear all of VRAM (1024x512), `GsInitGraph(320, 240, 4, 1, 0)`, `GsDefDispBuff`,
  `GsInit3D`, then display on.
- `func_8001EA54(name, buf, offset, count)`: read `count` sectors of a file from
  `offset` (allocates buf via `func_8001F1A0` = heap alloc if NULL). Used for LOAD.DAT.
- `func_80012868`: double buffer setup with `DisplayBuffer` {DRAWENV, DISPENV, ...,
  heap buffer at +0x74 (OT/packet area?)}.
- `func_8001C130`: GameState init that queues files 0x5B, 0x5C, 0x13, 0x14, 0x17, 0x18.
- `func_80013FB8(slot)`: start the CD read of a queued request (`CdlReadN` with
  `func_800140A0` as the ready callback).
- **FileRequest corrected:** the array starts at `D_800502E8`, 32 bytes each:
  {cur, dest, arg2, flags, index, size, lba, remaining}.
- Result: `game: 72/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 48. Heap and memory card reads → 74/163
- **Heap allocator understood** (parked): blocks have a 16-byte `HeapBlock` header
  {prev, next, size, used}; head `D_80058F7C`, tail `D_8005AB1C`, allocation count
  `D_80058C14`. `func_8001F1A0` = alloc from the front (first fit, split), `func_8001F28C`
  = alloc from the back. Both have a `break 1` trap instruction on the out-of-memory
  path (probably an inline-asm debug assert) and an unrotated `goto` loop; parked.
- `func_8001E968(name, &buf, high)`: **load a whole CD file into a new heap block**,
  rounded up to whole sectors, returns the file size. `func_8001EB28(name)` = load file,
  process with `func_8001EEE0`, free it (`func_8001F378` = heap free).
- `func_8001AEE0(slot)`: read the header of **saved board design** `slot` from the card
  (`bu00:BASCUS-94358BOARD1`..`7`; the name template `D_80010C2C` is copied by value,
  so it's a `char[24]` struct, giving `lwl/lwr` copies).
- Main save file name: `D_800102E8` = `"bu00:BASCUS-94358SAVE0"`.
- Parked `func_80018678` (read main save header): one extra register copy before a
  sign test.
- Result: `game: 74/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 49. 3 more functions → 77/163
- `func_80012770(w, h)`: **set screen resolution**; interlaced when h > 256; fills the
  GsOT/GsDISPENV-style globals around `0x80058BA4`-`0x80058C10` and calls `GsInit3D`.
  Params must be `s32` (s16 adds sign-extension).
- `func_800138D0(ot, dr, x, y, w, h)`: add a `DR_ENV` (SetDrawEnv) that moves the drawing
  offset to the centre of a rectangle. Same `d = dr++; ... return dr;` pattern as the
  tpage function: this seems to be how the team wrote "add a primitive" helpers.
- `func_8001E468(player, kind, idx)`: count an event per player (`D_80057FDC` /
  `D_80058000`) and in counter `kind` (0-3) of entry `idx` of a 16-byte record table.
- Parked `func_8001B228` (controller init: InitPAD/SendPAD/StartPAD, default analog or
  config values at `D_80057FC2`-`D_80057FDA`): chained assignments fixed most of it,
  but the original loads `0x80` before `0x18`.
- Skipped as sound: `func_80016928` (sound queue push with pitch).
- Result: `game: 77/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 50. 2 more functions → 79/163
- `func_800129E8(ot, p, x, y, rect, rgb, semi)`: add a free-size `SPRT` coloured by `rgb`
  (neutral grey 0x80 when NULL), optionally semi-transparent. Same `sprt = p++` pattern.
- `func_80019058(data)`: validate a save block: 7-byte magic at `D_80010508` ("CB..."),
  byte 7 = version (stored in `D_80045370`), checksums over the 16-byte header and the
  0x998-byte body. Returns -1/-2 = bad, 1 = OK, 0x10000 = body checksum wrong.
- Parked `func_8001EC78` (upload a TIM image plus optional CLUT with `LoadImage`) and
  `func_8001EEE0` (same for the game's own CLUT-rect + pixel-rect image header, used by
  `func_8001EB28`): the original walks the header with a pointer that goes up 2 bytes
  per field, while GCC folds my versions into fixed offsets.
- Note: a function that only shows as "moved" in check_funcs is not proven to match.
  Always re-check after the size problem in front of it is fixed.
- Result: `game: 79/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 51. Overlay loader and SAVE0 read → 81/163
- `Overlay_Load(mode, size)`: copies the two 14-entry tables `g_OverlayFileIds` and
  `g_OverlayEnds` to the stack (struct copy), reads the mode's overlay to
  `g_OverlayLoadAddr` via `File_Read`, then gives the memory from the overlay's end up to
  `0x801F1E00 - size` to the heap (`func_8001F150`). Returns the heap end.
- `func_80019428()`: open the card (event set of 8), read the whole main save
  `bu00:BASCUS-94358SAVE0` (0xA80 bytes after the 0x200-byte card header), validate it
  (`func_80019530`) and unpack it (`func_800195F8`). Returns 1 OK, -1 no card,
  -2 unformatted, -4 bad data, -6 read error.
- Parked `func_80018044` (build a memory card file header: "SC", icon frame count,
  Shift-JIS title, 16-colour CLUT, icon bitmaps): only register choices differ.
- Skipped as sound/music: `func_800172B8` (pauses CD audio and remembers its position).
- Result: `game: 81/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 52. Second save reader and link cable connect → 83/163
- `func_80018F44()`: same flow as the SAVE0 reader, but for the second card file
  (`D_800104F0`), validated with `func_80019058` and unpacked by `func_80019154`;
  sets `D_80047D10` = "save loaded".
- `func_8001BDD8(timeout)`: **link cable connect**. Reads the serial status through
  `func_8003D714` (bits 0x180 = DSR/CTS-style lines). Whichever console sees the other
  first becomes master (`func_8001BF48`), the other answers (`func_8001BFFC`);
  `D_8005AB5C` = link state (0 idle, 1/2 = side, 3 = waiting).
- Parked `func_8001BCB4` (swap one byte over the link cable using an 8-byte packet that
  ends in 0xDD). The original switch compiles to a range check (`< 3`, `> 0`) that I
  couldn't reproduce yet.
- Result: `game: 83/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 53. Heap free and screen settings backup → 85/163
- `func_8001F378(ptr)`: **heap free**. Marks the block's header unused and merges it
  with a free previous and/or next block (adding 0x10 per header removed), updates the
  tail `D_8005AB1C` and the allocation count `D_80058C14`. The heap is now understood:
  init `func_8001F150`, alloc front/back `func_8001F1A0`/`func_8001F28C` (parked),
  free `func_8001F378`, load-file-into-heap `func_8001E968`.
- `func_80012508()`: back up the current screen settings: struct copies of
  `D_80058BA0` (0x5C bytes), `D_80058C00` (0x14 bytes of shorts) and `D_80058F70` (a
  RECT), plus 4 shorts. Plain struct assignment gives exactly the original copy loops
  and `lwl/lwr` pairs.
- Parked `func_8001D968` (load the next of 3 rotating files, read its header into
  `D_800570C8`..): the original keeps `&D_800570C8` in a saved register for 2 stores.
  `D_800570C8` is now declared as an `s16[]` array.
- Result: `game: 85/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 54. Card events, screen restore, card record read → 88/163
- `func_800178CC(events)`: open and enable the **8 memory card events** (BIOS software
  `0xF4000001` and hardware `0xF0000011` card events, each for IOE/ERROR/TIMEOUT/NEWCARD).
  `func_80017A00` closes them again.
- `func_8001263C()`: restore the screen settings saved by `func_80012508`.
- `func_8001A4D4(slot, out)`: open card file `D_80010A00` with slot digit `'1'+slot`,
  read the 0x80 bytes at offset 0x100, validate with `func_8001A608`, copy a 16-byte
  record (the offset is stored at +0xC) to `out`.
- Parked `func_8001F4A8` (**heap resize in place**: shrink, or grow into a free next
  block, splitting off the rest): two differences left. The original returns
  `b + 1` computed from the header pointer rather than the argument, and swaps 2 registers.
- Result: `game: 88/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 55. Save write, save unpack, debug screenshots → 91/163
- `func_80018808()`: **write the main save** to the card. Builds a 0x2000-byte card
  file in a stack buffer (`func_80018968` creates/opens the file and fills the header,
  `func_80018CC0` packs the 0x998-byte body at +0x21C), writes the two checksums
  (`func_800181D4`) at +0x208 and +0x214, writes it all, and checks the card events.
  Returns 0 OK, -1 no card, -7 card error, -2 unformatted, -3 can't create, -6 write error.
- `func_800195F8(data, body)`: **unpack the main save**: size word 0xC4, checksum,
  then options (`D_800570C8`..`D_800570D0`, `D_800570EC`/`EE`) and 8 records of 0xA8
  bytes starting at `D_80057118` (one u16 plus 10 u16 each, probably per-rider or
  per-course records). Needed 4 separate pointers in the exact original order.
- `func_8001E5AC(y)`: **debug screenshot**: saves the screen as `<prefix>NNN.bmp`
  (up to 1000) through `func_8001E6F4`. A leftover developer tool.
- `D_80047D10` ("save is loaded") is a `u16`.
- Matching lessons: stores through `char *` can alias a global, so read the global into a
  local once. Ternary vs if/else changes which register is used.
- Result: `game: 91/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 56. Memory card status check → 92/163
- `func_80017B64(events)`: **check the card in slot 1** with the BIOS: clear the
  4 software events, call `_card_info(0)` and wait for one of them (retry up to 16
  times). On "new card" it clears the hardware events and runs `_card_clear(0)`. The
  answer comes from the table `D_80010224` = {0, -1, -2, 1, -3}: OK, error, timeout,
  new card, new card failed.
  Matching needed a single exit (`return results.v[r]`; early returns turn into direct
  stack loads) and `break` + a test after the second loop.
- Skipped as music: `func_80016EE4` (scans `\CDDA\` for the CD audio tracks and builds
  the track position table).
- The image-uploader family is now 4 functions (`func_8001EC78`, `func_8001ED74`,
  `func_8001EEE0`, `func_8001EFE4`; TIM/image upload, the last two with x/y
  overrides). All are parked for the same reason: the original steps its read pointer
  2 bytes at a time and never folds the steps into offsets. Tried -O1, cse/strength-
  reduce flags, an inline helper, a volatile pointer and a register variable; none
  reproduce it. Maybe this was a different source file with other flags. Needs more
  research.
- Result: `game: 92/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 57. Link cable data exchange → 94/163
- `func_8001BAFC(n, buf, tag)`: **link cable block exchange**. Copies `n` bytes into
  the 8-byte send buffer (padded with 0), puts `tag` in byte 7, then the master writes
  first and reads, while the slave reads first and writes. Copies the received bytes
  back to `buf` and returns the other side's tag. If not connected, it zeroes `buf`.
- `func_8001BCB4(timeout, value)` (was parked): swap one byte, packet ends in 0xDD.
- Matching lessons:
  - The `slti 3` / `blez` range check comes from **nested ifs**
    (`if (x < 3) { if (x > 0) ...`). A combined condition gets folded into one
    unsigned compare.
  - Signed `slt` pointer compares in loops come from **index loops** (`buf[i]`) that
    GCC turned into pointers.
  - An `andi 0xFF` at the return means the result went through a promoted `u8`
    **parameter** being reused as the return variable.
  - `func_80012950` (sprite helper) is an **old-style K&R definition**: its callers pass
    x/y as plain ints without narrowing them. Changing it keeps it matching and lets
    callers match.
- Parked `func_8001DE20` (tiled background, 4x5 + 2x5 grid of 64x48 sprites from
  `D_8001125C`): loop-invariant hoisting differs.
- Parked `func_80017CFC` (`_card_load`, read the card directory): one register held across calls.
- Result: `game: 94/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 58. Save board design → 95/163
- `func_8001A900(slot, kind, clut, pixels)`: **save a board design** (slot 0-6) to the
  card as `BOARD1`..`BOARD7`. Allocates a 0x4000-byte buffer on the heap, creates the
  file (`func_8001AAD0`), stores the kind at +0x208 and the 256-colour image
  (`func_8001ADC8`) at +0x210, checksums 0x2200 bytes into +0x20C, writes 16 KB.
  Matched on the first try using the same pattern as the other card functions.
- Parked `func_8001E6F4` (**debug BMP writer**: uploads VRAM rows with `StoreImage`,
  converts 15-bit to 24-bit BGR, writes to the PC through `PCcreat`/`PCwrite`/`PCclose`).
  Everything matches except `x` and the file handle sit in swapped saved registers.
  Found: the file size must be written as `w * (h + h + h)`.
- Result: `game: 95/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 59. First switch with a jump table → 96/163
- `func_8001C208(state, arg1)`: **init for game mode 2**: clears the 16-word state,
  loads files 0x5D/0x5E (or 0x5F), then picks the course file by `D_800570E0` (a switch;
  course 0 uses the table `D_80010C58[D_800570DC]`).
- **Jump tables:** GCC puts a switch's jump table in `.rodata`, and the linker places
  `game.o(.rodata)` wherever splat says. In `scus_943.58.yaml` the old rodata piece at
  0x800 was split as `[0x1470, .rodata, game]` (the 0x24-byte table) +
  `[0x1494, rodata]`, then `make split-main` was re-run. With `INCLUDE_ASM` the table
  comes from the function's `.s` (splat migrated it there). In C, GCC emits it in the
  same place. Note: after a re-split, do `make clean`, because make doesn't notice the
  changed `.s` includes.
- `tools/check_funcs.py`: read the function address after its `nonmatching` line (the
  `.s` now starts with the migrated table).
- Matching lesson: the original keeps `&D_800570E0` in a saved register. A local
  `s32 *mode = &D_800570E0;` set at the same point reproduces it.
- Result: `game: 96/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 60. Card data save → 97/163
- `func_80019748(slot, data, size)`: **save a data block** (slot 0-1) to the card,
  using the file name in `D_80010538`. Header at +0x10C (0x18, size), data copied
  to +0x118 (`func_8001A3DC`), and checksums at +0x114 (data) and +0x108 (header).
  Matched on the first try.
- Parked `func_8001AFD0` (**load board design**: reads 0x2280 bytes at offset 0x200,
  checks them with `func_8001B1AC`, copies 256 palette entries and 0x2000 pixels out).
  The logic is right, but the original shares saved registers between
  slot/buffer/result and name/fd; mine uses one more saved register.
- Retried `func_8001D968` with a header pointer; it is still parked.
- Result: `game: 97/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 61. Near misses saved as drafts; inline helpers found
- New folder `docs/nonmatching/`: C drafts that are right in logic but not yet
  byte-identical, with notes, so the work isn't lost. They are not compiled.
  - `func_8001A6B8` (load ghost data from the card): only `buf` and `out` sit in
    swapped saved registers.
  - `func_80012EA0` (draw a number with digit sprites + set the texture page) and
    its right-aligned twin `func_800130F0`: same instructions, different saved
    registers.
  - `func_80017CFC` (read the card directory and wait) and `func_80017DE8` (format
    the card): the index into the result table is computed in a different place.
- **Finding: the original source used inline helpers.** Several functions contain a
  whole copy of another game function, along with the extra register copy GCC makes
  for an inlined parameter:
  - `func_8001A6B8` contains `func_8001A608` (GHOSTDAT check).
  - `func_80012EA0` contains `func_80012B6C` (texture page).
  - `func_80017DE8` contains `func_800178CC` + `func_80017CFC` + `func_80017A00`.
  In GCC 2.7 a non-static `inline` function is still emitted on its own, and it is also
  expanded into calls that come after it. Marking the helper `inline` reproduces this.
  (Copying the helper's body in by hand does not.) This should unlock these
  functions once the register details are solved.
- Skipped `func_80017074` (random CD music track): sound, saved for the final stage.
- Still `game: 97/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 62. Mode 13 init → 98/163
- `func_8001C3C4(state, choice)`: **init for game mode 13**. Clears the state and loads
  files 0x6E/0x6F. It then picks four more files from four 8-entry `s16` tables
  (`D_80010C94`..`D_80010CC4`, copied to the stack), indexed by `D_800570C8[0]` and the
  three choices, and finally loads 0x3E/0x3F. Matched on the first try.
- Added `POLY_F3` / `setPolyF3` to `include/psyq.h` and mesh types to `game.c`, then
  parked `func_8001DB10` (draws one triangle group of a flat 2D mesh, scaled and
  semi-transparent, then a texture page). Draft and notes are in
  `docs/nonmatching/func_8001DB10.c`.
- Result: `game: 98/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 63. Controller reader → 99/163
- `func_8001B320(port, info)`: **read a controller**. `D_80058B58` is now typed as
  `PadBuf[2]` (0x22-byte InitPAD receive buffers: status, type, 2 button bytes, 4
  analog bytes). It returns the buttons active-high, or 0xFFFF0000 if there's no data,
  and fills `info` with the analog/mouse bytes and the pad type. Types: 0x41 digital,
  0x73 analog, 0x53 analog joystick (some buttons remapped), 0x12 mouse (its buttons
  are inverted).
  - Matching: the joystick remap had to be written as separate steps
    (`buttons &= 0xFF61; buttons |= (old & 4) << 5; ... old &= 0x80; old >>= 6;
    buttons |= old;`), and the buttons as `~((b0 << 8) | b1)`.
- Parked `func_800140A0` (**CD ready callback**: copies one sector into the current
  `FileRequest`, re-seeks if the sector is wrong, restarts on a disk error). Only v0/v1
  are swapped on one line; the draft is in `docs/nonmatching/`. Kept from that work:
  `CdGetSector` in `psyq.h`, the proper callback prototype, and the three CD counters
  declared `volatile` (the original re-reads them after each `++`).
- Result: `game: 99/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 64. Division checks: maspsx `--expand-div`
- The original assembler (ASPSX) wraps every division by a variable in
  divide-by-zero / overflow checks (`bnez ...; break 7` and `... break 6`). Our
  maspsx didn't, so any C function that divides by a variable came out shorter.
  Added `--expand-div` to `MASPSX` in the `Makefile`. With the new function back as
  asm, every existing binary still matched (no C function so far divided by a variable).
- Added `POLY_FT4` / `setPolyFT4` to `include/psyq.h`.
- Parked `func_80013654` (draws a texture cell as 3 stacked quads, each shifted right
  by `step`). The whole loop body matches; only the prologue doesn't (the original
  keeps a copy of `x` in `s1` and saves an unused `s2`). Draft is in `docs/nonmatching/`.
- Still `game: 99/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 65. Boot screen → 100/163
- `func_80015508`: **boot screen**. Loads a random loading screen
  (`func_8001579C`, which now returns the buffer), uploads it to VRAM (0, 0x1FF)
  and frees it. Then it sets a plain 320x240 draw/display environment and draws two
  sprites straight away with `DrawPrim`: 256 px from the 8-bit page at (0, 256) plus
  64 px from the next page. It waits like the loading screen (`func_80013C70`, reading
  the pad), sets `D_8004534C = 1`, and copies the screen to y = 256 with `MoveImage`.
  - Matching: the two `DR_TPAGE`s and the two `SPRT`s are arrays (`tp[2]`,
    `sprt[2]`); separate variables get 8-byte stack alignment. The wait loop has the
    same shape as `func_80014388`.
- Added `PutDrawEnv`, `PutDispEnv`, `DrawPrim` and `MoveImage` to `psyq.h`.
- Result: `game: 100/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 66. Race file loader parked
- `func_8001D5C8` **loads the files for a race**. It loads the rider (`0x101 + rider`,
  `0xEF + rider`), a mode file (0x127-0x12C), the course file from table `D_80011158`,
  a random course variant (`D_80010CE4[course]*4 + rand()%4 + 0xE5`), file 0xED and
  a course extra (0xD8/0xDA/0xDC, or a value from the setup) into `state->unkC[0..5]`.
- The draft is the same size as the original; only one register swap is left.
  Parked in `docs/nonmatching/func_8001D5C8.c`. Added `RaceSetup` and `FileIds7`
  types to `src/game.c`.
- Still `game: 100/163 functions in C, 0 mismatching`; binary OK.

### 67. Memory card file creator → 101/163
- `func_8001AAD0(name, buf, n)`: **creates a memory card save file**. It makes local
  copies of the save title (`D_80010A48`, 0x41 bytes, Shift-JIS), the icon palette
  (`D_80010A8C`, 0x20) and the icon (`D_80010AAC`, 0x180). If `n > 0` it ends the
  title with a full-width digit (0x82, 0x50+n). It checks the file can be opened
  (or created with mode 0x20200), reopens it for writing (0x8002), clears the
  0x2280-byte buffer, builds the header with `func_80018044` and puts an 8-byte tag
  (`D_80010A3C`) at +0x200. It returns the file handle.
  - Matching: the clear loop is a `do`-`while`; the tag copy uses a `src` pointer
    variable (`hdr[i] = src[i]`), which also fixed a register swap.
- New types: `CardTitle`, `CardClut`, `CardIcon`.
- Result: `game: 101/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 68. Analog pad converter → 102/163
- `func_8001B6A8(in, out)`: **converts raw analog controller bytes**.
  - Analog sticks (type 0x53/0x73): each of the 4 axes becomes -128..127 around the
    calibrated centre, with a dead zone and a range (`D_80057FC2[2]`, new `StickCal`).
  - negCon (0x23): the twist becomes -128..127 (`D_80057FD2/4/6`), and buttons
    I/II/L become 0..255 (`D_80057FD8`, new `TwistCal`).
  - Other pads: the bytes are copied as they are. The pad type is copied to `out[4]`.
  - Matching: one variable holds the axis value and then its result; the store is a
    ternary (`out[i] = neg ? -v - 0x80 : v - 0x80`). An if/else made GCC step a
    pointer instead. The variable divisions only match because of `--expand-div`
    (step 64).
- Replaced the unused loose `s16` declarations of `D_80057FC2`..`D_80057FDA` with
  these types.
- Result: `game: 102/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 69. Rotated sprite drawer → 103/163
- `func_80013340(ot, p, cell, x, y, angle, scale, rgba)`: **draws a texture cell
  rotated and scaled** as one `POLY_FT4` around (x, y). The half sizes are scaled by
  `scale`/256, then rotated with `rsin`/`rcos` (4096 = 1.0). `rgba` is either NULL
  (neutral 0x80 grey) or a colour; a non-zero 4th byte turns on semi-transparency.
  It returns the next free primitive. Matched on the first try.
- Moved the `TexCell` type (u, v, w, h, clut, tpage) back into `src/game.c`; parked
  `func_80013654` uses it too. Added `rsin` / `rcos` prototypes to `psyq.h`.
- Result: `game: 103/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 70. File queue servicer → 104/163
- `func_80013C70`: **runs the file-read queue** (20 `FileRequest` slots at
  `D_800502E8`, current slot `D_80045368`). It is called every frame by the
  loading screens.
  - When the current slot has finished reading (flag bit 0 clear), it handles
    bit 1 / bit 2 (send the data to VRAM with `func_8001EC78` / `func_8001EEE0`)
    and bit 8 (free the buffer), then clears the slot.
  - Then it moves to the next slot. If that slot has no buffer, it allocates one the
    size of the file (high heap when the flags have 0x106, else low heap) and
    returns -2 if that fails. It stores the buffer through `arg2` if given, and starts
    the read with `func_80013FB8`.
  - While a read is running, it restarts the read after 0xB5 frames without
    progress (`VSync(-1) - D_80045350`).
  - It returns the number of busy slots (0 = everything loaded).
  - Matching tricks:
    - Each allocation branch stores the result itself. The compiler merges the two
      stores later, which is why the NULL check reads memory again.
    - One variable holds the next slot, the elapsed time and the count.
- Added prototypes for `func_8001EC78` and `func_80013FB8`.
- Result: `game: 104/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 71. Memory card file opener → 105/163
- `func_80018968(name, buf)`: **opens the main save file**. It reads 0x2000 bytes
  into `buf` and checks the 8-byte tag `"CB2ASAVE"` (`D_80010300`) at +0x200. If the
  file is missing (it is created with mode 0x10200) or the tag is wrong, it clears
  `buf` and builds a new header with `func_80018044` (3 icon frames; title
  `D_8001030C`, palette `D_80010350`, icon `D_80010370`). Then it writes the tag
  and zeroes the four words after it, and reopens the file for writing (0x8002).
  It is the counterpart of `func_8001AAD0` (step 67).
  - Matching: the tag pointer is set once at the top and used by both loops.
- Result: `game: 105/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 72. Memory card check screen parked
- `func_8001827C`: **memory card check screen**. It shows a "checking" message, runs
  the check (`func_80018808`) and shows either an error (chosen by the error code:
  -1, -2/-3/-7, other) plus two hint lines for 180 frames, or the OK message for
  120 frames. A newly pressed button ends the wait early.
- The draft is 5 instructions longer than the original: the address of the
  primitive buffer stays in a saved register. Parked in
  `docs/nonmatching/func_8001827C.c`.
- Kept from this attempt: the `func_80012C30` (string drawer) and `func_80018604`
  prototypes, the `RgbPair` type, the message string externs, and `ClearOTag` /
  `DrawOTag` in `psyq.h`.
- Still `game: 105/163 functions in C, 0 mismatching`; binary OK.

### 73. Animated text drawer parked
- `func_8001514C`: **animated text**. `text` holds `count` (glyph, x offset) byte
  pairs. Glyph i appears at time i*step. For `len` ticks it zooms in as 6
  semi-transparent `POLY_FT4`s that shrink towards the glyph's size (into `ot[1]`).
  After that it is drawn as a normal sprite (`func_80012950` + `func_80012B6C`).
- Near match (233 vs 239 instructions). A finding: the outer loop has to be
  written with `goto` to get the original's loop-invariant hoisting. Only register
  allocation is left. Parked in `docs/nonmatching/func_8001514C.c`.
- Still `game: 105/163 functions in C, 0 mismatching`; binary OK.

### 74. Panel drawer parked
- `func_8001DFCC(ot, p, x, y, w, h, e, rgb, alpha, flags)`: **draws a framed
  panel** (menu window). Two `LINE_F4`s and two `LINE_F2`s make a bevelled border,
  shaded by `alpha`. A `POLY_G4` fill gets a diagonal gradient of `rgb` (semi-
  transparent if flags & 0x80), and a texture page sets the blend mode (flags & 3).
- The draft has the same size and instruction order as the original; only register
  numbers differ. Parked in `docs/nonmatching/func_8001DFCC.c` with notes.
- Added `LINE_F2`, `LINE_F4`, `POLY_G4` and their set macros to `psyq.h`.
- Still `game: 105/163 functions in C, 0 mismatching`; binary OK.

### 75. Retrying old parks → 106/163
- `func_8001EB94(x, y, cx, cy)` (parked in step 45) now matches: it **sets the 2D
  sprite state** for a texture at VRAM (x, y) with its CLUT at (cx, cy). That covers
  the u/v offsets (`(x % 64) * 4`, `y % 256`), the CLUT id, a neutral 0x80 colour,
  320x240, and the texture page `((y & 0x100) >> 4) | ((x & 0x3C0) >> 6)`.
  - The fix was statement order: the texture page is assigned before the colour.
- Retried `func_8001F1A0` (heap alloc from the front). It is still a near match; the
  draft is in `docs/nonmatching/func_8001F1A0.c`.
  - New trick: the `break 1, 7` out-of-memory trap is written as
    `__asm__ volatile("break 0x407")`, because maspsx rewrites `break N` as
    `break N>>10, N&0x3FF`.
- Result: `game: 106/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 76. Card slot checks (old parks) → 108/163
- `func_8001AE14(out)` (parked in step 46): **status of all 7 save slots**. It
  opens the card events, checks the card, then reads each slot with
  `func_8001AEE0` into `out[i]`, setting bit i for usable slots. It returns -1/-2/-6
  on card errors.
  - The fix: the original called `func_8001AEE0` before its definition, so the call
    returned an implicit `int` that it cast to `s16` itself. That is reproduced with
    `(s16)((s32 (*)(s32))func_8001AEE0)(i)` into an `s32`. It also needed
    `if (ok >= 0) {...} else -1` branch order and `out[i]` indexing.
- `func_8001A410(buf)` (parked in step 45): the same for **both memory card ports**
  (`func_8001A4D4(i, buf + i*16)`), with u16 error codes 0xFFFF/0xFFFE/0xFFFA. It
  matched with the same shape.
- Parked again with a draft: `func_8001D8B4` (same size; the original keeps
  `&D_800570D2` in a register). See `docs/nonmatching/func_8001D8B4.c`.
- Result: `game: 108/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 77. Save header reader (old park) → 109/163
- `func_80018678` (parked in step 48): **reads and checks the main save header**. It
  opens the card events, opens `"bu00:BASCUS-94358SAVE0"`, seeks to 0x200, reads
  0x80 bytes and checks them with `func_80018768`. It returns 0/1 (bit 0 of the
  check), -4 (bad header), -6 (read error) or -1/-2/-6 (card errors).
  - The fix: one result variable `r` for both `func_80017CFC` and `func_80018768`
    (that's the "extra register copy"). The check result is written as
    `ret = -4; if (r >= 0) ret = r & 1;`.
- Result: `game: 109/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 78. Controller init retry (parked again)
- Retried `func_8001B228` (controller init) with the `StickCal`/`TwistCal` types. The
  logic is right and the size is the same, but the order of the constant loads and
  stores differs in every chain order tried. The draft is in
  `docs/nonmatching/func_8001B228.c`.
- The TIM uploader family (`func_8001EC78` etc.) was left alone; it was already
  researched in depth (step 52).
- Result: unchanged, `game: 109/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 79. Memory card header builder (old park) → 110/163
- `func_80018044(buf, type, frames, clut, icon, title)` (parked in step 51): **builds
  a memory card file header**. It clears `(frames+1)*128` bytes, writes "SC", the icon
  flag + frame count and the Shift-JIS title (2 bytes at a time, up to 64), the
  16-colour CLUT at 0x60, then each 128-byte icon frame. It returns frames + 1 (the
  number of 128-byte blocks).
  - Matching needed: plain `u8 *` parameters (callers now pass `clut.b`, `icon.b`,
    `title.b`); the CLUT parameter is incremented directly; the title is walked
    through a local `src`.
  - The icon loop reuses the `type`/`clut` parameters as its counter/pointer. The
    row offset `i << 7` reuses the `src` variable: an odd trick, but it is what the
    registers show.
- Retried `func_800139C4` (byte mirror): still only registers differ after 20+ forms.
  The draft is in `docs/nonmatching/func_800139C4.c`.
- Result: `game: 110/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 80. Main save pack/unpack → 112/163
- New `SaveBody` type (0x998 bytes): size word, three 2-byte-aligned blobs
  (options `D_800570F4` 0x1A, audio `D_80057FB8` 0xA, pad calibration
  `D_80057FC2` 0x1A), then word-aligned records: 10 x 0xC0 (from
  `D_800570F4 + 0x570`), 3 x 0x68 (`D_80057DE4`), one 0x6C (`D_80057F1C`) and
  3 x 0x10 (`D_80057F88`).
- `func_80018CC0(body)`: **packs the main save body** with struct copies. The
  odd-aligned blobs come out as `lwl/lwr` pairs, and the big records as GCC's
  16-byte copy loop.
- `func_80019154(data, body)`: **unpacks it** after checking the size (-1) and
  the checksum at `data + 0x14` (-2).
- Matching needed: the record-copy loops differ only in how the pointer is set up:
  `for (i = 0, src = base + 0x570; ...) body->rec[i] = *src++` when packing, and
  `for (i = 0, dst = base + 0x570; ...) dst[i] = body->rec[i]` when unpacking.
- Improved draft `docs/nonmatching/func_80012EA0.c` (number drawer): store order and
  return pointer fixed. Only register choice is left.
- Skipped as sound: `func_80016010` (sets up SPU streaming for a music/sound bank).
- Result: `game: 112/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 81. Tiled background retry (parked again)
- Retried `func_8001DE20`. It draws a 4x5 grid of 64x48 tiles from x - 32, a texture
  page, a 2x5 grid at x + 224 from row y2, and another page. It is the same size, but
  register use differs: the original keeps both offsets in saved registers and
  doesn't hoist the tile address. The draft is in `docs/nonmatching/func_8001DE20.c`.
- Result: unchanged, `game: 112/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 82. File_Read → 113/163; more drafts
- `File_Read(index, dest, arg2, flags)` (parked in step 45) now matches. It takes
  request slot `(last + 1) % 20`, returns -1 if busy, and fills flags|1, index,
  size (from `g_FileTable`), then the last-slot global, dest and arg2. It returns the
  file's size. The fix was exactly that store order.
- New or updated drafts in `docs/nonmatching/`:
  - `func_8001F28C` (heap alloc from the back): same reload problem as `func_8001F1A0`.
  - `func_8001D968` (load the next of 3 rotating race files): same pointer-folding
    problem as `func_8001D8B4`; `register` didn't help.
  - `func_8001AFD0` (load board design): 9 words left. The original uses one variable
    for the buffer and then the result.
- All other remaining small functions are sound/CD-audio (SPU, CdMix, CD-DA) and wait
  for the final stage: `func_80015814`, `func_80015948`, `func_80015B70`,
  `func_80015C8C`, `func_80016354`, `func_80016748`, `func_80016AEC`, `func_80017470`.
- Result: `game: 113/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 83. Race file loader near match
- `func_8001CC14(rf, setup, board, mode)`: **queues the files for a race**: the course,
  the board's textures (patched into VRAM via a temporary StoreImage/LoadImage copy),
  and the extra files for mode 0/1/2. It gets as close as 2 differing words (same size,
  310 instructions); only the scheduling of two additions differs. The draft is saved
  with the types it needs in `docs/nonmatching/func_8001CC14.c`.
- Things learned along the way (useful for other big functions):
  - GCC's block-copy loop is a single instruction until final output, so the
    scheduler moves loads and arithmetic across struct copies.
  - `if (x >= 0 && x < 2)` is folded into one unsigned compare (`sltiu`). Two separate
    signed tests (`bltz` + `slti`) need `if (x < 0) goto other; if (x < 2) ...`.
- Result: unchanged, `game: 113/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 84. Two-player race file loader draft
- `func_8001D0EC(rf, setup)`: **queues the files for a two-player race**: the course
  (special versions of courses 0 and 9 in mode 3), both characters and boards, a random
  extra file (`rand() % 4`), and per player a character file. Characters 4/5/6 have
  fixed files; for characters 2/3, a board-dependent file when `D_800570EA` is set.
  Same size and frame as the original with nearly the same instruction order; only
  the saved-register assignment differs. The draft is in
  `docs/nonmatching/func_8001D0EC.c`.
- New types in the draft: `RacePlayer` (10 bytes: character, board, colour),
  `RaceSetup2` (2 players, course at +0x14, mode at +0x18), `RaceFiles2`.
- Result: unchanged, `game: 113/163 functions in C, 0 mismatching`; all 15 binaries OK.

### 85. New goal: native build first. Survey of what's left
- User decision: the first goal is to **compile the game and run it natively on PC**;
  exact matching is secondary. 2-player (link cable) and sound are not needed for now.
- Survey of the code (by instruction count):
  - Main executable `game` segment: 163 functions, ~13.6k instructions. 113 are in
    C, and about 15 more are near-match drafts in `docs/nonmatching/`.
  - PsyQ SDK library (`asm/psyq.s`): ~1000 functions. These don't get decompiled; a PC
    port replaces them (graphics, CD, pad, memory card, sound) with its own layer.
  - 14 code overlays (`asm/ovl/*`): 3,700 functions / 578k instructions, but many are
    copies. By shape there are **~944 unique functions / ~215k instructions**. The 9
    race overlays (bp, comb, free, hp, omt, sbc1, sbc2, tm, vs) share 218 functions
    (28k instructions) exactly.
  - The race code uses the GTE (3D coprocessor: `lwc2/swc2/mtc2/ctc2`), which a PC
    build has to emulate in software.
- So the main game code done so far is about 10% of all unique game code. Decompiling
  everything by hand before anything runs would take a very long time.

### 86. Port plan: static recompilation + runtime
- Decided how to reach a running PC build: see `docs/PORT_PLAN.md`. A recompiler turns
  all the remaining MIPS code into plain C automatically, a PC runtime stands in for
  the PS1 hardware and PsyQ library (memory, GTE, GPU, CD from the disc image, pad;
  sound stubbed), and hand-decompiled functions replace the recompiled ones over time.
- Milestones M1 (main exe recompiles and builds on PC) through M5 (a race is playable).

### 87. Milestone 1: the main executable recompiles to C that builds on PC
- New `tools/recomp/recomp.py` (plain Python, no dependencies) with `tools/recomp/elf.py`.
  It reads the built ELF and turns every function of the main executable's code
  (1176 functions, 52,609 MIPS instructions, crt0 + game + PsyQ libraries) into a C
  function `void f_XXXXXXXX(CPU *c)`. Branch delay slots, tail calls, fall-through
  into the next function, jump tables (`jr` to a computed address) and GTE
  instructions are handled. 0 unknown instructions, 0 warnings.
- New `port/runtime.h`: the CPU register file, RAM/scratchpad access (hardware
  registers go to a slow path), unaligned loads/stores, PS1 divide rules, and the
  hooks the generated code calls (`rt_call`, syscall, GTE...).
- Output goes to `build/recomp/` (not committed: it is a translation of game code).
- Found an installed Windows clang (llvm-mingw, `~/.local/share/retcomm/toolchains/
  cmake-clang-v1/latest/bin/clang`). All 8 generated files compile with it.
  The port can be a real Windows .exe.
- Next (M2): `port/runtime.c` with memory, the function table lookup, BIOS calls
  and a `main()` that loads `disc/SCUS_943.58` into RAM and starts the game.

### 88. Milestone 2: the game boots natively and runs its frame loop
- `port/` now holds the PC runtime, built into `build/port/cb2.exe` by `sh port/build.sh`
  (llvm-mingw clang, about 2 minutes for a full build; ~580k recompiled instructions):
  - `runtime.c`: loads `disc/SCUS_943.58` into the emulated RAM and calls its entry
    point; function lookup for computed calls (main executable + whichever overlay is
    in RAM, recognized by three 64-byte code signatures); hardware register stubs;
    DMA channel 3 (CD); debugging aids: `CB2_VERBOSE`, `CB2_FRAMES=n` (stop after n
    frames), `CB2_WATCH=addr` (report stores to a word), `CB2_DUMP=file` (RAM dump),
    and a watchdog that prints the last 64 functions entered when frames stop.
  - `bios.c`: the BIOS calls PsyQ makes (C library, events, memory card = "no card",
    SPU transfer events finish at once).
  - `cdrom.c`: libcd replaced at the function level. Files are found through the
    disc's ISO 9660 directory and sectors are read from the user's own
    `original_rom/... (Track 01).bin` (`CB2_DISC` to change).
  - `overrides.c` + `overrides.txt`: library functions replaced by C (controllers,
    VSync, CD). The recompiler calls `ovr_NAME` for them.
  - `gte.c`: GTE registers only (commands come later); `platform.c`: frame counter.
- Recompiler improvements: overlays (`--prefix`, `--extern`, `--overlay`); each
  function's extent comes from following its branches (PsyQ functions share tails);
  only reachable code is emitted.
- Bugs found on the way: CdGetSector must continue within a sector; ReadN carries a
  seek position; ISO sector numbers were offset twice.
- Result: the game runs start-up, loads INIT.BIN and its data (LZ-compressed files
  decompress correctly), then MODE_SEL.BIN, and runs ~590 frames until the intro
  movie, which needs the MDEC video decoder and CD streaming (not done yet;
  `.STR` files are hidden for now). Nothing is drawn yet: the GPU is next.

### 89. Milestone 3: the title screen draws natively
- `port/gpu.c`: software GPU. 1024x512 VRAM; GP0 polygons (flat/gouraud,
  textured 4/8/15-bit with CLUT, semi-transparency, texture window, mask bit),
  lines and polylines, rectangles/sprites, fill, VRAM copies and CPU transfers;
  GP1 display control; GPUSTAT.
- `port/hw.c`: hardware registers and DMA (MDEC in/out, GPU block and linked-list,
  CD, ordering-table clear) with completion flags and DMACallback callbacks.
  An **emulated clock** (CPU cycles; each function entry counts ~120) makes
  vertical blank and CD sectors timed "interrupts" handled at the next function
  entry outside a critical section. `VSync(0)` jumps the clock to the next
  vertical blank. This fixed the busy-wait loops (they time out on real time).
- `port/mdec.c`: the movie decoder (run-length, IDCT, YUV to RGB, 15/24-bit).
- `port/platform.c`: a plain Win32 window (scaled 3x), keyboard as pad 1, 60 fps;
  `CB2_HEADLESS`, `CB2_SHOT=n,...` (BMP screenshots), `CB2_FASTCD=n`.
- CD: sectors arrive at real 2x speed; Setloc/ReadS semantics fixed; CD data
  port and CdReady status for the streaming library; XA audio sectors skipped.
- Overlay functions can be replaced too (`overlay:function` in overrides.txt,
  `port/overlays_ovr.c`). The intro movie player in MODE_SEL is skipped for now:
  the first movie frame arrives intact, but the streaming library's ring status
  never reaches "ready" (to be continued; `CB2_MOVIES=1` runs the real player).
- Result: UEP logo, then the **Cool Boarders 2 title screen** ("Press X Button or
  Start Button") draw correctly. After idling, the attract demo's "Now Loading"
  screen draws; the demo does not start yet.

### 90. The attract-mode demo race runs natively in 3D
- CD: libcd's `CdRead` switches the drive to whole-sector mode (`mode | 0x20`) and
  copies the data part out. The port kept the caller's mode, so the game's own
  file loader (which checks the sector header position) rejected every sector
  and retried forever. Fixed by doing the same as libcd.
- `port/gte.c`: the full GTE (3D maths coprocessor): RTPS/RTPT with the
  hardware's reciprocal-table division, NCLIP, AVSZ3/4, MVMVA, OP, SQR, all
  lighting commands (NCS/NCT, NCCS/NCCT, NCDS/NCDT, CC, CDP), DPCS/DPCT, INTPL,
  DCPL, GPF/GPL; saturation and FLAG bits like the chip; register read/write
  quirks (SXYP push, IRGB/ORGB, LZCS/LZCR, sign-extended registers).
- Recompiler: functions with no symbol that are reached only through pointer
  tables are found by scanning for words that point at a function prologue
  (`addiu sp, sp, -N`); the main executable also scans the overlays
  (`--ptr-from`), because the race overlays hold pointers into libgs packet code.
- Result: after the title screen idles, the "Now Loading" screen, then the
  **demo race plays in 3D** (course, rider, scenery, checkpoint, "DEMO PLAY").
  Known glitch: a white box behind the rider (likely semi-transparency).

### 91. Menus work with input; testing tools
- `CB2_INPUT=frame:button,...` presses pad buttons from a script (headless tests).
  With it: title -> main menu (Competition / Free Style / Big Air / Half Pipe...)
  -> "Now Loading" -> boarder / course / board screen -> boarder select with the
  rotating 3D model and the wear menu. All draw correctly.
- `CB2_PROBE=x,y,frame` logs every GPU primitive that draws a pixel (with its
  colour, blend mode and command words); `CB2_VRAM=file` dumps VRAM.
- The white box behind the rider in the demo: the snow-spray sprite is drawn
  with additive blending over near-white snow; its palette and texture look
  right (index 15 transparent), so it saturates to white on hardware too. Left
  as is unless a comparison with the real console shows otherwise.
- Speed: 6000 frames (100 s of game, including the 3D demo race) run in about
  4 s without the frame limit, about 25x faster than needed.
- README: native port section (build, run, keys, testing options).

### 92. Milestone 5: a competition event plays from the menus
- Scripted run: title -> Competition -> boarder/course/board screen -> START ->
  "Tour Competition, Round 1, 1st stage Big Air (Stadium Kicker)" -> PRESS START
  -> overlay SBC1 loads -> the jump plays in 3D in the stadium with the score
  HUD (speed, spin, fakie, grab, distance, landing) -> "1st stage result" with
  the computer riders' tricks and points -> 2nd try -> results.
- No crashes or stalls in 8000 frames. Still open: the intro movie (CD
  streaming), sound (deferred), 2-player (deferred), checking a downhill course.

### 93. The intro movie plays (CD streaming + MDEC)
Three bugs kept the movie from playing:
- `CdDataCallback` was a stub. libcd's version registers a DMA channel 3
  callback; the streaming library uses it (`data_ready_callback`) to mark a frame
  "ready" after its last sector. Without it the library waited forever after
  the first frame. Also: a finished DMA now raises its callback only when that
  channel's interrupt is enabled in DICR (the library turns it on only for a
  frame's last sector), `DMACallback` enables it like libetc does, and byte
  writes to DICR no longer clear its flag bits.
- Busy-wait loops with no calls (e.g. "wait until the MDEC callback sets a
  flag") never let time pass. The recompiler now emits `LOOP_TICK(addr)` on
  every backward jump: 16 cycles pass and due interrupts run. `rt_last_loop`
  shows the last loop (printed with `CB2_COUNT`), which found the next bug.
- The MDEC decoded the end-of-data padding words (0xFE00) as extra macroblocks
  that nobody read, so it reported "busy" until the game's DecDCTinSync timed out
  (half a second per frame). It now stops when only padding is left.
- Result: the intro (TransWorld SNOWboarding logo, "COOLBOARDERS", the
  black-and-white snowboarding footage; the video has no colour, checked in the
  data) plays at full rate to its end, then the title screen; Start skips it.
  Movies are on by default now (`CB2_NOMOVIES=1` skips them).
- New tool: `CB2_COUNT=addr,...` counts calls of functions (printed at the end).
- The full scripted run (movie skip, menus, Big Air event) still works. Speed:
  7000 frames in 5.6 s (about 20x real time) with the loop ticks.

### 94. Memory card saving
- `port/memcard.c`: slot 1 is a standard 128 KB memory card image
  (`saves/card1.mcd`, the raw format emulators use, so saves can be swapped
  with emulators; `CB2_CARD=file` picks another). A formatted card is created on
  first run. It implements the real card layout (directory frames with state,
  size, block chain, name and checksum; 15 data blocks of 8 KB).
- `port/bios.c`: open (incl. create with a block count, and asynchronous mode),
  read, write, lseek, close, format, `_card_info`, `_card_load`, `_card_write`
  work on it and report "done" through the card events; slot 2 has no card.
- Tested: Options -> Auto Save ON -> "Save Successful!", the card holds
  `BASCUS-94358SAVE0` (1 block, standard "SC" save header). On the next start
  the game reads it back: changing the volume then auto-saves (it does not with
  a blank card), so the saved Auto Save setting was loaded. Competition LOAD
  with no competition saved says "No data!" as it should.
- Bug found on the way: the menu overlay calls an unnamed main-program
  function directly (`jal 80045300`, memcmp-like code inside `memmove`). The
  recompiler now also takes every overlay `jal` target in the main code as a
  function start.
- Removed `CB2_NOMOVIES`: hiding the movie file made the movie player wait
  forever (it never really skipped the movie). Start skips the movie.
- Also seen working: Tour Competition round 1 stage 2 (Boarder Cross downhill
  race at White Resort) loads overlay SBC2 and plays.

### 95. Port: 32-bit build with PS1 RAM at its real address
Preparation for using the hand-decompiled C (src/game.c) in the PC build: that
code works with real pointers and the game's struct layouts, so PS1 addresses
must be valid PC addresses.
- The port is now a 32-bit Windows program (`--target=i686-w64-mingw32`,
  large-address-aware, so the upper 2 GB are usable).
- PS1 RAM is one shared memory block mapped at 0x80000000 and mirrored at
  0xA0000000; the scratchpad is at 0x1F800000. `rt_ram`/`rt_scratch` are now
  these fixed addresses.
- The program is loaded at 0x60000000 and runs on its own stack at 0x6E000000,
  so all PC memory the game code could see lies in 0x6xxxxxxx, which the PS1
  never uses; `rt_ptr`/`MEM_*` treat those addresses as plain PC memory.
- Same results as before (movie, menus, Big Air event, saving). Speed: about
  10x real time (the 64-bit build was about 20x; x86-32 has fewer registers).

### 96. The hand-decompiled C now runs in the PC build
- `src/game.c` is compiled for the PC unchanged (`-std=gnu89 -DM2CTX`, so
  `INCLUDE_ASM` is empty) and its 113 functions replace their recompiled
  versions; the recompiler skips them (skip list = overrides + game functions).
- `tools/port/gen_game_glue.py` generates the glue (see docs/PORT_PLAN.md):
  148 game variables placed at their PS1 addresses (absolute symbols in an
  assembly file; the Windows linker has no --defsym), 81 bridges from C to
  recompiled/library functions, 113 wrappers from recompiled code to C, and
  `gm_` names so the game's `open`/`read`/`rand` don't clash with the PC's.
- Runtime: `rt_c_to_guest` (C calls recompiled code: a0-a3 + stack arguments,
  stack and ra restored); `rt_call` calls PC addresses directly (the game's C
  file loader `func_800140A0` is given to CdReadyCallback); a vectored exception
  handler turns C calls into PS1 code (overlay entries) into recompiled calls;
  a crash handler prints the exception and the call trace.
- Tested: boot, movie, menus, memory card, Big Air event, all as before. The
  run is faster (7.4k frames in 7.9 s instead of 12 s): the C functions are
  real PC code. `GAME_C=0` still builds the recompiled-only version.
- From now on every function decompiled in src/ is used by the PC build.

### 97. Non-matching C goes into the PC build (policy: "the mix")
Decision (with the user): try for a byte-exact match first; if a function
won't match after a reasonable effort, keep its working C for the PC build and
move on. Such functions sit in `src/game.c` as
`#ifdef NON_MATCHING <C> #else INCLUDE_ASM(...) #endif`; the PC build defines
NON_MATCHING, the matching build does not (still byte-identical, sha1 checked).
- Moved the 21 near-match drafts from `docs/nonmatching/` into `src/game.c`
  this way (folder removed; their notes on what differs travel with them).
  The PC build now runs 134 C functions instead of 113.
- Fixes needed: a duplicate TexCell typedef; `format("bu00:")` uses the real
  string D_80010248; func_8001F28C's prototype is s32; the heap allocators'
  MIPS `break` trap is `HEAP_TRAP()` (`__builtin_trap()` on the PC); `format`
  declared in psyq.h.
- Bug found by testing: the glue passed only 8 arguments, and
  func_8001514C (animated title text) and func_8001DFCC (framed panels) take
  10, so the "TOUR COMPETITION" title vanished and the result rows had wrong
  colours. The glue, rt_call and the trampoline now pass 12.
- Tested: movie, menus, Big Air event and results screen (same as the
  recompiled-only build), auto-save to a fresh card. The 2-player loader
  (func_8001D0EC) is untested (2-player is deferred).

### 98. Main exe: image upload, heap resize and text functions
- New tool `tools/diff_func.py NAME...` (or `--all`): compares single functions
  of the built exe with the original even after earlier functions moved; call
  targets are compared by name (from the asm files, symbol_addrs.txt,
  symbols_psyq.txt), jumps inside a function by offset.
- Matching (4): func_8001EC78 (upload a TIM: palette if flag bit 3, then
  pixels), func_8001ED74 (same, at given places; negative = keep stored),
  func_8001EEE0 / func_8001EFE4 (packed image: 4-byte header, two rects, pixels).
  Keys: the parameter itself is the walking `u16 *` pointer (a separate pointer
  lets GCC fold the steps), `r.x = (x >= 0) ? x : r.x`, `n += 2`, w*h order.
  The compare caught a real bug in the first draft (the 4-byte header).
- NON_MATCHING (4): func_8001F4A8 (heap resize in place; scheduling only),
  func_80013A20 (nibble mirror), func_80012C30 (draw a string with font
  sprites), func_800130F0 (right-aligned number) - the last two are the
  func_80012EA0 family with the same register-allocation problem.
- PC build: `-Wno-error=incompatible-pointer-types` for src/game.c (newer
  clang makes it an error; GCC 2.7 only warns); casts added at two callers.
- Both builds checked: matching sha1 identical; PC build runs the full test
  the same. The PC build now runs 142 C functions (117 matching + 25
  NON_MATCHING) of the main exe's 163.

### 99. Main exe: debug screenshot to the PC (func_8001E6F4, NON_MATCHING)
- func_8001E6F4 saves a VRAM area as a 24-bit BMP on the development PC over
  the PsyQ PC link (PCcreat / PCwrite = func_80044860 / PCclose); the header is
  built 2 bytes into the buffer (BmpFile) so its 32-bit fields are aligned, rows
  are read one at a time with StoreImage, bottom row first, and converted from
  15-bit BGR. Near match: GCC walks the output row with two pointers.
- Matching build identical; PC build runs the test as before.

### 100. Main exe: race/event setup func_8001C6EC (NON_MATCHING)
- func_8001C6EC(state, arg1): sets up the next race or event for the game mode
  (D_800570E0): loads the files (func_8001CC14 / func_8001D5C8 /
  func_8001D0EC), picks the overlay to run, then computes the competition
  standing into D_80058090[0..5] (stage, finished flag, points needed, points
  so far, unk58, rank reached from the thresholds at D_80010CD6).
- New types: GameSetup (the block at D_800570C8: current and saved selections,
  course D_800570DC, mode D_800570E0, stage D_80057118, 8 RiderRec of 0xA8 at
  D_80057124), viewed through `#define g_Setup ((GameSetup *)D_800570C8)`
  since the original addresses all of it from one base register.
- func_8001C67C really takes a second argument that it passes on in a1
  untouched; now written that way (still matching), so the PC build passes it.
- NON_MATCHING because its switch needs a jump table in game.c's .rodata, and
  the data between func_8001C208's table and this one (file id tables, demo
  file names, D_80010D3C) would first have to move into C.
- Checked: PS1 RAM dumps (new: `CB2_DUMP=file` also writes at the CB2_FRAMES
  stop) after setting up the Big Air event are identical between the C build
  and the recompiled-only build for the whole setup block and the standings.

### 101. Main exe: memory card save-file creation (func_80019920, matching)
- func_80019920(name, buf, slot, kind) creates the save file: card title with
  the slot letter, clears 0x2000 bytes, builds the card header with one of 7
  icons and palettes (func_80018044), and writes the game's 8-byte header at
  buf+0x100. Matches byte for byte; the key was writing the local copies of the
  icon tables in the original's declaration order.
- Checked: matching sha1 identical; saving to a fresh card in the PC build
  still writes BASCUS-94358SAVE0 starting with "SC".

### 102. Main exe: round intro screen (func_800143E0, NON_MATCHING); C runs on the PS1 stack
- func_800143E0(mode, info): the "TOUR COMPETITION ROUND n" screen - title,
  round number, stage name, the event's pictures, points and letters, a
  blinking mark and two panels fading in; mode 0 waits for loading to finish
  and Start/Cross. Size is within 2 instructions of the original (805 vs 807);
  left as NON_MATCHING (register allocation / stack slots). This was the last
  non-sound function of the main exe.
- Found a port bug with it: C functions kept their local arrays on the PC
  stack, so a primitive buffer there got a PC address, and the GPU's 24-bit
  ordering-table links can't point to it (the screen was skipped). Now C
  functions called from game code run on the game's own stack in PS1 RAM, as
  on the console (rt_enter_c / rt_call_on_stack in port/runtime.c; the
  generated wrappers use it). When such C code calls recompiled code, the call
  switches back to the PC stack and the game stack continues below the C
  frames.
- Checked: matching sha1 identical; PC test shows the intro screen and then
  the results (JIN 134, NICK 44); memory card save still works.

### 103. Overlays in C: INIT.BIN (5 matching, 3 NON_MATCHING)
- The INIT overlay is now split into functions (`[0x4, c, init]` in
  ovl/init.yaml, `src_path: src/ovl`), with its C in `src/ovl/init.c`. The
  Makefile builds `src/ovl/<name>.c` into the overlay and skips the
  `nonmatchings` folders; `tools/gen_overlay_configs.py` knows which overlays
  are in C (C_OVERLAYS) so re-running it keeps them.
- Tools: `check_funcs.py ovl/init`, `diff_func.py --ovl init NAME`,
  `OVL=init tools/m2c.sh NAME`.
- New `include/game.h`: types and functions of the main program that overlays
  use too. The setup block at D_800570C8 is now one struct (GameSetup, 0xF5C
  bytes: selections, 8 rider records with four 34-byte names each, course,
  event and other best records) declared as `extern GameSetup D_800570C8`, so
  code can address its fields directly as the original does. game.c updated
  (all its functions still match).
- INIT functions:
  - ovl_init_entry (matching): on the first boot shows the warning (if
    func_80018F44 says so), builds the disc file table, plays the opening.
  - func_8005AC00 (matching): the warning screen (WARNING.FBD in 2 strips).
  - func_8005C7C0 (matching): inverts a 256-colour palette in VRAM.
  - func_8005C87C (matching): image upload that sets the semi-transparency bit.
  - func_8005CA34 (matching): "LzP1" decompressor.
  - func_8005ADC4 (NON_MATCHING, same size, two registers swapped): resets the
    setup block and best records to the defaults stored in INIT.
  - func_8005C2A4 (NON_MATCHING, its switch table is in INIT's data): sets up
    the 320 particles of the opening in one of 7 patterns.
  - func_8005B694 (NON_MATCHING): the "UEP Systems PRESENTS" opening at
    640x480 (logo, particles forming the letters, fade out; skippable).
- PC build: the glue generator handles overlay C files (names prefixed
  `init_c_`, skip-list lines `init:NAME`); port/build.sh builds every
  `src/ovl/*.c`, and clears an overlay's old recompiled files before
  regenerating them.
- Checked: all 15 files still match their sha1. The opening compared with the
  recompiled-only build: with `CB2_VSYNC1` (new: fixes VSync(1)) and the 2
  frames the C build boots faster taken into account, all 7 particle
  patterns are pixel-identical. Full play test and memory card save work.
  (The rivals' scores differ, 104 instead of 134: INIT seeds rand() with the
  frame counter, and the C build reaches INIT 2 frames earlier.)

### 104. All overlays split into functions; code shared between overlays written once
- The other 13 overlays are now split like INIT (`[0x4, c, <name>]`, C in
  `src/ovl/<name>.c`, still all INCLUDE_ASM). 3430 functions in all.
- The race overlays (BP, COMB, FREE, HP, OMT, SBC1, SBC2, TM, VS and parts of
  others) carry copies of the same engine code at different addresses.
  `tools/find_shared.py` finds identical functions (comparing the code with
  addresses masked out): 452 groups cover 2750 of the 3430 functions
  (list in docs/shared_functions.txt).
- `tools/align_shared.py` gives each group one name in every overlay that has
  it: `s_<overlay>_<address>` for functions (address in the first of comb,
  ...) and `sd_<overlay>_<address>` for the variables they use. It writes these
  into a marked section of each `ovl/<name>.symbols.txt` (hand-given names are
  left alone) and the group list to docs/shared_groups.txt (426 groups, 2555
  functions, 3813 variable names).
- `tools/use_shared.py`: a shared function is decompiled once, into
  `src/ovl/shared/<name>.c`; the script replaces its INCLUDE_ASM line with
  `#include "ovl/shared/<name>.c"` in every overlay that has it. Each overlay
  file starts with `#include "ovl/shared.h"` and defines `OVL_ASM_DIR` so a
  NON_MATCHING shared file can fall back to `INCLUDE_ASM(OVL_ASM_DIR, name)`.
  The Makefile now rebuilds overlays when a shared file changes.
- First batch: 26 small shared functions (226 copies over 10 overlays): 22
  matching, 4 NON_MATCHING (s_comb_80070C78, s_comb_80072164,
  s_comb_8009621C, s_comb_80080770: same size, register or instruction order
  only). Sound functions (SpuSetKey callers) are left as asm.
- Checked: all 15 files match their sha1; the PC build compiles all 14
  overlay C files; the play test runs a race to the results screen.

### 105. Second batch of shared overlay functions (22: 12 matching, 10 NON_MATCHING)
- 22 more functions written once in `src/ovl/shared/` (20-32 instructions,
  each in 9 or more overlays): counters, a score formula, camera setup
  (GsInitCoordinate2/GsSetRefView2), a blinking flag, a value kept within
  80..160, point and colour tables, heap blocks, a direction angle (ratan2),
  2D length (SquareRoot0/12), a clip code, saving two palettes from VRAM
  (StoreImage), adding a primitive to the ordering table, offset-to-pointer
  fixups, a list search.
- Variables used by more than one shared file are declared once in
  `src/ovl/shared.h` (packet pointer D_80058ACC as `u32 *`, the point sets,
  the colour table, the three heap blocks, libgs/libgte prototypes), so that
  shared files that end up in the same overlay agree.
- Matching lessons: a 12-byte struct copy gives the lw/lw/lw sw/sw/sw order;
  an `int` result variable in a function returning s16 keeps constants like
  0xF800 unsigned (andi); a function's own size change shifts every later
  address, so fix size mismatches first, then compare the rest.
- NON_MATCHING (same size, register or order only, unless noted):
  s_comb_8005FC1C, s_comb_8006AC14, s_comb_80095530, s_comb_8009624C,
  s_comb_800977A8; and different size: s_comb_80074D58, s_comb_800807B4,
  s_comb_80091424, s_comb_80095588, s_comb_80097B44.
- Left as asm (sound / streaming): s_comb_80069CE0 (SpuGetKeyStatus),
  s_comb_8007E6D4 (func_80015C8C), s_comb_800658FC (waits on func_80016220).
- Checked: all 15 files match their sha1; PC build and play test (race to
  the results screen) unchanged.

### 106. Third batch of shared overlay functions (20: 14 matching, 6 NON_MATCHING)
- 20 more shared functions (20-45 instructions, 9+ overlays): setting three
  16-byte settings, running a timed list of entries (two copies), freeing a
  setup's blocks, an id-range test, camera aim and camera matrix setup
  (RotMatrixX), an animated icon, a list reset, three speed curves, a vector
  from length and angles (rsin/rcos) and back (ratan2/SquareRoot0), adding
  3- and 5-word primitives to the ordering table, slot search/free in object
  lists.
- shared.h now has MATRIX/SVECTOR, RotMatrixX, ShPrim3/ShPrim5, and the
  colour table entry holds its 3-word primitive at 0x14.
- Some also appear in MAIN_SEL and ENDING (now 2 and 3 functions in C there).
- Matching lessons: `a < 2 && a >= 0` is folded into one unsigned compare,
  nested ifs keep the original two tests; an argument the function only passes
  on (a3 here) must still be a parameter; `a = b = c = 0` stores c first;
  testing `i < l->count` (not a cached copy) lets gcc skip the check when the
  list is empty.
- NON_MATCHING: s_comb_8006A1A0, s_comb_80097800, s_comb_80095E90 (size);
  s_comb_8007DCE0, s_comb_8007DD6C, s_comb_8007DE04 (registers only).
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 107. Fourth batch of shared overlay functions (26: 19 matching, 7 NON_MATCHING)
- Every remaining shared group of up to 30 instructions, whatever the number
  of overlays (some only in 2-8 overlays, including MAIN_SEL): rider state
  summary, saving/restoring the rider's 0x3BF4-byte block, a push force, a
  list clear, drawing-widget wrappers that advance the packet pointer, number
  display (2 and 3 digits), a bit count, a field sum, list setup/search in
  MAIN_SEL.
- BP's rider structure is laid out slightly differently (fields from about
  0xC00 on are 8 bytes lower), so the same code is two groups there; each gets
  its own file.
- Left out: sound/CD-audio callers (s_comb_80060728, s_comb_800658FC,
  s_comb_80069D40, s_omt_8005F918, s_omt_80068C64), two functions whose
  switch table is in overlay data (s_bp_8005F8F8, s_comb_800608D4), the
  2-player link function s_comb_80075AFC, a busy-wait (s_mode_sel_80068AB4)
  and the copies of Sony library code (MDEC/DMA callbacks) in MODE_SEL.
- 9 names were given to more than one group by align_shared.py (same name,
  different code). tools/use_shared.py now refuses those names.
- shared.h: ShBlock3BF4, ShWidget, the race settings pointer
  sd_comb_800A5D5C (two shared files had declared it with different types;
  only the PC build, which compiles the NON_MATCHING code, noticed).
- NON_MATCHING: s_main_sel_80074CC8, s_bp_800766E4, s_comb_8006BC40,
  s_comb_80081270, s_comb_8006AB40, s_hp_8006A874, s_main_sel_80074AE0.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 108. Fifth batch of shared overlay functions (21: 11 matching, 10 NON_MATCHING)
- The 21 remaining shared functions of 31-60 instructions that are in 7 or
  more overlays: frame start (packet area, clear each player's OT), screen
  fades (a full-screen TILE), a centred rectangle, running an object's timed
  lists, a camera shake, finding the ground triangle under an object, reading
  both pads, a two-line label, random points, VRAM animations (palette and
  strip rotation/scroll, palette restore, frame upload), two 16x16 sprites,
  the screen clip rectangle, the pad button table, model object lists.
- Findings: what was called a "widget" is a GsOT (ordering table) header
  (unk4 + 0xC is entry 3, unk4 + 0x1FFC the last); loops that run `i <= 0`
  are per-player loops built for one player.
- The pad buffer at 0x800A4CBC had no shared name in COMB (the others call it
  sd_bp_8009EBDC). Named by hand in ovl/comb.symbols.txt and COMB re-split
  (new build/resplit1.sh-style step: split, then tools/use_shared.py).
- Matching lessons: two fields of one struct (not an array) get the
  `%lo(sym+2)` addressing; a constant 0x8000 stored to a u16 is `ori`, to an
  s16 `li -32768`; a function that only passes its first argument on must
  still name it.
- NON_MATCHING: s_comb_8006FAAC, s_comb_80075A68 (pads), s_comb_80080808,
  s_comb_8006BE3C, s_comb_80078470, s_comb_80080938, s_comb_800809F4,
  s_comb_80080FD8, s_comb_80081184, s_comb_80096FA8.
- Checked: all 15 files match their sha1; PC build and play test unchanged
  (the PC build now reads the pads through the C version).

### 109. Sixth batch of shared overlay functions (11: 5 matching, 6 NON_MATCHING)
- Shared functions of up to 60 instructions found in 2-6 overlays: freeing
  the riders' memory at the end of a race (1-player and 2-player versions),
  updating each rider, the result of a run (2, 1 or 0), a rider's trick
  points, a 192x24 sprite, three flat lights plus ambient (menus), and a
  list of model slots (take a free slot / free one).
- shared.h: `sd_comb_800A5B10` (the rider pointers) declared once; ShRace
  gains unk1C; GsSetFlatLight, GsSetAmbient, GetClut declared.
- Matching lessons: two arrays 4 bytes apart (sd_bp_8009E928/8009E92C) must
  stay two symbols; a value passed to a call and then read back is kept in a
  pointer variable (`s32 *q = &x; f(q); y = *q;`); a global address used in
  a loop can be hoisted with a local pointer; returning one variable instead
  of two `return`s keeps the shared `move v0` at the end.
- NON_MATCHING: s_bp_8005F024, s_comb_8005FB48, s_comb_800605A8,
  s_comb_80060660, s_comb_8006B2D0, s_main_sel_80074B38.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 110. Seventh batch of shared overlay functions (16: 4 matching, 12 NON_MATCHING)
- First batch of the larger shared functions (67-80 instructions, in 9
  overlays). The small 9-overlay ones that are left all drive sound
  (SpuSetKey, SpuGetKeyStatus, CD audio) and stay asm for now.
- Functions: a point part of the way between two others, a segment search,
  VRAM animation settings per scene, taking a free object, a new entry list,
  camera setup, a centred textured rectangle (POLY_FT4), fade levels, a
  cached rotation matrix, a same-side-of-plane test, swapping two list
  entries, row unpacking (bit masks, repeat-the-byte-above), steering with a
  short hold, a coloured entry from a TIM image, a shaded textured rectangle
  (POLY_GT4), course signs on courses 3 and 4.
- psyq.h: POLY_GT4 and CVECTOR. shared.h: RotMatrix, ApplyMatrixSV,
  Push/PopMatrix, SetPolyGT4, GetTPage, D_80058E20 (identity matrix),
  sd_comb_8009FF58 and sd_comb_800A5AE4 declared once; ShColor gains
  unk10/unk12.
- PC build: two shared files declared s_comb_800654F0 with different return
  types; both now use `void *`.
- Matching lessons: arguments computed before a switch (k, pos) are held in
  registers, so name them as locals at the top; `(f << 16) >> 31` passes the
  sign of a 16-bit flag; a shared tail (`f = -1; n = 8;`) after an
  if/else shows the original jumps into it.
- NON_MATCHING: s_comb_8005EC58, s_comb_800654F0, s_comb_8006A740,
  s_comb_8006D400, s_comb_80076C2C, s_comb_8007A104, s_comb_8007D65C,
  s_comb_8007DBB8, s_comb_8007E960, s_comb_80091480, s_comb_800960E4,
  s_comb_80097A18.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 111. Eighth batch of shared overlay functions (12: 3 matching, 9 NON_MATCHING)
- Shared functions of 80-92 instructions in 9 overlays: sprite setup
  (SPRT + DR_MODE + position), the overlay picture (POLY_FT4), setting the
  world rotation and rotating by its inverse, a point of two track sections,
  text drawing (one character at a time from a font page, with line wrap;
  centred or at a column/row), a race time as M'SS"mmm, a sliding message,
  a direction table lookup, and where two points lie against a line.
- psyq.h: VECTOR, DVECTOR, DR_MODE. shared.h: the world rotation globals
  (sd_comb_800A5D98/5AF8/5D70/5EB8), ShTrack (0x90-byte track section,
  pointer sd_comb_800A4D80), ShColor's text fields (x, y, u, v, character
  size), strlen/sprintf, ApplyMatrixLV, SetDrawMode, SetPolyFT4, and the
  prototypes of s_comb_80095D20 and s_comb_8009624C.
- sd_comb_8009A4FC is read as 32 bits in one file and 16 in another; it is
  declared s32 and the 16-bit reader uses `*(s16 *)&`.
- PC build fixes: unprototyped declarations clash with functions that take
  u8/s16 parameters, so those get one real prototype in shared.h.
- NON_MATCHING: s_comb_80064418, s_comb_8006A8A8, s_comb_8006C358,
  s_comb_80072194, s_comb_80077EE4, s_comb_80078924, s_comb_8007F134,
  s_comb_80095D20, s_comb_80095F24.
- Checked: all 15 files match their sha1; PC build and play test unchanged
  (the results screen text now comes from the C text functions).

### 112. Ninth batch of shared overlay functions (9: 2 matching, 7 NON_MATCHING)
- Shared functions of 92-111 instructions in 9 overlays: rotating a short
  vector by the inverse world rotation, double-size text (string and one
  character as POLY_FT4), a new text/sprite colour entry, a number to text
  (width, padding, sign), a "three points close together" test, a pulsing
  semi-transparent rectangle, fade curve 9, and a number drawn with the
  digit sprite.
- s_comb_8006FEE8 left as asm: its first draft has too many unclear stack
  values.
- PC build: functions with s16 parameters can't be called through an
  unprototyped declaration, and every file that declares a function must
  agree on its return type (s_comb_80076FA0 and s_comb_80078A7C return the
  count drawn; their declarations in s_comb_8006AB40, s_hp_8006A874 and
  s_comb_80078924 now say s32).
- Matching lesson: `if ((s16)v < 0)` compiles to sll/bgez, `v & 0x8000` to
  andi/beqz.
- NON_MATCHING: s_comb_80076D68, s_comb_80076FA0, s_comb_80078A7C,
  s_comb_80078BFC, s_comb_8007DE98, s_comb_800920FC, s_comb_80095AEC.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 113. Tenth batch of shared overlay functions (5, all NON_MATCHING)
- Shared functions of 112-128 instructions in 9 overlays: loading a TIM
  image (and palette) into VRAM for a sprite, a rotated and scaled quad,
  numbers in the text font (with fill digit) and in red with the digit
  sprite, and a sign that slides in, waits and slides out.
- Left as asm for now: s_comb_8007E728 (calls the sound-volume function
  func_80015D84) and s_comb_80091220 (the packer for the row format that
  s_comb_80091480 unpacks; to be done with it).
- All five differ from the original only in instruction order or register
  choice; they stay NON_MATCHING. Declarations of s_comb_8007735C fixed to
  return s32 (the places drawn).
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 114. Eleventh batch of shared overlay functions (6: 2 matching, 4 NON_MATCHING)
- The last shared functions of 129-139 instructions in 9 overlays: putting
  an object on the ground near a triangle, a course's extra path tables
  (mirrored for mirror mode), two pictures that drop in and rise out, a
  gauge (POLY_GT4), the slope of the ground in a direction, and the sky
  dome points (3 + 7 rings of 16).
- With this, every shared function of 9+ overlays up to 140 instructions is
  in C, except sound callers, s_comb_8006FEE8, s_comb_8007E728 (sound
  volume) and s_comb_80091220 (packer). The 761-instruction s_comb_80078FAC
  remains.
- shared.h: memset; sd_comb_800A4D50 (sky dome) declared once.
- PC build fixes: s_comb_8007B3A8's third argument is a pointer (the
  counter), so s_comb_8006BC98's declaration and parameter now say s32 *;
  s_comb_80069ACC takes s32 offsets (cast to s16 inside) so the
  unprototyped call in s_comb_80064418 stays valid; func_80012B6C declared
  the same way everywhere.
- NON_MATCHING: s_comb_80069ACC, s_comb_800702F4, s_comb_80077548,
  s_comb_80078D80.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 115. Twelfth batch: shared functions in 2-8 overlays (12: 6 matching, 6 NON_MATCHING)
- Started on the shared groups used by fewer overlays, smallest first (118
  left after skipping sound callers). Many come in comb/bp pairs: the same
  code with the rider struct's later fields 8 bytes apart.
- Matching: rider state restore (s_comb_8006988C / s_bp_8006865C, the
  inverse of the 80069814 / 800685E4 save), rebuilding the rider's and
  board's rotation matrices (s_comb_800699A0 / s_bp_80068770), clearing
  sbc1's 8-entry table (s_sbc1_8005FBB0), and an sbc2 course setup from two
  small tables (s_sbc2_8006684C).
- NON_MATCHING: direction arrow angle (s_comb_8005EDC4 / s_bp_8005E700),
  on-screen check of a point above the rider (s_comb_8006BD38 /
  s_bp_8006A79C), ground search in a triangle and its neighbours
  (s_comb_8006FB98), omt score panel (s_omt_8008574C).
- shared.h: RotMatrixY/Z, SetRotMatrix, RotTransPers; ShRace.unk0.
- Matching lesson: in the restore, store order is 1D8, 1DA, 1DC, ... and the
  scheduler then interleaves; the order written first did not match.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 116. Thirteenth batch: shared functions in 2-8 overlays (8: 1 matching, 7 NON_MATCHING)
- Matching: s_comb_80070CC4 (course start entries and race counters).
- NON_MATCHING (scheduling or register choice only):
  - rider reset at the start: s_comb_80064984 / s_bp_8006391C
  - rider falls (remember where and when): s_comb_80075070 / s_omt_800739F0
  - course pieces around a triangle: s_comb_8005DF88
  - distance from the start shown as a number: s_comb_8006A9EC
  - omt per-frame panel: s_omt_8005E874
- Very large rider struct: these use byte-offset macros (H/W/B, #undef'd at
  the end of each file) instead of a struct with dozens of pads. The bp/omt
  copies are the same code with fields from 0xCB0 and 0x48xx on 8 bytes lower.
- shared.h: prototype for s_comb_80095588 (s16 parameters; needed by the PC
  build).
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 117. Fourteenth batch: shared functions in 2-8 overlays (10: 1 matching, 9 NON_MATCHING)
- Matching: s_comb_80086EF8, ranking the 8 riders by score (mode 1 first
  run, 2 both runs, 3 points from placings via D_80047DA0). Lessons: the
  ranking loop reuses the first loops' counter; in mode 3 the sum is read
  into a temporary before the "pts >= 0" test.
- NON_MATCHING:
  - slope ahead/sideways averaged over 16 frames: s_comb_80062B2C /
    s_bp_80061ABC
  - pushing the rider in one of four directions: s_comb_80062CF8 and
    s_comb_80062E8C (byte-identical twins) / s_bp_80061C88, s_bp_80061E1C
  - results-bar spacing: s_comb_80087080
  - a screen with its own double-buffered draw loop (main_sel/omt):
    s_omt_80085F24
- The sbc1 table from step 115 (8 entries of 0xA8) is the riders' results:
  two run scores at +0x2/+0x4 of each entry, a bar position at +0x8E,
  placings at +0x94.
- shared.h: prototype for s_comb_800702F4 (struct tag S800702F4) so callers
  in earlier files compile in the PC build.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 118. Fifteenth batch: shared functions in 2-8 overlays (9: 2 matching, 7 NON_MATCHING)
- Matching: steering in the start gate, turning with the pad and pushing off
  (s_comb_80075894 / s_bp_80073CE4). Lesson: write `<< pad * 16` in each test
  rather than keeping the shift in a variable.
- NON_MATCHING:
  - turning the speed towards the facing (s_comb_80062978 / s_bp_80061908)
  - one start-gate frame (s_bp_80073B2C)
  - place 1 or 2 in a two-rider race (s_comb_8005F398)
  - clearing the run record and loading a saved one (s_comb_80074DB4)
  - pose matrices with the in-air variant (s_omt_80068814)
- bp.c now defines OVL_BP: in bp the sound-effect call of s_bp_80073B2C goes
  to an empty stub (func_80068B10) instead of s_comb_80069D40, so the shared
  file picks the name with #ifdef OVL_BP.
- shared.h: sd_comb_800A4CB0 and sd_comb_800A5AE0 (type ShSet12) declared
  once; prototype for s_comb_800966A8.
- Checked: all 15 files match their sha1; PC build and play test unchanged.

### 119. Sixteenth batch: movie-player and MDEC helpers (16: 11 matching, 5 NON_MATCHING)
- The candidate list had missed shared groups whose asm only exists in an
  overlay other than the one in the name (e.g. s_mode_sel_* functions present
  in mode_sel and ending, asm under ending/). 16 small ones done:
  - matching: s_comb_80075AFC (returns 0), MDEC library helpers
    s_mode_sel_8006EFA4 (reset), 8006F104, 8006F18C, 8006F224/8006F248
    (DMA callbacks), 8006EFDC (default tables), 8006F110 (decode flags),
    8006F3FC (start a DMA to the MDEC), 8006F5BC (status), and 800681B0
    (play movie i from g_FileTable)
  - NON_MATCHING: 80068708 (CD seek and stream read with retries), 800688FC
    (next movie frame), 80068AB4 (wait for frame decoded), 8006F1AC/8006F1E8
- tools/use_shared.py: a shared C file now goes only into the overlays its
  group lists. A name can also be an unrelated function in another overlay
  (s_comb_80075AFC is a 0x158-byte function in comb/vs); the tool now also
  undoes such includes. It undid 4 from earlier batches (all NON_MATCHING,
  so the PS1 build was unaffected, but the PC build had wrong code). The
  OVL_BP switch from step 118 is gone again: bp is not in that group.
- PC port fixes:
  - port/build.sh defines PORT for the hand-written C.
  - PORT_WAIT() (src/ovl/shared.h, _port_wait in port/hw.c): busy-wait
    loops in C call it each round so emulated time passes and callbacks
    run; without it the movie player waited forever for "frame decoded".
  - Functions that touch hardware registers through pointers (MDEC/DMA at
    0x1F80xxxx: s_mode_sel_8006F3FC, 8006F5BC) are `#ifndef PORT`: the PC
    port keeps their recompiled code, which reaches the emulated hardware.
- Lesson: once a function is wrapped, tools/diff_func.py compares the asm
  fallback and says MATCH; check the size of the C before unwrapping.
- Checked: all 15 files match their sha1; PC build and play test unchanged
  (intro movie plays, results screen as before).

### 120. Seventeenth batch: more movie-player helpers (14: 5 matching, 9 NON_MATCHING)
- matching: s_mode_sel_8006F368 (send a command and its data to the MDEC by
  DMA), 8006F48C/8006F524 (wait until the MDEC input/output is free, with
  timeout), 8006F068 (set and send the quantisation tables), 8006864C
  (start streaming a movie: clear screen, ring buffer, MDEC reset, callback)
- NON_MATCHING: s_mode_sel_800685A8 (player set-up; constants are scheduled
  differently), 80068788 ("decoded" callback: next slice, load finished
  one into VRAM), 8006898C (next frame from the stream ring), 8006F26C
  (MDEC reset), 8006F5D4 (timeout report), 8006FA98 (unpack the default
  tables), s_main_sel_8005D7D0 (load a TIM image), s_main_sel_80079B9C
  (memory card screen loop), s_comb_8005E9E0 (course event table)
- The MDEC register functions (8006F368, F48C, F524, F26C, F5D4) are
  `#ifndef PORT`, like step 119's, so the PC port keeps the recompiled code.
- Matching lesson (8006F068): copy loops walk the argument register itself;
  keep a saved copy for the second loop and the return value.
- s_mode_sel_800688FC now declares the frame from 8006898C as a pointer
  (the PC build refused the mismatched declarations).
- Checked: all 15 files match their sha1; PC build, intro and results-screen
  play tests unchanged.

### 121. New final goal; eighteenth batch (8: 1 matching, 7 NON_MATCHING)
- The user set the final goal (2026-12-12): a buildable source tree for a
  modern Windows exe that plays like the console game but is PS1-independent,
  so it can get a new compiler, shaders, 60 fps and new features. Rebuilding
  the original disc 100% is not a goal. docs/PORT_PLAN.md has the new stages:
  1. all game code in C
  2. native PsyQ replacements
  3. leave the PS1 memory map / 64-bit
  4. modern renderer
  5. 60 fps and features
- Matching is now optional: write working C and go NON_MATCHING at once
  unless a match comes quickly. The sha1 checks stay, as a free regression
  test.
- Batch 18:
  - matching: s_comb_80065604 (mirror rider textures in VRAM)
  - NON_MATCHING:
    - s_comb_80060C24 (smooth a value over its last 4 readings)
    - s_comb_80090750 (3 HUD panel sprites)
    - s_comb_8008B418 (race time as 8 digit sprites)
    - s_comb_8008D91C (panel slide-in animation)
    - s_bp_80073204 (start a run record, take a matching saved one)
    - s_omt_80085D54 (scaled number with unit sign)
    - s_comb_8006B370 (debug settings display)
- src/game.c: func_8001DE20 (tiled background) now returns the last
  texture-page pointer as the original does; its callers use it.
- PC port: in sbc1 the part-time table pointer of s_bp_80073204 is NULL. The
  PS1 then reads RAM address 0 (the mirror of 0x80000000); under PORT the C
  does the same. Stage 3 (leaving the PS1 memory map) must replace this
  with a real default.
- Checked: all 15 files match their sha1; PC build, intro and results-screen
  play tests unchanged.

### 122. Nineteenth batch (6: 1 matching, 5 NON_MATCHING)
- matching: s_comb_8005BBD8 (screen layout: view centre and rectangles for
  one view or a left/right or top/bottom split)
- NON_MATCHING:
  - s_comb_80061C20 and its bp/omt/sbc1/tm twin s_bp_80060C44 (set up the
    rider camera; it rises and rolls with speed above 70 and tilts below it)
  - s_comb_8006B920 (build a trick name such as "Fakie 540" or "Shifty to
    Mute Grab"; the results screen of the play test shows it working)
  - s_comb_8008EE7C (3-item picture menu with a pulsing cursor)
- s_comb_8008B9DC now returns its last texture-page pointer, as the
  original does (still matching).
- 0x800A4A20 is used both as 4 view numbers (s_comb_8005BBD8) and as two
  buffer pointers (s_comb_8005B8D0); the view code addresses the block as
  `sd_comb_800A4A14[10]`, so the two C declarations don't clash.
- Checked: all 15 files match their sha1; PC build, intro and results-screen
  play tests unchanged.

### 123. Twentieth batch (4 NON_MATCHING); demo-race play test finds a crash
- NON_MATCHING:
  - s_comb_8005E7A4 and its bp/omt/tm twin s_bp_8005E0E0 (draw the rider
    model: scale the root matrix for the size, sort each body part, then the
    board one ordering-table step nearer)
  - s_omt_80085878 (six score columns with labels and a frame)
  - s_comb_8008E988 (a number 0-999 as scaled digit quads)
- New port/playtest.sh: `results` is the scripted Big Air event up to the
  results screen (the old /tmp/run.sh); `demo` plays with no input through
  the intro movie and title into the 3D demo race. The results test never
  shows a rider on the slope; the demo does.
- The demo test found a crash from step 118: s_comb_80074DB4 (the
  comb/free/hp/sbc2/vs twin of s_bp_80073204) reads the NULL part-time
  table of the demo race. It now gets the same PORT fix as step 121.
- Checked: all 15 files match their sha1; both play tests run (demo: loading
  screen, rider on three courses, trick name "Backflip Mute Air").

### 124. 2-player postponed; twenty-first batch (4: 1 matching, 3 NON_MATCHING)
- The user decided (2026-12-12): leave the 2-player-only code (the VS
  overlay's own functions, shared groups that exist only for VS, 2P menu
  screens) as asm until the end, like sound. 2P branches inside shared
  functions that 1-player code also runs are still done. Postponed so far:
  s_comb_800600E8 and s_comb_80060328 (comb/vs: comparing two riders).
- matching: s_comb_80089C40 (three menu items; the selected one grows in
  and slides to the top). Lesson: `t * 320 * t` and `t * (t * 320)`
  give the two operands of `mult` in opposite order.
- NON_MATCHING:
  - s_comb_800617CC and its bp/omt/sbc1/tm twin s_bp_800607F0 (camera
    follow: pitch from steering through s_comb_80060C24, turn towards the
    next course point by at most 0x5B a frame, ease the height)
  - s_omt_80085AB4 (score of up to 4 digits plus unit sign, each character
    popping in and shrinking)
- Checked: all 15 files match their sha1; both play tests (port/playtest.sh
  all) unchanged, demo-race camera included.

### 125. Twenty-second batch (3 NON_MATCHING)
- s_bp_8005B4A4 (bp/omt/tm: allocate the race: the 0x491C-byte rider, its
  0x1B8 block, its list, three record buffers, two 0x20C0 buffers, the work
  area; then the course light; 0 when memory runs out). The Big Air play
  test runs through it.
- s_comb_8008EBB0 (the "continue?" panel: title slides down, the 3-item
  menu slides in and bounces from frame 0xD2)
- s_comb_80090094 (board-stats panel: frame, labels, three growing bars,
  then a texture page)
- Declarations: s_comb_8007A104 and s_comb_80090354 now return `void *`
  (all shared files of an overlay are one translation unit, so a file can't
  name another file's local struct types); s_comb_80078D80 (u8 parameters)
  got a prototype in shared.h.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 126. Twenty-third batch (3 NON_MATCHING)
- s_comb_8007379C (comb/free) and its bp/omt/sbc1/tm twin s_bp_80071D78:
  put the rider on the course. Either keep the speed and recompute it
  (from == -1), or find the ground under the position (two ground queries,
  the lower valid one wins). Then reset the body and board matrices, the
  list and the last two motion states (0x28 bytes at 0x80 -> 0xD8,
  0x28 -> 0x80). The twins differ in the 0x48xx/0xCxx offsets and in the
  list pointer: 0x4914 in comb but 0x490C in bp (m2c showed 0x490C for
  both; the asm says otherwise).
- s_comb_8009042C (board-stats panel: two labels and the board-kind name)
- Checked: all 15 files match their sha1; both play tests give the same
  frames as before.

### 127. Twenty-fourth batch (3 NON_MATCHING)
- s_comb_800622D8 (comb/free) and its bp/omt/sbc1/tm twin s_bp_800612DC:
  the gravity pull for one frame. In the air a fixed pull (bigger above
  speed 0xA000, another one while landing); on the ground the pull is
  replaced by the step down to the ground found under the moved position
  (s_comb_8006FC8C). On the board edge the sideways part is cut to 3/10.
  Added to the speed vector (comb 0x48D8, bp 0x48D0).
- s_comb_80061440 (comb/free/vs: camera follow in "slope" mode; pitch
  from the slope between the last course points, capped at 800; yaw
  turns at most 0x5B a frame; height eases to a limit)
- Checked: all 15 files match their sha1; both play tests give the same
  frames as before (the demo race runs the gravity code every frame).

### 128. Twenty-fifth batch (4 NON_MATCHING)
- s_comb_80069E00 (comb/free/vs) and its bp/omt/sbc1/tm twin s_bp_80068BA0:
  fill the controller-vibration request from the rider (heading error,
  the tricks being held, distance to the last mark, the power bar, the
  lean and turn input). Twins differ in the 0x48xx/0xC3x/0x89x offsets
  and the three strength tables.
- s_comb_8006AEEC (comb/free) and its twin s_bp_80069C8C: the 3D arrow over
  the rider that points down the course (aims at the triangle two steps
  ahead, turns at most 0x5B a frame, grows in over 12 frames). The
  original writes 0 to address 0 at the start; under PORT that goes to
  0x80000000 (the same RAM the PS1 hits, through the mirror).
  GsDOBJ2/GsCOORDINATE2 are not visible to the shared files, so a small
  local {flg, MATRIX} type is used.
- Checked: all 15 files match their sha1; both play tests give the same
  frames as before.

### 129. Twenty-sixth batch (3 NON_MATCHING)
- s_comb_80089504 (bp/comb/free/vs: a menu screen with its own draw loop,
  like s_omt_80085F24; s_comb_800896C0 draws it; returns the chosen item)
- s_comb_8008FE70 (bp/comb/free/vs: shows the board-stats panel until a
  face button or 301 frames, with a DR_OFFSET for the buffer)
- s_comb_80089310 (comb/omt/sbc1: draw a time in tenths: icon, tenths
  digit, separator, two-digit seconds). The PC compiler refuses to assign
  between two anonymous structs, so the byte copies use named types.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 130. Twenty-seventh batch (6 NON_MATCHING, three twin pairs)
- s_comb_80070514 / s_bp_8006ECA4: did the rider pass through the ground
  between two motion states? (ground at the new spot, -2 = above,
  -1 = through; on landing s_comb_8006F13C; speed cut when too deep)
- s_comb_8005F544 / s_bp_8005EA24: race places (progress along the course;
  on the same triangle, who is ahead along the course direction).
  bp's copy has one rider.
- s_comb_8005F7EC / s_bp_8005ECD0: riders bumping into each other (pair
  close riders whose paths cross, push them apart, harder when head-on).
- Lesson: a file that declared sd_comb_800A5D5C as `u8 *` broke six
  overlays' sha1 (and the PC build) because shared.h has it as `ShRace *`;
  use the shared type. sd_comb_800A5B10 stays `[2]` everywhere.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 131. Twenty-eighth batch (3 NON_MATCHING)
- s_comb_8006A288 (comb/free/vs) and its twin s_bp_80069028: trick button
  combos. 13 command entries of 0x48 bytes (comb 0x890, bp 0x888): timer,
  window, step, length, state, trick id, key list. A finished combo
  returns its trick id and resets the entries that may not follow it
  (table of 5 pairs). A d-pad step followed by a d-pad key is taken in the
  same frame.
- s_comb_8008DB08 (bp/comb/free/vs): the pause menu with its own draw
  loop (4 items; item 1 opens a 0..3 setting kept in *val).
- s_comb_80075A68 now returns the pad value (the PS1 code leaves it in v0
  and the pause menu uses it); s_comb_80075AFC is called without
  arguments on the PC.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 132. Twenty-ninth batch (2 NON_MATCHING)
- s_comb_8005FC84 (comb/free/vs) and its twin s_bp_8005F158: (re)start
  the rider from a start record (settings, camera, model); from == -1
  puts it on the course line moving downhill at the start speed;
  reset == -1 also clears the ground queries and motion states and drops
  the rider at the spot (or on its start line for a fixed start). The PS1
  code passes a 4th argument to s_comb_80064418 that the callee ignores;
  the PC call leaves it out.
- s_comb_800607B4 (s16 parameter) now has a prototype in shared.h through
  a struct tag (S800607B4); still matching. sd_comb_8009A4FC stays s32
  (the spawn code reads its low half).
- Checked: all 15 files match their sha1; both play tests unchanged.

### 133. Thirtieth batch (2 NON_MATCHING)
- s_comb_80090920 (bp/comb/free/vs): a bar of n pixels in 9-pixel
  segments of growing height, shaded between two colours (semi-transparent
  POLY_F4). Used by the board-stats panel.
- s_comb_80090DA4 (bp/comb/free/vs): draw up to 20 polygons of a TMD model
  as flat textured quads (lit with the given rotation, projected from a
  fixed camera). The board picture in the stats panel.
- include/psyq.h: added POLY_F4 and setPolyF4 (the standard PsyQ layout).
- Checked: all 15 files match their sha1; both play tests unchanged.

### 134. Thirty-first batch (1 NON_MATCHING)
- s_tm_80088A60 (mode_sel/tm): draw a menu label as 16 vertical strips
  that pulse in a wave when selected (the main-menu items such as
  COMPETITION). Early-frames check: the main menu looks as before.
- Skipped s_mode_sel_8006F738 (ending/mode_sel): the hand-written MDEC
  bit-stream decoder for movies (irreducible control flow, uses the
  status register); the PC port will play movies its own way.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 135. Thirty-second batch (2 NON_MATCHING)
- s_comb_8006457C (comb/vs) and its twin s_bp_80063510 (bp/hp/omt/tm):
  fill a rider's start record from the course tables (speed per set,
  course and rider kind, the speed percent per course, the start slot;
  kinds 5 and 6 have fixed slots 12 and 13), then work out the start
  position in a 0x4F4-byte scratch block. The bp copy passes
  "is mirrored" where comb passes its second argument.
- Checked: all 15 files match their sha1; both play tests unchanged
  (both races are set up through these).

### 136. Thirty-third batch (2 NON_MATCHING)
- s_comb_800751B0 (comb/free) and its twin s_bp_80073600: one frame of a
  rider that fell (keeps moving and turning, camera by mode, a countdown
  that fades the screen over its last 30 frames; at 0 the rider is put
  back at the respawn spot for its triangle, the camera is reset, a
  pending record entry is closed and s_comb_800756DC runs). Also records
  the pad for the replay (up to 7500 frames) and shifts the motion states.
- The respawn table pointer sd_comb_800A4CB0 is `ShPointSet *` in
  shared.h; the new code reads it as rows of six s16 through a cast.
- Checked: all 15 files match their sha1; both play tests unchanged (the
  demo rider may never fall, so the respawn path is not yet seen).

### 137. Thirty-fourth batch (1 NON_MATCHING)
- s_comb_800896C0 (bp/comb/free/vs): the 3-item menu screen drawn by the
  s_comb_80089504 loop (choose with up/down and X, cancel with
  triangle/circle/start, open/close animation via s_comb_80089C40).
  The original keeps a "change title" step that can never run (its value
  is always -1); the C leaves it out with a comment.
- s_comb_80089C40 now returns the next free primitive (the PS1 code
  leaves it in v0 and this caller uses it); still matching.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 138. Thirty-fifth batch (1 NON_MATCHING, 7 copies)
- s_comb_8005E0D8 (bp/comb/free/hp/omt/sbc1/tm): draw the course around
  the rider: one triangle's six scenery objects (moved by the camera
  offset while drawn; screen scale and shift by distance; past `near`
  steps only when in view; lit attribute up to `hi` steps), then walk on
  to its neighbours (recursive, at most 20 triangles a frame).
  The demo race's scenery is drawn through it and looks the same.
- Lesson: a PC build that fails leaves the old exe; the play tests must
  only be read after `port/build.sh` exits 0 (an implicit declaration of
  s_comb_8005E9E0 had to get a prototype).
- Checked: all 15 files match their sha1; both play tests unchanged.

### 139. Thirty-sixth batch (2 NON_MATCHING)
- s_comb_80060E14 (comb/free/vs) and its twin s_bp_8005FE38: the main
  follow camera. Pitch aims at the slope towards the next course point,
  smoothed through a 4-frame history (a steady trend jumps ahead), moves at
  most 5 a frame (15 while the landing bump plays, which also kicks it up
  by 60 for two frames); yaw follows the heading by at most 0xAA a frame;
  then the matrix is built with the rider's tilt. Returns the bump frames
  left. Twins differ only in the 0xC54/0xCB0 offsets (bp 0xC4C/0xCA8).
- The demo race's camera gives the same frames on all three courses.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 140. Thirty-seventh batch (1 NON_MATCHING, 8 copies)
- s_comb_8007A648 (bp/comb/free/hp/omt/sbc1/sbc2/tm): the snow spray
  behind the board. Each live point of the spray trail (between two points
  on odd frames) is projected and drawn as a semi-transparent textured
  quad, tall near the board and shrinking along the trail, sorted by depth.
  The original runs the GTE inline (lwc2/rtps/swc2/mfc2 SZ3); the C uses
  RotTransPers, which returns the same SZ3/4 depth.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 141. Thirty-eighth batch (1 NON_MATCHING, 8 copies)
- s_comb_80077764 (bp/comb/free/hp/omt/sbc1/sbc2/vs): the race time
  M'SS"mmm in green, drawn digit by digit from the digit-strip sprite
  (the two separator marks sit right after the 9). Written with a small
  static helper for one number.
- Lesson: a helper function must sit inside the `#ifdef NON_MATCHING`
  block too, or the matching build gains extra code (all 8 overlays
  failed their sha1 until it was moved).
- The play tests do not show the race timer, so only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 142. Thirty-ninth batch (1 NON_MATCHING, 2 copies)
- s_comb_8005D910 in omt/sbc1 (a shorter single-player variant of comb's
  function of the same address): one frame of the rider's view. It handles
  the camera-view button (the switch waits until the camera allows it),
  runs the camera, draws the course (the finish backdrop when the
  section lookup gives -1) and the snow, then the rider with its spray, and
  finally the HUD.
- Callees defined later in the same overlay file got real prototypes
  (the PC compiler rejects implicit declarations).
- Not exercised by the play tests (omt/sbc1 modes); only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 143. Fortieth batch (1 NON_MATCHING, 2 copies)
- s_bp_8006268C (hp/omt): course start-up for the half-pipe / omt modes.
  It uploads both riders' board textures and palettes to VRAM (rider 2
  into the lower rows; board 0x17 also gets an extra palette and texture
  from fixed RAM), frees the loaded files, relocates the course packs,
  maps and links the course models, and picks the course's extra scenery
  model (course 9, 13, or 3-4).
- Not exercised by the play tests (hp/omt modes); only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 144. Forty-first batch (1 NON_MATCHING, 3 copies)
- s_comb_80063714 (comb/free/vs): course start-up for the race modes, the
  same steps as s_bp_8006268C (step 143) plus a second course texture
  (0x300,0x1F4) and comb's own globals; both texture packs are relocated
  without a NULL check here.
- The demo races load through it: same courses, rider and board textures.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 145. Forty-second batch (1 NON_MATCHING, 3 copies)
- s_comb_80088C78 (comb/omt/sbc1): one row of the stage results: rank,
  rider name plate, board kind and number (T-1..), 1st and 2nd try points
  ("---" when missing), the total and, in time modes, the time
  (s_comb_80089310).
- The results-screen play test draws these rows (JIN 104 / NICK 44 /
  KELLY 635 / BOSS 527 / YAGGI) and is unchanged pixel for pixel.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 146. Forty-third batch (1 NON_MATCHING, 4 copies)
- s_comb_8008CEDC (bp/comb/free/vs): the after-run menu with its own draw
  loop. It slides in for 28 frames over the board-stats panel (kind >= 0)
  or the course's results tables (kind < 0), then up/down + X picks an
  entry; the "retry" code (1) resets the run (s_comb_8006076C) and
  switches to the short list, any other entry ends the menu and is
  returned. Reuses the double-buffer layout of the pause menu.
- Not exercised by the play tests; only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 147. Forty-fourth batch (1 NON_MATCHING, 4 copies)
- s_bp_80063A58 (bp/omt/sbc1/tm): rider set-up at the start of a run
  (bp layout): coordinate systems, the 3 body parts, start angle and
  height for the course slot, the camera rig, the 13 trick-command
  entries (with their d-pad keys), and every state field. About 200
  stores; their widths were taken straight from the asm by a small
  script that converted the m2c draft.
- Declarations follow the existing ones: sd_comb_80098374/80098434 use
  S80064418_T, the button map is sd_comb_8009FF58[16] (FF5A = [1]),
  sd_bp_8009E9D8 is u32[]. s_bp_8006391C takes 2 arguments in C (the
  original also passes two unused values).
- Not exercised by the play tests (bp-style modes); only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 148. Forty-fifth batch (1 NON_MATCHING, 3 copies)
- s_comb_80064AC0 (comb/free/vs): the comb-layout twin of the rider
  set-up from step 147. It was generated from the bp file: every field from
  0x7FC up is 8 bytes higher, the data symbols are comb's
  (8009A410 / 800A4AC0 / 800A4AD0), it ends with s_comb_80064984, and
  it also sets one extra 8-byte entry at 0x7FC (-1, 30, 0).
- A small script checked every store offset and width in both C files
  against their asm: all agree.
- The demo races set up their rider through it: rider, camera and trick
  text are unchanged.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 149. Forty-sixth batch (1 NON_MATCHING, 4 copies)
- s_comb_8008BAC8 (bp/comb/free/vs): the end-of-run records flow for one
  course. It puts the run into the three ranking tables (time and two
  trick scores, 3 entries of 12 bytes each), the best split times and the
  best total with two rider names. When a ranking was made it runs the
  name entry and copies the name to the other new entries. It counts first
  places to hand out the three bonus boards (4 -> 5 first places in a
  table) and the extra for 10 in every table, then shows the after-run
  menu (s_comb_8008CEDC) and returns its choice.
- The locals that the next screens receive by pointer (vals, ranks,
  new-best flags, total flag, names, first-place counts) are a struct
  laid out like the original stack area at sp+0x28.
- Not exercised by the play tests; only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 150. Forty-seventh batch (1 NON_MATCHING, 3 copies)
- s_comb_8006CB0C (comb/free/vs): rail grinding, run every frame for the
  rider. Off a rail it looks for a rail point at the rider's course
  section and locks on (at once when sideways to the rail, or with a
  grind button when facing along it). On the rail it carries the rider at
  the same speed, steers in the turning state with left/right, follows
  the rail height and steps to the next point; when the rail ends the grind
  stops. When not grinding the normal ground step (s_comb_8006D510) runs.
  The rider's course-section fields are refreshed at the end.
- Lesson: the asm-reading filter also hid argument stores such as
  `sw $s1, 0x10($sp)`; read raw lines for call arguments and delay slots.
- The demo runs through its off-rail path every frame: unchanged.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 151. Forty-eighth batch (1 NON_MATCHING, 4 copies)
- s_bp_8006B29C (bp/omt/sbc1/tm): the bp-layout twin of the rail
  grinding from step 150. It was generated from the comb file: fields
  0x48xx/0x49xx are 8 lower, 0xC5C -> 0xC54, and three callees have bp
  names (8006F5A8, 8006FB10, 8006BCA0). The instruction lists of the
  two copies differ only in those.
- Not exercised by the play tests; only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 152. Forty-ninth batch (1 NON_MATCHING, 4 copies)
- s_comb_8008DECC (bp/comb/free/vs): draws the pause panel for the pause
  menu (s_comb_8008DB08). It draws the 6 frame pieces, the header (1P or
  2P version), and the 4 items or a setting's 4 values with the pulsing
  highlight. Then come the 2 x 4 score table with totals (the cursor cell
  and the higher total pulse in size and colour) and the table's 5 lines
  (TILEs).
- Not exercised by the play tests; only the build checks it.
- Checked: all 15 files match their sha1; both play tests unchanged.

### 153. Fiftieth batch (2 NON_MATCHING, 6 copies), coverage tool, corrections
- s_comb_8006D510 (comb/free/vs) and its bp-layout twin s_bp_8006BCA0
  (bp/omt/sbc1): one frame of movement on the ground. It adds the push to
  the speed, moves, finds the ground, undoes the move when it is off the
  course, too steep or through a wall, and works the speed out again from
  the distance really covered. The twin was generated (fields 0x48xx are 8
  lower, other callee names); the instruction lists differ only in those.
- tm has a different, shorter s_bp_8006BCA0 (no wall checks, an extra call
  in triangle 7); it stays asm for now.
- New tools/port/coverage.sh: builds an instrumented exe and lists every C
  function the play tests really call (build/port/cover_*.txt). 131 of the
  315 shared files run in at least one test. The demo runs the `free`
  overlay and the results test `sbc1`, not `comb` as assumed before.
- Corrections to earlier steps, from that list:
  - s_comb_80060E14 (follow camera, step 139) is NOT run by either test.
  - s_bp_80063A58 (step 147) and s_comb_8007A648 (step 140) ARE run.
  - s_comb_8006D510 runs 2540 times in the demo, s_comb_8006CB0C too (its
    no-grind path).
- Correction: the candidate list (build/cands.txt) was filtered and missed
  most functions, so "only four left" was wrong. tools/remaining.py gives
  the true count: 141 shared functions (45,700 instructions) and 704 in a
  single overlay (178,000), including sound and 2P-only ones.
- port/build.sh now rebuilds an overlay when a shared file it includes
  changes; before, only changes to src/ovl/*.c itself were noticed.
- Checked: all 15 files match their sha1; both play tests unchanged, also
  with all C compiled from scratch.

### 154. Fifty-first batch (6 NON_MATCHING, 54 copies)
All six are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_80065968: steps a pose animation forwards, in a loop or backwards
  (run: 2540 times in the demo).
- s_comb_8006A4F8: direction keys -> the rider's lean (run: 2480 times).
- s_comb_80063E24: the course lights, ambient light and fog (run).
- s_comb_80076864: tells the text code where the fonts are in VRAM (run).
- s_comb_8007007C: slope of the ground as two angles (not run; build only).
- s_comb_8007D96C: draws a time difference like "+0.350sec" (not run;
  build only).
- s_comb_80073254 left for later: three field layouts (comb, bp, hp).
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 155. Fifty-second batch (7 NON_MATCHING, 63 copies)
All seven are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_800722F8: do two paths cross, seen from above, and where (run:
  43060 times in the demo).
- s_comb_8006F13C: hitting a wall or an object on the course; picks the
  hit and pushes the rider along the wall (run: 3 hits or checks).
- s_comb_8006AC7C: the rider's shadow on the ground (run: 1270 times).
- s_comb_80080AB0 / s_comb_80080D78: set up / move and draw the flying
  object of courses 3 and 4 (not run; build only).
- s_comb_8007C2FC: draws a number in the big digits with its unit (not
  run; build only).
- s_comb_80091220: packs a replay ("Kid" header, a bit mask and only the
  changed bytes of each record) (not run; build only).
- s_comb_80060940 left for later (jump table; vs has its own version).
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 156. Fifty-third batch (8 NON_MATCHING, 72 copies)
All eight are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_80065BA8: a rider's speed table from the board's numbers (run).
- s_comb_800725EC: path crossing test for s16 points (run: 477 times).
- s_comb_80078560: the number drawing of the race display (run).
- s_comb_8007AC70: the sign at the start of a run (called every frame,
  but the demo may only reach the "not showing" exit).
- s_comb_8007B0FC: that sign breaking into 64 pieces (not run).
- s_comb_800743F0: the "Yes  No" question (not run).
- s_comb_8007C550: a number popping in digit by digit (not run).
- s_comb_8007BF24: draws a scaled and turned picture (not run).
- TexCell is now in src/ovl/shared.h.
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 157. Fifty-fourth batch (7 NON_MATCHING, 63 copies)
All seven are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_80097C3C: carries out one animation key (attribute, turn / size /
  place, model swap, parent, add / remove a part) (run: 3019 times). One
  NULL check was added for kind 3 on a missing part; the original would
  follow a garbage pointer there.
- s_comb_800968B4: writes the primitive codes into a model's packets; its
  16 nearly equal jump-table cases became one small table (run).
- s_comb_8007A218: adds a puff to the snow spray (run: 2540 times).
- s_comb_8006B528: the trick name on its see-through bar (run).
- s_comb_80078054: draws a score with its unit (not run).
- s_comb_8007C8E8: a number flying in digit by digit (not run).
- s_comb_80074750: a text menu with a moving choice (not run).
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 158. Fifty-fifth batch (3 NON_MATCHING, 27 copies); drafts with jump tables
All three are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_800971C0: the animation key decoder, forwards (run: 26676 times);
  s_comb_80097C3C is the same backwards and now shares its move helper. As
  there, kind 3 on a missing part got a NULL check the original lacks.
- s_comb_8006F494: finds the longest or shortest edge of a wall that a line
  crosses (run: 9 times). The original reads the corners of primitive type
  0x3C from the wrong place (0x12, not 0x16); kept as it is.
- s_comb_800800B8: mirrors a model left to right (not run). Its offsets
  were not copied by hand: the original code was run in a small interpreter
  on one fake primitive of each of the 20 types, and the table in the C
  file was generated from the bytes that moved.
- tools/m2c_jtbl.py (new), tools/m2c.sh: functions with jump tables can now
  be drafted.
- tools/use_shared.py: ending and main_sel have a different function also
  named s_comb_800971C0. A shared file can now say which group it is for
  (first line `/* group: comb */`).
- shared.h: the entry types of the part lists moved here.
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 159. Fifty-sixth batch (4 NON_MATCHING, 36 copies)
All four are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_8007EAC8: which buttons a computer rider presses (follow its line,
  brake when off it, give way, jump near jumping spots) (not run: the
  tests have no computer riders).
- s_comb_80079C84: falling snow, drawn as short lines (not run).
- s_comb_8007F2D4: draws the sign with the running texture (not run).
- s_comb_8007FAB8: sets that sign up, mirrored if needed (run).
- shared.h: ShTrack now has names for the computer riders' fields.
  psyq.h: LINE_G2, DR_TWIN, setPolyGT4.
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 160. Fifty-seventh batch (6 NON_MATCHING, 54 copies)
All six are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_8006E230: height of the ground under a point (run: 11161 times).
- s_comb_8006FC8C: nearest point on a ground triangle's plane (run: 3274).
- s_comb_8006FEE8: mirrors a direction in that plane (not run).
- s_comb_80070760, s_comb_800709BC: is the rider beside a rail; slide along
  it (not run: the tests never grind a rail).
- s_comb_800956FC: where a line goes through a plane (not run).
- The GTE squares and products they use work on 16 bits; the C versions
  cut their values to 16 bits in the same places.
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 161. Fifty-eighth batch (9 functions, 17 files, 72 copies); dropped arguments
- s_comb_8005D774: draws and shows one race frame (run: 1270 times),
  s_comb_8005F23C: the panels of each mode, 6 versions (run in free),
  s_comb_80065278: sets up an animated figure, 2 versions (run),
  s_comb_800762C4, 8007623C, 80076310, 8007676C, 800767C4: draw one picture
  of the set (not run), s_comb_8006076C: gives the rider its id, 2 versions
  (not run).
- **Three mistakes in earlier batches fixed.** Where the original leaves an
  argument in its register and calls on, the C must write it out; the
  matching build cannot see the difference, the PC build would pass garbage:
  - s_comb_8006AB94 called s_comb_800767C4 without its widget,
  - s_comb_8006AC14 called s_comb_8007676C without its widget,
  - s_comb_800960E4 called s_comb_80096DE8 without the TIM picture (and so
    with every other argument one place off).
  None of the three is run by the play tests.
- tools/check_args.py (new): compares every call in the C code with what the
  callee uses. It found these three and no others, and now runs after every
  batch (it already caught one in this batch).
- tools/use_shared.py: src/ovl/shared/NAME__OVL.c is another version of NAME
  for the group of overlay OVL (or for OVL alone).
- sd_comb_800A4D08 / 0C (the picture set) named by hand in the 9 race
  overlays: the automatic naming had missed them.
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 162. Fifty-ninth batch (2 NON_MATCHING, 18 copies)
Both are in all 9 race overlays. "Run" is what coverage.sh reports.
- s_comb_8006E534: finds the ground triangle at a point and the height
  there (run: 983 times). It shares its table of primitive types with
  s_comb_8006F494. One difference on purpose: for extremely large triangles
  the original gives up scaling the normal down (after 16 steps) and works
  on with overflowing numbers; the C version always scales.
- s_comb_8007B5C0: the word and points after a jump (not run).
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 163. Sixtieth batch (9 functions, 14 files)
"Run" is what coverage.sh reports.
- s_comb_8007CD1C: the big messages of a race (run: 1270 times; all 9 race
  overlays).
- s_comb_80070E10 (comb, free, vs) and its twin s_bp_8006F5A8 (bp; omt,
  sbc1, tm): did the rider run into a wall, post or line of the course
  (the first run 5070 times in free, the twin not run). Both come from
  s_comb_80070E10.inc. bp differs: low walls only call func_80016860.
- s_comb_80062694: top speed of a rider, 2 versions (free's run 2480 times,
  the one of comb and vs not run).
- s_comb_80063D2C: memory for moving course parts, 3 versions (free's run).
- s_comb_800756DC: back to the course, 2 versions (not run).
- s_comb_800608D4: next state of a rider (not run).
- s_bp_800744DC (run in sbc1), s_bp_80074524 (not run): memory of the
  picture set; added to docs/shared_groups.txt by hand.
- s_comb_80069D84 left as asm: it only picks a sound.
- Checked: all 15 files match their sha1; both play tests byte-identical;
  check_args.py finds nothing.

### 164. Dropped return values (7 functions fixed)
- A function that ends with a call leaves that call's result for its own
  caller. Written as `void` in C the matching build is still right, but the
  PC build would hand back garbage.
- tools/check_returns.py (new): reads the original code and lists functions
  that are `void` in C though a caller uses their result. It found seven, all
  real, all fixed: func_80018230 (memory card check), func_8001C67C (next
  race), func_8001DD60 (next free packet), s_comb_80063714 and s_bp_8006268C
  (did the course fit in memory), s_comb_80069E00 and s_bp_80068BA0
  (controller vibration).
- Runs after every batch from now on, with check_args.py.
- Checked: all 15 files match their sha1; both play tests byte-identical.

### 165. Sixty-first batch (3 functions, 5 files): race start and race loop
- s_bp_80061FB0 (bp, omt, sbc1): runs one course from loading to leaving:
  the race, watching it again, demo, ending pictures (run in sbc1).
- s_bp_800623D4 (3 versions: bp, omt, sbc1; sbc1's run) and
  s_comb_80063460 (comb, vs; not run): all that starts afresh with a race.
  Common code in s_comb_80063460.inc, prototypes in race_calls.inc.
- shared.h: the types of s_comb_80063E24 and s_comb_80097074 moved there.
- Checked: all 15 files match their sha1; both play tests byte-identical;
  check_args.py and check_returns.py find nothing.

### 166. Sixty-second batch (6 functions, 19 files): hitting things
- s_comb_800728EC: bounce off a wall, a post or another rider; by speed,
  angle and kind of wall the rider staggers or falls. 7 versions from one
  s_comb_800728EC.inc (free's run 7 times): they differ in where the rider's
  late fields are, the cry, and bp's hit sounds. Its two tables are written
  in C (checked: the same bytes in all 8 overlays).
- s_comb_80073254: slide along a wall, 5 versions (not run). hp also says one
  of three things at the first touch.
- s_comb_80071A38 and its twin s_bp_8006FF34: a post, tree or rider near the
  path (the first run 88 times, the twin not run).
- s_bp_80062D38 (3 versions), s_hp_80062EB0 (2): memory of the moving course
  parts (not run).
- Checked: all 15 files match their sha1; both play tests byte-identical;
  both audits find nothing.

### 167. Duplicated functions under other names found and joined

- The overlays still held many copies of the same function that
  `tools/align_shared.py` had missed: it joins exact copies only, and drops a
  whole family when two names clash. So the "704 functions in one overlay
  only" were mostly not unique.
- New `tools/name_twins.py`: pairs exact and near copies between overlays,
  and the variables and functions they use at the same place, best match
  first. No overlay gets a name twice and no given name changes.
  1,212 new names, 368 of them functions. Same-code copies were added to
  docs/shared_groups.txt ("twins found by ...").
- Left now: 157 shared functions (47,377 instructions) and 369 in one overlay
  (76,751). Before: 72 (30,837) and 704 (178,055).
- 11 of the renamed copies already had C code and use it now.
- `tools/use_shared.py`: new `--off` puts the INCLUDE_ASM lines back, because
  splat only writes the assembly of functions it finds in such a line.
  `make split` now does this before and after. A name with more than one group
  belongs to the first one unless the file says otherwise.
- `tools/check_args.py` now looks at every overlay on its own (one name can be
  another version in each) and reads the .inc files too. It found one bug:
  s_comb_8008DB08 called s_comb_80075AFC without its argument. Comb and Vs use
  it (they send the pad to the other console). Fixed.
- Mistake: this step was first committed (a142de8) with the PC build failing:
  the fix above passed an argument to a function declared as `(void)`. Fixed in
  the commit after it. build/gate.sh now has to pass before a commit is made.
- Checks after the fix: all 15 files match the disc, PC build fine, both play
  tests give the same pictures, both audits silent.

### 168. One C file for all versions of a rider function (about 80 functions)

- Most of the copies found in step 167 differ from existing C only in the
  offsets of rider fields. src/ovl/shared.h now has `RO(x)`: x is the offset
  in COMB/FREE/VS, RO gives it for the overlay being built (BP, OMT, SBC1, TM:
  -8; SBC2: +8; HP: +0xA4 in the middle part, +0x960 in the last).
  `BY_RIDER(comb, bp, sbc2, hp)` picks any other value the same way, and
  `RIDERS` is the number of riders (SBC2 has 3). Each overlay C file defines
  `OVL_<NAME>`.
- A shared file can now start with `/* for: bp hp sbc2 */`: the overlays it
  serves, with the differences inside (tools/use_shared.py).
- 59 files written or converted this way; the separate versions of
  s_bp_80062D38, s_comb_8006076C and s_comb_80063D2C became one file each.
  Values other than offsets that differ: sounds, number of riders, menu
  palettes, HP's smoothing and how fast it lifts a rider out of the ground.
- New `tools/check_variants.py` compiles each such file for every overlay with
  the PS1 compiler and checks that the versions differ in the same numbers as
  the original code. 50 files pass; the 9 others were checked by hand (the
  compiler splits a number, or the overlay has extra code).
- Bugs found on the way: s_bp_80073B2C used BP's start sound (0xF) in OMT,
  SBC1 and TM, which play -1. Three files only compiled because an earlier
  file happened to declare their variables; now declared in shared.h.
- FREE, TM and VS: what step 167 named s_bp_80062D38 is s_bp_80074524.
- Left: 121 shared functions (41,523 instructions), 361 in one overlay
  (75,412).
- Checks: all 15 files match the disc, PC build fine, both play tests give the
  same pictures, both audits silent. Most of this code is in HP and SBC2,
  which the play tests do not run.

### 169. Number check of all written C; camera views and course parts (batch 63)

- New `tools/check_numbers.py` compares every NON_MATCHING function with the
  original: which functions it calls, which variables it uses and, with `-n`,
  which numbers appear. 1,719 functions compared, no wrong call found. 157
  differ in some number; the ones that looked odd were checked by hand and are
  the compiler folding sums, stack positions or inlined macros. The list is a
  help for finding mistakes, not a proof that there are none.
- Found and fixed with it: three functions (one in game.c, s_comb_80077764 and
  s_comb_80077EE4, the race times) divided signed where the original divides
  unsigned. Only matters for negative values.
- 5 functions in C, all race overlays: s_comb_80060940 (the camera views;
  VS has its own distances), s_bp_80063080 (sets up the moving course parts),
  s_comb_80076088, s_bp_80073F74 and s_comb_80076814 (the race screen's
  picture set).
- The play test caught a mistake in s_comb_80060940 before it was committed:
  its struct was 2 bytes short, so the demo picture changed. Fixed. The number
  check had let it pass because it allowed nearby numbers; it is now exact.
- s_mode_sel_8006F5D4 was declared with two different return types; fixed.
- Left: 116 shared functions (40,788 instructions), 361 in one overlay
  (75,412).
- Checks: all 15 files match the disc, PC build fine, both play tests give the
  same pictures, both audits silent.

### 170. Race loop, race start, rider view: the other overlays' versions (batch 64)

- 35 overlay copies that were still assembly now come from C, by putting each
  overlay's differences into the existing file (19 files, `/* for: */`):
  the race loop (s_bp_80061FB0), race start (s_bp_800623D4, s_comb_80063460),
  race memory (s_bp_8005B4A4, s_comb_80063D2C, s_free_80063850), a rider's
  view (s_comb_8005D910), the frame (s_comb_8005D774), back on the course
  (s_comb_800756DC), run records (s_bp_80073204, 80073420, 80073470) and a few
  small ones. VS keeps its own loop, view and frame (two players).
- Differences worth knowing: HP's run record has 49 tracks instead of 6
  (0x44B0 bytes, REC_SIZE in shared.h). FREE races against a saved run and
  loads a demo run from a file. TM has 13 sets of moving course parts and
  draws the course with a different function (rider first). SBC2 hides riders
  depending on their place. COMB and SBC2 mark riders behind the camera.
- `sd_comb_800A5B10` (the riders) is declared with 3 entries: SBC2 has three,
  and a modern compiler may break a loop that goes past the declared size.
- tools/check_numbers.py found two mistakes before the commit: FREE frees with
  its own function (s_free_80063850), and TM's s_comb_80063D2C only returns -1.
- tools/use_shared.py wrote a wrong name when a `NAME__OVL.c` file was removed;
  fixed.
- Left: 107 shared functions (39,468 instructions), 356 in one overlay
  (75,635).
- Checks: all 15 files match the disc, PC build fine, both play tests give the
  same pictures, both audits silent. The FREE demo now runs its race loop,
  start, view and frame from this C. COMB, HP, SBC2 and TM are not covered by
  a play test.

### 171. Ten more functions for the overlays that still lacked them (batch 65)

- From assembly to C in the overlays given: s_comb_80064AC0 (rider set-up,
  SBC2), s_bp_80063510 (start records, FREE, SBC1, SBC2), s_comb_800751B0 (a
  fallen rider) and s_comb_8007379C (put a rider on the course; both HP, VS),
  s_comb_8006B920 (trick names; TM and HP), s_comb_8006B370 (debug lines, HP),
  s_comb_800971C0 (animation keys; ENDING and MAIN_SEL),
  s_comb_8005F23C (panels, BP), s_comb_8006A9EC and s_comb_8006B2D0 (VS).
- Correction: SBC2's rider fields are moved 8 bytes from 0x804 on, not from
  0x840 (the set-up code shows it). `RO()` in shared.h is fixed; no earlier
  file used a field in between.
- HP has its own names for grabs on each side of the board, so its trick names
  are a separate file (s_comb_8006B920__hp.c).
- tools/check_numbers.py caught two offsets that were not converted
  (`r[0x491E]` in HP, 0xCD8 in SBC2) before the commit.
- Left: 101 shared functions (38,091 instructions), 353 in one overlay
  (74,984).
- Checks: all 15 files match the disc, PC build fine, both play tests give the
  same pictures, both audits silent. HP, SBC2, TM, VS and the menus are not
  covered by a play test.

### 172. Panels, end of a run and other overlay versions (batch 66)

- From assembly to C in the overlays given: s_omt_8005E874 (the panels on the
  screen during a run; BP, COMB, FREE, HP, SBC2, TM; one file, each overlay
  with the panels it has), s_comb_800605A8 (end of a finished run: trick
  total, best trick, records; FREE, HP, OMT, and SBC1 with its contest table),
  s_sbc1_8005FBB0 (menu after an unfinished run; BP, FREE, HP, TM),
  s_comb_8005DF88 (draw the course; SBC2, TM), s_comb_80065278 (set up a
  figure, SBC2), s_bp_8005E0E0 (draw the rider in the menu view; SBC1, SBC2),
  s_comb_8006FB98 (find the ground, TM), s_comb_80075A68 (read the pads) and
  s_comb_80075AFC (send them over the link cable), both COMB.
- Two oddities of the original: HP and OMT work out the run's total and split
  times and then do not use them; TM's course drawing calls func_80087148 with
  two arguments too few (written as 0 and -1 in the C, as the function would
  read leftovers on the PC).
- tools/use_shared.py: a `/* for: ... */` line now also works in the file of
  another version (NAME__OVL.c). It was ignored before, so FREE, HP and TM
  stayed on the assembly without a word; found by counting.
- tools/check_args.py now follows #if per overlay. Tested with a planted
  mistake, which it still finds.
- Left: 96 shared functions (37,679 instructions), 349 in one overlay
  (74,669).
- Checks: all 15 files match the disc, PC build fine, both play tests give the
  same pictures, both audits silent. COMB, HP, OMT, SBC2 and TM are not
  covered by a play test.

### 173. Checkpoints, poses after the race, score pictures (batch 67)

- 15 functions from assembly to C, 61 overlay copies: s_bp_8005F5BC (a rider
  passes a checkpoint; BP, FREE, HP, OMT, SBC1, TM, and SBC2's own version),
  s_comb_800600E8 and s_comb_80060328 (checkpoints and the winner in a race of
  two, COMB and VS), s_comb_80073F68 (poses after the race; COMB's own
  version, VS left as assembly), s_bp_80061698 (slow down to the top speed),
  s_bp_800746A0, s_free_80076A04, s_bp_800748B0 and s_free_80076C9C (pictures
  of the score panel), s_comb_800871EC (the results screen with its own draw
  loop), s_comb_8008B604 and s_omt_80086C84 (small text), s_bp_8005F8F8 (next
  camera view), s_free_8006514C (set up a figure in FREE), s_omt_8005F918.
- Helper change: the one-line listing of a function's assembly now keeps the
  empty instruction after a branch. Without it the next instruction looked
  like part of the branch. The functions of steps 171 and 172 were read again
  with this in mind: nothing to correct.
- The types of the small font and its colour moved to shared.h.
- Left: 81 shared functions (36,256 instructions), 351 in one overlay
  (74,869; VS's version of s_comb_80073F68 now counts there).
- Checks: all 15 files match the disc, PC build fine, both play tests give the
  same pictures, both audits silent.

### 174. Camera slope mode and score pictures for more overlays (batch 68, first part)

- 2 functions from assembly to C, 8 overlay copies: s_bp_80060464 (camera
  follows the slope; BP, HP, OMT, SBC1, SBC2, TM, with the HP and OMT/SBC1
  differences in `#if`) and s_hp_80075B48 (score panel pictures; HP, VS).
- Correction to step 173: it said the functions of step 171 had been read
  again for the hidden `nop` after a branch. That had only been done from
  memory; they have now been compared with full listings. Nothing to correct.
- Checks: 15 files match, PC build and play tests pass, pictures unchanged,
  number check 8 compared, 0 different. The play tests run only FREE and SBC1,
  so the other copies are compiled and compared, not played.
- Rest of batch 68, read but not written: s_bp_8006A95C, s_hp_8006BCD0,
  s_free_8006CB5C (score panel), s_comb_8008BAC8 (HP, OMT), s_comb_8008EBB0
  (SBC2, TM), s_sbc2_80073DE4, s_comb_8006963C, s_hp_80088E54, s_hp_800884D0,
  s_hp_8008836C.

### 175. Score panels, rankings and their menus (batch 68, second part)

- 10 functions from assembly to C, 28 overlay copies: the score panel in its
  three versions (s_bp_8006A95C, s_free_8006CB5C, s_hp_8006BCD0; all overlays),
  s_sbc2_80073DE4 (pose before a run; SBC2, TM), s_comb_8006963C (rider past
  the finish; COMB, VS), s_comb_8008BAC8 (end of a run: ranking, name entry,
  menu; HP and OMT from one file), s_comb_8008EBB0 (title panel; SBC2 and TM,
  each its own), s_hp_8008836C, s_hp_800884D0, s_hp_80088E54 (the ranking
  screen; HP, MAIN_SEL, MODE_SEL, TM).
- Oddity of the original: HP keeps the name of a new best trick but does not
  write its points back in this function.
- Checks: 15 files match, PC build and play tests pass, pictures unchanged,
  audits silent; number check: 37 compared, 3 listed (array members with their
  own symbol, harmless). HP, OMT, SBC2, TM, COMB, VS and the menus are compiled
  and compared only, no play test runs them.

### 176. Ranking screens and the menus after a run (batch 69)

- 11 functions from assembly to C, 37 overlay copies: s_comb_8008AFF8 and
  s_main_sel_8007926C (one row of a ranking; the second has its own pictures),
  s_comb_8008B68C and s_hp_80088F20 (points with a run of colours, the second
  with one decimal), s_hp_800885D8 (the half-pipe ranking), s_tm_800883D0,
  s_tm_80088694, s_tm_800888EC and s_tm_80088E38 (the trick ranking and its
  parts), s_hp_8008A054 (the menu after a run; one file for HP, OMT, TM) and
  s_hp_8008A470 (its pictures; TM has its own version).
- The overlays differ only in texture pages, palettes and cell positions;
  those are macros at the top of each file.
- Checks: 15 files match, PC build and play tests pass, pictures unchanged,
  audits silent; number check: 37 compared, 1 listed (the best trick's name is
  reached through the ranking's address, harmless). No play test runs these
  screens.

### 177. Course rankings, start of the menus and their pictures (batch 70)

- 19 functions from assembly to C, 32 overlay copies: s_omt_800862C4 (ranking
  of one course), s_omt_800860A0 (a page of it), s_main_sel_800783BC and
  s_main_sel_80078868 (the menus' copies of a ranking row and its points),
  s_main_sel_8005BE14 (pads), s_main_sel_8005BA2C (display, lists, light),
  s_main_sel_80079CD4 (choices over the link cable), s_main_sel_8005EE0C,
  8006917C, 8007438C and 8006E608 (pictures), func_8005D8C4 (BDEDIT: palette;
  MAIN_SEL: screen shake), func_80064B04 (MAIN_SEL: course panel; MODE_SEL: one
  or two), func_80065978 (MODE_SEL letters), func_80066B00, func_8006688C and
  func_80066F44 (MAIN_SEL course pictures).
- `MENU_PIC` in src/ovl/shared.h sets the corners of a menu picture.
- Functions of two overlays that only share an address (func_8005D8C4,
  func_80064B04) are separate files with `__OVERLAY` in the name.
- Comments of s_main_sel_80079B9C corrected: it talks over the link cable, not
  to the memory card.
- Seen in the original: s_main_sel_8005BA2C sets up three lights but fills in
  only the first; the other two come from whatever is on the stack. Kept.
- Checks: 15 files match, PC build and play tests pass, pictures unchanged,
  audits silent; number check: 32 compared, 3 listed, harmless (array members
  with their own symbol, a table written as `static`). No play test runs the
  menus.

### 178. Record tables, race menu, start of a run, camera (batch 71)

- 7 functions from assembly to C, 40 overlay copies: s_comb_80089EB0,
  s_comb_8008A50C and s_comb_8008AB98 (the three record tables of a course,
  which unroll), s_comb_8008D5B0 (pictures of the menu after a race),
  s_tm_80087A08 (text in small letters; ENDING, TM), s_omt_80071CD0 (the start
  of a run for one or two riders) and s_bp_80060E6C (the rider's camera, every
  frame; one file for nine overlays).
- Tables of records: 0xC0 bytes per course at D_80057664 (3 section times, 3
  entries of 12 bytes each for time, trick points and the third table, best
  trick and its name).
- The demo play test caught two things:
  - s_bp_80060E6C saved and cleared two 16-bit fields (0x1D8, 0x1DC) as 32-bit
    ones. Fixed.
  - With s_omt_80071CD0 in C the demo race runs one screen refresh (1/60 s)
    earlier, so its picture changes. This is the test's clock, not the code:
    the PC build counts time per recompiled call, C calling C is free, and the
    first frame of the start was 1320 cycles from the limit. Checked by dumping
    all 2 MB of game memory right after the function's only call: equal except
    for PC addresses, old stack contents and the refresh counter. With
    the 1320 cycles added back the old picture returns bit for bit.
  - So the reference picture of the demo is new from this step on: md5
    7f55f6440bd42100a2874e6743262d94 (was 39dfb23751bda8b8f6caaedbbc577c7b).
    The results picture is unchanged.
- Checks: 15 files match, PC build and play tests pass, audits silent; number
  check: 40 compared, 3 listed, harmless (record fields with their own symbol).
  Only s_omt_80071CD0 (without its first part) and s_bp_80060E6C run in the
  play tests, both in FREE.

### 179. Lines of the course, course start-up (batch 72)

- 6 functions from assembly to C, 18 overlay copies:
  - s_comb_80071348 (COMB, FREE, HP, VS) and s_bp_8006FB10 (BP, OMT, SBC1,
    SBC2, TM): which of the numbered lines on the course did the rider's step
    cross, and what does that set off (steps of the start, a new track of the
    score, sounds of the surroundings, the announcer, the crowd). One body for
    both names, in src/ovl/shared/lines_crossed.h. TM also has a short
    function under the first name (a counter).
  - s_comb_8005E0D8 (drawing the course around the rider): SBC2 and VS versions.
  - s_bp_8006268C (course start-up): BP, SBC1, SBC2 and TM versions. TM sets up
    13 parts of the course one after the other.
  - func_80066614 and func_800666A4 (SBC2): board pictures of the 8 riders.
- tools/m2c_jtbl.py: the zeros that pad a jump table are no longer taken for
  jump targets.
- In BP the line number 0x33 has code, but the list before it never lets it
  through. Kept as in the original.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent; number check: 27 compared, 3 listed, harmless (fields with
  their own symbol, a function calling itself). The play tests run the FREE
  copies of the first two kinds and SBC1's start-up; BP, SBC2, TM, HP and VS
  are compiled and compared only.

### 180. Setting up a race (batch 73)

- s_comb_8005AF30 from assembly to C, 8 overlay copies: one file for COMB,
  FREE, HP, OMT, SBC1, BP and TM, one for SBC2 (eight riders, whose speed and
  boards follow from the races so far). VS's copy stays assembly (two players).
- sd_comb_800A5EE0 is a list of 6 pointers; each overlay fills other places
  (the names given by address made it look like separate variables).
- src/ovl/shared/s_comb_80063460.inc now declares the function in full.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent; number check: only array and struct members that have their
  own symbol in the original. The play tests run the FREE and SBC1 copies.

### 181. Entering a name (batch 74)

- s_comb_8008C29C from assembly to C, 7 overlay copies: the screen where the
  player picks four letters from a turning wheel for the records. One file;
  HP, OMT and TM show their own table and call it with fewer arguments. VS's
  copy is the same code as COMB's.
- func_80089C90 (TM): the cell that marks the next letter, with rows further
  apart than in the other overlays.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent; number check: 8 compared, none listed. The play tests do not
  reach this screen, so it is compiled and compared only.

### 182. End of a run that was given up (batch 75)

- s_comb_8008F078 from assembly to C, 5 overlay copies (BP, COMB, FREE, HP,
  VS): a word drops in and bursts into 160 triangles, then a menu of three
  items. HP has one word, the others choose one of four.
- The original writes out the texture-page packet by hand; the C calls
  func_80012B6C, which makes the same packet.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent; number check: 5 compared, 2 listed (that packet). The play
  tests do not reach this screen, so it is compiled and compared only.

### 183. Drawing the track close to the camera (batch 76)

- 6 functions from assembly to C, 54 overlay copies (all nine race overlays
  have the same code): s_comb_800915B0 draws a 3D model near the camera, and
  s_comb_800922A8, 80092DCC, 80093894, 80093F20 and 80094A30 draw one kind of
  triangle each, cut at the edges of the view.
- New `include/gte.h`: the PS1's 3D maths chip (GTE) as named steps for C
  code; `port/gte.c` provides them in the PC build. New
  `src/ovl/shared/near_tris.h`: what the six share. `include/psyq.h`:
  POLY_G3, POLY_FT3, POLY_GT3.
- Bug of the original put right: 80092DCC and 800922A8 link the packet after
  the one they made when a clipped triangle is not subdivided. With
  subdivision off this hangs the original; the game always has it on here.
- Comparison with the original code, with a temporary log (removed): for
  every call in the demo race, a checksum of the packets made, the ordering
  table and the work area, with subdivision as the game sets it and switched
  off. 11792 calls each: on = all equal; off = 259 differ, and all equal once
  the bug above is put back.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent. Calls in the demo: 800915B0 12013, 80093F20 8147, 800922A8
  4475, 80094A30 735, 80093894 65; 80092DCC is not reached by the tests.
  Number check: only calls and variables that moved into near_tris.h.

### 184. The sky (batch 77)

- s_comb_80078FAC from assembly to C, 9 overlay copies (all the race
  overlays): a dome of 9 rings of 16 points around the camera, plain at the
  top, with the picture below. The original keeps its variables in the
  scratchpad, the C in ordinary ones.
- `include/gte.h`: projecting one point, setting the translation. The flag
  reader was unsigned, so "< 0" never held in this function; now signed (the
  routines of step 183 put it in a signed variable and were right).
- Comparison with the original (temporary log, removed): packets and ordering
  table of all 1038 calls in the demo race are equal.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent.

### 185. The main loop of a race (batch 78)

- s_bp_8005BCE0 from assembly to C, 7 overlay copies (bp free hp omt sbc1 sbc2
  tm): buttons or recording, fades, pause menu, countdown, riders, time limit,
  voices along the course, what follows the end. COMB's and VS's copies are
  the two-player race and stay in assembly for now.
- Drawing buffers, darkening, distances between riders and one rider's frame
  are helper functions in the same file (the original has them inline).
- One change: skipping a replay on its very last frame divided by zero in the
  original; the C keeps the fade speed there.
- Field sizes checked against the original (four corrected before building).
- Checks: 15 files match, PC build and play tests pass (pictures unchanged;
  FREE's and SBC1's versions run in them), audits silent. Number check: 7
  compared, 6 listed, only what moved to the helpers. BP, HP, OMT, SBC2 and TM
  are compiled and compared only.

### 186. The standings screen (batch 79)

- s_comb_800874E0 from assembly to C, 3 overlay copies (comb omt sbc1, all
  with the same logic): heading, column titles, the 8 riders with the trick
  names of the run, scrolling, fades and slides, the final standings with a
  time column.
- Comparison with the original (temporary log, removed): 402 frames in the
  results play test (modes 0, 1 and 3), each with the same number of packet
  words, the same ordering table and the same screen state. 307 frames differ
  in the hash; in the three frames dumped word by word only the top byte of a
  corner colour differs, which is unused (leftover stack data in the original).
  Modes 2 and 4 to 11 are not reached by the tests.
- Checks: 15 files match, PC build and play tests pass (pictures unchanged),
  audits silent. Number check: constants folded by the compiler only.

### 187. One frame of a rider (batch 80)

`s_comb_80065F5C` (3499 instructions, used by 9 overlays) is the heart of the
game: it crouches, jumps, steers, spins, lands, falls, chooses the next pose
of the rider and plays it. It is one shared file split into small helper
functions (`_rider_jump`, `_rider_turn`, `_rider_lands`, `_rider_takes_off`,
`_rider_air_pose`, `_rider_ground_pose`, ...).

| Topic | What was done |
|---|---|
| Overlays | bp comb free hp omt sbc1 sbc2 tm vs. They differ in function names, voice and tune numbers, the lean angles (halved, or whole and kept in the air), the Half Pipe's height and landing angle, and Trick Master's own points call |
| Matching | no (NON_MATCHING); the 15 sha1 checks still pass |
| Play tests | pictures unchanged; the demo calls it 2482 times |
| Compared with the original | 497 calls of the demo race, each with 20 sets of buttons and rider fields (19 of them random): 9940 runs, the rider is the same every time. All of memory is also the same, except the screen refresh counter (C costs no emulated time) and addresses of PC code |
| Not run | the bp, hp, omt, sbc1, sbc2, tm and vs copies (compiled, numbers and calls compared only); the Half Pipe and Trick Master parts among them |
| Temporary changes | a logger in port/gte.c and its call in s_bp_8005BCE0.c, both removed again |

### 188. A memory dump was committed by mistake, and removed

- Commit f7d50e1 (step 187) contained a file called `1`: 2 MB of PS1 memory,
  so game data. It came from the comparison in step 187: the program already
  uses the variable CB2_DUMP as the name of a memory dump file, and I used the
  same name with the value 1. `git add -A` then took the file along.
- The file is deleted in this commit. It is still in the history of the
  repository until that commit is rewritten.
- From now on files are added by name, not with `git add -A`.

### 189. The cameras beside the course (batch 81)

- `s_comb_800812E4` (comb free hp vs) and `s_bp_8007F4C8` (bp omt tm), 5893
  instructions each, are the same function with other variables. The C is in
  `src/ovl/shared/track_camera.inc`; both files include it.
- Each course has a list of cameras (0x24 bytes each): the pieces of the course
  it films, how its eye moves, how the point it looks at moves, and numbers for
  both. The rider's piece picks the camera.
- Compared with the original (FREE): 224 values of `move` x 2500 random
  inputs = 560000 runs, camera and globals identical in all. As a counter-check
  a number changed on purpose was noticed. The copies of the other overlays
  were built but not run; their field offsets are the known shifts. The demo
  does not use this camera.
- 15 files still match, both play test pictures unchanged.
- With this all functions shared by overlays are in C, except sound / CD / movie
  and two-player ones. Left: functions that exist in one overlay only.

### 190. The entries of the race overlays, and the rest of FREE (batch 82)

- `ovl_*_entry` of bp comb free hp omt sbc1 sbc2 tm vs (206-248 instructions
  each) are one function with small differences; the C is in
  `src/ovl/shared/race_entry.inc`. It sets the pointers into the setup block,
  picks the music, runs the race and loads the files of what comes next.
- One difference on purpose: in the opening mode the original uploads two
  images from a block that only SBC1 and SBC2 load. Elsewhere the pointer is 0
  and it would read from address 0; the C skips that.
- FREE: `func_800651EC` (1168 instructions) changes the brightness of a model's
  colours; 16 copies of the same loop became one table. `func_8005FBF0` picks
  the tune at the finish. FREE is now in C except sound and two-player code.
- Compared with the original on random data: 8000 models and 3000 finishes,
  no difference. The entries of FREE and SBC1 run in the play tests (pictures
  unchanged); those of the other overlays were built and read only.

### 191. BP's own functions: the trick panel and the combo sign (batch 83)

- 12 functions of Board Park (BP): the pad with the buttons to press, the name
  of the trick, the power bar (`func_8008510C` and helpers) and the sign whose
  size shows the combo (`func_80085824`). BP is now in C except sound and
  two-player code.
- New play test `sh port/playtest.sh park`: from the title through the menus
  into Board Park, then a run. It works in the PC build; it is now part of
  `all`, the coverage run and my checks (two runs gave the same picture).
- Compared with the original inside that run: 12000 random states (6000 panel,
  6000 combo). Packets and memory identical except the address of a temporary
  rectangle on the stack.

### 192. HP's own functions: the judges of the half-pipe (batch 84)

- 14 functions of the half-pipe (HP): points of a jump (`s_bp_80068BA0`), its
  record and the sums of the run (`HpJudge`), the voice that names the trick,
  the five judges' marks and their table on the screen. HP is now in C except
  sound and two-player code. The sprite helper of BP and HP is shared
  (`panel_sprite.h`).
- Compared with the original on 30000 random states in a real run. The first
  time 999 of 6000 judgings differed: I had read one sum as unsigned. Fixed,
  then no difference.
- Crash found by playing a run to the end, in C from an earlier batch: in view
  5 (fixed camera) the game writes through an empty pointer. On the PS1 this
  hits address 0 and does nothing; on Windows it stops the program. The write is
  now skipped (`s_bp_80060E6C`, and the same line in `s_bp_80073600` and
  `s_comb_800751B0`).
- New play test `sh port/playtest.sh pipe`: a half-pipe run, judges, replay,
  ranking. 8 pictures of this run are equal to those of a build with HP's
  original code.

### 193. SBC1's own functions: the other riders of the contest (batch 85)

- 2 functions of SBC1 (Big Air contest): `func_80068EF0` makes up a computer
  rider's jump (points by difficulty, course and place, grabs, flips, name,
  a chance to fall) and `func_8005F5C8` lets the riders jump before and after
  the player. SBC1 is now in C except sound and two-player code.
- Compared with the original on 12000 random contests with the same random
  seed: points, names and memory identical.

### 194. SBC2: the eight riders of Boarder Cross (batch 86)

- 13 functions of SBC2: places (`s_bp_8005EA24`), the short simulation of the
  riders that are not drawn (`func_800603F0`), who becomes one of the three
  drawn riders, finishing times, points of the championship and what comes next
  after a race.
- Scripted input can hold a button: `CB2_INPUT=5900-5982:cross`.
- With it the PC build plays a new competition from the menu: two Big Air jumps
  (they land, 330 points, 6th), then Boarder Cross until the time is over.
- Compared with the original: the same race, 3249 frames, the records of all
  riders equal in each; 28000 random states, no difference. The first random
  test stopped in the original code, because it called `func_8006094C` with
  nobody waiting for the start, which the game never does.

### 195. SBC2: the results screens of the competition (batch 87)

- The last 13 functions of SBC2: the order by time and by points
  (`func_80081D98`), the results screen with its states (`func_800820B8`,
  `func_8008244C`, 1941 instructions), one line of the table, "game over, retry",
  the menu "next round / gear select / save", and saving the championship on the
  memory card (`func_80085C04`).
- Compared with the original: 24000 random states of the screen, of the order and
  of the parts. 94 differ, all where the original reads behind its own array:
  a place needed to go on that everybody has reached, which takes an exact tie of
  the last riders. The C code draws no line there.
- Played live in both versions: points, ranking, menu, overwrite, save, next
  round: 24 pictures and the saved memory card equal. For this the test changed
  the race to round 3 and took away the place needed; formatting a card and the
  error messages were only tested as pictures, not with a real card.
- The bridge between C and recompiled code passed 12 arguments; `func_800842A0`
  has 13. Now 16 (`port/runtime.c`, `tools/port/gen_game_glue.py`).
- New play test `sh port/playtest.sh comp`: a new competition, two Big Air jumps,
  Boarder Cross until the time is over, results, game over.

### 196. main_sel: the basic parts of the menu before a race (batch 88)

- `main_sel` is the menu with boarder, course, board, start and music, and the
  boards between the races of a competition. First 15 functions: buttons
  (`func_8005B6C8`), end of a frame (`func_8005BC48`), the whole picture
  (`func_8005BF24`), the background with wall, street and fire, texts
  (`func_8005E3F0`), gauge, signs, labels and the question "ok?".
- Two helpers (`_menu_pic`, `_menu_add`) for the pictures all these functions draw.
- Compared with the original by a new random test for drawing functions, about
  590 random calls each: packets, lists and memory equal. Differences: addresses
  of local variables, and the gauge above its largest value 90, where the
  original reads behind its table. `func_8005BC48` runs in every frame of the
  menu and was not compared separately; its part for the link cable never ran.

### 197. main_sel: the boarder window (batch 89)

- 9 functions: window with portrait, name, labels, gauges and 3D boarder
  (`func_80062250`, `func_800624A8`, common part in `_boarder_window`), the word
  BOARDER with its jump, the blue spot behind it, and the step to the next or
  previous boarder (`func_80063AE8`).
- `func_80063AE8`: the original searches without an end when the boarder is not
  in the list; the C stops. This does not happen with the values the menu uses.
- PC build: `CB2_NO_WATCHDOG` switches off the stop after 5 seconds without a
  frame. The random test of batch 88 had been ended by it (590 instead of 1000
  calls for each function).
- Compared with the original: 100 random calls each, 900 in all, no difference.

### 198. main_sel: the course window (batch 90)

- 13 functions: the courses of each mode out of the file (`func_80065BE8`), the
  window (`func_80066468`), the figures that count up with the records (races,
  big air, half-pipe, board park), their labels, the rotating model
  (`func_80069350`) and the fade of the picture's palette (`func_80069534`).
- Common parts: `_info_pics`, `_info_int`, `_info_tenths`, `_info_time`, `_up_to`.
- 300 random calls each of 11 functions: 10 equal to the original. The fade
  differed in the address of a local variable in the 5 cases looked at; the
  palette was empty in that run, so its colours were only seen in a picture of
  the menu, not compared.
- From here on no tests and no comparisons, by the user's wish: the user plays
  and reports. Batches are only compiled (PC build and matching build).

### 199. main_sel: board window pictures, flying words, models (batch 91)

- 19 functions: words that fly to the middle of the screen and back
  (`func_8005D9B4`), the board window from the menu and back (`func_8006A660`),
  its loader (`func_8006AA78`) and pictures, models of boards and signs turned
  into packets (`func_800705F0`, `func_80070AB8`, `func_80070C8C`), and the
  boarder: ready (`func_80064674`), drawn and moved (`func_80064830`), chosen
  (`func_80063F6C`).
- Only compiled, not tested.

### 200. main_sel: the boarder, clothes, course and music screens (batch 92)

- 8 functions in C: the boarder part of the menu (func_8005F890), the boarder
  window from the menu and back (func_8005FE6C), its data (func_8006040C),
  choosing the boarder (func_80060C8C) and his clothes (func_800615F8), the
  course window with its records (func_80064D54), the music part of the menu
  (func_800718B0) and choosing the music (func_80071A94).
- Comments corrected: func_80063D18 dresses a boarder (jacket and trousers);
  it has nothing to do with the boards. func_80063AE8 takes a direction.
- Only compiled, not tested.

### 201. main_sel: the board screens (batch 93)

- 5 functions in C: the board part of the menu (func_800698C8), choosing style
  and TYPE (func_8006AF98), choosing the board on the turning ring
  (func_8006CB9C), drawing a board model (func_8006EFE4) and the frame around
  the board in front (func_80070EEC).
- What the numbers mean: choice = 4 * style + TYPE (3 = the board with a sign,
  only when won); board = 6 * style + number, 18 + style with a sign, 23 the
  player's own board.
- Only compiled, not tested.

### 202. main_sel: options, memory card, main loop; the menu before a race is done (batch 94)

- 10 functions in C: the main loop of the menu (ovl_main_sel_entry), the option
  window (func_80071110, func_80072D00, func_800733FC), loading and saving a
  ghost (func_80073980, func_80073C78, func_8007467C) and the START, OPTION and
  music parts of the menu (func_80071CEC, func_80072368, func_800727A0).
- Nothing single-player is left as assembly in main_sel.
- Only compiled, not tested.

### 203. mode_sel: the mode menu itself (batch 95)

- 43 functions in C: the title and the menu's main loop (ovl_mode_sel_entry), its
  buttons (func_8005B3C8), the hidden button orders (func_8005CA78, 8005CC60,
  8005CE90, 8005D078), the words that jump forward (func_8005E85C, 8005F9C0,
  80060B34, 80060F38, 80062544, 80062B00), the screen with the moving pictures
  (func_8005D0FC, 80063C58, 80063FC4, 800641F0, 80064504), the breaking picture at
  the end (func_8005B7D4), the options with volumes, records and name
  (func_80064668, 80065BD4, 80065D70, 80066018, 80066208 and their pictures) and
  the memory card box (func_80067878).
- Found in the original: 8 x 6 pieces of the breaking picture are numbered as
  if there were 4 in a column, so some of them move together. Kept.
- The volumes still do nothing on the PC (func_80015EC8 is sound, last stage).
- Only compiled, not tested.

### 204. mode_sel: the records screens; the mode menu is done (batch 96)

- 6 functions in C: the records of the courses (func_80068B2C, func_80068E34), of
  big air (func_8006B7DC, func_8006BAB4) and of the half pipe (func_8006CD48,
  func_8006D008). The three draw loops share one helper, _records.
- The turning palette is loaded directly between two frames; the original puts
  the load in the drawing list (DR_LOAD). Same picture.
- Left as assembly in mode_sel: only the movie player (last stage).
- Only compiled, not tested.

### 205. tm: Trick Master is done (batch 97)

- 30 functions in C: the endless course of four parts (func_80074E80, 80075030,
  80075114, 80075204, 80074B24), the wanted trick and whether it was done
  (func_8007428C, 8007452C, 80074854, 800752F8), its buttons on the bar
  (func_80086DF0 to 80087948), the screens beside the course (func_80087148), the
  panel with time, made and missed (func_8007705C, 800784D0), ranking and end menu
  (func_80088FE0, 8008918C, 8008A6E0).
- s_bp_8006BCA0 (movement on the ground) already existed for five overlays; tm now
  uses it too. Its copy has no wall check and moves on to the next part instead.
- Left as assembly in tm: sound, movies and s_comb_80073AFC (two players).
- Only compiled, not tested.

### 206. ending: the end of a competition (batch 98)

- All 21 functions of the `ending` overlay are C now (`src/ovl/ending.c`), NON_MATCHING:
  the award scene in five parts (start skips it), the riders and their four movements,
  the scene's models, the scrolling list of points and places, the fade, the film call,
  and the texts of what has been won (hard, mirror, boost mode) with saving.
- The sky `s_comb_80078FAC` is the same code as in the courses: the shared file is used.
- The three riders are a static array instead of 13 KB on the stack.
- Only compiled, not tested.

### 207. bdedit: the board editor (batch 99)

- All 81 functions of the `bdedit` overlay are C now (`src/ovl/bdedit.c`), NON_MATCHING:
  the main loop, the five tools (pen, line, box, filled box, paint), palette and colour
  sliders, pad and mouse, moving / turning / copying the picture, the menu for a new
  board, and loading and saving on the memory card with its questions.
- Same repeated pieces became helpers: one function for the three tools with two corners,
  one test for "is this point part of the board".
- The original never frees some buffers (the copy, the load buffers); here they are freed.
- Only compiled, not tested.

### 208. Stage 1 done for single player

- Looked at what is still assembly. In the main program: 17 sound functions. In the
  overlays: sound, the movie player, and two-player code.
- The 7 functions of `vs` that were candidates for single player (func_8005EFFC,
  8006BDB0, 8006BEFC, 8006C5C0, 80086A58, 80086B48, 80086D60) are only called inside the
  two-player overlay, so they wait too.
- README and PORT_PLAN say so now. Next: fix what playing shows, then stage 2 (native
  replacements for the PsyQ libraries).

### 209. Fixes after the first real play session
- Big Air Master crashed while loading: s_comb_80070C78 gets an empty (NULL) header there. The
  original reads address 8 without harm; on the PC that is a crash. Now checked.
- Grinding never started (board park and all other modes): s_bp_8006B29C and s_comb_8006CB0C reset
  the grind state every frame; the original resets it only in state 3 (sideways), so a grind begun
  with L1 or R1 lives until the turn is done. Checked with the rider placed on the board park's
  rail: states 1, then 3, slides along, loses the balance after about 30 frames without steering.
- New reference build (GAME_C=0, only original code). It shows that Titan's Toe has no finish
  banner in the original either, and that Big Air Master's clock behaves the same.
- Free ride with 3 courses is right: the game starts with 3 (init.c), championship stage 3 opens
  6 and stage 6 opens 9 (sbc2.c), finishing it opens 10.
- Crash after EXIT on Titan's Toe: NOT reproduced (exit from the results with a normal score,
  with a new record + name + saving, and from the pause menu all work). Crashes while playing now
  write crash_log.txt for the next time.
- Game controllers: winmm (PS4, PS5 and other pads), XInput (Xbox pads), controller.txt for other
  button numbers. Not tested with a real pad.
- CB2_POKE: writes into PS1 memory at a frame (tests).

### 210. Stage 2 begins: libgpu is native (port/libgpu.c)
- 29 functions of PsyQ's LIBGPU SYS.OBJ replaced by C written against the renderer: ResetGraph,
  Clear/Load/Store/MoveImage, ClearOTag(R), DrawOTag, DrawPrim, Put/GetDrawEnv, Put/GetDispEnv,
  SetDrawMode, SetTexWindow and so on. Read from the original code.
- The PS1 command queue, the GPU's DMA transfers and the waiting loops are gone for these calls:
  drawing happens at once and DrawSync never waits. The game never sets a DrawSyncCallback.
- gpu.c got direct calls (gpu_load, gpu_store, gpu_fill, gpu_show, gpu_set_display).
- The functions that only build primitives in memory (PRIM.OBJ, EXT.OBJ, FONT.OBJ) and libgs are
  still recompiled; they touch no hardware.
- Checked against the build of step 209: 24 pictures (intro movie, menus, Titan's Toe with result
  and ranking, a free ride) are the same pixel for pixel.

### 211. Controllers: stuck arrows fixed, PlayStation pads read directly
- Step 209's winmm code took the dongle of a wireless keyboard for a controller: it shows up as a
  joystick without buttons and with all axes at 0, which reads as up and left held, so the arrow
  keys did not work. Now a winmm device needs 8 buttons and 2 axes, its d-pad is used only when it
  has one, and a stick counts only after it has been in the middle.
- New port/controller.c: PS4 and PS5 pads are read through HID in a thread of their own (cable and
  Bluetooth reports), found again when they are plugged in later. XInput and winmm as before.
- The window title names the controller in use.
- Checked: the report decoding with made-up reports, and no stuck buttons on the PC with the
  dongle. Not tested with a real pad.

### 212. The window title names the device used last
- Keyboard and controller both work at any time (as before); the title now says "Keyboard" or the
  controller's name, whichever had a button pressed last.
- The user confirmed that the PS5 controller and the keyboard work (step 211).

### 213. Big Air Master played to its end
- The user's second play session: everything they tried works (grinding and controls included).
  Big Air Master seemed endless to them.
- It is not: the first level (10 tricks, done or missed) is practice with the clock stopped at 60;
  then the countdown runs, and at 0 come the grade, the ranking and the results.
- Run to the end without input on this build and on the one with only original code: same time
  (1'00"027), same missed count (19), same grade and the same screens.

### 214. Native libgte, part 1: 48 maths functions
- Looked for public C versions of the PsyQ libraries: PsyCross (MIT), PsyZ (MPL 2.0 and some files without a licence), psy-q-decomp (MIT). None is complete for this game; their model library (libgs) is mostly missing.
- New `port/libgte.c`: angles, square roots, matrices, the GTE control registers and the point functions (RotTransPers, RotAverage, RotAverageNclip ...). Written from the original code, because the functions must also leave the same values in the GTE registers.
- The sine and square root tables are worked out when the program starts. The arc tangent table (`port/libgte_atan.h`) comes from PsyCross and equals the game's; its MIT notice is in the file.
- RotMatrix's own sine table repeats a value at every quarter turn. Kept as it is.
- New `tools/port/gtetest.sh`: runs the original and the PC version of each function with the same random input and compares result, memory and all GTE registers. 48 functions, 300,000 rounds each, 0 different.
- It found one difference while writing: the two NclipColor functions have already loaded part of a normal when they stop at a back face.
- 28 pictures (intro, menus, Titan's Toe, 36 seconds of free ride on White Resort with steering and a fall) are the same as the step 209 build's.
- Correction to step 210: its "free ride" pictures never left the menus. The new ride also covers the native libgpu, as the step 209 build does not have it.
- Left in libgte: Clip3*, RCpoly*, GsTMDfast*, GsTMDdiv*.

### 215. Native libgte, part 2: the model drawing functions
- The ten GsTMDfast functions the game uses (flat/smooth, lit or not, textured or not, 3 or 4 corners) are now one routine, `tmd_faces` in `port/libgte.c`.
- `tools/port/gtetest.sh` compares them too: random faces, 50,000 rounds (about 200,000 faces) each; the packets, the ordering table, the returned end and the GTE registers are the same. Not compared: the GTE colour registers, which the PS1 versions also load for faces they do not draw.
- The same 28 pictures as in step 214 are still the same as the step 209 build's.
- Left in libgte: InitClip and the four Clip3 functions, GsTMDdivTF3L, RCpolyFT3, RCpolyGT3 (cutting and subdividing faces near the camera), and the ones only libgs calls.

### 216. Native libgte, part 3: cutting and subdividing faces near the camera
- InitClip and Clip3FP/GP/FTP/GTP: one routine cuts a triangle at the far and near planes and the four sides of the screen (up to 9 corners). The plain version rounds once where the other three round twice; kept.
- RCpolyFT3/GT3 and GsTMDdivTF3L: one recursive routine splits a textured triangle into 4, 16 or 64.
- `tools/port/gtetest.sh` covers them: 20,000 random triangles for each function; result, corner buffer, work area, packets, ordering table and all GTE registers are the same (not compared: return addresses the PS1 code keeps in the work area). Now 65 functions, 0 different.
- 28 pictures (intro, menus, Titan's Toe, 48 seconds of free ride) are the same as the step 209 build's. Not checked how often these runs use the new near-camera code.
- All libgte functions that the game's own code calls are native now. What is left of libgte is only called from inside the PsyQ libraries. Next: libgs.

### 217. Native libgs, part 1: coordinate systems, lights, fog, model set-up
- New `port/libgs.c`: 16 of the 26 libgs functions the game calls. GsGetLw, GsGetLs and GsGetLws were three copies of the same walk up a chain of coordinate systems; now one routine, `local_to_world`.
- `tools/port/gtetest.sh` covers 15 of them (random chains, models, lights; 20,000 rounds each; result, memory, the library's variables and the GTE registers): 80 functions, 0 different. GsClearOt is not in the tester, because it calls the native ClearOTagR.
- Pictures against the step 209 build: the 16 of the intro, menus and Titan's Toe are the same. In the free ride the first 4 of 12 are the same and the later 8 differ.
- Reason: the recompiled PS1 code counts simulated time for each call, native code does not, and the game seeds random effects from the clock. Checked with a temporary build in which the new functions spend the original's time: all 12 the same again. That build is not kept; the real one looks normal in 4 pictures of the ride.
- Left in libgs: GsInitGraph, GsSortClear, GsSetOffset, GsSetClip, GsSwapDispBuff, GsDefDispBuff, GsInit3D (screen), GsSetRefView2, GsSetRefView2L (camera), GsSortObject3 (drawing).

### 218. Native libgs, part 2: screen, camera, ready-made packets
- The other 10 libgs functions the game calls: GsInitGraph, GsInit3D, GsDefDispBuff, GsSwapDispBuff, GsSetOffset, GsSetClip, GsSortClear, GsSetRefView2, GsSetRefView2L, GsSortObject3. The 16 RotPMD functions behind GsSortObject3 are one routine, `sort_faces`.
- GsInitGraph no longer patches the PS1's system code (InitGeom's `_patch_gte`).
- `tools/port/gtetest.sh` covers them and GsClearOt; calls into libgpu are noted and compared. 91 functions, 20,000 rounds each, 0 different; GsInitGraph, the two cameras and GsSortObject3 also with 150,000. Not compared: the unused number in a matrix, and corners the PS1 code loads ahead.
- The tester found one real mistake: when the GTE adds the screen offset, the original uses the other picture's position. Fixed.
- Pictures: the 16 of the intro, menus and Titan's Toe are the same as the step 209 build's. The free ride drifts apart after frame 6300, as in step 217.
- Correction to step 217: the reason given there (random effects seeded from the clock) was not checked and cannot be all of it, because the picture scripts fix that clock value. What is shown: it is simulated time. A test program with the original 26 functions, taking no simulated time, gives the same 12 ride pictures as the new program. Where time enters the ride was not looked for.
- All libgs functions that the game calls are native now. Next in stage 2: disc reading, memory card; then movies and sound.

### 219. Disc image picker, program read from the image, loading can be skipped
- New `port/disc.c`. The image is CB2_DISC, a file dropped on the exe, the one in `cb2.ini`, the one in `original_rom/`, or what the player picks in a file dialog (kept in `cb2.ini`, git-ignored). `.cue` and raw `.bin` work; a plain 2048-byte `.iso` is refused, because it lacks the movie data.
- The program SCUS_943.58 comes from the image and its checksum is tested; the PC build no longer needs `disc/` to run.
- Saves and settings are looked for in the current folder, then beside the exe and up to 3 folders above, so the exe can be started from anywhere.
- Start, circle or cross during loading finishes the file reading at 100 sectors a picture; without a press nothing changes (the player wants to read the loading screens). The window title says so after a second. Movies are not touched: only reads that go to the game's own file loader are.
- Found: loading was never PS1 speed. One sector was handed over per vertical blank, 60 a second, not 150. Left as it is.
- comdlg32 is loaded only when the dialog opens: linked normally, its DLLs took the address of the game's stack.
- Checked: start from the repository and from another folder, .cue, dropped file, cb2.ini, music track, text file and missing file (refused with a reason); the dialog opens in an empty folder. Free ride: loading took 1049 frames, with a press after 190 frames 204; the race that follows is normal. Not checked: picking a file by hand, the loading screens of the other events.

### Next steps (as of step 35)
1. Keep decompiling `src/game.c`, small functions first; name globals as their purpose
   becomes clear.
2. Set up m2c (asm → C first draft) and a diff tool (asm-differ) to speed this up.
3. Switch one race overlay (COMB: most shared code) to `c` so the shared race engine
   can be decompiled once.

### Next steps (as of step 28)
1. Find shared code between overlays (same functions linked into several overlays).
2. Find how non-INIT overlays are loaded (`func_800142F0`).
3. Split the main exe's text into game code vs library files in the splat config.
4. Set up the compiler for PsyQ 3.7 (GCC 2.7.2-era `cc1psx`) and `maspsx`, then try
   decompiling a first small game function.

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

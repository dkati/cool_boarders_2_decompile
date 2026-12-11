/* Near-match draft (step 63). Needs CdGetSector in psyq.h, and D_80045358/5C/60 declared
   volatile (the original re-reads them after each ++). Only difference: in
   `D_80045354 = ++D_800502E8[D_80045368].lba;` the original keeps the slot offset
   in v0 and the value in v1; GCC here swaps them. Tried +=, a temp, a slot local,
   and splitting the line. */

/* CD ready callback: copy one sector into the current FileRequest, then ask for the
   next one (or re-seek if the sector isn't the expected one); restart on a disk error */
void func_800140A0(u8 intr, u8 *result) {
    CdlLOC pos;
    u_long head[0x200];
    u32 n;
    u32 words;

    CdReadyCallback(NULL);
    D_80045358++;
    if (intr != 1) {
        if (intr == 5) {
            D_8004535C++;
            func_80013FB8(D_80045368);
        }
        return;
    }
    {
        CdGetSector(head, 3);
        if (CdPosToInt((CdlLOC *)head) != D_800502E8[D_80045368].lba) {
            CdIntToPos(D_800502E8[D_80045368].lba, &pos);
            CdReadyCallback((void (*)())func_800140A0);
            CdControl(CdlReadN, (u_char *)&pos, 0);
            D_80045360++;
            return;
        }
        n = D_800502E8[D_80045368].remaining;
        n = (n > 0x800) ? 0x800 : n;
        words = (n + 3) >> 2;
        CdGetSector(D_800502E8[D_80045368].cur, words);
        D_800502E8[D_80045368].cur = (u8 *)D_800502E8[D_80045368].cur + words * 4;
        D_800502E8[D_80045368].remaining -= n;
        if (D_800502E8[D_80045368].remaining > 0) {
            CdReadyCallback((void (*)())func_800140A0);
            D_80045354 = ++D_800502E8[D_80045368].lba;
            D_80045350 = VSync(-1);
        } else {
            D_800502E8[D_80045368].flags &= 0xFFFE;
            CdControl(CdlPause, 0, 0);
            D_80045354 = 0;
        }
    }
}

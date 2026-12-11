/* func_8001AFD0 - load a custom board design from the card. NEAR MATCH: same size,
 * 9 differing words. Keys found: one variable `ret` holds first the work buffer, then
 * the result (the original shares s0 between slot, buffer and result), and the
 * buffer goes through a temp `buf` assigned after the slot digit is stored.
 * Left: the original schedules `addiu a0, sp, 0x10` before the slot-digit store,
 * and copies the buffer into a0 (not a3) for the copy loops. */
/* Load custom board design `slot` from the memory card: 256 CLUT entries into
   clut and 0x2000 pixel bytes into pixels. Returns the design's word at +8, or
   -4 bad data, -5 no file, -6 read error, -1/-2/-6 card errors */
s32 func_8001AFD0(s32 slot, u16 *clut, u8 *pixels) {
    s32 events[8];
    CardName name;
    s32 fd;
    u8 *buf;
    s32 r;
    s32 ret; /* first the work buffer, then the result */
    s32 i;

    name = D_80010C2C;
    buf = func_8001F1A0(0x4000);
    name.s[0x16] = slot + '1';
    ret = (s32)buf;
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(name.s, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, (u8 *)ret, 0x2280) == 0x2280) {
                    if (func_8001B1AC((u8 *)ret) == 0) {
                        buf = (u8 *)ret;
                        ret = *(s32 *)(buf + 8);
                        for (i = 0; i < 0x100; i++) {
                            clut[i] = ((u16 *)(buf + 0x10))[i];
                        }
                        for (i = 0; i < 0x2000; i++) {
                            pixels[i] = buf[0x210 + i];
                        }
                    } else {
                        ret = -4;
                    }
                } else {
                    ret = -6;
                }
                close(fd);
            } else {
                ret = -5;
            }
        } else if (r == 1) {
            ret = -2;
        } else {
            ret = -6;
        }
    } else {
        ret = -1;
    }
    func_80017A00(events);
    return ret;
}

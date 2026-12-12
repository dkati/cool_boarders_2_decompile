extern u8 sd_comb_8009A5F4[][10]; /* per board: {3 top speeds, 3 grips, 3 angles, s8 extra} */

#ifdef NON_MATCHING
/* Work out the speed table ln of board ln[0]. kind 0 = flat out, 1 = the
   third column, 2 and 3 = the second. Speeds are km/h * 10000 / 36, cut
   by 11/17 and raised by 10%. Returns kind. */
s16 s_comb_80065BA8(s32 *ln, s32 kind) {
    u8 *b = sd_comb_8009A5F4[ln[0]];
    s32 k = kind == 1 ? 2 : kind == 2 || kind == 3 ? 1 : 0;
    s32 grip = b[3 + k];
    s32 top, v;

    ln[0x3C / 4] = (b[6 + k] << 12) / 360;
    top = b[k] * 0xA000 / 36 * 11 / 17;
    v = top * 110 / 100;
    ln[0x24 / 4] = 0xC94E;
    ln[0x28 / 4] = 0x7308;
    ln[0x30 / 4] = 0x10000;
    ln[0x38 / 4] = 4;
    ln[0x2C / 4] = (grip + 4) * 0xF000 / 324000;
    ln[0x20 / 4] = v;
    ln[0x34 / 4] = grip * 0x19000 / 324000;
    ln[0x10 / 4] = v / 2;
    ln[4 / 4] = v / 12;
    ln[8 / 4] = v / 6;
    ln[0xC / 4] = v / 3;
    ln[0x14 / 4] = v * 2 / 3;
    ln[0x18 / 4] = v * 5 / 6;
    ln[0x1C / 4] = v * 11 / 12;
    ln[0x4C / 4] = k == 2 ? 1 : k == 1 ? 2 : 0;
    ln[0x40 / 4] = (s8)b[9];
    return kind;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80065BA8);
#endif

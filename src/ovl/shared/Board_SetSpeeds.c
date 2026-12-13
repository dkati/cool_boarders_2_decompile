extern u8 g_BoardSpeeds[][10]; /* per board: {3 top speeds, 3 grips, 3 angles, s8 extra} */

#ifdef NON_MATCHING
/* Work out the speed table ln of its board. kind 0 = flat out, 1 = the
   third column, 2 and 3 = the second. Speeds are km/h * 10000 / 36, cut
   by 11/17 and raised by 10%. Returns kind. */
s16 Board_SetSpeeds(BoardSpeeds *ln, s32 kind) {
    u8 *b = g_BoardSpeeds[ln->board];
    s32 k = kind == 1 ? 2 : kind == 2 || kind == 3 ? 1 : 0;
    s32 grip = b[3 + k];
    s32 top, v;

    ln->tiltMax = (b[6 + k] << 12) / 360;
    top = b[k] * 0xA000 / 36 * 11 / 17;
    v = top * 110 / 100;
    ln->veryFast = 0xC94E;
    ln->fast = 0x7308;
    ln->turn[1] = 0x10000;
    ln->turn[3] = 4;
    ln->turn[0] = (grip + 4) * 0xF000 / 324000;
    ln->topSpeed = v;
    ln->turn[2] = grip * 0x19000 / 324000;
    ln->speeds[3] = v / 2;
    ln->speeds[0] = v / 12;
    ln->speeds[1] = v / 6;
    ln->speeds[2] = v / 3;
    ln->speeds[4] = v * 2 / 3;
    ln->speeds[5] = v * 5 / 6;
    ln->speeds[6] = v * 11 / 12;
    ln->sound = k == 2 ? 1 : k == 1 ? 2 : 0;
    ln->bothWays = (s8)b[9];
    return kind;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Board_SetSpeeds);
#endif

/* for: vs */
extern u32 *JumpPoints_DrawNumber(u32 *ot, u32 *prim, s32 x, s32 y, s32 val, s32 min);

#ifdef NON_MATCHING
/* The points of a jump in a small view: only the number, which comes in from the right while *t
   counts, waits and goes out to the left */
u32 *JumpPoints_DrawSmall(u32 *ot, u32 *prim, s32 stacked, s32 val, s32 *t, s32 hold) {
    s32 k = *t;
    s32 x;

    if (val == 0) {
        return prim;
    }
    if (val < 0) {
        val = -val;
    }
    if (k < 0x10) {
        x = (0x10 - k) * (0x10 - k);
    } else if (k < 0x24) {
        x = 0;
    } else if (k < 0x34) {
        x = -(k - 0x24) * (k - 0x24);
    } else {
        *t = -1;
        return prim;
    }
    prim = JumpPoints_DrawNumber(ot, prim, x, -0x20, val, -0x68);
    if (hold == 0) {
        ++*t;
    }
    return prim;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, JumpPoints_DrawSmall);
#endif

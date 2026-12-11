/* func_8001D8B4 - activate a menu entry. NEAR MATCH (same size, 45 instructions).
 * The only difference: the original loads &D_800570D2 into a3 at the very top and
 * stores through it (0(a3), 8(a3)). GCC folds both a local pointer and a static
 * inline helper's pointer parameter into direct %lo(sym) addressing.
 * Tried: local `dst` pointer, static inline helper. */
/* Activate menu entry `e` (if it is in use): copy its two values to the race
   setup, derive the setup's course slot, and return the entry's id (or -1) */
s32 func_8001D8B4(UnkD8B4 *e) {
    s16 *dst = D_800570D2;
    s16 a = e->unkA;
    s16 c = e->unkC;
    s32 ret = -1;

    if (e->active != 0) {
        e->unk4 = 1;
        ret = e->unk9;
        dst[0] = a;
        D_800570D4 = c;
        D_800570D6 = 0;
        D_800570D8 = 0;
        if (a < 5) {
            if ((s16)(c % 4) == 3) {
                dst[4] = c / 4 + 0x12;
            } else {
                dst[4] = c / 4 * 6;
            }
        } else {
            dst[4] = a + 0x10;
        }
    }
    return ret;
}

extern void *SixScores_DrawColumns();
extern void *SixScores_DrawTotal();

#ifdef NON_MATCHING
/* The score panel: the total of six scores drops in after a while, the
   list slides in first. *t counts the frames. */
void *SixScores_Draw(u_long *ot, void *p, s32 *v, s32 *t) {
    s32 k = *t;
    s32 sum;
    s32 i;
    s32 y;
    s32 s;
    s32 d;

    if (k >= 0) {
        *t = k + 1;
        sum = 0;
        for (i = 0; i < 6; i++) {
            sum += v[i];
        }
        if (k >= 0x29) {
            if (k < 0x38) {
                y = -0x1C - (0x32 - k) * (0x32 - k);
                s = ((0x38 - k) << 6) + 0x100;
            } else {
                y = -0x40;
                s = 0x100;
            }
            p = SixScores_DrawTotal(ot, p, 0, y, sum, s);
        }
        if (k < 0x10) {
            d = (0x10 - k) * ((0x10 - k) * 0x140) / 256;
        } else {
            d = 0;
        }
        p = SixScores_DrawColumns(ot, p, v, d, k - 0x10);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SixScores_Draw);
#endif

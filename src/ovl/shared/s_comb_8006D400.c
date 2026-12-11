typedef struct {
    s32 key;
    s32 d[4];
} S8006D400; /* 0x14 */
extern s32 sd_comb_800A4B78[];
extern s32 s_comb_80070760();

#ifdef NON_MATCHING
/* Find the segment [e[i].key, e[i+1].key] that holds v and passes the test */
s32 s_comb_8006D400(s32 a0, S8006D400 *e, s32 a2, s32 idx, s32 v) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < sd_comb_800A4B78[idx] - 1; i++) {
        r = 0;
        if (v >= e[i].key && e[i + 1].key >= v) {
            r = s_comb_80070760(e[i].d, e[i + 1].d, a2, 0);
            if (r != 0) {
                return i;
            }
        }
    }
    if (r == 0) {
        return -1;
    }
    return i;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006D400);
#endif

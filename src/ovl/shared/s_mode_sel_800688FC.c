typedef struct {
    u32 *buf[2];
    s32 cur;
} S800688FC;
extern u8 sd_mode_sel_80071C38[];
extern u32 *s_mode_sel_8006898C();
extern void s_mode_sel_8006F738();
extern void StFreeRing();

#ifdef NON_MATCHING
/* Get the next movie frame from the stream (up to 2000 tries) and
   decode it into the other buffer. 0 if done, -1 if none came. */
s32 s_mode_sel_800688FC(S800688FC *m) {
    s32 n = 2000;
    u32 *f;

    do {
        f = s_mode_sel_8006898C(m);
        n--;
        if (f != 0) {
            m->cur = m->cur == 0;
            s_mode_sel_8006F738(f, m->buf[m->cur], sd_mode_sel_80071C38);
            StFreeRing(f);
            return 0;
        }
    } while (n != 0);
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_800688FC);
#endif

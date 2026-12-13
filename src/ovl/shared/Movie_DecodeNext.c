typedef struct {
    u32 *buf[2];
    s32 cur;
} S800688FC;
extern u8 sd_mode_sel_80071C38[];
extern u32 *Movie_NextFrame();
extern void DecDCTvlc();
extern void StFreeRing();

#ifdef NON_MATCHING
/* Get the next movie frame from the stream (up to 2000 tries) and
   decode it into the other buffer. 0 if done, -1 if none came. */
s32 Movie_DecodeNext(S800688FC *m) {
    s32 n = 2000;
    u32 *f;

    do {
        f = Movie_NextFrame(m);
        n--;
        if (f != 0) {
            m->cur = m->cur == 0;
            DecDCTvlc(f, m->buf[m->cur], sd_mode_sel_80071C38);
            StFreeRing(f);
            return 0;
        }
    } while (n != 0);
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Movie_DecodeNext);
#endif

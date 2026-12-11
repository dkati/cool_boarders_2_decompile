typedef struct {
    s16 x, y, w, h;
} S80068AB4_R;
typedef struct {
    u8 pad0[0x18];
    S80068AB4_R r[2];  /* 0x18 */
    s32 cur;           /* 0x28 */
    s16 x, y;          /* 0x2C */
    u8 pad30[4];
    volatile s32 done; /* 0x34, set by the decode callback */
} S80068AB4;

#ifdef NON_MATCHING
/* Wait for the movie frame to be decoded; after a (very long) timeout,
   switch the buffer by hand */
void s_mode_sel_80068AB4(S80068AB4 *m) {
    s32 n;

    if (m->done == 0) {
        for (n = 0x7FFFFFFF; m->done == 0; n--) {
            if (n == 0) {
                m->done = 1;
                m->cur = m->cur == 0;
                m->x = m->r[m->cur].x;
                m->y = m->r[m->cur].y;
            }
            PORT_WAIT();
        }
    }
    m->done = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_80068AB4);
#endif

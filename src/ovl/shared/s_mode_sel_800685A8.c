typedef struct {
    s16 x, y, w, h;
} S800685A8_R;
typedef struct {
    u32 *buf[2];      /* decoded frames */
    s32 cur;
    u32 *vlc[2];      /* 0xC, run-length data */
    s32 vcur;         /* 0x14 */
    S800685A8_R r[2];     /* 0x18, the two display areas */
    s32 dcur;         /* 0x28 */
    S800685A8_R slice;    /* 0x2C, the part being loaded */
    s32 done;         /* 0x34 */
} S800685A8_M;
extern void *func_8001F1A0();

#ifdef NON_MATCHING
/* Set up the movie player's buffers and screen areas */
void s_mode_sel_800685A8(S800685A8_M *m) {
    m->buf[0] = func_8001F1A0(0x10000);
    m->buf[1] = func_8001F1A0(0x10000);
    m->vlc[0] = func_8001F1A0(0x3000);
    m->vlc[1] = func_8001F1A0(0x3000);
    m->r[1].y = 0x100;
    m->cur = 0;
    m->vcur = 0;
    m->dcur = 0;
    m->done = 0;
    m->r[0].x = 0;
    m->r[0].y = 0;
    m->r[0].w = 0x1E0;
    m->r[0].h = 0xF0;
    m->r[1].x = 0;
    m->r[1].w = 0x1E0;
    m->r[1].h = 0xF0;
    m->slice.x = 0;
    m->slice.y = 0;
    m->slice.w = 0x18;
    m->slice.h = 0xF0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_800685A8);
#endif

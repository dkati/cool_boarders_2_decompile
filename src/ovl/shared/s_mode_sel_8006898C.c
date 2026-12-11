typedef struct {
    s16 x, y, w, h;
} S8006898C_R;
typedef struct {
    u32 *buf[2];      /* decoded frames */
    s32 cur;
    u32 *vlc[2];      /* 0xC, run-length data */
    s32 vcur;         /* 0x14 */
    S8006898C_R r[2];     /* 0x18, the two display areas */
    s32 dcur;         /* 0x28 */
    S8006898C_R slice;    /* 0x2C, the part being loaded */
    s32 done;         /* 0x34 */
} S8006898C_M;
typedef struct {
    u16 id, type, sec, nsec;
    u32 frame, size;
    u16 w, h;
} S8006898C_H; /* StHEADER */
extern s32 sd_mode_sel_80071BF8;
extern s32 sd_mode_sel_80071BFC;
extern s32 sd_mode_sel_80082C38;
extern s32 sd_mode_sel_80082C3C;
extern int StGetNext();

#ifdef NON_MATCHING
/* Next frame from the stream ring (up to 2000 tries; 0 if none). A new
   frame size clears the screen and resizes the display areas. */
u32 *s_mode_sel_8006898C(S8006898C_M *m) {
    u32 *addr;
    S8006898C_H *h;
    RECT r;
    s32 n = 2000;

    while (n--, StGetNext(&addr, &h) != 0) {
        if (n == 0) {
            return 0;
        }
    }
    sd_mode_sel_80071BF8 = sd_mode_sel_80071BFC - h->frame;
    if (sd_mode_sel_80082C38 != h->w || sd_mode_sel_80082C3C != h->h) {
        r.w = 0x1E0;
        r.x = 0;
        r.y = 0;
        r.h = 0x200;
        ClearImage(&r, 0, 0, 0);
        sd_mode_sel_80082C38 = h->w;
        sd_mode_sel_80082C3C = h->h;
    }
    m->r[1].w = m->r[0].w = (u32)(h->w * 3) >> 1;
    m->r[1].h = m->r[0].h = h->h;
    m->slice.h = h->h;
    return addr;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_8006898C);
#endif

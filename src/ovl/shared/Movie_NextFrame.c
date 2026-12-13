typedef struct {
    u16 id, type, sec, nsec;
    u32 frame, size;
    u16 w, h;
} StrHeader; /* StHEADER */
extern s32 g_MovieFramesLeft;
extern s32 g_MovieFrameCount;
extern s32 g_MovieWidth;
extern s32 g_MovieHeight;
extern int StGetNext();

#ifdef NON_MATCHING
/* Next frame from the stream ring (up to 2000 tries; 0 if none). A new
   frame size clears the screen and resizes the display areas. */
u32 *Movie_NextFrame(MovieBuffers *m) {
    u32 *addr;
    StrHeader *h;
    RECT r;
    s32 n = 2000;

    while (n--, StGetNext(&addr, &h) != 0) {
        if (n == 0) {
            return 0;
        }
    }
    g_MovieFramesLeft = g_MovieFrameCount - h->frame;
    if (g_MovieWidth != h->w || g_MovieHeight != h->h) {
        r.w = 0x1E0;
        r.x = 0;
        r.y = 0;
        r.h = 0x200;
        ClearImage(&r, 0, 0, 0);
        g_MovieWidth = h->w;
        g_MovieHeight = h->h;
    }
    m->r[1].w = m->r[0].w = (u32)(h->w * 3) >> 1;
    m->r[1].h = m->r[0].h = h->h;
    m->slice.h = h->h;
    return addr;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Movie_NextFrame);
#endif

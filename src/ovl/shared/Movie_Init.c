extern void *Heap_Alloc();

#ifdef NON_MATCHING
/* Set up the movie player's buffers and screen areas */
void Movie_Init(MovieBuffers *m) {
    m->buf[0] = Heap_Alloc(0x10000);
    m->buf[1] = Heap_Alloc(0x10000);
    m->vlc[0] = Heap_Alloc(0x3000);
    m->vlc[1] = Heap_Alloc(0x3000);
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
INCLUDE_ASM(OVL_ASM_DIR, Movie_Init);
#endif

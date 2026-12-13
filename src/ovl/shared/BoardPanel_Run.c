typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S_8008FE70_DB;
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern void Screen_InitBuffers();
extern u32 Pad_Read(s32 port, u8 *info);
extern void Sound_PlayEffect();
extern void GsSetProjection();
extern void *BoardPanel_Draw(u_long *ot, void *p, void *picture, s32 kind, s32 t);

#ifdef NON_MATCHING
/* Show the board-stats panel until a face button or 301 frames;
   returns the frame count */
u32 BoardPanel_Run(s32 kind, void *picture) {
    S_8008FE70_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    S_8008FE70_DB *d;
    u32 *o;
    u_short xy[2];
    s32 done = 0;
    u32 t = 0;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    Sound_PlayEffect(0x12, 0x80);
    Screen_InitBuffers(db, 0x2000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    GsSetProjection(0x200);
    buf = g_DrawBuffer;
    do {
        prev = cur;
        cur = Pad_Read(0, 0);
        if (((cur ^ (prev & cur)) & 0x70) || t >= 0x12D) {
            done = -1;
        }
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        o = BoardPanel_Draw(d->ot + 2, d->cur, picture, kind, t);
        d->cur = o + 3; /* past the DR_OFFSET */
        xy[0] = 0xA0;
        xy[1] = buf != 0 ? 0x78 : 0x178;
        SetDrawOffset((void *)o, xy);
        addPrim(d->ot, o);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        t++;
        DrawOTag(d->ot);
        g_FrameCount++;
        buf = (buf + 1) % 2;
    } while (done >= 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
    return t;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BoardPanel_Run);
#endif

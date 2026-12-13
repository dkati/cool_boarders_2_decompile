/* for: hp main_sel mode_sel tm */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S8008836C_DB;
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern void Screen_InitBuffers();
extern u32 Pad_Read(s32 port, u8 *info);
extern s32 Heap_Free(void *ptr);
extern void *Ranking_Draw();

#ifdef NON_MATCHING
/* The ranking screen with its own draw loop (until a button is pressed);
   mark = the line to point out, -1 none */
void Ranking_Run(s32 mark) {
    S8008836C_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    s32 st[4];
    S8008836C_DB *d;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    Screen_InitBuffers(db, 0x4000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    buf = g_DrawBuffer;
    st[0] = 1;
#if defined(OVL_TM) || defined(OVL_MODE_SEL)
    st[2] = 0;
#else
    st[3] = 0;
#endif
    st[1] = mark;
    do {
        prev = cur;
        cur = Pad_Read(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = Ranking_Draw(d->ot, d->cur, cur ^ (prev & cur), st, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        g_FrameCount++;
    } while (st[0] >= 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ranking_Run);
#endif

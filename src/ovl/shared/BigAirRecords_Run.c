typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S80085F24_DB;
typedef struct {
    s32 v[6];
} S80085F24_S;
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern void Screen_InitBuffers();
extern u32 Pad_Read(s32 port, u8 *info);
extern void *BigAirRecords_Draw();

#ifdef NON_MATCHING
/* A screen with its own draw loop (until its state goes negative);
   returns the first state value */
s32 BigAirRecords_Run(s32 a, s32 b) {
    S80085F24_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    S80085F24_S st;
    S80085F24_DB *d;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    Screen_InitBuffers(db, 0x4000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    buf = g_DrawBuffer;
    st.v[2] = 1;
    st.v[4] = 0;
    st.v[0] = a - 10;
    st.v[1] = a - 10;
    st.v[3] = b;
    st.v[5] = 0;
    do {
        prev = cur;
        cur = Pad_Read(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = BigAirRecords_Draw(d->ot, d->cur, cur ^ (prev & cur), st.v, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        g_FrameCount++;
    } while (st.v[2] >= 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
    return st.v[0];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigAirRecords_Run);
#endif

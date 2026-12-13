/* for: bp comb free main_sel vs */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S_80089504_DB;
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern void Screen_InitBuffers();
extern u32 Pad_Read(s32 port, u8 *info);
extern void Sound_PlayEffect();
extern void *CourseRecords_Draw();

#ifdef OVL_MAIN_SEL
#define MENU_SOUND 4
#else
#define MENU_SOUND 0x12
#endif

#ifdef NON_MATCHING
/* A menu screen with its own draw loop (CourseRecords_Draw draws it and
   moves st[2] negative when done); returns the chosen item */
s32 CourseRecords_Run(s32 open, s32 item, s32 a2, void *news) {
    S_80089504_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    s32 st[7];
    S_80089504_DB *d;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    Screen_InitBuffers(db, 0x4000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    if (open == 1) {
        Sound_PlayEffect(MENU_SOUND, 0x80);
        st[2] = open;
        st[4] = 0x14;
    } else {
        st[2] = 0;
        st[4] = 0;
    }
    buf = g_DrawBuffer;
    st[3] = a2;
    st[0] = item;
    st[1] = item;
    st[6] = TO32(news);
    st[5] = 0;
    while (st[2] >= 0) {
        prev = cur;
        cur = Pad_Read(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = CourseRecords_Draw(d->ot, d->cur, cur ^ (prev & cur), st, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        g_FrameCount++;
    }
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
    return st[0];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseRecords_Run);
#endif
#undef MENU_SOUND

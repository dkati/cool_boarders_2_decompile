/* for: comb omt sbc1 */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S800871EC_DB;
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern void Screen_InitBuffers();
extern void Speech_Clear();
extern void Speech_Say();
extern int Speech_Update();
extern void SoundQueue_Clear();
extern int SoundQueue_Play();
extern u32 Pad_Read();
extern void *Contest_DrawResults();

#ifdef NON_MATCHING
/* The results screen: mode 4 and 6 after a run of the contest (the speaker
   comments on the score), 0 and 1 shorter ones, others 2. It has its own
   draw loop; Contest_DrawResults draws it and makes st.mode negative at the
   end. */
s32 Contest_ShowResults(s32 mode, u8 *table, s32 *order, s32 who) {
    S800871EC_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    struct {
        s32 mode;
        u8 *table;
        s32 who;
        s32 unkC;
        s32 place;
        s32 unk14, unk18;
        s32 unk1C, unk20;
        s32 unk24, unk28;
        s32 unk2C, unk30;
    } st;
    S800871EC_DB *d;
    s32 buf, pad, score;

    Screen_InitBuffers(db, 0x4000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    SoundQueue_Clear();
    Speech_Clear();
    st.mode = mode;
    st.table = table;
    st.who = who;
    st.place = order[who + 8];
    st.unk14 = 0x1000;
    st.unk1C = -1;
    st.unk20 = -1;
    st.unk2C = -1;
    st.unk30 = -1;
    switch (mode) {
    case 0:
        st.unk24 = 0;
        st.unk28 = 0;
        st.unk18 = 0;
        st.unk14 = 0;
        break;
    case 4:
    case 6:
        st.unk24 = 30;
        st.unk28 = 30;
        st.unk18 = 0x1000;
        score = *(s16 *)(table + who * 0xA8 + *(s32 *)(table + 4) * 2 + 0xE);
        Speech_Say(score < 300 ? 0x10 : score < 600 ? 0xF : score < 800 ? 0xD : 0xE);
        break;
    case 1:
        st.unk24 = 90;
        st.unk28 = 90;
        st.unk18 = -200;
        st.unk14 = -200;
        st.unk2C = 180;
        st.unk30 = 180;
        break;
    default:
        st.mode = 2;
        st.unk24 = 30;
        st.unk28 = 30;
        st.unk18 = -200;
        st.unk1C = 60;
        st.unk20 = 60;
        break;
    }
    buf = g_DrawBuffer;
    while (st.mode >= 0) {
        d = &db[buf];
        pad = Pad_Read(0, 0);
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = Contest_DrawResults(d->ot, d->cur, pad, &st, order, 0, 0);
        Speech_Update();
        SoundQueue_Play();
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
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_ShowResults);
#endif

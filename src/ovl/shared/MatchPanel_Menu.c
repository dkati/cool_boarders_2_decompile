typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S_8008DB08_DB;
extern s16 g_DrawBuffer;
extern s16 g_GsActiveBuffer;
extern u16 g_FrameCount;
extern s32 g_MatchPanelCodes[4]; /* what each item returns */
extern void Screen_InitBuffers();
extern void Sound_PlayEffect();
extern void Music_Play();
extern void Music_Stop();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern void *MenuBackground_Draw();
extern void *MatchPanel_Draw();

#ifdef NON_MATCHING
/* The menu after a match of two, with its own draw loop: 4 items moved with up/down on
   either pad and picked with X; item 1 opens a setting (0..3, kept in
   *val) changed with up/down until X. Returns the picked item's code. */
s32 MatchPanel_Menu(s32 a0, s32 *val, s32 a2) {
    S_8008DB08_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    s32 ret[4];
    s32 pad[2], old[2], hit[2];
    S_8008DB08_DB *d;
    s32 item = 0, sub = 0, pick = -1;
    s32 v, buf;

    ret[0] = g_MatchPanelCodes[0];
    ret[1] = g_MatchPanelCodes[1];
    ret[2] = g_MatchPanelCodes[2];
    ret[3] = g_MatchPanelCodes[3];
    Music_Play(0x12, 2);
    Screen_InitBuffers(db, 0x2000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    old[0] = 0;
    hit[0] = 0;
    pad[0] = -1;
    old[1] = 0;
    hit[1] = 0;
    pad[1] = -1;
    v = *val;
    buf = (g_GsActiveBuffer + 1) % 2;
    do {
        old[0] = pad[0];
        old[1] = pad[1];
        pad[0] = RacePads_Read();
        pad[1] = RacePads_Swap(pad[0]); /* only comb and vs use it: they send it to the other console */
        hit[0] = pad[0] ^ (old[0] & pad[0]);
        hit[1] = pad[1] ^ (old[1] & pad[1]);
        if (sub == 0) {
            if ((hit[0] & 0x40) || (hit[1] & 0x40)) {
                Sound_PlayEffect(0x12, 0x80);
                if (item == 1) {
                    sub = 1;
                } else {
                    pick = item;
                }
            } else if ((hit[0] & 0x1000) || (hit[1] & 0x1000)) {
                if (item > 0) {
                    Sound_PlayEffect(0x11, 0x80);
                    item--;
                }
            } else if (((hit[0] & 0x4000) || (hit[1] & 0x4000)) && item < 3) {
                Sound_PlayEffect(0x11, 0x80);
                item++;
            }
        } else {
            if ((hit[0] & 0x40) || (hit[1] & 0x40)) {
                Sound_PlayEffect(0x12, 0x80);
                sub = 0;
            } else if ((hit[0] & 0x1000) || (hit[1] & 0x1000)) {
                if (v > 0) {
                    Sound_PlayEffect(0x11, 0x80);
                    v--;
                }
            } else if (((hit[0] & 0x4000) || (hit[1] & 0x4000)) && v < 3) {
                Sound_PlayEffect(0x11, 0x80);
                v++;
            }
        }
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = MatchPanel_Draw(d->ot + 2, d->cur, 0, 0, 0, 0, sub, sub ? v : item, val, a2, g_FrameCount);
        d->cur = MenuBackground_Draw(d->ot + 1, d->cur, 0, 0, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        g_FrameCount++;
        buf = (buf + 1) % 2;
    } while (pick < 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
    Music_Stop();
    if (*val != v) {
        *val = v;
    }
    return ret[pick];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MatchPanel_Menu);
#endif

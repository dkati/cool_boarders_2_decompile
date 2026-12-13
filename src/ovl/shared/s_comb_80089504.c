/* for: bp comb free main_sel vs */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S_80089504_DB;
extern s16 D_8004534C;
extern u16 D_80047DC0;
extern void func_80012868();
extern u32 func_8001B320(s32 port, u8 *info);
extern void Sound_PlayEffect();
extern void *s_comb_800896C0();

#ifdef OVL_MAIN_SEL
#define MENU_SOUND 4
#else
#define MENU_SOUND 0x12
#endif

#ifdef NON_MATCHING
/* A menu screen with its own draw loop (s_comb_800896C0 draws it and
   moves st[2] negative when done); returns the chosen item */
s32 s_comb_80089504(s32 open, s32 item, s32 a2, s32 a3) {
    S_80089504_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    s32 st[7];
    S_80089504_DB *d;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    func_80012868(db, 0x4000);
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
    buf = D_8004534C;
    st[3] = a2;
    st[0] = item;
    st[1] = item;
    st[6] = a3;
    st[5] = 0;
    while (st[2] >= 0) {
        prev = cur;
        cur = func_8001B320(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = s_comb_800896C0(d->ot, d->cur, cur ^ (prev & cur), st, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        D_80047DC0++;
    }
    DrawSync(0);
    func_8001F378(db[0].pk);
    func_8001F378(db[1].pk);
    D_8004534C = buf;
    return st[0];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80089504);
#endif
#undef MENU_SOUND

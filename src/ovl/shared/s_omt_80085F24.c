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
extern s16 D_8004534C;
extern u16 D_80047DC0;
extern void func_80012868();
extern u32 func_8001B320(s32 port, u8 *info);
extern void *s_omt_800860A0();

#ifdef NON_MATCHING
/* A screen with its own draw loop (until its state goes negative);
   returns the first state value */
s32 s_omt_80085F24(s32 a, s32 b) {
    S80085F24_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    S80085F24_S st;
    S80085F24_DB *d;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    func_80012868(db, 0x4000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    buf = D_8004534C;
    st.v[2] = 1;
    st.v[4] = 0;
    st.v[0] = a - 10;
    st.v[1] = a - 10;
    st.v[3] = b;
    st.v[5] = 0;
    do {
        prev = cur;
        cur = func_8001B320(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = s_omt_800860A0(d->ot, d->cur, cur ^ (prev & cur), &st, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        D_80047DC0++;
    } while (st.v[2] >= 0);
    DrawSync(0);
    func_8001F378(db[0].pk);
    func_8001F378(db[1].pk);
    D_8004534C = buf;
    return st.v[0];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_80085F24);
#endif

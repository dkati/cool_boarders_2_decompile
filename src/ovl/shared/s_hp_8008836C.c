/* for: hp main_sel mode_sel tm */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S8008836C_DB;
extern s16 D_8004534C;
extern u16 D_80047DC0;
extern void func_80012868();
extern u32 func_8001B320(s32 port, u8 *info);
extern s32 func_8001F378(void *ptr);
extern void *s_hp_800884D0();

#ifdef NON_MATCHING
/* The ranking screen with its own draw loop (until a button is pressed);
   mark = the line to point out, -1 none */
void s_hp_8008836C(s32 mark) {
    S8008836C_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    s32 st[4];
    S8008836C_DB *d;
    s32 cur = -1;
    s32 prev;
    s32 buf;

    func_80012868(db, 0x4000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    buf = D_8004534C;
    st[0] = 1;
#if defined(OVL_TM) || defined(OVL_MODE_SEL)
    st[2] = 0;
#else
    st[3] = 0;
#endif
    st[1] = mark;
    do {
        prev = cur;
        cur = func_8001B320(0, 0);
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        d->cur = s_hp_800884D0(d->ot, d->cur, cur ^ (prev & cur), st, 0, 0);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        D_80047DC0++;
    } while (st[0] >= 0);
    DrawSync(0);
    func_8001F378(db[0].pk);
    func_8001F378(db[1].pk);
    D_8004534C = buf;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_8008836C);
#endif

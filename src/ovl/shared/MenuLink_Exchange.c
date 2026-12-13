/* for: main_sel mode_sel */
extern s32 g_LinkState;        /* link state: 1 leads, 2 follows, -1 broken */
extern u8 g_LinkOtherTag;    /* the other side's tag */
extern u8 g_LinkExchanged;    /* 0xBB: exchange done */
extern s32 Link_Connect(s32 timeout);
extern u8 Link_Exchange(u8 n, u8 *buf, u8 tag);

#ifdef NON_MATCHING
/* Exchange the menu choices with the other console over the link cable: send
   tag, mine[0..4] and v, receive the other side's into g_LinkOtherTag,
   theirs and (unless this side leads) v. Returns v. */
s16 MenuLink_Exchange(s32 v, u16 *mine, u16 *theirs, s32 tag) {
    u8 buf[8];
    s32 state = g_LinkState;
    s32 i;

    g_LinkOtherTag = 0;
    g_LinkExchanged = 0;
    if (state == 0 || state == 3) {
        state = Link_Connect(0xFF);
    }
    if ((u32)(state - 1) < 2) {
        buf[0] = tag;
        for (i = 0; i < 5; i++) {
            buf[i + 1] = mine[i];
        }
        buf[6] = v;
        buf[7] = 0xBB;
        g_LinkExchanged = Link_Exchange(8, buf, 0xBB);
        if (g_LinkExchanged == 0xBB) {
            for (i = 0; i < 5; i++) {
                theirs[i] = buf[i + 1];
            }
            if (g_LinkState != 1) {
                v = buf[6];
            }
            g_LinkOtherTag = buf[0];
        } else {
            g_LinkState = -1;
        }
    }
    return v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MenuLink_Exchange);
#endif

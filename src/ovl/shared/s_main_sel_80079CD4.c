/* for: main_sel mode_sel */
extern s32 D_8005AB5C;        /* link state: 1 leads, 2 follows, -1 broken */
extern u8 sd_main_sel_8007CD98;    /* the other side's tag */
extern u8 sd_main_sel_8007CD9C;    /* 0xBB: exchange done */
extern s32 func_8001BDD8(s32 timeout);
extern u8 func_8001BAFC(u8 n, u8 *buf, u8 tag);

#ifdef NON_MATCHING
/* Exchange the menu choices with the other console over the link cable: send
   tag, mine[0..4] and v, receive the other side's into sd_main_sel_8007CD98,
   theirs and (unless this side leads) v. Returns v. */
s16 s_main_sel_80079CD4(s32 v, u16 *mine, u16 *theirs, s32 tag) {
    u8 buf[8];
    s32 state = D_8005AB5C;
    s32 i;

    sd_main_sel_8007CD98 = 0;
    sd_main_sel_8007CD9C = 0;
    if (state == 0 || state == 3) {
        state = func_8001BDD8(0xFF);
    }
    if ((u32)(state - 1) < 2) {
        buf[0] = tag;
        for (i = 0; i < 5; i++) {
            buf[i + 1] = mine[i];
        }
        buf[6] = v;
        buf[7] = 0xBB;
        sd_main_sel_8007CD9C = func_8001BAFC(8, buf, 0xBB);
        if (sd_main_sel_8007CD9C == 0xBB) {
            for (i = 0; i < 5; i++) {
                theirs[i] = buf[i + 1];
            }
            if (D_8005AB5C != 1) {
                v = buf[6];
            }
            sd_main_sel_8007CD98 = buf[0];
        } else {
            D_8005AB5C = -1;
        }
    }
    return v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_80079CD4);
#endif

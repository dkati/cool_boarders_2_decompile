extern s32 g_LinkState;        /* link cable state: 1 leads, 2 follows, 3 not linked, -1 broken */
extern u8 g_LinkOtherTag;
extern u8 g_LinkExchanged;
extern s16 MenuLink_Exchange();
extern void Link_Close();

#ifdef NON_MATCHING
/* Exchange choices over the link cable until the other console is at the same
   place (its tag is 1) or the link is gone; returns the selection */
s16 MenuLink_WaitForOther(s16 sel, u16 *mine, s16 *st) {
    do {
        sel = MenuLink_Exchange(sel, mine, st, 1);
        VSync(0);
    } while ((u32)(g_LinkState - 1) < 2 && g_LinkOtherTag != 1);
    if (g_LinkState < 3) {
        if (g_LinkState <= 0) {
            if (g_LinkState != 0) {
                goto fail;
            }
            goto reset;
        }
        if (g_LinkExchanged != 0xBB) {
            g_LinkState = -1;
            return 0;
        }
    } else if (g_LinkState != 3) {
fail:
        g_LinkState = -1;
    } else {
reset:
        Link_Close();
        st[0] = 3;
        st[2] = 0;
        st[3] = 0;
        st[1] = 0;
        st[4] = 0;
    }
    return sel;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MenuLink_WaitForOther);
#endif

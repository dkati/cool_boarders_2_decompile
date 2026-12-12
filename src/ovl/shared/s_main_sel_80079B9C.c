extern s32 D_8005AB5C;        /* link cable state: 1 leads, 2 follows, 3 not linked, -1 broken */
extern u8 sd_main_sel_8007CD98;
extern u8 sd_main_sel_8007CD9C;
extern s16 s_main_sel_80079CD4();
extern void func_8001BF08();

#ifdef NON_MATCHING
/* Exchange choices over the link cable until the other console is at the same
   place (its tag is 1) or the link is gone; returns the selection */
s16 s_main_sel_80079B9C(s16 sel, s32 a1, s16 *st) {
    do {
        sel = s_main_sel_80079CD4(sel, a1, st, 1);
        VSync(0);
    } while ((u32)(D_8005AB5C - 1) < 2 && sd_main_sel_8007CD98 != 1);
    if (D_8005AB5C < 3) {
        if (D_8005AB5C <= 0) {
            if (D_8005AB5C != 0) {
                goto fail;
            }
            goto reset;
        }
        if (sd_main_sel_8007CD9C != 0xBB) {
            D_8005AB5C = -1;
            return 0;
        }
    } else if (D_8005AB5C != 3) {
fail:
        D_8005AB5C = -1;
    } else {
reset:
        func_8001BF08();
        st[0] = 3;
        st[2] = 0;
        st[3] = 0;
        st[1] = 0;
        st[4] = 0;
    }
    return sel;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_80079B9C);
#endif

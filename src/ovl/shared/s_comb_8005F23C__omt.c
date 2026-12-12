extern void s_comb_8006BB20();
extern void s_comb_8006AB94();
extern s32 sd_omt_80099974; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking sign */
void s_comb_8005F23C(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    s_comb_8006BB20(w, r + 0x7C8, hold);
    if (mode == 3 && sd_omt_80099974 >= 6 && sd_omt_80099974 < 8) {
        s_comb_8006AB94(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F23C);
#endif

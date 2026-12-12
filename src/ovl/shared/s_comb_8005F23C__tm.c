extern void s_comb_8006BB20();
extern void s_comb_8006AB94();
extern void func_8006B3A4();
extern void s_hp_8006A874();
extern s32 D_8009B564; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking sign */
void s_comb_8005F23C(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);

    s_comb_8006BB20(w, r + 0x7C8, hold);
    func_8006B3A4(w, *(s32 *)(r + 0x7F8), r + 0x7F4, hold);
    if (mode != 3) {
        if (*(s32 *)(r + 0x800) >= 0) {
            s_hp_8006A874(w, *(s32 *)(r + 0x800), 0, 0);
        }
        return;
    }
    if (D_8009B564 >= 6 && D_8009B564 < 8) {
        s_comb_8006AB94(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F23C);
#endif

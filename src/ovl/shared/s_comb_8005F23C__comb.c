extern void s_comb_8006BB20();
extern void s_comb_8006AB94();
extern void s_comb_8006BBB4();
extern void s_comb_8006BC04();
extern void s_comb_8006BC40();
extern void s_comb_8006AB40();
extern void s_comb_8006C4AC();
extern s32 sd_comb_8009FF90;
extern u8 *sd_comb_800A5B10[3];
extern s32 sd_omt_80099974; /* replay kind */

#ifdef NON_MATCHING
/* Draw the panels on the screen: those of this mode, and in replays
   (mode 3) the blinking sign */
void s_comb_8005F23C(ShWidget *w, u8 *r, s32 paused, s32 mode) {
    s32 hold = -(paused != mode);
    u8 *r0 = sd_comb_800A5B10[0], *r1 = sd_comb_800A5B10[1];
    s16 a = *(s16 *)(r0 + 0x3C), b = *(s16 *)(r1 + 0x3C);
    s32 t0 = *(s32 *)(r0 + 0x808), t1 = *(s32 *)(r1 + 0x808);

    s_comb_8006BB20(w, r + 0x7C8, hold);
    s_comb_8006BC40(w, r + 0x7F0, hold, &sd_comb_8009FF90);
    s_comb_8006BBB4(w, 1, r + 0x7E0, hold, 0);
    s_comb_8006BC04(w, r + 0x7EC, hold);
    if (mode != 3) {
        if (*(s32 *)(r + 0x808) >= 0) {
            s_comb_8006AB40(w, t1 < t0 ? t1 : t0, 0, 0);
        }
        s_comb_8006C4AC(w, a, b, *(s16 *)(*(u8 **)(r + 0x4920) + 0x5C));
        return;
    }
    if (sd_omt_80099974 >= 6 && sd_omt_80099974 < 8) {
        s_comb_8006AB94(w, hold);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F23C);
#endif

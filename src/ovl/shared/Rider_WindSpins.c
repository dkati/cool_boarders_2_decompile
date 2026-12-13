extern u16 g_ButtonJump;
extern s32 Rider_WindSpin();

#ifdef NON_MATCHING
/* Turn the held direction keys into the rider's wind-up (RIDER_SPIN left/right,
   RIDER_FLIP up/down). Each has two smoothed followers; the stronger one wins.
   With the jump key held on the ground, the second pair starts from 0
   when it would push the first one further. */
void Rider_WindSpins(u8 *r, s32 pad) {
    s32 keys = *(s32 *)(r + RIDER_KEYS);
    s32 *lean = (s32 *)(r + RIDER_FALL_KIND);
    s32 sh = pad * 16;
    s32 l = keys & (g_Buttons[3] << sh);
    s32 rt = keys & (g_Buttons[2] << sh);
    s32 up = keys & (g_Buttons[0] << sh);
    s32 dn = keys & (g_Buttons[1] << sh);
    s32 jump = 0;
    s32 x, y, a, b, c, d;

    if (*(s16 *)(r + RIDER_AIR) == 0) {
        jump = keys & (g_ButtonJump << sh);
    }
    a = Rider_WindSpin(r + 0x774, lean[5], l, rt, jump);
    c = Rider_WindSpin(r + 0x78C, lean[4], up, dn, jump);
    x = lean[5];
    y = lean[4];
    if (jump != 0) {
        x &= (*(s32 *)(r + 0x778) * x) >> 31;
        y &= (*(s32 *)(r + 0x790) * y) >> 31;
    }
    b = Rider_WindSpin(r + 0x780, x, l, rt, jump);
    d = Rider_WindSpin(r + 0x798, y, up, dn, jump);
    lean[5] = (a < 0 ? -a : a) >= (b < 0 ? -b : b) ? a : b;
    lean[4] = (c < 0 ? -c : c) >= (d < 0 ? -d : d) ? c : d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_WindSpins);
#endif

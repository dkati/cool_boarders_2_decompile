/* func_8001827C - memory card check screen. NEAR MATCH (5 instructions longer).
 * The logic and call order are right. The difference: here the address of the
 * `prims` buffer (sp+0xA0) is kept in a saved register (one extra: s5, frame 0x10D8
 * instead of 0x10D0). The original recomputes it at each call. After the switch,
 * the original also uses fresh registers for ot/font/colour (s2/s1/s0), which hints
 * at an inline helper. Tried: a block with fresh local pointers for the two hint
 * lines. Needs func_80012C30 / RgbPair / string externs from src/game.c. */
/* Memory card check screen: show a "checking" message, run the check
   (func_80018808) and show the result (an error with two hint lines for 3 s,
   or the OK message for 2 s); a new button press skips the wait */
void func_8001827C(void) {
    DRAWENV draw;
    DISPENV disp;
    u8 prims[0x1000];
    RECT font;
    RgbPair col;
    u_long ot[1];
    s32 ret;
    s32 wait;
    s32 pad;
    s32 prev;
    void *p;

    font = D_80010250;
    col = D_80010258;
    if (D_80047D10 == 0 || D_80047D14 == 0) {
        return;
    }
    SetDefDrawEnv(&draw, 0, 0, 320, 240);
    draw.dtd = 0;
    draw.r0 = draw.g0 = draw.b0 = 0;
    draw.isbg = 1;
    draw.r0 = draw.g0 = draw.b0 = 0;
    SetDefDispEnv(&disp, 0, 0, 320, 240);
    PutDrawEnv(&draw);
    PutDispEnv(&disp);
    ClearOTag(ot, 1);
    func_80018604(ot, func_80012C30(ot, prims, &font, 0x733E, 0xB0, 0xC0, D_80010260, &col.c[0], 0));
    DrawOTag(ot);
    DrawSync(0);
    SetDispMask(1);
    ret = func_80018808();
    ClearOTag(ot, 1);
    if (ret < 0) {
        switch (ret) {
            case -1:
                p = func_80012C30(ot, prims, &font, 0x733E, 0x64, 0x72, D_80010270, &col.c[4], 0);
                break;
            case -2:
            case -3:
            case -7:
                p = func_80012C30(ot, prims, &font, 0x733E, 0x20, 0x72, D_80010280, &col.c[4], 0);
                break;
            default:
                p = func_80012C30(ot, prims, &font, 0x733E, 0x70, 0x72, D_800102A4, &col.c[4], 0);
                break;
        }
        p = func_80012C30(ot, p, &font, 0x733E, 0x6C, 0x8A, D_800102B4, &col.c[4], 0);
        p = func_80012C30(ot, p, &font, 0x733E, 0x68, 0xA2, D_800102C4, &col.c[4], 0);
        wait = 180;
    } else {
        p = func_80012C30(ot, prims, &font, 0x733E, 0xA0, 0xC0, D_800102D4, &col.c[0], 0);
        wait = 120;
    }
    func_80018604(ot, p);
    DrawOTag(ot);
    DrawSync(0);
    SetDispMask(1);
    pad = -1;
    while (--wait > 0) {
        prev = pad;
        pad = func_8001B320(0, 0);
        if (pad != (prev & pad)) {
            break;
        }
        VSync(0);
    }
}

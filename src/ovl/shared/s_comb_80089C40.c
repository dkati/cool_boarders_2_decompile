extern void *s_comb_80089EB0();
extern void *s_comb_8008A50C();
extern void *s_comb_8008AB98();

/* Three menu items in rows 0x30 apart. The selected one grows in (t goes
   0..20) and slides from its row to the top; the others slide away right */
void *s_comb_80089C40(u_long *ot, void *p, s32 sel, s32 a3, s32 t, s32 a5, s32 x, s32 y) {
    s32 dx, dy, s;

    if (sel != 0) {
        dx = t * 320 * t / 400;
        dy = 0;
        s = 0;
    } else {
        dx = 0;
        dy = 0;
        s = (t << 8) / 20;
    }
    p = s_comb_80089EB0(ot + 1, p, a3, dx + x, dy + y, s, a5, 0);
    if (sel != 1) {
        dx = t * 320 * t / 400;
        dy = 0x30;
        s = 0;
    } else {
        dx = 0;
        dy = (20 - t) * 0x30 / 20;
        s = (t << 8) / 20;
    }
    p = s_comb_8008A50C(ot + 1, p, a3, dx + x, dy + y, s, a5, 0);
    if (sel != 2) {
        dx = t * 320 * t / 400;
        dy = 0x60;
        s = 0;
    } else {
        dx = 0;
        dy = (20 - t) * 0x60 / 20;
        s = (t << 8) / 20;
    }
    return s_comb_8008AB98(ot + 1, p, a3, dx + x, dy + y, s, a5, 0);
}

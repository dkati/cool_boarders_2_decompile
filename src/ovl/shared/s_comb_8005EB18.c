extern s16 sd_comb_8009A4FC;
extern s32 sd_comb_80099ED0;
extern s32 sd_comb_80099ED4;
extern void s_comb_80080D78();

/* Course signs: draw a sign on certain parts of courses 3 and 4 */
void s_comb_8005EB18(ShWidget *w, u8 *rider) {
    s32 n = 0;
    s32 t = -1;
    s32 f = 0;
    s32 k = sd_comb_80099ED0 + 3;
    u8 *pos = rider + 0x2C;
    s32 at = *(s16 *)(rider + 0x3C);

    switch (sd_comb_800A5D5C->unk14) {
    case 3:
        if (at >= 0x63 && at < 0x6F) {
            t = 0;
        } else {
            n = 8;
            if (at < 0x94) {
                break;
            }
            t = 1;
        }
        f = -1;
        n = 8;
        break;
    case 4:
        if (at == 0x53) {
            t = 0;
            f = -1;
            n = 0x30;
        }
        break;
    }
    if (sd_comb_800A5D5C->unk18 == 1 || sd_comb_800A5D5C->unk18 == 2) {
        if (t >= 0) {
            w->unk4 += n * 4;
            s_comb_80080D78(w, t, (f << 16) >> 31, sd_comb_8009A4FC, pos, k,
                            (u8 *)0x1F800000 + sd_comb_80099ED4 * 4);
            w->unk4 -= n * 4;
        }
    }
}

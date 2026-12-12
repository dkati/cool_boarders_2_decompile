/* for: comb free omt sbc1 */
extern s32 sd_comb_800A5D28;
extern S8006A8A8 sd_comb_800A4B50;
extern void s_comb_80077764(u8 *w, s16 x, s32 y, s32 t);
extern void s_comb_80077EE4(ShWidget *w, s32 x, s32 y, s32 ms);
extern void s_comb_80078054(ShWidget *w, s32 x, s32 y, s32 val, s32 mode);
extern void s_comb_80078470(ShWidget *w, s32 x, s32 y, s32 a3, s32 a4, s32 a5);
extern void s_free_80076C9C(ShWidget *w, s32 kind);
extern s32 *sd_bp_8009FA40;   /* best split times */
extern void s_free_80076A04();

#ifdef NON_MATCHING
/* The score panel: at = start and split times, n = splits passed, tr = the
   tricks so far. kind 2 to 4: the value v, the trick total, or the run's
   total so far; 1 and 5: no numbers; -1: nothing; others: time and laps. */
void s_free_8006CB5C(ShWidget *w, s32 *at, s32 n, u8 *tr, s32 tricks, s32 x, s32 y, s32 kind, s32 v) {
    s32 laps = n < 4 ? n : 3;
    s32 sum = 0, row = -0x47, i;

#ifdef OVL_COMB
    if (kind >= 2 && kind <= 4) {
        s_comb_80077764((u8 *)w, x - 0x76, y - 0x54, at[laps] - at[0]);
        for (i = 0; i < 3; i++, row += 9) {
            if (i >= laps && n < 4) {
                s_comb_80095E90((u32 *)(w->unk4 + 0xC), sd_comb_800A5D28, (u8 *)&sd_comb_800A4B50, -0x7C, row, 0);
            } else {
                s_comb_80077EE4(w, -0x7C, row, at[i + 1] - at[i]);
            }
        }
    }
#endif
    switch (kind) {
    case -1:
    case 1:
        break;
    case 5:
        break;
    case 2:
    case 3:
    case 4:
        if (kind == 2) {
            sum = v;
        } else {
            for (i = 0; i < tricks; i++) {
                sum += *(s32 *)(tr + i * 0x34 + 0x14);
            }
            if (kind == 4) {
                sum = s_comb_8005FC1C(sd_comb_800A5D5C->unk14, sum, at[laps] - at[0], v);
            }
        }
        s_comb_80078054(w, x - 0xA0, y - 0x1F, sum, -1);
        s_free_80076A04(w, x - 0x98, y - 0x2C, kind);
        break;
    default:
        s_comb_80077764((u8 *)w, x - 0x76, y - 0x54, at[laps] - at[0]);
        for (i = 0; i < 3; i++, row += 9) {
            if (i >= laps && n < 4) {
                s_comb_80095E90((u32 *)(w->unk4 + 0xC), sd_comb_800A5D28, (u8 *)&sd_comb_800A4B50, -0x7C, row, 0);
            } else {
                s_comb_80077EE4(w, -0x7C, row, at[i + 1] - at[i]);
            }
        }
        for (i = 0; i < tricks; i++) {
            sum += *(s32 *)(tr + i * 0x34 + 0x14);
        }
        s_comb_80078054(w, -0x98, -0x1F, sum, 0);
        s_free_80076A04(w, -0x98, -0x1F, kind);
        break;
    }
#ifndef OVL_COMB
    if (kind != -1) {
        laps = laps - 1 < 0 ? 0 : laps - 1;
        s_comb_80078470(w, 0x4C, -0x53, sd_bp_8009FA40[3], sd_bp_8009FA40[laps], sd_bp_8009FA40[12]);
        s_free_80076C9C(w, n);
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_free_8006CB5C);
#endif

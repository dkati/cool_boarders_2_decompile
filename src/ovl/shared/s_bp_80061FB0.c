/* for: bp hp omt sbc1 */
extern s32 D_80047D58;
extern s32 sd_bp_80097BA8;
extern s32 sd_bp_8009EA3C;
extern s16 *sd_bp_8009FC88;
extern s32 sd_bp_8009E9BC, sd_bp_8009E9C0;
extern s32 sd_comb_800A5EF8;
extern s32 sd_comb_800A5AE8;
extern s32 sd_comb_8009A4FC;
extern s32 s_bp_8006268C(u8 *f, s16 *pl);
extern s32 s_bp_8005B4A4(void);
extern s32 s_bp_800744DC(void);
extern void s_bp_800623D4();
extern void s_bp_8005B720(void);
extern void s_bp_80062D38(void);
extern void s_bp_80074524(void);
extern void s_bp_80063080();
extern void s_bp_80073F74();
extern s32 s_bp_8005BCE0();
extern void s_comb_800657DC();
extern void s_comb_80060940();
#include "ovl/shared/race_calls.inc"

#ifdef NON_MATCHING
/* Run one course. n: 0 = the player races, < 0 = demo number -n, 2 = ending
   pictures, other > 0 = a replay. Returns what to do next (0..5).
   state: 2..5 = the player races, 6 and 7 = watch the race again, 8 = demo,
   9 = ending pictures; 1 and 10..13 = leave. */
s32 s_bp_80061FB0(u8 *f, s32 n) {
    s32 state = 0, time = 440, ok, first, half, i;
    u16 saved;
    u8 *r;

    SetDispMask(1);
    if (n < 0) {
        sd_bp_8009EA3C = (&D_80047D58)[-n];
    }
    sd_bp_8009FC88[0] = 0;
    sd_bp_8009FC88[1] = 0;
    sd_bp_80097BA8 = ((s16 *)sd_comb_800A5D5C)[0x12] != 0;
    sd_comb_8009A4FC = ((s16 *)sd_comb_800A5D5C)[0x13] != 0 ? -1 : 0;
    ok = s_bp_8006268C(f, (s16 *)sd_comb_800A5D5C);
    ok &= s_bp_8005B4A4();
    ok &= s_bp_800744DC();
    ok &= s_comb_80076EF8();
    s_comb_800808C8();
    s_comb_800657DC();
    s_bp_80073F74();
    s_comb_80076864();
    if ((s16)ok != 0) {
        s_bp_80063080(sd_bp_8009E9BC, sd_comb_800A5AE8, *(u16 *)(sd_bp_8009E9C0 + 4));
        state = n == 0 ? 4 : n < 0 ? 8 : n == 2 ? 9 : 7;
    }
    first = state;
    while (state >= 2 && state < 10) {
        ShRace *race = sd_comb_800A5D5C;

        half = race->unk14 == 1 || race->unk14 == 6 || race->unk14 == 0xF ? -1 : 0;
        s_bp_800623D4(race, state, 0, half);
        s_comb_80095448(sd_comb_800A5EF8, 400);
        s_comb_80079BB8(300);
        if (state < 6) {
            state = s_bp_8005BCE0(2, 0);
        }
        if (state >= 6 && state < 10) {
            /* nobody plays */
            if (state == 9) {
                half = -1;
            }
            s_bp_800623D4(sd_comb_800A5D5C, state, -1, half);
            r = (u8 *)sd_comb_800A5B10[0];
            saved = sd_comb_800A5D5C->pad16;
            if (state == 8) {
                time = 1800;
                s_comb_80060940(r, (rand() & 1) == 0 ? 5 : 0);
            } else {
                time = *(s16 *)(r + RO(0xCD4));
                if (state != 9) {
                    sd_comb_800A5D5C->pad16 = 0x10;
                }
            }
            for (i = 0; i < 1; i++) {
                *(s32 *)((u8 *)sd_comb_800A5B10[i] + RO(0xCBC)) = 0;
            }
            r[RO(0x491E)] = -1;
            state = s_bp_8005BCE0(state, time);
            if (first == 7) {
                state = 1;
            } else if (first == 8 || first == 9) {
                /* seen to the end? */
                state = *(s32 *)((u8 *)sd_comb_800A5B10[0] + RO(0xCBC)) < time ? 13 : 0;
            }
            sd_comb_800A5D5C->pad16 = saved;
        }
        s_comb_8007A0DC();
    }
    VSync(0);
    SpuSetKey(0, 0x7F80FF);
    s_bp_8005B720();
    s_bp_80062D38();
    s_comb_80076F58();
    s_bp_80074524();
    switch (state) {
    case 1:
        return 2;
    case 10:
        return 3;
    case 11:
        return 4;
    case 12:
        return 5;
    case 13:
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80061FB0);
#endif

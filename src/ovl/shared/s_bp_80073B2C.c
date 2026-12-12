/* for: bp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s32 v[10];
} S80073B2C_H; /* 0x28, every 0x58 from +0x28 */
extern void s_comb_80060940();
extern void s_bp_80061E1C();
extern void s_bp_80073CE4();
extern void s_comb_8007A218();
extern void s_comb_80069D40();

#ifdef OVL_BP
#define START_SOUND 0xF
#else
#define START_SOUND BY_RIDER(0, -1, 6, 0)
#endif

#ifdef NON_MATCHING
/* One frame of the rider in the start gate (k: the gate entry, -1 none) */
void s_bp_80073B2C(void *p, s32 pad, s32 k) {
    u8 snd = *((u8 *)p + RO(0x491F));
    s8 quiet = *((u8 *)p + RO(0x491E));
    u8 *e;
    s32 t;
    s32 i;

    if (k >= 0 && *(s16 *)(e = (u8 *)sd_comb_800A4CB0 + k * 12) >= 0) {
        s_comb_80060940(p, pad);
        H(0x1D8) = 0;
        H(0x1DC) = 0;
        s_comb_800966A8((SVECTOR *)((u8 *)p + 0x1D8));
        if (((s8 *)((u8 *)sd_comb_800A4CB0 + k * 12))[5] != 0) {
            s_bp_80061E1C(p, 0);
            s_bp_80061E1C(p, 0);
            s_bp_80061E1C(p, 0);
            s_bp_80061E1C(p, 0);
        }
        if (quiet == 0 && snd != 0) {
            s_comb_80069D40(START_SOUND);
        }
    } else {
        s_bp_80073CE4(p, pad);
    }
    W(RO(0x48B8)) = 0;
    if (quiet <= 0) {
        *((u8 *)p + 0x7AC) = 0;
    }
    s_comb_8007A218(W(RO(0x4914)), 0, 0, 0, 1);
    t = W(RO(0xCBC));
    if (t < 7500) {
        W(RO(0xCBC)) = t + 1;
        H(RO(0xE20) + t * 2) = W(0x28);
    }
    for (i = 2; i != 0; i--) {
        *(S80073B2C_H *)((u8 *)p + 0x28 + i * 0x58) = *(S80073B2C_H *)((u8 *)p + 0x28 + (i - 1) * 0x58);
    }
}
#undef H
#undef W
#undef START_SOUND
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80073B2C);
#endif

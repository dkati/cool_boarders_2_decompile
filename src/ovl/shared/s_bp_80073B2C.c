#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s32 v[10];
} S80073B2C_H; /* 0x28, every 0x58 from +0x28 */
extern void s_comb_80060940();
extern void s_bp_80061E1C();
extern void s_bp_80073CE4();
extern void s_comb_8007A218();
#ifdef OVL_BP
extern void func_80068B10(); /* bp: an empty sound-effect stub */
#define S80073B2C_SFX func_80068B10
#else
extern void s_comb_80069D40();
#define S80073B2C_SFX s_comb_80069D40
#endif

#ifdef NON_MATCHING
/* One frame of the rider in the start gate (k: the gate entry, -1 none) */
void s_bp_80073B2C(void *p, s32 pad, s32 k) {
    u8 snd = *((u8 *)p + 0x4917);
    s8 quiet = *((u8 *)p + 0x4916);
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
            S80073B2C_SFX(0xF);
        }
    } else {
        s_bp_80073CE4(p, pad);
    }
    W(0x48B0) = 0;
    if (quiet <= 0) {
        *((u8 *)p + 0x7AC) = 0;
    }
    s_comb_8007A218(W(0x490C), 0, 0, 0, 1);
    t = W(0xCB4);
    if (t < 7500) {
        W(0xCB4) = t + 1;
        H(0xE18 + t * 2) = W(0x28);
    }
    for (i = 2; i != 0; i--) {
        *(S80073B2C_H *)((u8 *)p + 0x28 + i * 0x58) = *(S80073B2C_H *)((u8 *)p + 0x28 + (i - 1) * 0x58);
    }
}
#undef H
#undef W
#undef S80073B2C_SFX
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80073B2C);
#endif

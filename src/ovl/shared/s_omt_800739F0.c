/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s16 unk0, unk2;
    u8 pad4[0x1A0];
    s32 unk1A4;
} S800739F0_S;
typedef struct {
    s32 v[4];
} S800739F0_V;
extern void s_comb_80060940();
extern void s_omt_80068C64();
extern void s_comb_80069D84();
#ifdef OVL_BP
#define FALL_SOUND(ch) s_comb_80069D84(0x1C, ch)
#elif defined(OVL_HP)
#define FALL_SOUND(ch) s_comb_80069D84(-9, ch)
#elif defined(OVL_SBC2)
#define FALL_SOUND(ch) s_omt_80068C64(0x26, ch)
#else
#define FALL_SOUND(ch) s_omt_80068C64(-7, ch)
#endif

#ifdef NON_MATCHING
/* The rider falls: remember where (v) and when (t) */
void s_omt_800739F0(void *p, s32 t, S800739F0_V *v) {
    S800739F0_S *s = *(S800739F0_S **)((u8 *)p + 0x6D8);
    u8 snd = *((u8 *)p + RO(0x491F));
    s8 quiet = *((s8 *)p + RO(0x491E));
    u8 ch = (*(u8 **)((u8 *)p + RO(0x4920)))[3];

    if (s->unk0 != 3) {
        if (s->unk2 == 1 || s->unk2 == 5) {
            s->unk0 = 3;
        } else {
            s_comb_80060940(p, 3);
            s->unk1A4 = H(0x3C);
        }
        W(RO(0x48D4)) = H(0x3C);
        *(S800739F0_V *)((u8 *)p + RO(0x48C4)) = *v;
        W(RO(0x48E8)) >>= 1;
        H(RO(0xCB0)) = 0;
        W(RO(0x48BC)) = t;
        H(0x7C2) = 0;
        W(RO(0x48F0)) >>= 1;
        if (H(RO(0x4918)) != 0) {
            H(RO(0xCD6))++;
        }
        if (quiet == 0 && snd != 0) {
            FALL_SOUND(ch);
        }
    }
}
#undef H
#undef W
#undef FALL_SOUND
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_800739F0);
#endif

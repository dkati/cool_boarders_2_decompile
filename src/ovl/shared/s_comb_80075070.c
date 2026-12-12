/* for: comb free vs */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s16 unk0, unk2;
    u8 pad4[0x1A0];
    s32 unk1A4;
} S80075070_S;
typedef struct {
    s32 v[4];
} S80075070_V;
extern void s_comb_80060940();
extern void s_comb_80069D84();

#ifdef OVL_VS
#define FALL_SOUND 0xE
#else
#define FALL_SOUND 0x1C
#endif

#ifdef NON_MATCHING
/* The rider falls: remember where (v) and when (t) */
void s_comb_80075070(void *p, s32 t, S80075070_V *v) {
    S80075070_S *s = *(S80075070_S **)((u8 *)p + 0x6D8);
    u8 snd = *((u8 *)p + 0x491F - 0);
    s8 quiet = *((s8 *)p + 0x491E - 0);
    u8 ch = (*(u8 **)((u8 *)p + 0x4920 - 0))[3];

    if (s->unk0 != 3) {
        if (s->unk2 == 1 || s->unk2 == 5) {
            s->unk0 = 3;
        } else {
            s_comb_80060940(p, 3);
            s->unk1A4 = H(0x3C);
        }
        W(0x48D4 - 0) = H(0x3C);
        *(S80075070_V *)((u8 *)p + 0x48C4 - 0) = *v;
        W(0x48E8 - 0) >>= 1;
        H(0xCB0 - 0) = 0;
        W(0x48BC - 0) = t;
        H(0x7C2) = 0;
        W(0x48F0 - 0) >>= 1;
        if (H(0x4918 - 0) != 0) {
            H(0xCD6 - 0)++;
        }
        if (quiet == 0 && snd != 0) {
            s_comb_80069D84(FALL_SOUND, ch);
        }
    }
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80075070);
#endif
#undef FALL_SOUND

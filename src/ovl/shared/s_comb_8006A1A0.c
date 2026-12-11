typedef struct {
    u8 unk0, unk1, unk2, unk3;
    u8 unk4[2];
    u8 unk6, unk7, unk8;
    u8 pad9;
    s16 unkA, unkC, unkE;
    u8 pad10[0xC];
    s16 unk1C, unk1E, unk20, unk22, unk24, unk26;
} S8006A1A0;

#ifdef NON_MATCHING
void s_comb_8006A1A0(S8006A1A0 *s) {
    s->unkE = 0;
    s->unkA /= 3;
    s->unkC /= 3;
    s->unk4[s->unk4[1] != 0] = 0;
    s->unk3 = 0;
    s->unk6 = 0;
    s->unk7 = 0;
    s->unk1 = 0;
    s->unk8 = 0;
    s->unk2 = 0;
    s->unk20 = 0;
    s->unk22 = 0;
    s->unk1C = -1;
    s->unk1E = -1;
    s->unk26 = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006A1A0);
#endif

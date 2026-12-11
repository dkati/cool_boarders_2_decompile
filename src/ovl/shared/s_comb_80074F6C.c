typedef struct {
    u8 unk0, unk1, unk2, unk3, unk4, unk5, unk6, unk7, unk8;
    u8 pad9;
    s16 unkA, unkC, unkE, unk10;
    s16 pad12;
    s32 unk14, unk18;
    s16 unk1C, unk1E, unk20, unk22, unk24, unk26;
    s32 unk28, unk2C;
    s16 unk30;
} S80074F6C;

void s_comb_80074F6C(S80074F6C *s) {
    s->unk4 = 0;
    s->unk5 = 0;
    s->unk3 = 0;
    s->unk6 = 0;
    s->unk2 = 0;
    s->unk7 = 0;
    s->unk8 = 0;
    s->unkA = 0;
    s->unkC = 0;
    s->unkE = 0;
    s->unk10 = 0;
    s->unk14 = 0;
    s->unk18 = 0;
    s->unk1C = -1;
    s->unk1E = -1;
    s->unk20 = 0;
    s->unk22 = 0;
    s->unk30 = 0;
    s->unk24 = 0;
    s->unk26 = -1;
    s->unk28 = 0;
    s->unk2C = 0;
    s->unk1 = 0;
}

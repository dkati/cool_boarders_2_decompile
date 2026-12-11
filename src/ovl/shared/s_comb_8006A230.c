typedef struct {
    u8 unk0, unk1, unk2, unk3, unk4, unk5, unk6;
    u8 pad7[3];
    s16 unkA, unkC, unkE;
    u16 unk10;
} S8006A230;

s32 s_comb_8006A230(S8006A230 *s) {
    return s->unk0 + s->unk1 + s->unk2 + s->unk4 + s->unk5 + s->unk3 + s->unk6 +
           s->unkA + s->unkC + s->unkE + s->unk10;
}

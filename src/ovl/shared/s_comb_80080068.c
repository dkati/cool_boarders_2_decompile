typedef struct {
    s32 unk0;
    void *unk4;
    void *unk8;
    void *unkC;
} S80080068;
extern void s_comb_800800B8();
extern void s_comb_80080770();
extern void s_comb_800807B4();

void s_comb_80080068(S80080068 *m) {
    void *b = m->unk8;
    void *c = m->unkC;

    s_comb_800800B8(m->unk4);
    s_comb_80080770(b);
    s_comb_800807B4(c);
}

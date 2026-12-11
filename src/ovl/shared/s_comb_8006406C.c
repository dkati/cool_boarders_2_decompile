typedef struct {
    s32 shift;
    s32 base;
    s32 unk8;
    s32 unkC;
    s32 last;
} S8006406C;

/* Set up a table of 1 << shift words at base: last = its last word */
void s_comb_8006406C(S8006406C *t, s32 base, s32 shift) {
    t->base = base;
    t->shift = shift;
    t->last = base + (4 << shift) - 4;
    t->unk8 = 0;
    t->unkC = 0;
}

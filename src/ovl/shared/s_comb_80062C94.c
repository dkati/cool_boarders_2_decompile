typedef struct {
    u8 pad0[0xc38];
    s32 *unkC38;
    u8 padC3C[0x3ca0];
    s32 unk48DC;
} S80062C94;
extern s32 sd_comb_80098204;
extern s32 sd_comb_80098208;

void s_comb_80062C94(S80062C94 *p, s32 alt) {
    s32 v;

    if (alt != 0) {
        v = -sd_comb_80098208;
    } else {
        v = -sd_comb_80098204;
    }
    v *= *p->unkC38 >> 6;
    p->unk48DC += v / 64;
}

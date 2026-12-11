typedef struct {
    s16 x, y, z;
    s16 pad6;
    s32 unk8;
} S80079BB8; /* 0xC */
extern s32 sd_comb_800A5AF0;
extern void *sd_comb_800A5D08;

/* Allocate n points at random positions */
void s_comb_80079BB8(s32 n) {
    s32 i;

    sd_comb_800A5AF0 = n;
    sd_comb_800A5D08 = func_8001F1A0(n * 0xC);
    for (i = 0; i < n; i++) {
        ((S80079BB8 *)sd_comb_800A5D08)[i].x = rand() * 2;
        ((S80079BB8 *)sd_comb_800A5D08)[i].y = rand() * 2;
        ((S80079BB8 *)sd_comb_800A5D08)[i].z = rand() * 2;
        ((S80079BB8 *)sd_comb_800A5D08)[i].unk8 = 0x7FFF7FFF;
    }
}

typedef struct {
    s32 unk0, unk4, unk8;
    s16 unkC, unkE, unk10;
    s16 pad12;
    s32 unk14;
} S800607B4_E; /* 0x18 */
typedef struct S800607B4 {
    u8 pad0[0x84];
    s16 unk84;
    s16 pad86;
    s32 unk88[16];
    s32 unkC8[16];
    s16 unk108[4];
    s16 *unk110;
    s16 unk114;
    s16 pad116;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    S800607B4_E e[4]; /* 0x12C */
    s32 unk18C;
    s32 unk190, unk194, unk198, unk19C, unk1A0;
} S800607B4;
extern long sd_comb_800A5D60, sd_comb_800A5D68;

void s_comb_800607B4(S800607B4 *c, s16 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 i;

    for (i = 0; i < 16; i++) {
        c->unk88[i] = 0;
        c->unkC8[i] = 0;
    }
    c->unk110 = c->unk108;
    for (i = 3; i >= 0; i--) {
        c->unk108[i] = 0;
    }
    c->unk114 = a1;
    c->unk118 = a2;
    c->e[0].unk0 = a3;
    c->e[0].unk4 = a4;
    c->e[0].unk8 = a5;
    c->e[0].unkC = 0;
    c->e[0].unkE = 0;
    c->e[0].unk10 = 0;
    c->e[0].unk14 = 1;
    c->unk11C = -c->unk84;
    for (i = 1; i < 4; i++) {
        c->e[i] = c->e[0];
    }
    c->unk18C = -1;
    c->unk120 = -10;
    c->unk124 = 0;
    c->unk128 = 0;
    c->unk190 = 0;
    c->unk194 = 0;
    c->unk198 = 0;
    c->unk19C = 0;
    c->unk1A0 = 0;
    ReadGeomOffset(&sd_comb_800A5D60, &sd_comb_800A5D68);
}

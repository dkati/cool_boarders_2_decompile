typedef struct {
    s32 v[3];
    u8 padC[0xC];
} S80060BD8_E;
typedef struct {
    u8 pad0[0x12C];
    S80060BD8_E hist[4]; /* 0x12C */
    s32 unk18C;          /* index of the newest entry */
} S80060BD8_A;

/* Add a point to a 4-entry ring buffer */
void s_comb_80060BD8(S80060BD8_A *a, s32 *v) {
    s32 i;

    i = a->unk18C + 1;
    i = (i < 4) ? i : 0;
    a->unk18C = i;
    a->hist[i].v[0] = v[0];
    a->hist[i].v[1] = v[1];
    a->hist[i].v[2] = v[2];
}

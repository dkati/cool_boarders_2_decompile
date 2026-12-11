typedef struct {
    s32 unk0, unk4, unk8, unkC;
    s32 unk10;
    s16 idx, unk16;
    s32 unk18;
    u8 pad1C[0x30];
    s32 unk4C, unk50, unk54;
} S8006FAAC_Q;
typedef struct {
    s32 unk0, unk4, unk8;
    u16 unkC, unkE, unk10;
} S8006FAAC_T; /* 0x38 */
typedef struct {
    S8006FAAC_T *tri;
    s32 unk4, unk8, unkC;
    u8 pad10[4];
    u16 unk14, unk16, unk18;
    u8 pad1A[0x22];
    s16 unk3C;
    s16 pad3E;
    u8 pad40[0x44];
    s32 pos[4];        /* 0x84 */
    s16 unk94;
} S8006FAAC;
extern s32 sd_comb_800A5AE8;
extern void s_comb_8006FB98();

#ifdef NON_MATCHING
/* Find what lies under the object. -1 if found, else 0. */
s32 s_comb_8006FAAC(S8006FAAC *o) {
    S8006FAAC_Q q;
    s32 r;

    q.unk8 = 0x800;
    q.idx = -1;
    q.unk0 = 0;
    q.unk4 = 0;
    q.unkC = 0;
    q.unk16 = 2;
    q.unk4C = 0;
    q.unk18 = 0;
    q.unk54 = 0;
    q.unk50 = 0;
    s_comb_8006FB98(o->pos, o->unk94, &q, 0);
    if (q.idx >= 0) {
        o->unk3C = q.idx;
        o->tri = (S8006FAAC_T *)(sd_comb_800A5AE8 + q.idx * 0x38);
        o->unk14 = o->tri->unkC;
        o->unk16 = o->tri->unkE;
        o->unk18 = o->tri->unk10;
        o->unk4 = o->tri->unk0;
        o->unk8 = o->tri->unk4;
        o->unkC = o->tri->unk8;
        r = -1;
    } else {
        r = 0;
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006FAAC);
#endif

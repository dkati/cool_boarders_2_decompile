typedef struct {
    s32 unk0, unk4, unk8, unkC;
    s32 unk10;
    s16 idx, unk16;
    s32 unk18;
    u8 pad1C[0x30];
    s32 unk4C, unk50, unk54;
} S80069ACC_Q; /* 0x58, ground query */
typedef struct {
    s32 unk0, unk4, unk8;
    u16 unkC, unkE, unk10;
} S80069ACC_T; /* 0x38, ground triangle */
typedef struct {
    S80069ACC_T *tri;
    s32 unk4, unk8, unkC;
    u8 pad10[4];
    u16 unk14, unk16, unk18;
    u8 pad1A[0xE];
    S80069ACC_Q q; /* 0x28 */
} S80069ACC;
extern s32 sd_comb_800A5AE8;
extern s32 s_comb_8006FB98();

#ifdef NON_MATCHING
/* Put the object on the ground near triangle idx, moved by (dx, dy, dz).
   -1 if ground was found, else 0. */
s32 s_comb_80069ACC(S80069ACC *o, s32 idx, s32 dx, s32 dy, s32 dz) {
    S80069ACC_T *t = (S80069ACC_T *)(sd_comb_800A5AE8 + idx * 0x38);
    S80069ACC_Q q;
    VECTOR v;
    VECTOR p;
    s32 r = 0;
    s32 res;

    memset(&v, 0, sizeof(v));
    v.vx = t->unk0 + (s16)dx;
    v.vy = t->unk4 + (s16)dy;
    v.vz = t->unk8 + (s16)dz;
    p = v;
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
    res = s_comb_8006FB98(&p, idx, &q, 0);
    if (q.idx >= 0) {
        o->q = q;
        o->q.idx = o->q.idx;
        o->tri = (S80069ACC_T *)(sd_comb_800A5AE8 + o->q.idx * 0x38);
        o->unk14 = o->tri->unkC;
        o->unk16 = o->tri->unkE;
        o->unk18 = o->tri->unk10;
        o->unk4 = o->tri->unk0;
        o->unk8 = o->tri->unk4;
        r = -1;
        o->unkC = o->tri->unk8;
        o->q.unk8 = res;
        o->q.unk16 = 0;
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80069ACC);
#endif

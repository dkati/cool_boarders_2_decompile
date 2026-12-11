typedef struct {
    s32 x, y, z, w;
} S8006FB98_V;
typedef struct {
    u8 pad0[0x14];
    s16 idx;
} S8006FB98_Q;
typedef struct {
    u8 pad0[0xC];
    s16 nb[3];
} S8006FB98_T;
extern s32 sd_comb_800A5AE8;
extern s32 s_comb_8006E230();

#ifdef NON_MATCHING
/* Look for the ground under pos in triangle idx, then in its neighbours */
s32 s_comb_8006FB98(void *pos, s32 idx, void *qv, s32 a3) {
    S8006FB98_Q *q = qv;
    S8006FB98_V v = *(S8006FB98_V *)pos;
    S8006FB98_T *t = (S8006FB98_T *)(sd_comb_800A5AE8 + idx * 0x38);
    s32 r = s_comb_8006E230(&v, idx, q, a3);
    s32 i;

    if (q->idx < 0) {
        for (i = 0; i < 3; i++) {
            if (t->nb[2 - i] >= 0) {
                r = s_comb_8006E230(&v, t->nb[2 - i], q, a3);
                if (q->idx >= 0) {
                    break;
                }
            }
        }
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006FB98);
#endif

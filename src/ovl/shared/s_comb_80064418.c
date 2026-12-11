typedef struct {
    s32 v[16][3];
} S80064418_T;
typedef struct {
    s32 w[0x58 / 4];
} S80064418_S;
typedef struct {
    u8 pad0[0x28];
    S80064418_S a; /* 0x28 */
    S80064418_S b; /* 0x80 */
} S80064418;
extern S80064418_T sd_comb_80098374;
extern S80064418_T sd_comb_80098434;
extern void s_comb_80069ACC();

#ifdef NON_MATCHING
void s_comb_80064418(S80064418 *o, s32 i, s32 dir) {
    S80064418_T a = sd_comb_80098374;
    S80064418_T b = sd_comb_80098434;
    s32 k;
    s32 v;

    if (dir != 0) {
        k = (dir != -1) * 2;
    } else {
        k = 1;
    }
    v = a.v[i][k];
    if (sd_comb_8009A4FC == -1) {
        v = -v;
    }
    s_comb_80069ACC(o, 1, (s16)v, 0, (s16)b.v[i][k]);
    o->b = o->a;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80064418);
#endif

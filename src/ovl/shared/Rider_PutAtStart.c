typedef struct {
    s32 w[0x58 / 4];
} S80064418_S;
typedef struct {
    u8 pad0[0x28];
    S80064418_S a; /* 0x28 */
    S80064418_S b; /* 0x80 */
} S80064418;
extern s32 Rider_PutOnGround();

#ifdef NON_MATCHING
void Rider_PutAtStart(S80064418 *o, s32 i, s32 dir) {
    S80064418_T a = g_StartX;
    S80064418_T b = g_StartZ;
    s32 k;
    s32 v;

    if (dir != 0) {
        k = (dir != -1) * 2;
    } else {
        k = 1;
    }
    v = a.v[i][k];
    if (g_Mirrored == -1) {
        v = -v;
    }
    Rider_PutOnGround(o, 1, (s16)v, 0, (s16)b.v[i][k]);
    o->b = o->a;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutAtStart);
#endif

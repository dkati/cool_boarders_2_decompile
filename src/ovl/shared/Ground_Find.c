/* for: bp comb free hp omt sbc1 sbc2 tm vs */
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
extern s32 g_CoursePieces;
extern s32 Ground_Height();
#ifdef OVL_TM
typedef struct {
    s32 tri;
    u8 pad4[0x4F0];
} S8006FB98_M; /* 0x4F4 */
extern S8006FB98_M g_ParkModels[]; /* course models */
extern s16 g_ParkPart;           /* part of the course the rider is in */
extern s16 g_ParkPartModel[];         /* which course model each part uses */
extern void Walls_Set();
#endif

#ifdef NON_MATCHING
/* Look for the ground under pos in triangle idx, then in its neighbours */
s32 Ground_Find(void *pos, s32 idx, void *qv, s32 a3) {
    S8006FB98_Q *q = qv;
    S8006FB98_V v = *(S8006FB98_V *)pos;
    S8006FB98_T *t = (S8006FB98_T *)(g_CoursePieces + idx * 0x38);
    s32 r = Ground_Height(&v, idx, q, a3);
    s32 i;

    if (q->idx < 0) {
        for (i = 0; i < 3; i++) {
            if (t->nb[2 - i] >= 0) {
                r = Ground_Height(&v, t->nb[2 - i], q, a3);
                if (q->idx >= 0) {
                    break;
                }
            }
        }
    }
#ifdef OVL_TM
    /* not found from the last triangle: try the start of the next part of
       the course, then put the course of this part back */
    if (q->idx < 0 && idx == 7) {
        Walls_Set(g_ParkModels[g_ParkPartModel[g_ParkPart + 1]].tri, NULL);
        r = Ground_Height(&v, 0, q, a3);
        Walls_Set(g_ParkModels[g_ParkPartModel[g_ParkPart]].tri, NULL);
    }
#endif
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_Find);
#endif

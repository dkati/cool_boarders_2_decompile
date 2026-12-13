/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#ifdef OVL_TM
extern s16 g_ParkPart;           /* part of the course the rider is in */
extern s16 g_ParkPartModel[];         /* which course model each part uses */
extern void Walls_Set();
#endif

#ifdef NON_MATCHING
/* Look for the ground under pos in triangle idx, then in its neighbours */
s32 Ground_Find(void *pos, s32 idx, RiderStep *q, s32 a3) {
    VECTOR v = *(VECTOR *)pos;
    CoursePiece *t = &g_CoursePieces[idx];
    s32 r = Ground_Height(&v, idx, q, a3);
    s32 i;

    if (q->piece < 0) {
        for (i = 0; i < 3; i++) {
            if (t->next[2 - i] >= 0) {
                r = Ground_Height(&v, t->next[2 - i], q, a3);
                if (q->piece >= 0) {
                    break;
                }
            }
        }
    }
#ifdef OVL_TM
    /* not found from the last triangle: try the start of the next part of
       the course, then put the course of this part back */
    if (q->piece < 0 && idx == 7) {
        Walls_Set(g_ParkCourses[g_ParkPartModel[g_ParkPart + 1]].head, NULL);
        r = Ground_Height(&v, 0, q, a3);
        Walls_Set(g_ParkCourses[g_ParkPartModel[g_ParkPart]].head, NULL);
    }
#endif
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_Find);
#endif

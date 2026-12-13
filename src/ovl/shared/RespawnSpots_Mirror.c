#ifdef NON_MATCHING
/* Negate angle and x of every point in all 10 sets */
void RespawnSpots_Mirror(void) {
    ShPoint *p;
    s32 i;

    for (i = 0; i < 10; i++) {
        for (p = g_AllRespawnSpots[i].p; p->piece >= 0; p++) {
            p->angle = -p->angle;
            p->x = -p->x;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RespawnSpots_Mirror);
#endif

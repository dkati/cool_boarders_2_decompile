#ifdef NON_MATCHING
/* Negate unk6 and unk8 of every point in all 10 sets */
void RespawnSpots_Mirror(void) {
    ShPoint *p;
    s32 i;

    for (i = 0; i < 10; i++) {
        for (p = g_AllRespawnSpots[i].p; p->unk0 >= 0; p++) {
            p->unk6 = -p->unk6;
            p->unk8 = -p->unk8;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RespawnSpots_Mirror);
#endif

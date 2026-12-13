/* for: comb free sbc2 */
extern s32 Rider_DrawSpeed();

#ifdef NON_MATCHING
void Race_MeasureSpeeds(s32 mode, s32 a1) {
    Rider *p;
    s32 v;
    s32 i;
    s32 z = 0;
    DrawTable **ot = g_DrawTable;

    for (i = 0; i < RIDERS; i++) {
        p = g_Riders[i];
        v = 0;
        if (i == 0 && mode == 2) {
            v = a1 & -(p->camera->view != 3);
        }
        p->moved = Rider_DrawSpeed(*ot, p, v, z, z);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_MeasureSpeeds);
#endif

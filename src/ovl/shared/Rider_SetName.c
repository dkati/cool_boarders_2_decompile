/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#if OVL_RIDER == 0
#define RUN_AGAIN RunRecord_Save
#else
#define RUN_AGAIN RunRecord_Save2
#endif
extern Rider *g_Riders[RIDERS];
extern s32 RUN_AGAIN();

#ifdef NON_MATCHING
/* Give the player's rider its name / id (4 letters) and start it again */
void Rider_SetName(u8 *id) {
    Rider *r = g_Riders[0];
    s32 i;

    for (i = 0; i < 4; i++) {
        ((u8 *)&r->record)[i] = id[i];
    }
    RUN_AGAIN(r);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SetName);
#endif
#undef RUN_AGAIN

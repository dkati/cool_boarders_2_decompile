/* for: bp hp omt sbc1 sbc2 tm */
extern ShBlock3BF4 *g_GhostRun2;

/* Save the run record at RIDER_RECORD of the rider */
s32 RunRecord_Save2(void *p) {
    *g_GhostRun2 = *(ShBlock3BF4 *)((u8 *)p + RIDER_RECORD);
    return sizeof(ShBlock3BF4);
}

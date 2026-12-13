/* for: bp hp omt sbc1 sbc2 tm */
extern ShBlock3BF4 *g_GhostRun2;

/* Restore the run record at RIDER_RECORD of the rider */
s32 RunRecord_Load2(void *p) {
    *(ShBlock3BF4 *)((u8 *)p + RIDER_RECORD) = *g_GhostRun2;
    return sizeof(ShBlock3BF4);
}

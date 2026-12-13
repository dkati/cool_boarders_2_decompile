/* for: bp hp omt sbc1 sbc2 tm */
extern RunRecord *g_GhostRun2;

/* Restore the run record at RIDER_RECORD of the rider */
s32 RunRecord_Load2(Rider *p) {
    p->record = *g_GhostRun2;
    return sizeof(RunRecord);
}

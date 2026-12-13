/* for: bp hp omt sbc1 sbc2 tm */
extern RunRecord *g_GhostRun2;

/* Save the run record at RIDER_RECORD of the rider */
s32 RunRecord_Save2(Rider *p) {
    *g_GhostRun2 = p->record;
    return sizeof(RunRecord);
}

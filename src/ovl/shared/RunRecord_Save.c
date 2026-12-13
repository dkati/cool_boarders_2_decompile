extern RunRecord *g_GhostRun;

/* Save the 0x3BF4-byte block at 0xcc4 of the rider */
s32 RunRecord_Save(Rider *p) {
    *g_GhostRun = p->record;
    return sizeof(RunRecord);
}

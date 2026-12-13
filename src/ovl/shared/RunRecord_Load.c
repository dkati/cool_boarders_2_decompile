extern RunRecord *g_GhostRun;

/* Restore the 0x3BF4-byte block at 0xcc4 of the rider */
s32 RunRecord_Load(Rider *p) {
    p->record = *g_GhostRun;
    return sizeof(RunRecord);
}

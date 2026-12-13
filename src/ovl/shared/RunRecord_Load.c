extern ShBlock3BF4 *g_GhostRun;

/* Restore the 0x3BF4-byte block at 0xcc4 of the rider */
s32 RunRecord_Load(void *p) {
    *(ShBlock3BF4 *)((u8 *)p + 0xcc4) = *g_GhostRun;
    return sizeof(ShBlock3BF4);
}

extern ShBlock3BF4 *g_GhostRun;

/* Save the 0x3BF4-byte block at 0xcc4 of the rider */
s32 RunRecord_Save(void *p) {
    *g_GhostRun = *(ShBlock3BF4 *)((u8 *)p + 0xcc4);
    return sizeof(ShBlock3BF4);
}

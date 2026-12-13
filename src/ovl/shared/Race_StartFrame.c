extern void GsSetWorkBase();
extern u8 *g_PacketBuffers[2];

/* Start a frame: packet area of the active buffer, clear each player's OT */
void Race_StartFrame(void) {
    s32 buf = GsGetActiveBuff();
    s32 i;

    GsSetWorkBase(g_PacketBuffers[buf]);
    for (i = 0; i < 1; i++) {
        g_DrawTable[i] = &g_DrawTables[i][buf];
        ClearOTagR(g_DrawTable[i]->org, 0x800);
    }
}

/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#ifdef PORT
extern void *port_packets(s32 buf, void *own); /* port/vars.c */
#endif
extern void GsSetWorkBase();
extern u8 *g_PacketBuffers[2];

#if defined(NON_MATCHING) || !defined(OVL_VS)
/* Start a frame: packet area of the active buffer, clear the drawing tables */
void Race_StartFrame(void) {
    s32 buf = GsGetActiveBuff();
    s32 i;

#ifdef PORT
    GsSetWorkBase(port_packets(buf, g_PacketBuffers[buf]));
#else
    GsSetWorkBase(g_PacketBuffers[buf]);
#endif
    for (i = 0; i < VIEWS; i++) {
        g_ViewTables[i] = &g_DrawTables[i][buf];
        ClearOTagR(g_ViewTables[i]->org, 0x800);
    }
#ifdef OVL_VS
    g_DrawTable[0] = &g_ScreenTables[buf];
    ClearOTagR(g_DrawTable[0]->org, 0x10);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_StartFrame);
#endif

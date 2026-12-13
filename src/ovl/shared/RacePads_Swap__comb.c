extern s32 g_PadUnplugged;  /* pad 1 is unplugged */
extern s32 g_OtherPadUnplugged;  /* the other console's pad is unplugged */
extern s32 g_LinkState;        /* link state: 0 no link, -1 broken */
extern s32 g_PacketSizes[];      /* data bytes per packet kind */
extern u8 Link_Exchange(u8 n, u8 *buf, u8 tag);

#ifdef NON_MATCHING
/* Link play: send our buttons to the other console and return its buttons.
   A packet is {kind, 6 data bytes, 0xAA}; kind 0xFE says that the pad is
   unplugged. */
s32 RacePads_Swap(u32 pad) {
    u8 pkt[8];
    s32 out = 0;
    s32 n, kind, i, r;

    pkt[7] = 0xAA;
    pkt[0] = g_PadUnplugged != 0 ? 0xFE : 0;
    n = g_PacketSizes[pkt[0]];
    for (i = 0; i < 6; i++) {
        pkt[1 + i] = i < n ? ((u8 *)&pad)[i] : 0;
    }
    r = Link_Exchange(8, pkt, 0xAA);
    if (g_LinkState != 0) {
        kind = pkt[0];
        if (g_LinkState < 0 || g_LinkState >= 3 || r != 0xAA) {
            g_LinkState = -1;
        } else if (kind < 3) {
            for (i = 0; i < g_PacketSizes[kind]; i++) {
                ((u8 *)&out)[i] = pkt[1 + i];
            }
        } else if (kind == 0xFE) {
            g_OtherPadUnplugged = -1;
        } else {
            g_LinkState = -1;
        }
    }
    return out;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RacePads_Swap);
#endif

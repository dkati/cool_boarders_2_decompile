extern s32 sd_comb_800A5EAC;  /* pad 1 is unplugged */
extern s32 sd_comb_800A5EB0;  /* the other console's pad is unplugged */
extern s32 D_8005AB5C;        /* link state: 0 no link, -1 broken */
extern s32 D_8009C500[];      /* data bytes per packet kind */
extern u8 func_8001BAFC(u8 n, u8 *buf, u8 tag);

#ifdef NON_MATCHING
/* Link play: send our buttons to the other console and return its buttons.
   A packet is {kind, 6 data bytes, 0xAA}; kind 0xFE says that the pad is
   unplugged. */
s32 s_comb_80075AFC(u32 pad) {
    u8 pkt[8];
    s32 out = 0;
    s32 n, kind, i, r;

    pkt[7] = 0xAA;
    pkt[0] = sd_comb_800A5EAC != 0 ? 0xFE : 0;
    n = D_8009C500[pkt[0]];
    for (i = 0; i < 6; i++) {
        pkt[1 + i] = i < n ? ((u8 *)&pad)[i] : 0;
    }
    r = func_8001BAFC(8, pkt, 0xAA);
    if (D_8005AB5C != 0) {
        kind = pkt[0];
        if (D_8005AB5C < 0 || D_8005AB5C >= 3 || r != 0xAA) {
            D_8005AB5C = -1;
        } else if (kind < 3) {
            for (i = 0; i < D_8009C500[kind]; i++) {
                ((u8 *)&out)[i] = pkt[1 + i];
            }
        } else if (kind == 0xFE) {
            sd_comb_800A5EB0 = -1;
        } else {
            D_8005AB5C = -1;
        }
    }
    return out;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80075AFC);
#endif

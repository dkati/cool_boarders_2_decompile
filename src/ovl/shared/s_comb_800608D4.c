/* for: comb free sbc2 vs */
#ifdef NON_MATCHING
/* Start the rider's next state: which one follows from the old one */
void s_comb_800608D4(u8 *r) {
    u8 *c = *(u8 **)(r + 0x6D8);
    s32 dir = *(s16 *)(r + 0x1DA);

    switch (*(s16 *)c) {
    case 0:
        *(s16 *)c = 1;
        break;
    case 2:
        *(s16 *)c = 6;
        break;
    case 1:
    case 5:
    case 6:
        *(s16 *)c = 0;
        break;
    }
    if (*(s16 *)(r + RO(0xC54)) != 0) {
        dir += 0x800; /* riding backwards */
    }
    *(s32 *)(c + 0x118) = dir;
    *(s16 *)(c + 8) = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800608D4);
#endif

/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
#define B(o) (*(u8 *)((u8 *)p + (o)))

#ifdef NON_MATCHING
/* Reset the rider's state at the start (facing back if back is set) */
void s_bp_8006391C(void *p, s32 back) {
    s32 i;
    s32 j;

    H(0x1D8) = 0;
    if (back) {
        H(0x1DA) = 0x800;
    } else {
        H(0x1DA) = 0;
    }
    W(RO(0x4900)) = 0x1CC;
    H(0x760) = 0xF;
    H(0x1DC) = 0;
    H(RO(0xCB0)) = 0;
    H(RO(0xCB2)) = 0;
    H(RO(0xCB4)) = 0;
    W(RO(0x48D8)) = 0;
    W(RO(0x48DC)) = 0;
    W(RO(0x48E0)) = 0;
    W(RO(0x48E8)) = 0;
    W(RO(0x48EC)) = 0;
    W(RO(0x48F0)) = 0;
    W(RO(0x48F8)) = 0;
    W(RO(0x48FC)) = 0;
    W(0x1E0) = 0;
    W(0x7A4) = 0;
    W(0x7A8) = 0;
    W(0x734) = 0;
    W(0x738) = 0;
    W(0x73C) = 0;
    W(0x744) = 0;
    W(0x748) = 0;
    W(0x74C) = 0;
    W(0x750) = 0;
    W(0x754) = 0;
    W(0x758) = 0;
    H(0x740) = 0;
    H(0x742) = 0;
    H(0x75E) = -1;
    H(0x75C) = -1;
    H(0x762) = 0;
    H(0x768) = 1;
    H(0x76A) = -1;
    H(0x76C) = 0;
    H(0x76E) = 0;
    H(0x770) = 0;
    H(0x772) = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            W(0x774 + i * 0x18 + j * 0xC) = 0;
            W(0x778 + i * 0x18 + j * 0xC) = 0;
            H(0x77C + i * 0x18 + j * 0xC) = 0;
            H(0x77E + i * 0x18 + j * 0xC) = 0;
        }
    }
    H(0x1A) = 0;
    H(0x1C) = -1;
    W(0x20) = 0;
    W(0x24) = 0;
    H(RO(0x4906)) = 0;
    H(RO(0x4908)) = 0;
    H(RO(0x490A)) = 0;
    H(RO(0x490C)) = 0;
    H(RO(0x490E)) = 0;
    H(RO(0x4910)) = 0;
    B(RO(0x4912)) = 0;
    B(RO(0x4913)) = 0;
    H(RO(0x4904)) = 0;
}
#undef H
#undef W
#undef B
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006391C);
#endif

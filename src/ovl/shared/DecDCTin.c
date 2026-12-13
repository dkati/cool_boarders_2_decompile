extern void MDEC_in();

/* Set the MDEC decode flags (bit 0: 24-bit colour, bit 1: signed) */
void DecDCTin(u32 *env, s32 flags) {
    if (flags & 1) {
        *env &= ~0x08000000;
    } else {
        *env |= 0x08000000;
    }
    if (flags & 2) {
        *env |= 0x02000000;
    } else {
        *env &= ~0x02000000;
    }
    MDEC_in(env, *(u16 *)env);
}

extern void s_mode_sel_8006F368();

/* Set the MDEC decode flags (bit 0: 24-bit colour, bit 1: signed) */
void s_mode_sel_8006F110(u32 *env, s32 flags) {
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
    s_mode_sel_8006F368(env, *(u16 *)env);
}

extern u32 g_MdecQuantCommand[];
extern u32 g_MdecQuantTableY[16];
extern u32 g_MdecQuantTableC[16];
extern u32 g_MdecDctCommand[];
extern void MDEC_in();

/* Set the MDEC quantisation tables from t and send them */
u32 *DecDCTPutEnv(u32 *t) {
    u32 *save = t;
    u32 *d;
    s32 i;

    d = g_MdecQuantTableY;
    for (i = 15; i != -1; i--) {
        *d++ = *t++;
    }
    d = g_MdecQuantTableC;
    t = save + 16;
    for (i = 15; i != -1; i--) {
        *d++ = *t++;
    }
    MDEC_in(g_MdecQuantCommand, 0x20);
    MDEC_in(g_MdecDctCommand, 0x20);
    return save;
}

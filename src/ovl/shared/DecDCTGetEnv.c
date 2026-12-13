extern u32 g_MdecQuantTableY[16];
extern u32 g_MdecQuantTableC[16];
extern u32 g_MdecDctTable[32];

/* Copy the MDEC default tables (two quantisation tables and the DCT
   matrix) into t */
u32 *DecDCTGetEnv(u32 *t) {
    u32 *d;
    u32 *s;
    s32 i;

    d = t;
    s = g_MdecQuantTableY;
    for (i = 15; i != -1; i--) {
        *d++ = *s++;
    }
    d = t + 16;
    s = g_MdecQuantTableC;
    for (i = 15; i != -1; i--) {
        *d++ = *s++;
    }
    d = t + 32;
    s = g_MdecDctTable;
    for (i = 31; i != -1; i--) {
        *d++ = *s++;
    }
    return t;
}

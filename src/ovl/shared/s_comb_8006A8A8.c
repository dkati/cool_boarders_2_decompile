typedef struct {
    u8 b[9];
} S8006A8A8;
extern S8006A8A8 sd_comb_8009899C;
extern S8006A8A8 sd_comb_800A4B50;
extern POLY_FT4 sd_comb_800A4B28;
extern s32 sd_comb_800A4B60;
extern s32 sd_comb_800A5D24;

#ifdef NON_MATCHING
void s_comb_8006A8A8(s32 on) {
    s32 n = 4;

    if (on) {
        sd_comb_800A4B60 = -1;
    } else {
        sd_comb_800A4B60 = 0;
    }
    sd_comb_800A4B50 = sd_comb_8009899C;
    sd_comb_800A5D24 = 0;
    sd_comb_800A4B50.b[4] = 0x22;
    SetPolyFT4(&sd_comb_800A4B28);
    sd_comb_800A4B28.r0 = 0x80;
    sd_comb_800A4B28.g0 = 0x80;
    sd_comb_800A4B28.b0 = 0x80;
    sd_comb_800A4B28.clut = GetClut(0x330, 0x1D0);
    sd_comb_800A4B28.tpage = GetTPage(0, 2, 0x180, 0x100);
    sd_comb_800A4B28.v0 = 0;
    sd_comb_800A4B28.v1 = 0;
    sd_comb_800A4B28.v2 = 0x2F;
    sd_comb_800A4B28.v3 = 0x2F;
    sd_comb_800A4B28.u0 = n * 0x18;
    sd_comb_800A4B28.u1 = n * 0x18 + 0x2F;
    sd_comb_800A4B28.u2 = n * 0x18;
    sd_comb_800A4B28.u3 = n * 0x18 + 0x2F;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006A8A8);
#endif

typedef struct {
    u8 b[9];
} S8006A8A8;
extern S8006A8A8 sd_comb_8009899C;
extern S8006A8A8 sd_comb_800A4B50;
extern POLY_FT4 g_ShadowPicture;
extern s32 sd_comb_800A4B60;
extern s32 sd_comb_800A5D24;

#ifdef NON_MATCHING
void Shadow_Init(s32 on) {
    s32 n = 4;

    if (on) {
        sd_comb_800A4B60 = -1;
    } else {
        sd_comb_800A4B60 = 0;
    }
    sd_comb_800A4B50 = sd_comb_8009899C;
    sd_comb_800A5D24 = 0;
    sd_comb_800A4B50.b[4] = 0x22;
    SetPolyFT4(&g_ShadowPicture);
    g_ShadowPicture.r0 = 0x80;
    g_ShadowPicture.g0 = 0x80;
    g_ShadowPicture.b0 = 0x80;
    g_ShadowPicture.clut = GetClut(0x330, 0x1D0);
    g_ShadowPicture.tpage = GetTPage(0, 2, 0x180, 0x100);
    g_ShadowPicture.v0 = 0;
    g_ShadowPicture.v1 = 0;
    g_ShadowPicture.v2 = 0x2F;
    g_ShadowPicture.v3 = 0x2F;
    g_ShadowPicture.u0 = n * 0x18;
    g_ShadowPicture.u1 = n * 0x18 + 0x2F;
    g_ShadowPicture.u2 = n * 0x18;
    g_ShadowPicture.u3 = n * 0x18 + 0x2F;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Shadow_Init);
#endif

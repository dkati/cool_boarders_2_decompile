typedef struct {
    u8 b[9];
} NoTimeText;
extern NoTimeText g_NoTimeText;
extern NoTimeText g_NoTime;
extern POLY_FT4 g_ShadowPicture;
extern s32 g_ShadowOn;
extern s32 g_ShowTrickDebug;

#ifdef NON_MATCHING
void Shadow_Init(s32 on) {
    s32 n = 4;

    if (on) {
        g_ShadowOn = -1;
    } else {
        g_ShadowOn = 0;
    }
    g_NoTime = g_NoTimeText;
    g_ShowTrickDebug = 0;
    g_NoTime.b[4] = 0x22;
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

extern u32 g_PictureWait;
extern s16 g_PictureShown;

#ifdef NON_MATCHING
/* A picture that changes, on course 9. Every 4th call: upload the next of two frames (a palette and a 16x64
   image) from the data at d */
void Scenery_NextPicture(u32 *d) {
    RECT r;
    u32 *p;

    if (++g_PictureWait >= 4) {
        g_PictureWait = 0;
        r.x = 0x320;
        r.y = 0x1C3;
        r.w = 16;
        r.h = 1;
        p = d + d[g_PictureShown + 1];
        LoadImage(&r, p + 5);
        r.x = 0x2F0;
        r.y = 0x100;
        r.w = 16;
        r.h = 0x40;
        LoadImage(&r, p + 16);
        g_PictureShown = (g_PictureShown + 1) % 2;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Scenery_NextPicture);
#endif

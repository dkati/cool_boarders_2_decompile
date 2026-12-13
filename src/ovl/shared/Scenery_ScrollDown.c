extern u32 g_DownRows[];

#ifdef NON_MATCHING
/* A picture that runs down, on course 7. Every 2nd call: scroll the 24x128 VRAM area at (744,256) down by 8 lines */
void Scenery_ScrollDown(void) {
    RECT r;
    s16 i;

    if (++g_ScrollWait.c1 >= 2) {
        r.x = 0x2E8;
        r.y = 0x178;
        r.w = 0x18;
        r.h = 8;
        StoreImage(&r, g_DownRows);
        for (i = 0; i < 15; i++) {
            r.y = (15 - i) * 8 + 0xF8;
            MoveImage(&r, 0x2E8, (15 - i) * 8 + 0x100);
        }
        r.y = 0x100;
        LoadImage(&r, g_DownRows);
        g_ScrollWait.c1 = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Scenery_ScrollDown);
#endif

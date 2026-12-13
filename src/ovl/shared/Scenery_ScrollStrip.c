extern u32 g_StripColumns[];

#ifdef NON_MATCHING
/* A picture that runs sideways, on every course. Every 2nd call: rotate the 12x0x29 VRAM area at (0x3F2,0x10B) one 2 columns left
   (save the first 2 columns, move the rest, put them back at the end) */
void Scenery_ScrollStrip(void) {
    RECT r;

    if (++g_ScrollWait.c0 >= 2) {
        r.x = 0x3F2;
        r.y = 0x10B;
        r.w = 2;
        r.h = 0x29;
        StoreImage(&r, g_StripColumns);
        r.x = 0x3F2 + 2;
        r.w = 12 - 2;
        MoveImage(&r, 0x3F2, 0x10B);
        r.x = 0x3F2 + 12 - 2;
        r.w = 2;
        LoadImage(&r, g_StripColumns);
        g_ScrollWait.c0 = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Scenery_ScrollStrip);
#endif

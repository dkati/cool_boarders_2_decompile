extern s16 g_ScrollLeftWait;
extern u32 g_LeftColumns[];

/* A picture that runs sideways, on course 9. Every 2nd call: rotate the 32x0x60 VRAM area at (0x360,0x100) one 2 columns left
   (save the first 2 columns, move the rest, put them back at the end) */
void Scenery_ScrollLeft(void) {
    RECT r;

    if (++g_ScrollLeftWait >= 2) {
        r.x = 0x360;
        r.y = 0x100;
        r.w = 2;
        r.h = 0x60;
        StoreImage(&r, g_LeftColumns);
        r.x = 0x360 + 2;
        r.w = 32 - 2;
        MoveImage(&r, 0x360, 0x100);
        r.x = 0x360 + 32 - 2;
        r.w = 2;
        LoadImage(&r, g_LeftColumns);
        g_ScrollLeftWait = 0;
    }
}

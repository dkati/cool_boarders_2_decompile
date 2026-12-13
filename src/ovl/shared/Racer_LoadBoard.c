/* for: sbc2 */
extern s32 Image_LoadTimAt(u16 *p, s32 cx, s32 cy, s32 x, s32 y);
extern void Picture_Mirror4(u8 *buf);

#ifdef NON_MATCHING
/* Upload the two pictures of a computer rider's board to the place of slot
   0 to 7; a == -1: mirror the second one left-right */
void Racer_LoadBoard(s32 slot, s32 board, u32 *t, s32 a) {
    s32 cx[2] = {0x360, 0x370};
    s32 y[2] = {0xC0, 0xE0};
    s32 row = slot < 4 ? slot : slot != 7 ? slot + 1 : 4;
    s32 x = 0x180 + (slot < 4 ? slot + 4 : slot - 4) * 0x20;
    s32 first = (board / 4 * 3 + board % 4) * 2 + 0x19;
    s32 i;
    u8 buf[0x1000];
    RECT r;

    for (i = 0; i < 2; i++) {
        Image_LoadTimAt(FROM32(u16 *, t[first + i]), cx[i], row * 2 + 0x1EE, x, y[i]);
        DrawSync(0);
    }
    if (a == -1) {
        r.x = x;
        r.w = 0x20;
        r.h = 0x40;
        r.y = y[0];
        StoreImage(&r, (u_long *)buf);
        Picture_Mirror4(buf);
        LoadImage(&r, (u_long *)buf);
    }
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Racer_LoadBoard);
#endif

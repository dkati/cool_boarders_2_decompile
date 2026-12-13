/* for: sbc2 */
extern RECT g_BoardPictureArea;
extern void Picture_Mirror8(u8 *buf);

#ifdef NON_MATCHING
/* Mirror rider 1's board picture left-right when a == -1 */
void Rider_MirrorBoard(s32 a) {
    RECT r = g_BoardPictureArea;
    u8 buf[0x2000];

    if (a == -1) {
        StoreImage(&r, (u_long *)buf);
        DrawSync(0);
        Picture_Mirror8(buf);
        LoadImage(&r, (u_long *)buf);
        DrawSync(0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_MirrorBoard);
#endif

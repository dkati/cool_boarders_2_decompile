/* for: bdedit */

#ifdef NON_MATCHING
/* Load 256 palette colours */
void func_8005D8C4(u_long *pal) {
    RECT r;

    r.x = 0x300;
    r.y = 0x1F7;
    r.w = 0x100;
    r.h = 1;
    LoadImage(&r, pal);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D8C4);
#endif

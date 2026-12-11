#ifdef NON_MATCHING
/* Load a TIM image (and its palette) into VRAM */
void s_main_sel_8005D7D0(u32 *tim) {
    RECT r;
    u32 *p = tim + 2;

    if (tim[1] & 8) {
        r.x = ((s16 *)p)[2];
        r.y = ((s16 *)p)[3];
        r.w = ((s16 *)p)[4];
        r.h = ((s16 *)p)[5];
        LoadImage(&r, p + 3);
        p += 3 + r.w * r.h / 2;
    }
    r.x = ((s16 *)p)[2];
    r.y = ((s16 *)p)[3];
    r.w = ((s16 *)p)[4];
    r.h = ((s16 *)p)[5];
    if (r.w > 0 && r.h > 0) {
        LoadImage(&r, p + 3);
    }
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_8005D7D0);
#endif

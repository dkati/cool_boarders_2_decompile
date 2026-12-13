/* for: sbc2 */
extern TexCell D_8008E238;
extern void *Draw_TexturePage();
extern void *func_80013340();

#ifdef NON_MATCHING
/* SBC2: only the title, shrinking into place over the first 15 frames */
u32 *s_comb_8008EBB0(u_long *ot, u32 *p, s32 *step, s32 hold) {
    TexCell title = D_8008E238;
    s32 t = *step;
    s32 k;

    if (t < 0) {
        return p;
    }
    if (t < 15) {
        k = 13 - t;
        p = func_80013340(ot, p, &title, 0, -k * k - 0x1C, 0, (15 - t) * 32 + 0x100, 0);
    } else {
        p = func_80013340(ot, p, &title, 0, -0x20, 0, 0x100, 0);
    }
    p = Draw_TexturePage(ot, p, title.tpage);
    if (hold == 0) {
        (*step)++;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8008EBB0);
#endif

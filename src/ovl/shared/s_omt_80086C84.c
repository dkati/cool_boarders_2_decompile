/* for: main_sel mode_sel omt */
extern S800896C0_F sd_omt_80093440;
extern S800896C0_C sd_omt_80093448;
extern void *func_80012C30();
#ifdef OVL_MAIN_SEL
#define SMALL_CLUT 0x73FA
#else
#define SMALL_CLUT 0x733E
#endif

#ifdef NON_MATCHING
/* Print text in the other small font at x, y; returns the end of the packets */
void *s_omt_80086C84(u_long *ot, void *pk, s32 x, s32 y, char *text) {
    S800896C0_F font = sd_omt_80093440;
    S800896C0_C rgb = sd_omt_80093448;

    return func_80012C30(ot, pk, &font, SMALL_CLUT, x, y + 2, text, &rgb, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_80086C84);
#endif
#undef SMALL_CLUT

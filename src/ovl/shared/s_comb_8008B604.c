/* for: bp comb free main_sel mode_sel vs */
extern S800896C0_F sd_comb_80099A2C;
extern S800896C0_C sd_comb_80099A34;
extern void *func_80012C30();
#ifdef OVL_MAIN_SEL
#define SMALL_CLUT 0x73FA
#else
#define SMALL_CLUT 0x733E
#endif

#ifdef NON_MATCHING
/* Print text in the small font at x, y; returns the end of the packets */
void *s_comb_8008B604(u_long *ot, void *pk, s32 x, s32 y, char *text) {
    S800896C0_F font = sd_comb_80099A2C;
    S800896C0_C rgb = sd_comb_80099A34;

    return func_80012C30(ot, pk, &font, SMALL_CLUT, x, y + 2, text, &rgb, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8008B604);
#endif
#undef SMALL_CLUT

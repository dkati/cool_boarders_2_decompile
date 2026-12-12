/* for: comb free hp omt sbc1 tm vs */
#define PIC(i) \
    s_comb_80096CF4(ot, &sd_comb_800A4D08[i]); \
    s_comb_80096D78(ot, &sd_comb_800A4D0C[i])
#define PIC_AT(i, x, y) \
    sd_comb_800A4D08[i].x0 = (x); \
    sd_comb_800A4D08[i].y0 = (y); \
    PIC(i)
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Pictures of the trick score: the frame, then the one for kind (0 and 1,
   2, others) at a fixed place */
void s_free_80076C9C(ShWidget *w, s32 kind) {
    u8 *ot = w->unk4 + 0xC;
    s32 i = kind == 2 ? 6 : kind == 0 || kind == 1 ? 5 : 7;
    SPRT *s;
    s32 x, y;

    PIC(3);
    PIC(4);
    s = &sd_comb_800A4D08[i];
    x = s->x0;
    y = s->y0;
    PIC_AT(i, 0x34, -0x4A);
    s->x0 = x;
    s->y0 = y;
    PIC(8);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_free_80076C9C);
#endif
#undef PIC
#undef PIC_AT

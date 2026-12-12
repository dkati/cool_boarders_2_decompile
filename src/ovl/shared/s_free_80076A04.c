/* for: comb free omt sbc1 tm */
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
/* Pictures of the score panel: kind 0 all in their own places (COMB draws
   these for every kind), the others one picture at x, y (kind 5: three
   below each other) */
void s_free_80076A04(ShWidget *w, s32 x, s32 y, u32 kind) {
    u8 *ot = w->unk4 + 0xC;

#ifndef OVL_COMB
    if (kind == 0)
#endif
    {
        PIC(9);
        PIC(5);
        PIC(6);
        PIC(7);
    }
    switch (kind) {
    case 0:
        PIC(10);
        break;
    case 5:
        PIC_AT(9, x, y);
        PIC_AT(14, x, y + 0x10);
        PIC_AT(15, x, y + 0x20);
        break;
    case 3:
        PIC_AT(10, x, y);
        break;
    case 4:
        PIC_AT(12, x, y);
        break;
    case 2:
        PIC_AT(11, x, y);
        break;
    default:
        PIC_AT(9, x, y);
        break;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_free_80076A04);
#endif
#undef PIC
#undef PIC_AT

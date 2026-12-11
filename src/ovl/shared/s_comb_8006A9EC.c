typedef struct {
    u8 pad0[0x84];
    s32 x, y, z;    /* 0x84 */
    u8 pad90[0x4C];
    s32 sx, sy, sz; /* 0xDC */
} S8006A9EC;
extern void s_comb_800762C4();

#ifdef NON_MATCHING
/* Distance from the start, shown as a number with its unit at (x, y + 0x50)
   if show. Returns the raw distance. */
s32 s_comb_8006A9EC(ShWidget *w, S8006A9EC *p, s32 show, s32 x, s32 y) {
    u32 *ot = (u32 *)(w->unk4 + 0x10);
    s32 yy = y + 0x50;
    s32 d = s_comb_80095588((s16)(p->x - p->sx), (s16)(p->z - p->sz));
    s32 v = d * 108000 / 170500 * 100 / 110 * 100 / 160;

    if (show) {
        s_comb_8007715C(ot, v, x + 0x58, yy);
        s_comb_800762C4(ot, x + 0x70, yy);
    }
    return d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006A9EC);
#endif

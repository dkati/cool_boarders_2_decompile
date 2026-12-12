extern s32 sd_comb_800A4B98;
extern s16 D_80092A3C[3];
extern s16 D_8009BC0C;
extern void func_800166A4(void);
extern void func_800166DC();

#ifdef NON_MATCHING
/* The first touch: stop the voice and say one of three things */
static void s_comb_80073254_first(u8 *r, u8 *late) {
    s32 k;

    *(s32 *)(r + 0x930) = -1;
    *(s16 *)(r + 0x772) = 15;
    func_800166A4();
    SpuSetKey(0, 0x20000);
    k = rand() % 3;
    if (late[0x491E] == 0) {
        func_800166DC(D_80092A3C[k]);
    }
}

#define SLIDE_FIRST s_comb_80073254_first(r, late);
#include "ovl/shared/s_comb_80073254.inc"

void s_comb_80073254(u8 *r, SVECTOR *dir, SVECTOR *nrm, s32 kind) {
    s_comb_80073254_slide(r, r + 0x960, dir, nrm);
    D_8009BC0C = kind != 0x4C;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80073254);
#endif

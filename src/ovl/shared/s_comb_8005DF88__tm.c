extern s16 D_8009600C;      /* part of the course the rider is in */
extern s16 D_80096010[];    /* which course model each part uses */
extern s32 D_8009CB50;
extern s16 D_8009CB58;
extern s32 D_8009CB5C;
extern s32 sd_comb_800A5D64; /* course pieces to draw */
extern void func_800752F8();
extern void func_8006B2F4();
extern void func_80087148();
extern void func_80074E80();
extern void func_80074B24();
extern void GsSetLightMatrix();

#ifdef NON_MATCHING
/* TM: draw the course, 8 pieces per part, from two pieces behind piece idx
   on. Pieces before the part are those of the part before it. */
void s_comb_8005DF88(s32 r, s32 ot, s32 cam, s32 a3, s32 idx) {
    struct {
        s16 piece, model;
    } list[26];
    s32 i, k, part, piece, near, other;

    func_800752F8(ot, *(s16 *)(r + RIDER_SWITCH) != 0);
    func_8006B2F4(ot, D_8009CB50);
    /* the original leaves out the last two (the last is the picture not to
       repeat in kind 3, so it compared with whatever was in the register) */
    func_80087148(D_8009CB58, D_8009CB5C, 0, -1);
    func_80074E80(r);
    k = idx - 2;
    for (i = 0; i < sd_comb_800A5D64; i++, k++) {
        if (k < 0) {
            piece = k + 8;
            part = D_8009600C != 0 ? D_8009600C - 1 : 3;
        } else if (k < 8) {
            piece = k;
            part = D_8009600C;
        } else {
            piece = k % 8;
            part = (D_8009600C + 1) % 8;
        }
        list[i].piece = piece;
        list[i].model = D_80096010[(s16)part];
    }
    GsSetLightMatrix(&g_IdentityMatrix);
    for (i = 0; i < sd_comb_800A5D64; i++) {
        near = 0;
        if (i >= 1 && i < 5) {
            near = i == 2 ? -1 : -2;
        }
        other = list[i].model != D_80096010[D_8009600C];
        if (i < 2) {
            other = -other;
        }
        func_80074B24(ot, cam, list[i].piece, list[i].model, other, near);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005DF88);
#endif

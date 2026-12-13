extern s32 sd_comb_800A5108[2];      /* how far each part moves a frame: x */
extern s32 sd_comb_800A5110[2];      /* y */
extern s32 sd_comb_800A5118[2];      /* z */
extern s32 sd_comb_800A5120[2];      /* where each part starts: x */
extern s32 sd_comb_800A5128[2];      /* y */
extern s32 sd_comb_800A5130[2];      /* z */
extern S80080AB0_C sd_comb_800A5138; /* type: s_comb_80080AB0.c */
extern s32 sd_comb_800A5188[4];      /* its object {attribute, coord, ...} */
extern s16 sd_comb_800A5198[2];      /* last frame */
extern SVECTOR sd_comb_800A519C[2];  /* turn */
extern s16 sd_comb_800A51AC[2];      /* frame now */
extern MATRIX *TransMatrix();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void func_80032908();

#ifdef NON_MATCHING
/* Move part i of the flying course object (set up by s_comb_80080AB0) one
   frame on while `on`, else put it back at the start; then draw it. cam is
   the camera position. */
void s_comb_80080D78(u32 *ot, s32 i, s32 on, s32 a3, s32 *cam, s32 shift, s32 work) {
    MATRIX ls, m;
    VECTOR pos;

    i = (s16)i;
    m = g_IdentityMatrix;
    if ((s16)on != 0) {
        sd_comb_800A51AC[i]++;
        if (sd_comb_800A5198[i] < sd_comb_800A51AC[i]) {
            sd_comb_800A51AC[i] = sd_comb_800A5198[i];
        }
    } else {
        sd_comb_800A51AC[i] = 0;
    }
    RotMatrix(&sd_comb_800A519C[i], &m);
    pos.vx = sd_comb_800A5120[i] + sd_comb_800A5108[i] * sd_comb_800A51AC[i] - cam[0];
    pos.vy = sd_comb_800A5128[i] + sd_comb_800A5110[i] * sd_comb_800A51AC[i] - cam[1];
    pos.vz = sd_comb_800A5130[i] + sd_comb_800A5118[i] * sd_comb_800A51AC[i] - cam[2];
    TransMatrix(&m, &pos);
    sd_comb_800A5138.coord = m;
    sd_comb_800A5138.flg = 0;
    GsGetLs(&sd_comb_800A5138, &ls);
    GsSetLsMatrix(&ls);
    func_80032908(sd_comb_800A5188, ot, shift, work);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80080D78);
#endif

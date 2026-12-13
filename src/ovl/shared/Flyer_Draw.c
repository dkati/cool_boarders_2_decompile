extern s32 g_FlyerSpeedX[2];      /* how far each part moves a frame: x */
extern s32 g_FlyerSpeedY[2];      /* y */
extern s32 g_FlyerSpeedZ[2];      /* z */
extern s32 g_FlyerStartX[2];      /* where each part starts: x */
extern s32 g_FlyerStartY[2];      /* y */
extern s32 g_FlyerStartZ[2];      /* z */
extern FlyerCoord g_FlyerCoord; /* type: Flyer_SetUp.c */
extern s32 g_FlyerObject[4];      /* its object {attribute, coord, ...} */
extern s16 g_FlyerLastFrame[2];      /* last frame */
extern SVECTOR g_FlyerTurn[2];  /* turn */
extern s16 g_FlyerFrame[2];      /* frame now */
extern MATRIX *TransMatrix();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void func_80032908();

#ifdef NON_MATCHING
/* Move part i of the flying course object (set up by Flyer_SetUp) one
   frame on while `on`, else put it back at the start; then draw it. cam is
   the camera position. */
void Flyer_Draw(u32 *ot, s32 i, s32 on, s32 a3, s32 *cam, s32 shift, void *work) {
    MATRIX ls, m;
    VECTOR pos;

    i = (s16)i;
    m = g_IdentityMatrix;
    if ((s16)on != 0) {
        g_FlyerFrame[i]++;
        if (g_FlyerLastFrame[i] < g_FlyerFrame[i]) {
            g_FlyerFrame[i] = g_FlyerLastFrame[i];
        }
    } else {
        g_FlyerFrame[i] = 0;
    }
    RotMatrix(&g_FlyerTurn[i], &m);
    pos.vx = g_FlyerStartX[i] + g_FlyerSpeedX[i] * g_FlyerFrame[i] - cam[0];
    pos.vy = g_FlyerStartY[i] + g_FlyerSpeedY[i] * g_FlyerFrame[i] - cam[1];
    pos.vz = g_FlyerStartZ[i] + g_FlyerSpeedZ[i] * g_FlyerFrame[i] - cam[2];
    TransMatrix(&m, &pos);
    g_FlyerCoord.coord = m;
    g_FlyerCoord.flg = 0;
    GsGetLs(&g_FlyerCoord, &ls);
    GsSetLsMatrix(&ls);
    func_80032908(g_FlyerObject, ot, shift, work);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Flyer_Draw);
#endif

typedef struct { u32 flg; MATRIX coord; u8 rest[0x2C]; } FlyerCoord; /* GsCOORDINATE2 */
extern FlyerCoord g_FlyerCoord;
extern s32 g_FlyerSpeedX[2];
extern s32 g_FlyerSpeedY[2];
extern s32 g_FlyerSpeedZ[2];
extern s32 g_FlyerStartX[2];
extern s32 g_FlyerStartY[2];
extern s32 g_FlyerStartZ[2];
extern s32 g_FlyerObject[4];
extern s16 g_FlyerLastFrame[2];
extern SVECTOR g_FlyerTurn[2];
extern s16 g_FlyerFrame[2];
extern void Model_Mirror();
extern void GsLinkObject4();

#ifdef NON_MATCHING
/* Set up the flying course object of course 3 (two parts) or 4 (one):
   start, speed per frame and last frame; mirrored on a mirrored course.
   Unless `loaded`, also flip the model tmd (mirror) and link it. Drawn by
   Flyer_Draw. */
void Flyer_SetUp(u8 *tmd, s32 course, s32 loaded, s32 mirror) {
    course = (s16)course;
    if (course == 3) {
        g_FlyerStartX[0] = 0x31413;
        g_FlyerStartY[0] = 0x303B5;
        g_FlyerStartZ[0] = 0xFFFC5EAE;
        g_FlyerSpeedX[0] = -0xC7;
        g_FlyerSpeedY[0] = 0;
        g_FlyerSpeedZ[0] = -0xE7;
        g_FlyerLastFrame[0] = 0x96;
        g_FlyerTurn[0].vx = 0;
        g_FlyerTurn[0].vy = 0x1C6;
        g_FlyerTurn[0].vz = 0;
        g_FlyerFrame[0] = 0;
        g_FlyerStartX[1] = 0x381A8;
        g_FlyerStartY[1] = 0x48A31;
        g_FlyerStartZ[1] = 0xFFF9FBCC;
        g_FlyerSpeedX[1] = -0x13;
        g_FlyerSpeedY[1] = 0xE;
        g_FlyerSpeedZ[1] = -0x38;
        g_FlyerLastFrame[1] = 0x168;
        g_FlyerTurn[1].vx = 0x8B;
        g_FlyerTurn[1].vy = 0xD4;
        g_FlyerTurn[1].vz = -0xA0;
        g_FlyerFrame[1] = 0;
        if ((s16)mirror != 0) {
            g_FlyerSpeedX[0] = 0xC7;
            g_FlyerSpeedX[1] = 0x13;
            g_FlyerStartX[0] = 0xFFFCEBED;
            g_FlyerStartX[1] = 0xFFFC7E58;
            g_FlyerTurn[0].vy = -0x1C6;
            g_FlyerTurn[1].vy = -0xD4;
        }
    } else if (course == 4) {
        g_FlyerStartX[0] = 0xFFFBB629;
        g_FlyerStartY[0] = 0x309E4;
        g_FlyerStartZ[0] = 0xFFFE1F56;
        g_FlyerSpeedX[0] = 0x79;
        g_FlyerSpeedY[0] = 0x2F;
        g_FlyerSpeedZ[0] = -0x87;
        g_FlyerLastFrame[0] = 0x78;
        g_FlyerTurn[0].vx = 0;
        g_FlyerTurn[0].vy = 0;
        g_FlyerTurn[0].vz = 0;
        g_FlyerFrame[0] = 0;
        if ((s16)mirror != 0) {
            g_FlyerSpeedX[0] = -0x79;
            g_FlyerStartX[0] = 0x449D7;
        }
    }
    if ((s16)loaded == 0) {
        if ((s16)mirror != 0) {
            Model_Mirror(tmd);
        }
        GsInitCoordinate2(0, &g_FlyerCoord);
        GsLinkObject4(tmd + 0xC, g_FlyerObject, 0);
        g_FlyerObject[1] = TO32(&g_FlyerCoord);
        g_FlyerObject[0] = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Flyer_SetUp);
#endif

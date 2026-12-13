/* for: hp omt sbc1 */

#ifdef NON_MATCHING
/* Rebuild the rider's and board's rotation matrices (a rider in the air,
   air set, turns about Y first) */
void Rider_SetMatricesTilted(Rider *p) {
    s32 ty = p->boardCoord.coord.t[1];
    s32 a;

    p->boardCoord.coord = g_IdentityMatrix;
    p->coord.coord = g_IdentityMatrix;
    if (p->now.air == 0) {
        RotMatrixX(p->turn.vx, &p->coord.coord);
        RotMatrixZ(p->turn.vz, &p->coord.coord);
        RotMatrixY(p->turn.vy, &p->coord.coord);
    } else {
        RotMatrixY(p->turn.vy, &p->coord.coord);
        if (p->sliding == 0) {
            a = p->turn.vx;
            if (p->switched != 0) {
                a = -a;
            }
            RotMatrixX(a, &p->coord.coord);
        }
        a = p->turn.vz;
        if (p->switched != 0) {
            a = -a;
        }
        RotMatrixZ(a, &p->coord.coord);
    }
    RotMatrixY(p->turn.vy - p->tiltYaw, &p->boardCoord.coord);
    RotMatrixX(p->tilt, &p->boardCoord.coord);
    RotMatrixY(p->tiltYaw - p->turn.vy, &p->boardCoord.coord);
    p->boardCoord.coord.t[1] = ty;
    p->boardCoord.flag = 0;
    p->coord.flag = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SetMatricesTilted);
#endif

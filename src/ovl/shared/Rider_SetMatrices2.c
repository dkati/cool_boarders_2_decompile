/* for: bp sbc2 tm */

/* Rebuild the rider's and board's rotation matrices from their angles */
void Rider_SetMatrices2(Rider *p) {
    s32 ty = p->boardCoord.coord.t[1];

    p->boardCoord.coord = g_IdentityMatrix;
    p->coord.coord = g_IdentityMatrix;
    RotMatrixX(p->turn.vx, &p->coord.coord);
    RotMatrixZ(p->turn.vz, &p->coord.coord);
    RotMatrixY(p->turn.vy, &p->coord.coord);
    RotMatrixY(p->turn.vy - p->tiltYaw, &p->boardCoord.coord);
    RotMatrixX(p->tilt, &p->boardCoord.coord);
    RotMatrixY(p->tiltYaw - p->turn.vy, &p->boardCoord.coord);
    p->boardCoord.coord.t[1] = ty;
    p->boardCoord.flag = 0;
    p->coord.flag = 0;
}

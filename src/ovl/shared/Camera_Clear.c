extern long g_ViewCentreX, g_ViewCentreY;

void Camera_Clear(Camera *c, s16 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 i;

    for (i = 0; i < 16; i++) {
        c->slopesAhead[i] = 0;
        c->slopesSide[i] = 0;
    }
    c->heightNow = c->heights;
    for (i = 3; i >= 0; i--) {
        c->heights[i] = 0;
    }
    c->pitch = a1;
    c->yaw = a2;
    c->points[0].pos[0] = a3;
    c->points[0].pos[1] = a4;
    c->points[0].pos[2] = a5;
    c->points[0].unusedC = 0;
    c->points[0].unusedE = 0;
    c->points[0].unused10 = 0;
    c->points[0].unused14 = 1;
    c->back = -c->dist;
    for (i = 1; i < 4; i++) {
        c->points[i] = c->points[0];
    }
    c->newest = -1;
    c->savedPiece = -10;
    c->unused124 = 0;
    c->unused128 = 0;
    c->close = 0;
    c->bouncing = 0;
    c->bounceLeft = 0;
    c->bounceWait = 0;
    c->bounceState = 0;
    ReadGeomOffset(&g_ViewCentreX, &g_ViewCentreY);
}

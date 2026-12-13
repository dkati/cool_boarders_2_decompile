/* Slide along a wall: keep only the speed in its direction nrm (either way),
   nothing at all if the rider touched a wall the frame before too. */
static void Rider_SlideAlongCommon(Rider *r, SVECTOR *dir, SVECTOR *nrm) {
    s32 wall = ratan2(nrm->vx, nrm->vz);
    s32 ang = ratan2(dir->vx, dir->vz);
    s32 d = ((ang - wall) << 20) >> 20;
    s32 v, x, z;

    if (d < -0x400 || d > 0x400) {
        wall = wall > 0 ? wall - 0x800 : wall + 0x800;
        d = ((ang - wall) << 20) >> 20;
    }
    v = (r->speed >> 6) * (rcos(d) >> 6) >> 6;
    r->velocity[0] = v * (rsin(wall) >> 6);
    r->velocity[2] = v * (rcos(wall) >> 6);
    x = r->velocity[0] >> 6;
    z = r->velocity[2] >> 6;
    r->speed = SquareRoot12(x * x + z * z);
    if (r->sliding == 0) {
        SLIDE_FIRST
    }
    if (r->sliding == -1) {
        r->speed = 0;
        r->velocity[0] = 0;
        r->velocity[2] = 0;
    }
    r->sliding = -1;
    if ((s8)(u8)r->who <= 0) {
        g_WallsMissed = 0;
    }
}

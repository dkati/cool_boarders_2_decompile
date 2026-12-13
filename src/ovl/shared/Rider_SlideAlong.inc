/* Slide along a wall: keep only the speed in its direction nrm (either way),
   nothing at all if the rider touched a wall the frame before too. late = r
   plus how far this overlay's late fields are moved. */
static void Rider_SlideAlongCommon(u8 *r, u8 *late, SVECTOR *dir, SVECTOR *nrm) {
    s32 wall = ratan2(nrm->vx, nrm->vz);
    s32 ang = ratan2(dir->vx, dir->vz);
    s32 d = ((ang - wall) << 20) >> 20;
    s32 v, x, z;

    if (d < -0x400 || d > 0x400) {
        wall = wall > 0 ? wall - 0x800 : wall + 0x800;
        d = ((ang - wall) << 20) >> 20;
    }
    v = (*(s32 *)(late + 0x48F8) >> 6) * (rcos(d) >> 6) >> 6;
    *(s32 *)(late + 0x48E8) = v * (rsin(wall) >> 6);
    *(s32 *)(late + 0x48F0) = v * (rcos(wall) >> 6);
    x = *(s32 *)(late + 0x48E8) >> 6;
    z = *(s32 *)(late + 0x48F0) >> 6;
    *(s32 *)(late + 0x48F8) = SquareRoot12(x * x + z * z);
    if (*(s16 *)(late + 0x4904) == 0) {
        SLIDE_FIRST
    }
    if (*(s16 *)(late + 0x4904) == -1) {
        *(s32 *)(late + 0x48F8) = 0;
        *(s32 *)(late + 0x48E8) = 0;
        *(s32 *)(late + 0x48F0) = 0;
    }
    *(s16 *)(late + 0x4904) = -1;
    if ((s8)late[0x491E] <= 0) {
        sd_comb_800A4B98 = 0;
    }
}

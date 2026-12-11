/* Angles of the vector (x, y, z) into out; returns its length in x-z */
s32 s_comb_80091188(s32 x, s32 y, s32 z, SVECTOR *out) {
    s32 d = SquareRoot0(x * x + z * z);

    out->vx = (ratan2(y, d) << 20) >> 20;
    out->vy = (ratan2(x, z) << 20) >> 20;
    return d;
}

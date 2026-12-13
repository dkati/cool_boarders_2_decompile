/* The rider going from `from` to `to` against a post at `at`. kind: 0x39 =
   thick post, 0x3A = thin, 0x3B = tree, 0x3C = another rider (no bounce).
   Returns 0 = missed, -1 = brushed it, -2 = hit it full on. */
static s32 s_comb_80071A38_post(u8 *r, u8 *late, s32 *from, s32 *to, s32 *at, u32 kind) {
    s32 far, near, top, dist, len, a, b, qx, qz, d0, ang, side = -1, ret = 0;
    s32 course9 = sd_comb_800A5D5C->unk14 == 9;
    SVECTOR dir, nrm;

    memset(&dir, 0, sizeof(dir));
    memset(&nrm, 0, sizeof(nrm));
    dir.vx = to[0] - from[0];
    dir.vz = to[2] - from[2];
    top = at[1] - 0xD00;
    switch (kind) {
    case 0x39:
        far = course9 ? 0x200 : 0x300;
        near = course9 ? 0x200 : 0x100;
        break;
    case 0x3A:
        far = near = 0x100;
        break;
    case 0x3B:
        far = 0x600;
        near = 0x300;
        top = at[1] - 0x2800;
        break;
    case 0x3C:
        far = near = 0x80;
        break;
    default:
        return 0;
    }
    if (course9 && kind != 0x3C) {
        kind = 1;
    }
    if ((from[1] < to[1] ? to[1] : from[1]) < top) {
        return 0; /* over it */
    }
    /* distance from the line of the path */
    dist = dir.vz * (at[0] - from[0]) - dir.vx * (at[2] - from[2]);
    if (dist < 0) {
        side = 1;
        dist = -dist;
    }
    len = SquareRoot0(dir.vz * dir.vz + dir.vx * dir.vx);
    if (len == 0) {
        return 0;
    }
    dist /= len;
    if (dist > far) {
        return 0;
    }
    a = dir.vx * (at[0] - from[0]) + dir.vz * (at[2] - from[2]);
    b = dir.vx * (at[0] - to[0]) + dir.vz * (at[2] - to[2]);
    d0 = dist;
    if ((a > 0 && b > 0) || (a < 0 && b < 0)) {
        /* the path ends before it: distance from its end */
        qx = at[0] - to[0];
        qz = at[2] - to[2];
        d0 = qx * qx + qz * qz;
        d0 = d0 < 0 ? -d0 : d0;
        len = SquareRoot0((s16)qx * (s16)qx + (s16)qz * (s16)qz);
        if (len != 0) {
            d0 /= len;
        }
        if (d0 > far) {
            return 0;
        }
    }
    qx = at[0] - from[0];
    qz = at[2] - from[2];
    a = qx * qx + qz * qz;
    a = a < 0 ? -a : a;
    len = SquareRoot0((s16)qx * (s16)qx + (s16)qz * (s16)qz);
    if (len != 0) {
        a /= len;
    }
    if (a > near && d0 <= near) {
        if (dist < near / 4) {
            ret = -2;
            ang = 0;
            nrm.vx = dir.vz;
            nrm.vz = -dir.vx;
        } else {
            ret = -1;
            nrm.vx = dir.vx + dir.vz / 3 * side;
            nrm.vz = dir.vz + -dir.vx / 3 * side;
            if (side < 0) {
                nrm.vx = -nrm.vx;
                nrm.vz = -nrm.vz;
            }
            ang = ratan2(near - dist, near);
            ang = ang < 0 ? -ang : ang;
            ang = (ang <= 0x400 ? ang : 0x800 - ang) * 90 / 1024 + 15;
        }
        if (kind != 0x3C) {
            sd_comb_800A5D10 = ang;
            s_comb_800728EC(r, &dir, &nrm, kind);
            sd_comb_800A5D10 = 0;
        }
    } else if (a > far && sd_comb_800A5D5C->unk14 != 8 && (s8)late[0x491E] == 0) {
        SoundQueue_AddEffect(0x1F, late[0x491F]); /* close by */
    }
    return ret;
}

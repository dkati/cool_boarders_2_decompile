extern s32 sd_comb_800A5AE8;
extern s32 s_comb_8006E534();

#ifdef NON_MATCHING
/* Height of the ground under pos, for ground query q. If q's triangle is
   from track part idx and pos is still over it, its plane gives the
   height; else the part is searched (layer 0 = the ground, else its second
   layer) and q gets the new triangle, part (-1 = nothing there), place and
   height. */
s32 s_comb_8006E230(VECTOR *pos, s32 idx, u8 *q, s32 layer) {
    u8 *part = (u8 *)(sd_comb_800A5AE8 + idx * 0x38);
    SVECTOR *v = (SVECTOR *)(q + 0x1C);
    s32 *n = (s32 *)(q + 0x3C);
    VECTOR p = *pos;
    SVECTOR at;
    u8 *l, *list = NULL;
    s32 i = 0, left = 3, ny, r, y, c;

    if (layer == 0) {
        list = *(u8 **)(*(u8 **)(part + 0x20) + 8);
    } else {
        l = *(u8 **)(part + 0x2C);
        if (l != NULL) {
            list = *(u8 **)(l + 8);
        }
    }
    at.vx = p.vx - ((s32 *)part)[0];
    at.vy = p.vy - ((s32 *)part)[1];
    at.vz = p.vz - ((s32 *)part)[2];
    if (idx == *(s16 *)(q + 0x14)) {
        v[3] = v[0];
        for (; i < 3; i++) {
            /* which side of the edge (the GTE's outer product, 16 bits) */
            c = (s16)(at.vx - v[i].vx) * (s16)(v[i + 1].vz - v[i].vz)
                - (s16)(at.vz - v[i].vz) * (s16)(v[i + 1].vx - v[i].vx);
            if (c < 0 || (c == 0 && --left == 0)) {
                break;
            }
        }
    }
    if (i < 3) {
        if (list != NULL) {
            r = s_comb_8006E534(list, &at, q);
            if ((s16)r < 0) {
                idx = -1;
            }
        } else {
            r = 0xFFFF;
            idx = -1;
        }
        *(s32 *)(q + 0x54) = (s16)r;
        y = (r >> 16) + ((s32 *)part)[1];
    } else {
        ny = n[1] != 0 ? n[1] : 1;
        y = (n[0] * (v[0].vx - at.vx) + ny * v[0].vy + n[2] * (v[0].vz - at.vz)) / ny + ((s32 *)part)[1];
    }
    *(s16 *)(q + 0x14) = idx;
    *(VECTOR *)(q + 4) = p;
    *(s32 *)(q + 0x4C) = y;
    return y;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006E230);
#endif

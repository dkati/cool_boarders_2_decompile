/* Did the rider r, going from `from` to `to`, run into a wall, a post or a
   line of the course piece he is on? Returns its kind (0 = no). h = the
   height for posts. The file that includes this gives WH_LATE (how far the
   rider's late fields are moved), WH_POST, WH_SEEN,
   WH_DIST and WH_WAIT. */
static s32 s_comb_80070E10_hit(u8 *r, s32 *from, s32 *to, s32 h) {
    u8 *piece = *(u8 **)r;
    u16 *list = *(u16 **)(piece + 0x18);
    s32 n = *(u16 *)(piece + 0x14);
    s32 num = *(s8 *)(r + WH_LATE + 0x491E);
    s32 side = *(s32 *)(r + WH_LATE + 0x48B8);
    s32 under = 0, hit = 0;
    SVECTOR dir, nrm;
    s32 pa[4], pb[4], at[4];
    s32 i, j, d, kind, high;
    s32 *a, *b;
    u16 *e;

    dir.vx = to[0] - from[0];
    dir.vy = 0;
    dir.vz = to[2] - from[2];
    d = s_comb_80095588(dir.vx, dir.vz) * 108000 / 170500;
    if (d < WH_DIST && num <= 0) {
        WH_DIST = d;
    }
    for (i = 0; i < n; i++, list++) {
        e = (u16 *)(sd_comb_800A4B84 + *list * 6);
        if (sd_comb_8009A4FC != -1) {
            a = (s32 *)(sd_comb_800A4B80 + e[0] * 8);
            b = (s32 *)(sd_comb_800A4B80 + e[1] * 8);
        } else {
            a = (s32 *)(sd_comb_800A4B80 + e[1] * 8);
            b = (s32 *)(sd_comb_800A4B80 + e[0] * 8);
        }
        kind = e[2];
        pa[0] = a[0];
        pa[2] = a[1];
        if (hit == 0 && e[0] == e[1]) {
            /* a post, unless it was the last one hit or is done already */
            if (*(s16 *)(r + 0x734 + 0x2E) != 0 && *(s32 *)(r + 0x734 + 0x30) == *list) {
                continue;
            }
            for (j = 0; j < sd_comb_800A4BA4 && WH_SEEN[j] != e[0]; j++) {
            }
            if (j < sd_comb_800A4BA4) {
                continue;
            }
            pa[1] = h;
            j = WH_POST(r, from, to, pa, kind);
            WH_SEEN[sd_comb_800A4BA4++] = e[0];
            if (j != 0) {
                *(s16 *)(r + 0x734 + 0x2E) = 300;
                *(s32 *)(r + 0x734 + 0x30) = *list;
                hit = kind;
            }
            continue;
        }
        if (!(kind >= 1 && kind <= 7) && !(kind >= 9 && kind <= 0xC) && kind != 0x11 && kind != 0x4C) {
            if (kind != 0x12 && kind != 0x13) {
                continue;
            }
        } else if (hit != 0) {
            continue;
        }
        pa[1] = 0;
        pb[0] = b[0];
        pb[1] = 0;
        pb[2] = b[1];
        j = s_comb_800722F8(pa, pb, from, to, at);
        if (j != -1 && (j != -2 || kind != 0x11)) {
            continue;
        }
        nrm.vx = pb[0] - pa[0];
        nrm.vy = 0;
        nrm.vz = pb[2] - pa[2];
        switch (kind) {
        case 9:
        case 0xA:
#ifdef WH_SOUND
            if (num == 0 && r[WH_LATE + 0x491F] != 0) {
                SoundQueue_AddEffect(0xB, r[WH_LATE + 0x491F]);
            }
            break;
#endif
        case 0xB:
        case 0xC:
            /* only so high */
            high = kind == 9 ? 0x100 : kind == 0xC ? 0x400 : 0x200;
            if (*(s32 *)(r + 0xCC) - from[1] <= high) {
                hit = kind;
                s_comb_800728EC(r, &dir, &nrm, kind);
            }
            break;
        case 0x11:
            /* from one side only */
            if (j == -1) {
                under = -1;
            } else {
                hit = kind;
                s_comb_800728EC(r, &dir, &nrm, kind);
            }
            break;
        case 0x12:
            side = -1;
            break;
        case 0x13:
            side = 0;
            break;
        default:
            hit = kind;
            s_comb_80073254(r, &dir, &nrm, kind);
            break;
        }
    }
    if (hit == 0) {
        *(s16 *)(r + WH_LATE + 0x48C0) = under;
        *(s32 *)(r + WH_LATE + 0x48B8) = side;
        if (WH_WAIT != 0 && num <= 0) {
            WH_WAIT--;
        }
    }
    return hit;
}

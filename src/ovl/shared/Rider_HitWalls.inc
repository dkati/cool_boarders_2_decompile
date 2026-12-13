/* Did the rider r, going from `from` to `to`, run into a wall, a post or a
   line of the course piece he is on? Returns its kind (0 = no). h = the
   height for posts. The file that includes this gives WH_POST, WH_SEEN,
   WH_DIST and WH_WAIT. */
static s32 Rider_HitWallsCommon(Rider *r, s32 *from, s32 *to, s32 h) {
    CoursePiece *piece = r->piece;
    u16 *list = FROM32(u16 *, piece->walls);
    s32 n = piece->wallCount;
    s32 num = r->who;
    s32 side = r->outside;
    s32 under = 0, hit = 0;
    SVECTOR dir, nrm;
    s32 pa[4], pb[4], at[4];
    s32 i, j, d, kind, high;
    s32 *a, *b;
    u16 *e;

    dir.vx = to[0] - from[0];
    dir.vy = 0;
    dir.vz = to[2] - from[2];
    d = Vector_LengthRounded(dir.vx, dir.vz) * 108000 / 170500;
    if (d < WH_DIST && num <= 0) {
        WH_DIST = d;
    }
    for (i = 0; i < n; i++, list++) {
        e = (u16 *)(g_WallLines + *list * 6);
        if (g_Mirrored != -1) {
            a = (s32 *)(g_WallPoints + e[0] * 8);
            b = (s32 *)(g_WallPoints + e[1] * 8);
        } else {
            a = (s32 *)(g_WallPoints + e[1] * 8);
            b = (s32 *)(g_WallPoints + e[0] * 8);
        }
        kind = e[2];
        pa[0] = a[0];
        pa[2] = a[1];
        if (hit == 0 && e[0] == e[1]) {
            /* a post, unless it was the last one hit or is done already */
            if (r->postWait != 0 && r->lastPost == *list) {
                continue;
            }
            for (j = 0; j < g_SeenPostCount && WH_SEEN[j] != e[0]; j++) {
            }
            if (j < g_SeenPostCount) {
                continue;
            }
            pa[1] = h;
            j = WH_POST(r, from, to, pa, kind);
            WH_SEEN[g_SeenPostCount++] = e[0];
            if (j != 0) {
                r->postWait = 300;
                r->lastPost = *list;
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
        j = Lines_Cross(pa, pb, from, to, at);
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
            if (num == 0 && r->sound != 0) {
                SoundQueue_AddEffect(0xB, r->sound);
            }
            break;
#endif
        case 0xB:
        case 0xC:
            /* only so high */
            high = kind == 9 ? 0x100 : kind == 0xC ? 0x400 : 0x200;
            if (r->last.height - from[1] <= high) {
                hit = kind;
                Rider_Bounce(r, &dir, &nrm, kind);
            }
            break;
        case 0x11:
            /* from one side only */
            if (j == -1) {
                under = -1;
            } else {
                hit = kind;
                Rider_Bounce(r, &dir, &nrm, kind);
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
            Rider_SlideAlong(r, &dir, &nrm, kind);
            break;
        }
    }
    if (hit == 0) {
        r->gone = under;
        r->outside = side;
        if (WH_WAIT != 0 && num <= 0) {
            WH_WAIT--;
        }
    }
    return hit;
}

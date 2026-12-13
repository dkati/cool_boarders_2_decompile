#ifdef NON_MATCHING
/* -1 if three points are close together (height spread < 0x200 and width
   spread < 0x400), else 0 */
s32 NearModel_IsSmall(DVECTOR *a, DVECTOR *b, DVECTOR *c) {
    s16 d;
    s16 e;
    s32 r;

    if (b->vy < a->vy) {
        d = a->vy - b->vy;
    } else {
        d = b->vy - a->vy;
    }
    if (c->vy < b->vy) {
        e = b->vy - c->vy;
    } else {
        e = c->vy - b->vy;
    }
    if (d < e) {
        d = e;
    }
    if (a->vy < c->vy) {
        e = c->vy - a->vy;
    } else {
        e = a->vy - c->vy;
    }
    if (d < e) {
        d = e;
    }
    r = 0;
    if (d < 0x200) {
        if (b->vx < a->vx) {
            d = a->vx - b->vx;
        } else {
            d = b->vx - a->vx;
        }
        if (c->vx < b->vx) {
            e = b->vx - c->vx;
        } else {
            e = c->vx - b->vx;
        }
        if (d < e) {
            d = e;
        }
        if (a->vx < c->vx) {
            e = c->vx - a->vx;
        } else {
            e = a->vx - c->vx;
        }
        if (d < e) {
            d = e;
        }
        r = -1;
        if (d >= 0x400) {
            r = 0;
        }
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, NearModel_IsSmall);
#endif

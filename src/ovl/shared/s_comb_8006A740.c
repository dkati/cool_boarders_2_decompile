typedef struct {
    s32 timer;
    s32 dir;
    s16 state;
    s16 unkA;
} S8006A740;

#ifdef NON_MATCHING
/* Steering input with a short hold: returns the steering to use */
s32 s_comb_8006A740(S8006A740 *s, s32 in, s32 l, s32 r, s32 on) {
    if (on) {
        if (s->state == 0) {
            if (in != 0 && ((in > 0 && l == 0) || (in < 0 && r == 0))) {
                s->timer = 30;
                s->dir = in;
            }
            if (s->dir != 0 && ((s->dir > 0 && r != 0) || (s->dir < 0 && l != 0))) {
                s->state = -1;
            }
        }
        if (s->state != 0) {
            if (s->dir > 0 && l != 0) {
                s->state = -2;
            } else if (s->dir < 0 && r != 0) {
                s->state = -2;
            } else {
                s->state = -1;
            }
        }
    } else if (s->timer > 0 && s->state == -2) {
        s->unkA = -1;
        in = s->dir + s->dir / 2;
    }
    if (s->timer > 0) {
        s->timer--;
    } else {
        s->timer = 0;
    }
    if (!on || s->timer == 0) {
        s->timer = 0;
        s->state = 0;
        s->dir = 0;
    }
    return in;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006A740);
#endif

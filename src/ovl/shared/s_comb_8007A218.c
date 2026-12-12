typedef struct {
    s16 x, y, z, pad;
    s32 dx, dz; /* 0x8, how fast it drifts */
    s32 size;   /* 0x10 */
} S8007A218_P;
typedef struct {
    S8007A218_P *p;
    s32 n;    /* 0x4 */
    s32 cur;  /* 0x8, the newest one */
    s16 size; /* 0xC */
    s16 x, z; /* 0xE, the last move */
    s16 kind; /* 0x12 */
} S8007A218;

#ifdef NON_MATCHING
/* Add a puff to the rider's snow spray t and move the others: the rider
   moved by (x, y, z). kind 0 = none (the spray fades), 1 = riding, 2 =
   carving (bigger). Drawn by s_comb_8007A648. */
void s_comb_8007A218(S8007A218 *t, s32 x, s32 y, s32 z, s32 kind) {
    s32 dx = x, dz = z;
    s32 old = t->cur;
    s32 i, size;
    S8007A218_P *p;

    if (t->kind != 0 || kind == 0) {
        dx = x - t->x;
        dz = z - t->z;
    }
    t->cur = (old + 1) % t->n;
    for (i = 0; i < t->n; i++) {
        if ((t->cur + i) % t->n == 0) {
            p = &t->p[t->cur];
            p->x = dx;
            p->y = 0;
            p->z = dz;
            size = 0;
            if (kind == 1 || kind == 2) {
                p->dx = dx;
                p->dz = dz;
                size = SquareRoot0(x * x + y * y + z * z) * kind + SquareRoot0(dx * dx + dz * dz) * 8;
            } else if (kind == 0) {
                p->dx = 0;
                p->dz = 0;
                size = t->p[old].size >> 1;
            }
            if (size < t->size) {
                size = (size + t->size * 3) / 4;
            }
            if (size > 0x300) {
                size = 0x300;
            }
            t->size = size;
            p->size = (s16)size;
        } else {
            p = &t->p[i];
            p->x -= x + p->dx * 8;
            p->y -= y;
            p->z -= z + p->dz * 8;
        }
    }
    t->x = x;
    t->z = z;
    t->kind = kind;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007A218);
#endif

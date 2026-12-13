
#ifdef NON_MATCHING
/* Add a puff to the rider's snow spray t and move the others: the rider
   moved by (x, y, z). kind 0 = none (the spray fades), 1 = riding, 2 =
   carving (bigger). Drawn by SnowSpray_Draw. */
void SnowSpray_Add(SnowSpray *t, s32 x, s32 y, s32 z, s32 kind) {
    s32 dx = x, dz = z;
    s32 old = t->newest;
    s32 i, size;
    SnowPuff *p;

    if (t->kind != 0 || kind == 0) {
        dx = x - t->x;
        dz = z - t->z;
    }
    t->newest = (old + 1) % t->count;
    for (i = 0; i < t->count; i++) {
        if ((t->newest + i) % t->count == 0) {
            p = &t->items[t->newest];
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
                size = t->items[old].size >> 1;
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
            p = &t->items[i];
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
INCLUDE_ASM(OVL_ASM_DIR, SnowSpray_Add);
#endif

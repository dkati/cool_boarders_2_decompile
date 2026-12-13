typedef struct {
    s32 x, y, z;
} MidPoint;

/* The point n/(n+m) of the way from a to b */
void Vector_Between(MidPoint *a, MidPoint *b, s32 n, s32 m, MidPoint *out) {
    s32 t = n + m;

    out->x = a->x + (b->x - a->x) * n / t;
    out->y = a->y + (b->y - a->y) * n / t;
    out->z = a->z + (b->z - a->z) * n / t;
}

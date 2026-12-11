typedef struct {
    s32 x, y, z;
} S800955F0;

/* The point n/(n+m) of the way from a to b */
void s_comb_800955F0(S800955F0 *a, S800955F0 *b, s32 n, s32 m, S800955F0 *out) {
    s32 t = n + m;

    out->x = a->x + (b->x - a->x) * n / t;
    out->y = a->y + (b->y - a->y) * n / t;
    out->z = a->z + (b->z - a->z) * n / t;
}

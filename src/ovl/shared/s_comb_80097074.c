typedef struct {
    s32 w[4];
} S80097074;
extern S80097074 sd_comb_800A5AB0;
extern S80097074 sd_comb_800A5AC0;
extern S80097074 sd_comb_800A5AD0;

/* Set any of three 16-byte settings (NULL = leave as it is) */
void s_comb_80097074(S80097074 *a, S80097074 *b, S80097074 *c) {
    if (a != NULL) {
        sd_comb_800A5AB0 = *a;
    }
    if (b != NULL) {
        sd_comb_800A5AC0 = *b;
    }
    if (c != NULL) {
        sd_comb_800A5AD0 = *c;
    }
}

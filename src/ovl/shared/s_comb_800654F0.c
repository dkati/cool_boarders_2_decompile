typedef struct {
    s32 unk0;
    u8 pad4[0x18];
    s32 unk1C;
    u8 pad20[0x28];
    s32 id; /* 0x48, 0 = free */
} S800654F0_O;
typedef struct {
    s32 unk0;
    S800654F0_O *o;
    u8 pad8[0x10];
} S800654F0_E; /* 0x18 */
typedef struct {
    S800654F0_E *items;
    s32 count;
} S800654F0;

#ifdef NON_MATCHING
/* Take the first free object for id. Sets status flags when none is free
   (2) or when more than one was (0x10, count in the top half). */
void *s_comb_800654F0(S800654F0 *l, s32 id, s32 a, s32 b) {
    S800654F0_E *e = l->items;
    s32 n = l->count;
    S800654F0_O *o;
    s32 i;
    s32 k;
    s32 f;

    for (i = 0; i < n; i++) {
        if (e[i].o->id == 0) {
            break;
        }
    }
    if (i < n) {
        o = e[i].o;
        o->id = id;
        o->unk0 = 0;
        o->unk1C += a + b;
        k = 1;
        for (i++; i < n; i++) {
            if (e[i].o->id == 0) {
                k++;
            }
        }
        if (k < 2) {
            return o;
        }
        o = NULL;
        f = sd_comb_800A5AE4 | 0x10;
        f |= k << 16;
    } else {
        o = NULL;
        f = sd_comb_800A5AE4 | 2;
    }
    sd_comb_800A5AE4 = f;
    return o;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800654F0);
#endif

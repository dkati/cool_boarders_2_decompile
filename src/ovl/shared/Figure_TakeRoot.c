typedef struct {
    s32 unk0;
    u8 pad4[0x18];
    s32 unk1C;
    u8 pad20[0x28];
    s32 unk48; /* the coordinate system it hangs on (4-byte pointer), 0 = free */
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
/* Take the first free object and hang it on coord. Sets status flags when none is free
   (2) or when more than one was (0x10, count in the top half). */
void *Figure_TakeRoot(S800654F0 *l, void *coord, s32 a, s32 b) {
    S800654F0_E *e = l->items;
    s32 n = l->count;
    S800654F0_O *o;
    s32 i;
    s32 k;
    s32 f;

    for (i = 0; i < n; i++) {
        if (e[i].o->unk48 == 0) {
            break;
        }
    }
    if (i < n) {
        o = e[i].o;
        o->unk48 = TO32(coord);
        o->unk0 = 0;
        o->unk1C += a + b;
        k = 1;
        for (i++; i < n; i++) {
            if (e[i].o->unk48 == 0) {
                k++;
            }
        }
        if (k < 2) {
            return o;
        }
        o = NULL;
        f = g_RaceFlags | 0x10;
        f |= k << 16;
    } else {
        o = NULL;
        f = g_RaceFlags | 2;
    }
    g_RaceFlags = f;
    return o;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_TakeRoot);
#endif

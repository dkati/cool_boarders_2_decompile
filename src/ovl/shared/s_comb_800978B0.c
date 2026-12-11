typedef struct {
    s32 unk0;
    void *coord;
    u8 pad8[0xC];
    s32 id; /* -1 = free */
} S800978B0_E; /* 0x18 */
typedef struct {
    S800978B0_E *items;
    s32 count;
    s32 max;
} S800978B0;

/* The slot with this id, or the first free one (taken for id). NULL if full. */
S800978B0_E *s_comb_800978B0(S800978B0 *l, s32 id) {
    S800978B0_E *p = l->items;
    s32 i;

    for (i = 0; i < l->count; i++, p++) {
        if (p->id == -1 || p->id == id) {
            break;
        }
    }
    if (i >= l->max) {
        p = NULL;
    } else if (p->id == -1) {
        if (i >= l->count) {
            p = &l->items[l->count++];
        }
        p->id = id;
        p->unk0 = 0;
        GsInitCoordinate2(NULL, p->coord);
    }
    return p;
}

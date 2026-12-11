typedef struct {
    u8 pad0[0xC];
    s32 n;
} S80097A18_H;
typedef struct {
    s32 unk0;
    s32 unk4;
    S80097A18_H *unk8;
    s32 unkC;
    s32 unk10;
    s32 id;
} S80097A18_E; /* 0x18 */
typedef struct {
    S80097A18_E *items;
    s32 count;
} S80097A18;

#ifdef NON_MATCHING
/* Swap the entry at the place of id (in ids) with the entry named id2 */
void s_comb_80097A18(S80097A18 *l, s32 *ids, s32 id2, s32 id) {
    s32 n = l->items->unk8->n;
    S80097A18_E *a;
    S80097A18_E *b;
    S80097A18_E t;
    s32 i;

    for (i = 0; i < n; i++) {
        if (id == ids[i]) {
            break;
        }
    }
    if (i < n) {
        b = l->items;
        a = &b[i];
        for (i = 0; i < l->count; i++, b++) {
            if (id2 == b->id) {
                break;
            }
        }
        if (i == l->count) {
            b = NULL;
        }
        t = *a;
        a->unk0 = b->unk0;
        a->unk4 = b->unk4;
        a->id = b->id;
        b->unk0 = t.unk0;
        b->unk4 = t.unk4;
        b->id = t.id;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80097A18);
#endif

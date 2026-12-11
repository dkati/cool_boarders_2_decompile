typedef struct {
    u8 pad0[0x44];
    s32 unk44;
    u8 pad48[8];
} S80096FA8_D; /* 0x50 */
typedef struct {
    s32 flags;
    S80096FA8_D *data;
    s32 unk8, unkC, unk10;
    s32 id;
} S80096FA8_E; /* 0x18 */
typedef struct {
    S80096FA8_E *items;
    s32 count;
    s32 max;
} S80096FA8;
extern void s_comb_800968B4();

#ifdef NON_MATCHING
/* Set up a list of n objects for a model and link them to it */
void s_comb_80096FA8(S80096FA8 *l, S80096FA8_E *items, S80096FA8_D *data, s32 v, s32 n, u32 model) {
    S80096FA8_E *e = items;
    s32 i;

    l->count = 0;
    l->items = items;
    l->max = n;
    for (i = 0; i < n; i++) {
        e->flags = 0x80000000;
        e->data = data;
        data->unk44 = v;
        e->unk8 = 0;
        e->unkC = 0;
        e->unk10 = 0;
        e->id = -1;
        e++;
        data++;
        v += 0x28;
    }
    GsLinkObject3(model, items);
    for (i = 0; i < n; i++) {
        if (items->unk8 != 0) {
            s_comb_800968B4(items);
        }
        items++;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80096FA8);
#endif

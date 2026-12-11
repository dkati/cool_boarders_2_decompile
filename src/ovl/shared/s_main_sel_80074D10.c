typedef struct {
    u8 pad0[0x44];
    s32 unk44;
    u8 pad48[8];
} S80074D10_D; /* 0x50 */
typedef struct {
    s32 flags;
    S80074D10_D *data;
    s32 unk8;
    s32 id;
} S80074D10_E; /* 0x10 */
typedef struct {
    S80074D10_E *items;
    s32 count;
    s32 max;
} S80074D10;

void s_main_sel_80074D10(S80074D10 *l, S80074D10_E *items, S80074D10_D *data, s32 v, s32 max) {
    s32 i;

    l->count = 0;
    l->items = items;
    l->max = max;
    for (i = 0; i < max; i++) {
        items->flags = 0x80000000;
        items->data = data;
        data->unk44 = v;
        items->unk8 = 0;
        items->id = -1;
        items++;
        data++;
        v += 0x28;
    }
}

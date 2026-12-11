typedef struct {
    s16 unk0, unk2, unk4;
    s16 pad6;
    s32 unk8, unkC, unk10;
} S8007ABC8_E; /* 0x14 */
typedef struct {
    S8007ABC8_E *items;
    s32 count;
    s32 unk8;
    s16 unkC, unkE, unk10, unk12;
} S8007ABC8;

void s_comb_8007ABC8(S8007ABC8 *l) {
    s32 i;

    l->unk8 = 0;
    l->unkC = 0;
    l->unk10 = 0;
    l->unkE = 0;
    l->unk12 = 1;
    for (i = 0; i < l->count; i++) {
        l->items[i].unk0 = l->items[i].unk2 = l->items[i].unk4 = 0;
        l->items[i].unk8 = l->items[i].unkC = 0;
        l->items[i].unk10 = 0;
    }
}

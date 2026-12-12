/* Set up figure o: its model, its 100 animations and the parts, and start
   animation 1. alt = the second set of animations, picked by a table. */
static void s_comb_80065278_set(S80065428 *o, s32 pos, u8 *model, s32 alt, s32 *tab0, s32 *tab1, u8 *order) {
    s32 from = 0, to = 100;
    s32 i;
    u8 *a;

    if (alt == 0) {
        from = -120;
        to = 120;
        for (i = 1; i <= 100; i++) {
            o->lists[i] = ((void ***)sd_comb_800A4A98)[i];
        }
    } else {
        for (i = 1; i <= 100; i++) {
            o->lists[i] = ((void ***)sd_comb_800A4A9C)[order[i]];
        }
    }
    o->unk4DC = -1;
    o->unk4E0 = -1;
    o->unk4E8 = 1;
    o->model = model;
    o->unk1B0 = alt == 0 ? tab0 : tab1;
    o->unk4E4 = 0;
    s_comb_80096FA8(o, o->items, o->data, o->unk18, 0x20, model);
    for (i = 1; i <= 100; i++) {
        a = (u8 *)o->lists[i];
        o->count[i] = *(s32 *)(a + 4);
        o->start[i] = *(s32 *)(*(u8 **)(a + 8) + 4);
        o->lists[i] = (void **)(a + 8);
    }
    s_comb_80065428(o, pos, 1, from, to);
}

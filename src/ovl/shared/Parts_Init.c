extern void Model_SetUpPackets();

#ifdef NON_MATCHING
/* Set up a list of n objects for a model and link them to it */
void Parts_Init(PartList *l, FigurePart *items, Coord2 *data, u8 *v, s32 n, u8 *model) {
    FigurePart *e = items;
    s32 i;

    l->count = 0;
    l->items = items;
    l->max = n;
    for (i = 0; i < n; i++) {
        e->attribute = 0x80000000;
        e->coord = TO32(data);
        data->param = TO32(v);
        e->model = 0;
        e->packets = 0;
        e->number = 0;
        e->id = -1;
        e++;
        data++;
        v += 0x28;
    }
    GsLinkObject3(model, items);
    for (i = 0; i < n; i++) {
        if (items->model != 0) {
            Model_SetUpPackets((u32 *)items);
        }
        items++;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_Init);
#endif


void Parts_Init2(SceneList *l, SceneObject *items, Coord2 *data, u8 *v, s32 max) {
    s32 i;

    l->count = 0;
    l->items = items;
    l->max = max;
    for (i = 0; i < max; i++) {
        items->attribute = 0x80000000;
        items->coord = TO32(data);
        data->param = TO32(v);
        items->model = 0;
        items->id = -1;
        items++;
        data++;
        v += 0x28;
    }
}

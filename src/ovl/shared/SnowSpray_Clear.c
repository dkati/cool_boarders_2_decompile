
void SnowSpray_Clear(SnowSpray *l) {
    s32 i;

    l->newest = 0;
    l->size = 0;
    l->z = 0;
    l->x = 0;
    l->kind = 1;
    for (i = 0; i < l->count; i++) {
        l->items[i].x = l->items[i].y = l->items[i].z = 0;
        l->items[i].dx = l->items[i].dz = 0;
        l->items[i].size = 0;
    }
}

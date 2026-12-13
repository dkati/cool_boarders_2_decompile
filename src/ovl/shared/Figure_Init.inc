/* Set up figure o: its model, its 100 animations and the parts, and start
   animation 1. alt = the second set of animations, picked by a table. */
static void Figure_InitWith(Figure *o, void *pos, u8 *model, s32 alt, s32 *tab0, s32 *tab1, u8 *order) {
    s32 from = 0, to = 100;
    s32 i;
    u8 *a;

    if (alt == 0) {
        from = -120;
        to = 120;
        for (i = 1; i <= 100; i++) {
            o->lists[i] = FROM32(s32 *, ((s32 *)g_Animations)[i]);
        }
    } else {
        for (i = 1; i <= 100; i++) {
            o->lists[i] = FROM32(s32 *, ((s32 *)g_Animations2nd)[order[i]]);
        }
    }
    o->framesLeft = -1;
    o->pose = -1;
    o->play = 1;
    o->model = model;
    o->partNumbers = alt == 0 ? tab0 : tab1;
    o->frame = 0;
    Parts_Init(&o->list, o->items, o->data, o->params, 0x20, model);
    for (i = 1; i <= 100; i++) {
        a = (u8 *)o->lists[i];
        o->count[i] = *(s32 *)(a + 4);
        o->start[i] = FROM32(s32 *, *(s32 *)(a + 8))[1];
        o->lists[i] = (s32 *)(a + 8);
    }
    Figure_Start(o, pos, 1, from, to);
}

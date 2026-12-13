extern void Figure_Start();
extern void Parts_Init();
extern void ***g_RacerAnimations;
extern u8 **g_RacerModels;
extern s32 g_RacerPartNumbers[];

#ifdef NON_MATCHING
/* Set up figure o: model `which`, its 100 animations and the parts, and
   start animation 1 */
void Figure_Init(S80065428 *o, void *pos, s32 which, s32 alt) {
    u8 *model = g_RacerModels[which];
    s32 i;
    u8 *a;

    for (i = 1; i <= 100; i++) {
        o->lists[i] = g_RacerAnimations[i];
    }
    o->unk4DC = -1;
    o->unk4E0 = -1;
    o->unk4E8 = 1;
    o->model = model;
    o->unk1B0 = g_RacerPartNumbers;
    o->unk4E4 = 0;
    Parts_Init(o, o->items, o->data, o->params, 0x20, model);
    for (i = 1; i <= 100; i++) {
        a = (u8 *)o->lists[i];
        o->count[i] = *(s32 *)(a + 4);
        o->start[i] = *(s32 *)(*(u8 **)(a + 8) + 4);
        o->lists[i] = (void **)(a + 8);
    }
    Figure_Start(o, pos, 1, -120, 120);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Init);
#endif

extern void Figure_Start();
extern void Parts_Init();
extern s32 *g_RacerAnimations;
extern s32 *g_RacerModels;
extern s32 g_RacerPartNumbers[];

#ifdef PORT
u8 *port_guest_order(void); /* port/rival_guests.h */
#endif

#ifdef NON_MATCHING
/* Set up figure o: model `which`, its 100 animations and the parts, and
   start animation 1 */
void Figure_Init(Figure *o, void *pos, s32 which, s32 alt) {
    u8 *model = FROM32(u8 *, g_RacerModels[which]);
    s32 i;
    u8 *a;

    for (i = 1; i <= 100; i++) {
        o->lists[i] = FROM32(s32 *, g_RacerAnimations[i]);
    }
#ifdef PORT /* Snowman: the second set of animations, as Figure_InitWith has it */
    if (alt != 0) {
        for (i = 1; i <= 100; i++) {
            o->lists[i] = FROM32(s32 *, g_RacerAnimations2nd[port_guest_order()[i]]);
        }
    }
#endif
    o->framesLeft = -1;
    o->pose = -1;
    o->play = 1;
    o->model = model;
    o->partNumbers = g_RacerPartNumbers;
#ifdef PORT
    if (alt != 0) {
        o->partNumbers += 12;
    }
#endif
    o->frame = 0;
    Parts_Init(&o->list, o->items, o->data, o->params, 0x20, model);
    for (i = 1; i <= 100; i++) {
        a = (u8 *)o->lists[i];
        o->count[i] = *(s32 *)(a + 4);
        o->start[i] = FROM32(s32 *, *(s32 *)(a + 8))[1];
        o->lists[i] = (s32 *)(a + 8);
    }
#ifdef PORT
    if (alt != 0) {
        Figure_Start(o, pos, 1, 0, 100);
        return;
    }
#endif
    Figure_Start(o, pos, 1, -120, 120);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Init);
#endif

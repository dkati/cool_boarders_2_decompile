extern CourseLengths g_CourseLengths; /* per course */
extern BaseSpeeds g_BaseSpeeds; /* base speed per set, course, rider kind */
extern RiderPathTable g_RiderPaths; /* per set, course, rider kind */
extern CourseSpeeds g_CourseSpeedPercents; /* speed percent per course */
extern u8 g_RiderSkills[];     /* 16 bytes per rider kind */
extern s32 g_HardMode;
extern void *Heap_Alloc(u32 size);
extern s16 Board_SetSpeeds();
extern void Figure_Init();

#ifdef PORT
u8 *port_rival_skills(s32 player); /* port/rivals.c */
#endif

#ifdef NON_MATCHING
/* Fill a start record for a rider of kind `kind` (negative: the mirror
   kind ~kind, record flag -kind) on the current course: course tables,
   speed, start slot (kinds 5 and 6 have fixed slots 12 and 13), fixed
   start `fixed` (0: none) and the start position worked out in a
   0x4F4-byte scratch block from a5..a7 */
void Rider_FillStart(RiderStart *rec, s32 a1, s32 kind, s32 slot, s32 fixed, void *a5, void *a6, void *a7) {
    CourseLengths ta = g_CourseLengths;
    BaseSpeeds tb = g_BaseSpeeds;
    RiderPathTable tc = g_RiderPaths;
    CourseSpeeds td = g_CourseSpeedPercents;
    s16 course = g_Race->course;
    BoardSpeeds *ln = &rec->speeds;
    Figure *w = Heap_Alloc(sizeof(Figure));
    s32 k = (s8)kind;
    s32 neg, v, spd;

    if (k >= 0) {
        neg = 0;
    } else {
        neg = -k;
        k = ~k;
    }
    v = tc.v[g_HardMode][course][k];
    spd = tb.v[g_HardMode][course][k];
    rec->piece = 1;
    rec->unused2 = 0xFF;
    rec->skills = g_RiderSkills + k * 0x10;
#ifdef PORT
    if (port_rival_skills(neg != 0) != NULL) {
        rec->skills = port_rival_skills(neg != 0);
    }
#endif
    rec->place = neg + 1;
    rec->time = -1;
    rec->who = k;
    rec->control = neg;
    rec->sound = 0;
    if (k == 5) {
        slot = 0xC;
    }
    if (k == 6) {
        slot = 0xD;
    }
    ln->board = slot;
    ln->turnHeld = 0;
    ln->edgeHeld = 0;
    Board_SetSpeeds(ln, 0, neg);
    rec->path = v;
    *(u16 *)&rec->end = ta.v[course];
    rec->unused6C = 0;
    rec->count = 0;
    rec->pace = 0x1E;
    rec->total = spd * td.v[course] / 100;
    rec->delay = fixed != 0 ? fixed : -1;
    w->items = a5;
    w->data = a6;
    w->params = a7;
    Figure_Init(w, 0, a1, -(k == 6));
    rec->list.items = w->list.items;
    rec->list.count = w->list.count;
    rec->list.max = w->list.max;
    rec->model = w->model;
    rec->rootHeight = w->rootHeight;
    rec->root = w->root;
    Heap_Free(w);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_FillStart);
#endif

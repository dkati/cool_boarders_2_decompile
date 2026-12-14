/* for: bp free hp omt sbc1 sbc2 tm */
extern CourseLengths g_CourseLengths2; /* per course */
extern BaseSpeeds g_BaseSpeeds2; /* base speed per set, course, rider kind */
extern RiderPathTable g_RiderPaths2; /* per set, course, rider kind */
extern CourseSpeeds g_CourseSpeedPercents2; /* speed percent per course */
#ifdef OVL_FREE
#define START_KINDS g_RiderSkills
#else
#define START_KINDS g_RiderSkills2
#endif
extern u8 START_KINDS[];     /* 16 bytes per rider kind */
extern s32 g_HardMode2;
extern void *Heap_Alloc(u32 size);
extern s16 Board_SetSpeeds();
extern void Figure_Init();
#ifdef OVL_SBC2
extern s16 *g_PathLengths[10]; /* per course: length of each route */
#endif

#ifdef PORT
u8 *port_rival_skills(s32 player); /* port/rivals.c */
s32 port_guest_speeds(void);       /* port/rival_guests.h */
#endif
#if defined(PORT) && defined(OVL_SBC1)
#define OWN_MOVES(player) -((player) && g_Animations2nd != NULL)
#elif defined(PORT) && defined(OVL_SBC2)
#define OWN_MOVES(player) -((player) && g_RacerAnimations2nd != NULL)
#else
#define OWN_MOVES(player) 0
#endif

#ifdef NON_MATCHING
/* Fill a start record for a rider of kind `kind` (negative: the mirror
   kind ~kind, record flag -kind) on the current course: course tables,
   speed, start slot (kinds 5 and 6 have fixed slots 12 and 13), fixed
   start `fixed` (0: none) and the start position worked out in a
   0x4F4-byte scratch block from a5..a7 */
void Rider_FillStart2(RiderStart *rec, s32 a1, s32 kind, s32 slot, s32 fixed, void *a5, void *a6, void *a7) {
    CourseLengths ta = g_CourseLengths2;
    BaseSpeeds tb = g_BaseSpeeds2;
    RiderPathTable tc = g_RiderPaths2;
    CourseSpeeds td = g_CourseSpeedPercents2;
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
    v = tc.v[g_HardMode2][course][k];
    spd = tb.v[g_HardMode2][course][k];
    rec->piece = 1;
    rec->unused2 = 0xFF;
    rec->skills = START_KINDS + k * 0x10;
#ifdef PORT
#ifdef OVL_SBC2 /* the others are the computer's */
    if (neg == 0 && port_rival_skills(0) != NULL) {
#else
    if (port_rival_skills(neg != 0) != NULL) {
#endif
        rec->skills = port_rival_skills(neg != 0);
    }
#endif
    rec->place = neg + 1;
    rec->time = -1;
    rec->who = k;
    rec->control = neg;
    rec->sound = 0;
#if !defined(OVL_SBC1) && !defined(OVL_SBC2)
    if (k == 5) {
        slot = 0xC;
    }
    if (k == 6) {
        slot = 0xD;
    }
#elif defined(PORT) /* the boards of Gray and Snowman */
    if (neg == 0 && port_guest_speeds() >= 0) {
        slot = port_guest_speeds();
    }
#endif
    ln->board = slot;
    ln->turnHeld = 0;
    ln->edgeHeld = 0;
    Board_SetSpeeds(ln, 0, neg);
    rec->path = v;
    *(u16 *)&rec->end = ta.v[course];
    rec->unused6C = 0;
    rec->count = 0;
    rec->total = spd * td.v[course] / 100;
#ifdef OVL_SBC2
    rec->pace = (s32)((u32)(rec->total * 30) / g_PathLengths[course][rec->path]) / 1000
                           - 1 + rand() % 2;
#else
    rec->pace = 0x1E;
#endif
    rec->delay = fixed != 0 ? fixed : -1;
    w->items = a5;
    w->data = a6;
    w->params = a7;
#if defined(OVL_SBC1)
    Figure_Init(w, 0, neg != 0, OWN_MOVES(neg == 0));
#elif defined(OVL_SBC2)
    Figure_Init(w, 0, k + 1, OWN_MOVES(neg == 0));
#elif defined(OVL_FREE)
    Figure_Init(w, 0, a1 >= 2 && a1 < 4 ? a1 : neg != 0, -(k == 6));
#else
    Figure_Init(w, 0, neg != 0, -(k == 6));
#endif
    rec->list.items = w->list.items;
    rec->list.count = w->list.count;
    rec->list.max = w->list.max;
    rec->model = w->model;
    rec->rootHeight = w->rootHeight;
    rec->root = w->root;
    Heap_Free(w);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_FillStart2);
#endif
#undef START_KINDS

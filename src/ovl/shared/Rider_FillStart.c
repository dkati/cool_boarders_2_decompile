typedef struct { u16 v[16]; } S8006457C_A;
typedef struct { s32 v[2][10][8]; } S8006457C_B;
typedef struct { s16 v[2][10][8]; } S8006457C_C;
typedef struct { s16 v[10]; } S8006457C_D;
extern S8006457C_A g_CourseLengths; /* per course */
extern S8006457C_B g_BaseSpeeds; /* base speed per set, course, rider kind */
extern S8006457C_C g_RiderPaths; /* per set, course, rider kind */
extern S8006457C_D g_CourseSpeedPercents; /* speed percent per course */
extern u8 g_RiderSkills[];     /* 16 bytes per rider kind */
extern s32 g_HardMode;
extern void *Heap_Alloc(u32 size);
extern s16 Board_SetSpeeds();
extern void Figure_Init();

#ifdef NON_MATCHING
/* Fill a start record for a rider of kind `kind` (negative: the mirror
   kind ~kind, record flag -kind) on the current course: course tables,
   speed, start slot (kinds 5 and 6 have fixed slots 12 and 13), fixed
   start `fixed` (0: none) and the start position worked out in a
   0x4F4-byte scratch block from a5..a7 */
void Rider_FillStart(RiderStart *rec, s32 a1, s32 kind, s32 slot, s32 fixed, void *a5, void *a6, void *a7) {
    S8006457C_A ta = g_CourseLengths;
    S8006457C_B tb = g_BaseSpeeds;
    S8006457C_C tc = g_RiderPaths;
    S8006457C_D td = g_CourseSpeedPercents;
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
    rec->unk2 = 0xFF;
    rec->skills = g_RiderSkills + k * 0x10;
    rec->place = neg + 1;
    rec->time = -1;
    rec->who = k;
    rec->unk5A = neg;
    rec->unk5B = 0;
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
    rec->unk6C = 0;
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

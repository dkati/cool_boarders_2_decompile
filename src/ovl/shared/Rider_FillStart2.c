/* for: bp free hp omt sbc1 sbc2 tm */
typedef struct { u16 v[16]; } S80063510_A;
typedef struct { s32 v[2][10][8]; } S80063510_B;
typedef struct { s16 v[2][10][8]; } S80063510_C;
typedef struct { s16 v[10]; } S80063510_D;
extern S80063510_A g_CourseLengths2; /* per course */
extern S80063510_B g_BaseSpeeds2; /* base speed per set, course, rider kind */
extern S80063510_C g_RiderPaths2; /* per set, course, rider kind */
extern S80063510_D g_CourseSpeedPercents2; /* speed percent per course */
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
extern s16 *g_PathLengths[]; /* per course: length of each route */
#endif

#ifdef NON_MATCHING
/* Fill a start record for a rider of kind `kind` (negative: the mirror
   kind ~kind, record flag -kind) on the current course: course tables,
   speed, start slot (kinds 5 and 6 have fixed slots 12 and 13), fixed
   start `fixed` (0: none) and the start position worked out in a
   0x4F4-byte scratch block from a5..a7 */
void Rider_FillStart2(u8 *rec, s32 a1, s32 kind, s32 slot, s32 fixed, void *a5, void *a6, void *a7) {
    S80063510_A ta = g_CourseLengths2;
    S80063510_B tb = g_BaseSpeeds2;
    S80063510_C tc = g_RiderPaths2;
    S80063510_D td = g_CourseSpeedPercents2;
    s16 course = g_Race->course;
    u8 *ln = rec + 4;
    u8 *w = Heap_Alloc(0x4F4);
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
    *(s16 *)(rec + 0) = 1;
    rec[2] = 0xFF;
    *(u8 **)(rec + 0x54) = START_KINDS + k * 0x10;
    *(s16 *)(rec + 0x58) = neg + 1;
    *(s16 *)(rec + 0x66) = -1;
    rec[3] = k;
    rec[0x5A] = neg;
    rec[0x5B] = 0;
#if !defined(OVL_SBC1) && !defined(OVL_SBC2)
    if (k == 5) {
        slot = 0xC;
    }
    if (k == 6) {
        slot = 0xD;
    }
#endif
    *(s32 *)(ln + 0) = slot;
    *(s32 *)(ln + 0x44) = 0;
    *(s32 *)(ln + 0x48) = 0;
    Board_SetSpeeds(ln, 0, neg);
    *(s16 *)(rec + 0x5E) = v;
    *(u16 *)(rec + 0x5C) = ta.v[course];
    *(s32 *)(rec + 0x6C) = 0;
    *(s16 *)(rec + 0x62) = 0;
    *(s32 *)(rec + 0x68) = spd * td.v[course] / 100;
#ifdef OVL_SBC2
    *(s16 *)(rec + 0x60) = (s32)((u32)(*(s32 *)(rec + 0x68) * 30) / g_PathLengths[course][*(s16 *)(rec + 0x5E)]) / 1000
                           - 1 + rand() % 2;
#else
    *(s16 *)(rec + 0x60) = 0x1E;
#endif
    *(s16 *)(rec + 0x64) = fixed != 0 ? fixed : -1;
    *(void **)(w + 0x10) = a5;
    *(void **)(w + 0x14) = a6;
    *(void **)(w + 0x18) = a7;
#if defined(OVL_SBC1)
    Figure_Init(w, 0, neg != 0, 0);
#elif defined(OVL_SBC2)
    Figure_Init(w, 0, k + 1, 0);
#elif defined(OVL_FREE)
    Figure_Init(w, 0, a1 >= 2 && a1 < 4 ? a1 : neg != 0, -(k == 6));
#else
    Figure_Init(w, 0, neg != 0, -(k == 6));
#endif
    *(s32 *)(rec + 0x70) = *(s32 *)(w + 0);
    *(s32 *)(rec + 0x74) = *(s32 *)(w + 4);
    *(s32 *)(rec + 0x78) = *(s32 *)(w + 8);
    *(s32 *)(rec + 0x7C) = *(s32 *)(w + 0xC);
    *(u16 *)(rec + 0x1284) = *(u16 *)(w + 0x4EC);
    *(s32 *)(rec + 0x1280) = *(s32 *)(w + 0x4F0);
    Heap_Free(w);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_FillStart2);
#endif
#undef START_KINDS

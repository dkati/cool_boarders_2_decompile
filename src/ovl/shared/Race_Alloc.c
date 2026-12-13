/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#if OVL_RIDER == 0
#define RA_BLOCKS g_Cameras
#define RA_BUFS g_DrawTableMemory
#else
#define RA_BLOCKS g_Cameras2
#define RA_BUFS g_DrawTableMemory2
#endif
#ifdef OVL_SBC1
#define RA_SPRAY_COL g_DarkSprayColour2
#define RA_STRIPS g_RiderStrips2
#else
#define RA_SPRAY_COL g_DarkSprayColour
#define RA_STRIPS g_RiderStrips
#endif
#if defined(OVL_VS)
#define RA_SKY_COL g_SkyColours
#elif defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT)
#define RA_SKY_COL g_BackColours2
#else
#define RA_SKY_COL g_BackColours
#endif
#if defined(OVL_SBC1)
#define RA_SKY_TURN g_SkyTurns2
#elif defined(OVL_SBC2)
#define RA_SKY_TURN g_SkyTurns3
#else
#define RA_SKY_TURN g_SkyTurns
#endif
#if defined(OVL_SBC1) || defined(OVL_SBC2)
#define RA_COURSE g_SetupBlock.stage
#else
#define RA_COURSE g_Race->course
#endif
#if defined(OVL_HP) || defined(OVL_VS)
#define RA_LIST 1
#else
#define RA_LIST 8
#endif
#ifdef OVL_VS
#define RA_VIEWS 2
extern void *g_ViewMemory1, *g_ViewMemory2;
#else
#define RA_VIEWS 1
#endif
#if defined(OVL_COMB) || defined(OVL_VS)
extern s32 g_MatchRule, g_MatchWinner;
#endif
typedef struct {
    s16 a, el;
} SkyTurn;
extern CVECTOR RA_SPRAY_COL;       /* colour of the snow spray on course 6 */
extern void *RA_BLOCKS[RIDERS];       /* per rider: 0x1B8-byte block */
extern u8 RA_STRIPS[];          /* per rider: three 0x300/0xA00 buffers */
extern void *RA_BUFS[RA_VIEWS][2];   /* per rider: two 0x20C0-byte buffers */
extern SkyColours RA_SKY_COL[]; /* per course: what the screen is cleared with, colour of the sky */
extern SkyTurn RA_SKY_TURN[]; /* per course: which way the sky is turned */
extern u8 *g_Riders[RIDERS];     /* the riders (RIDER_SIZE bytes each) */
extern void *g_PiecesDrawn;
extern s16 g_BackCourse;
extern void *Heap_Alloc();
extern void *SnowSpray_Create();
extern void SnowSpray_Clear();
extern void Figure_Init();

#ifdef NON_MATCHING
/* Allocate the race: the rider and its blocks and buffers, its list, the
   work area, then make the sky. 0 when memory runs out, else -1. */
s32 Race_Alloc(void) {
    s16 mode = g_Race->rider;
    s16 course = RA_COURSE;
    CVECTOR col = RA_SPRAY_COL;
    u8 *r;
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        g_Riders[i] = Heap_Alloc(RIDER_SIZE);
        RA_BLOCKS[i] = Heap_Alloc(0x1B8);
        if (g_Riders[i] == NULL || RA_BLOCKS[i] == NULL) {
            return 0;
        }
        r = g_Riders[i];
        *(void **)(r + RIDER_SPRAY) = SnowSpray_Create(RA_LIST, g_Race->course == 6 ? &col : NULL);
        SnowSpray_Clear(*(void **)(g_Riders[i] + RIDER_SPRAY));
        *(u8 **)(g_Riders[i] + 0x1F4) = RA_STRIPS + i * 0x1288;
        *(u8 **)(g_Riders[i] + 0x1F8) = RA_STRIPS + 0x300 + i * 0x1288;
        *(u8 **)(g_Riders[i] + 0x1FC) = RA_STRIPS + 0xD00 + i * 0x1288;
        r = g_Riders[i];
#if defined(OVL_SBC2)
        Figure_Init(r + RIDER_FIGURE, r + RIDER_BOARD_COORD, i == 0 ? mode + 1 : i == 1 ? 8 : 7, 0);
#elif defined(OVL_SBC1)
        Figure_Init(r + RIDER_FIGURE, r + RIDER_BOARD_COORD, i != 0, 0);
#else
        Figure_Init(r + RIDER_FIGURE, r + RIDER_BOARD_COORD, i != 0,
                        -((i == 0 ? mode : *(s16 *)((u8 *)g_Race + 0xA)) == 6));
#endif
    }
    for (i = 0; i < RA_VIEWS; i++) {
        RA_BUFS[i][0] = Heap_Alloc(0x20C0);
        if (RA_BUFS[i][0] == NULL) {
            return 0;
        }
        RA_BUFS[i][1] = Heap_Alloc(0x20C0);
        if (RA_BUFS[i][1] == NULL) {
            return 0;
        }
    }
#ifdef OVL_VS
    g_ViewMemory1 = Heap_Alloc(0x40);
    if (g_ViewMemory1 == NULL) {
        return 0;
    }
    g_ViewMemory2 = Heap_Alloc(0x40);
    if (g_ViewMemory2 == NULL) {
        return 0;
    }
#endif
    g_PiecesDrawn = Heap_Alloc(0x50);
    if (g_PiecesDrawn == NULL) {
        return 0;
    }
    g_BackCourse = course;
    Sky_Create(RA_SKY_COL[course].r, RA_SKY_COL[course].g, RA_SKY_COL[course].b,
                    RA_SKY_TURN[course].a, RA_SKY_TURN[course].el);
#if defined(OVL_COMB) || defined(OVL_VS)
    g_MatchWinner = 0;
    g_MatchRule = *(s16 *)((u8 *)g_Race + 0x1C);
#endif
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_Alloc);
#endif
#undef RA_BLOCKS
#undef RA_BUFS
#undef RA_SPRAY_COL
#undef RA_STRIPS
#undef RA_SKY_COL
#undef RA_SKY_TURN
#undef RA_COURSE
#undef RA_LIST
#undef RA_VIEWS

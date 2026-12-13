/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    s16 gap, line, waiting;
} WallTalk;
extern WallTalk g_WallTalks[][2];  /* per course: how near the wall, what is said, still to be said */
extern s32 g_HitSoundWait;
extern s32 g_NearestWall;  /* the smallest distance to a wall since the narrow place began */
extern s32 g_WallsMissed;  /* -1: no wall touched */
extern s32 g_WallTalkStep;
extern WallTalk *g_WallTalk;
extern s32 g_HitAngle;
extern s32 g_StartZone;
extern s32 g_StartZone2;
extern void Walls_ClearSeenPosts();
#ifdef OVL_BP
extern s32 g_InComboZone;
#endif

/* Start of a race: the two things the speaker may say when the rider gets
   through a narrow place without touching a wall, and the zones he starts in */
void Walls_Init(void) {
    WallTalk *e;
    s32 i;

    g_HitSoundWait = 0;
    e = g_WallTalk = g_WallTalks[g_Race->course];
    for (i = 0; i < 2; i++) {
        e->waiting = ~e->gap >> 31;
        e++;
    }
    g_NearestWall = 0;
    g_WallsMissed = -1;
    g_WallTalkStep = 0;
    g_HitAngle = 0;
    switch (g_Race->course) {
    case 0:
        g_StartZone = 1;
        g_StartZone2 = 1;
        break;
    case 1:
        g_StartZone = 1;
        g_StartZone2 = 4;
        break;
    case 10:
        g_StartZone = 3;
        g_StartZone2 = 3;
        break;
    case 14:
        g_StartZone = 0x4C;
        g_StartZone2 = 0x4C;
        break;
    default:
        g_StartZone = 1;
        g_StartZone2 = 4;
        break;
    }
#ifdef OVL_BP
    g_InComboZone = 0;
#endif
    Walls_ClearSeenPosts();
}

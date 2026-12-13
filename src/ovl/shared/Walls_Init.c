/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    s16 unk0, unk2, unk4;
} S80070CC4;
extern S80070CC4 sd_comb_8009A890[][2];
extern s32 g_HitSoundWait;
extern s32 sd_comb_800A4B94;
extern s32 sd_comb_800A4B98;
extern s32 sd_comb_800A4B9C;
extern S80070CC4 *sd_comb_800A4BA0;
extern s32 g_HitAngle;
extern s32 g_StartZone;
extern s32 g_StartZone2;
extern void Walls_ClearSeenPosts();
#ifdef OVL_BP
extern s32 D_8009FE70;
#endif

/* Set up the course's two start entries and race counters */
void Walls_Init(void) {
    S80070CC4 *e;
    s32 i;

    g_HitSoundWait = 0;
    e = sd_comb_800A4BA0 = sd_comb_8009A890[g_Race->course];
    for (i = 0; i < 2; i++) {
        e->unk4 = ~e->unk0 >> 31;
        e++;
    }
    sd_comb_800A4B94 = 0;
    sd_comb_800A4B98 = -1;
    sd_comb_800A4B9C = 0;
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
    D_8009FE70 = 0;
#endif
    Walls_ClearSeenPosts();
}

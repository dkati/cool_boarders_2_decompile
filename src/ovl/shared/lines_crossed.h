/* The body of Rider_CrossLines and Rider_CrossLines2 (the same function under two
   names); the file that includes this sets LINES_CROSSED to the name.

   The course has lines drawn on the ground, each with a number that says what
   happens when the rider's step from `from` to `to` crosses it:
     0x19-0x1F  camera or light zone (RIDER_ZONE; crossing back: the default)
     0x21-0x24  the same for a second setting (RIDER_ZONE2)
     0x29-0x2B  sound of the surroundings: 2, 1 or 3 (crossing back: 0)
     0x31 0x32 0x34  the steps of the start: 1, 2 and 3 are done
     0x33       a place to score at: starts a new track of the record
     0x35 0x36  places where the announcer speaks
     0x37       the crowd
   r+RIDER_LINES_USED holds the lines of 0x33 and 0x37 already used. */
#define LINE_LIST BY_RIDER(12, 12, 12, 98)  /* entries before the count */
typedef struct {
    s16 used[LINE_LIST]; /* lines of 0x33 already crossed */
    s16 n;
    s16 crowd[5];        /* lines of 0x37 already crossed */
    s16 ncrowd;
} SLinesUsed;
typedef struct { s16 unk0, unk2, unk4; } SLineTalk;
extern u8 *g_WallPoints;  /* points: s32 x, z */
extern u8 *g_WallLines;  /* lines: u16 point, point, number */
extern s32 g_Mirrored;  /* -1: the course is ridden the other way round */
extern s32 g_HitSoundWait;
extern s32 sd_comb_800A4B94;
extern s32 sd_comb_800A4B98;
extern s32 sd_comb_800A4B9C;
extern s32 g_StartZone;
extern s32 g_StartZone2;
extern s32 Lines_Cross();
extern s16 Board_SetSpeeds();
extern void Trick_Clear();
#ifdef OVL_BP
extern s32 D_8009FE70;
#else
extern s16 sd_omt_80092A78[]; /* three sounds of the crowd */
extern ShRace *g_Race;
extern void Speaker_Say();
extern void SoundQueue_AddEffect();
extern int rand();
#endif
#ifdef OVL_FREE
extern u8 *sd_comb_800A5B1C;
extern s32 g_SaveNeeded;
#endif
/* what the announcer says */
#if defined(OVL_COMB)
#define SAY_SCORE 0xB
#define SAY_CROWD 0x15
#elif defined(OVL_FREE)
#define SAY_SCORE 0xA
#define SAY_CROWD 0x1A
#elif defined(OVL_HP)
#define SAY_SCORE -1
#define SAY_CROWD 0x2F
#elif defined(OVL_TM)
#define SAY_SCORE 8
#define SAY_CROWD -1
#elif defined(OVL_SBC2)
#define SAY_CROWD 0x22
#elif defined(OVL_VS)
#define SAY_SCORE -1
#define SAY_CROWD 7
#else
#define SAY_CROWD 0x21
#endif

void LINES_CROSSED(u8 *r, s32 *from, s32 *to) {
    s32 rider = *(s8 *)(r + RIDER_WHO);
    s32 human = r[RIDER_SOUND];
    u8 *cell = *(u8 **)r;
    s32 count = *(u16 *)(cell + 0x16);
    u16 *ids = *(u16 **)(cell + 0x1C);
    SLinesUsed *used = (SLinesUsed *)(r + RIDER_LINES_USED);
    s32 a[4], b[4], at[4];
    s32 i, k, side, kind, id;

    for (i = 0; i < count; i++) {
        u16 *line = (u16 *)(g_WallLines + ids[i] * 6);
        s32 *pa, *pb;

        id = ids[i];
        if (g_Mirrored != -1) {
            pa = (s32 *)(g_WallPoints + line[0] * 8);
            pb = (s32 *)(g_WallPoints + line[1] * 8);
        } else {
            pa = (s32 *)(g_WallPoints + line[1] * 8);
            pb = (s32 *)(g_WallPoints + line[0] * 8);
        }
        kind = line[2];
        if (!((kind >= 0x19 && kind <= 0x1F) || (kind >= 0x21 && kind <= 0x24) ||
              (kind >= 0x29 && kind <= 0x2B) ||
#ifdef OVL_BP
              (kind >= 0x34 && kind <= 0x37))) {
#else
              (kind >= 0x31 && kind <= 0x37))) {
#endif
            continue;
        }
        a[0] = pa[0];
        a[1] = 0;
        a[2] = pa[1];
        b[0] = pb[0];
        b[1] = 0;
        b[2] = pb[1];
        side = Lines_Cross(a, b, from, to, at);
        if (side == -1) {
            switch (kind) {
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_VS) || defined(OVL_TM) || defined(OVL_SBC2)
            case 0x31:
                if (*(s16 *)(r + RIDER_CHECKPOINT) == 1) {
                    (*(s16 *)(r + RIDER_CHECKPOINT))++;
                }
                break;
            case 0x32:
                if (*(s16 *)(r + RIDER_CHECKPOINT) == 2) {
                    (*(s16 *)(r + RIDER_CHECKPOINT))++;
                }
                break;
#endif
            case 0x34:
                if (*(s16 *)(r + RIDER_CHECKPOINT) == 3) {
                    (*(s16 *)(r + RIDER_CHECKPOINT))++;
                }
#if defined(OVL_SBC2)
                {
                    u8 *run = *(u8 **)(r + RIDER_START);

                    if (*(s16 *)(run + 0x66) < 0) {
                        *(s16 *)(run + 0x66) = 0;
                    }
                }
#elif defined(OVL_BP) || defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_SBC1)
                if (*(s8 *)(r + RIDER_WHO) >= 0) {
                    *(s16 *)(*(u8 **)(r + RIDER_START) + 0x66) = 0;
                }
#endif
                break;
            case 0x33: /* never reached in BP: not in its list above */
                if (rider > 0) {
                    break;
                }
                for (k = 0; k < used->n; k++) {
                    if (used->used[k] == id) {
                        break;
                    }
                }
                if (k != used->n) {
                    break;
                }
                if (*(s32 *)(r + RIDER_IN_JUMP) == 0 && *(s16 *)(r + RIDER_TRICK_COUNT) < *(s16 *)(r + RIDER_TRICK_MAX)) {
#ifdef OVL_BP
                    if (*(s16 *)(r + RIDER_AIR) != 0) {
#else
                    if (*(s16 *)(r + RIDER_AIR) != 0 && *(s32 *)(r + RIDER_FALL) == 0) {
#endif
                        *(s32 *)(r + RIDER_IN_JUMP) = -1;
                    } else {
                        s32 at34 = *(s16 *)(r + RIDER_TRICK_COUNT) * TRICK_SIZE;

                        (*(s16 *)(r + RIDER_TRICK_COUNT))++;
                        Trick_Clear(*(u8 **)(r + RIDER_TRICK_LIST) + at34);
                        *(s32 *)(*(u8 **)(r + RIDER_TRICK_LIST) + at34 + TRICK_FROM_X) = from[0];
                        *(s32 *)(*(u8 **)(r + RIDER_TRICK_LIST) + at34 + TRICK_FROM_Z) = from[2];
                        *(s16 *)(*(u8 **)(r + RIDER_TRICK_LIST) + at34 + TRICK_MADE) = 0;
#if !defined(OVL_BP) && !defined(OVL_SBC2)
                        *(s32 *)(r + RIDER_JUMP_POINTS) = 0;
                        *(s32 *)(r + RIDER_JUMP_RESULT) = 0;
#endif
#ifdef SAY_SCORE
                        if (rider == 0 && human != 0 && *(s32 *)(r + RIDER_FALL) == 0) {
                            Speaker_Say(SAY_SCORE);
                        }
#endif
                    }
                }
                used->used[used->n] = id;
                if (used->n < LINE_LIST - 1) {
                    used->n++;
                }
                break;
            case 0x29:
                *(s16 *)(r + RIDER_SNOW) = 2;
                break;
#ifdef OVL_BP
            case 0x35:
                D_8009FE70 = -1;
                break;
            case 0x36:
                D_8009FE70 = 0;
                break;
#else
            case 0x2A:
                *(s16 *)(r + RIDER_SNOW) = 1;
                break;
            case 0x2B:
                *(s16 *)(r + RIDER_SNOW) = 3;
                break;
            case 0x37:
                if (rider <= 0) {
                    s32 snd = 0x20;

                    if (g_Race->course == 2) {
                        if (used->ncrowd < 5) {
                            for (k = 0; k < used->ncrowd; k++) {
                                if (used->crowd[k] == id) {
                                    break;
                                }
                            }
                            if (k == used->ncrowd) {
                                used->crowd[k] = id;
                                used->ncrowd++;
                            }
                            if (rider == 0 && human != 0 && used->ncrowd == 5) {
#ifdef OVL_FREE
                                g_SaveNeeded = 1;
                                *(s16 *)(sd_comb_800A5B1C + 4) = -1;
                                *(s16 *)(sd_comb_800A5B1C + 6) = -1;
#endif
                                Speaker_Say(SAY_CROWD);
                            }
                        }
                    } else if (g_Race->course == 8) {
                        snd = sd_omt_80092A78[rand() % 3];
                    }
                    if (snd >= 0) {
                        SoundQueue_AddEffect(snd, r[RIDER_SOUND]);
                    }
                }
                break;
            case 0x35:
                if (rider <= 0) {
                    sd_comb_800A4B98 = -1;
                    sd_comb_800A4B94 = 0x1000;
                }
                break;
            case 0x36:
                if (rider == 0 && human != 0) {
                    SLineTalk *e = (SLineTalk *)sd_comb_800A4BA0 + sd_comb_800A4B9C;

                    if (e->unk0 < sd_comb_800A4B94 && sd_comb_800A4B98 != 0 && e->unk4 != 0) {
                        Speaker_Say(e->unk2);
                    }
                    ((SLineTalk *)sd_comb_800A4BA0)[sd_comb_800A4B9C].unk4 = 0;
                    if (++sd_comb_800A4B9C >= 2) {
                        sd_comb_800A4B9C = 1;
                    }
                }
                break;
#endif
            case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F:
                *(s16 *)(r + RIDER_ZONE) = kind;
                break;
            case 0x21: case 0x22: case 0x23: case 0x24:
                *(s16 *)(r + RIDER_ZONE2) = kind;
                break;
            }
        } else if (side == -2) {
            switch (kind) {
            case 0x36:
                if (rider <= 0 && --sd_comb_800A4B9C < 0) {
                    sd_comb_800A4B9C = 0;
                }
                break;
            case 0x29:
#ifndef OVL_BP
            case 0x2A: case 0x2B:
#endif
                *(s16 *)(r + RIDER_SNOW) = 0;
                break;
            case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F:
                *(s16 *)(r + RIDER_ZONE) = g_StartZone;
                break;
            case 0x21: case 0x24:
#ifndef OVL_BP
            case 0x22: case 0x23:
#endif
                *(s16 *)(r + RIDER_ZONE2) = g_StartZone2;
                break;
            }
        }
    }
    if (*(s16 *)(r + RIDER_AIR) == 0) {
        *(s16 *)(r + RIDER_SNOW_NOW) = Board_SetSpeeds(r + RIDER_BOARD, *(s16 *)(r + RIDER_SNOW));
    }
    if (g_HitSoundWait != 0 && rider <= 0) {
        g_HitSoundWait--;
    }
}
#undef SAY_SCORE
#undef SAY_CROWD
#undef LINE_LIST
#undef LINES_CROSSED

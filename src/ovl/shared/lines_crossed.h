/* The body of s_comb_80071348 and s_bp_8006FB10 (the same function under two
   names); the file that includes this sets LINES_CROSSED to the name.

   The course has lines drawn on the ground, each with a number that says what
   happens when the rider's step from `from` to `to` crosses it:
     0x19-0x1F  camera or light zone (0x730; crossing back: the default)
     0x21-0x24  the same for a second setting (0x732)
     0x29-0x2B  sound of the surroundings: 2, 1 or 3 (crossing back: 0)
     0x31 0x32 0x34  the steps of the start: 1, 2 and 3 are done
     0x33       a place to score at: starts a new track of the record
     0x35 0x36  places where the announcer speaks
     0x37       the crowd
   r+0x828 holds the lines of 0x33 and 0x37 already used. */
#define LINE_LIST BY_RIDER(12, 12, 12, 98)  /* entries before the count */
typedef struct {
    s16 used[LINE_LIST]; /* lines of 0x33 already crossed */
    s16 n;
    s16 crowd[5];        /* lines of 0x37 already crossed */
    s16 ncrowd;
} SLinesUsed;
typedef struct { s16 unk0, unk2, unk4; } SLineTalk;
extern u8 *sd_comb_800A4B80;  /* points: s32 x, z */
extern u8 *sd_comb_800A4B84;  /* lines: u16 point, point, number */
extern s32 sd_comb_8009A4FC;  /* -1: the course is ridden the other way round */
extern s32 sd_comb_800A4B90;
extern s32 sd_comb_800A4B94;
extern s32 sd_comb_800A4B98;
extern s32 sd_comb_800A4B9C;
extern s32 sd_comb_800A5D20;
extern s32 sd_comb_800A5D30;
extern s32 s_comb_800722F8();
extern s16 s_comb_80065BA8();
extern void s_comb_80074F6C();
#ifdef OVL_BP
extern s32 D_8009FE70;
#else
extern s16 sd_omt_80092A78[]; /* three sounds of the crowd */
extern ShRace *sd_comb_800A5D5C;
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
    s32 rider = *(s8 *)(r + RO(0x491E));
    s32 human = r[RO(0x491F)];
    u8 *cell = *(u8 **)r;
    s32 count = *(u16 *)(cell + 0x16);
    u16 *ids = *(u16 **)(cell + 0x1C);
    SLinesUsed *used = (SLinesUsed *)(r + RO(0x828));
    s32 a[4], b[4], at[4];
    s32 i, k, side, kind, id;

    for (i = 0; i < count; i++) {
        u16 *line = (u16 *)(sd_comb_800A4B84 + ids[i] * 6);
        s32 *pa, *pb;

        id = ids[i];
        if (sd_comb_8009A4FC != -1) {
            pa = (s32 *)(sd_comb_800A4B80 + line[0] * 8);
            pb = (s32 *)(sd_comb_800A4B80 + line[1] * 8);
        } else {
            pa = (s32 *)(sd_comb_800A4B80 + line[1] * 8);
            pb = (s32 *)(sd_comb_800A4B80 + line[0] * 8);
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
        side = s_comb_800722F8(a, b, from, to, at);
        if (side == -1) {
            switch (kind) {
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_VS) || defined(OVL_TM) || defined(OVL_SBC2)
            case 0x31:
                if (*(s16 *)(r + RO(0xCB6)) == 1) {
                    (*(s16 *)(r + RO(0xCB6)))++;
                }
                break;
            case 0x32:
                if (*(s16 *)(r + RO(0xCB6)) == 2) {
                    (*(s16 *)(r + RO(0xCB6)))++;
                }
                break;
#endif
            case 0x34:
                if (*(s16 *)(r + RO(0xCB6)) == 3) {
                    (*(s16 *)(r + RO(0xCB6)))++;
                }
#if defined(OVL_SBC2)
                {
                    u8 *run = *(u8 **)(r + RO(0x4920));

                    if (*(s16 *)(run + 0x66) < 0) {
                        *(s16 *)(run + 0x66) = 0;
                    }
                }
#elif defined(OVL_BP) || defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_SBC1)
                if (*(s8 *)(r + RO(0x491E)) >= 0) {
                    *(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x66) = 0;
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
                if (*(s32 *)(r + RO(0x88C)) == 0 && *(s16 *)(r + RO(0x88A)) < *(s16 *)(r + RO(0x888))) {
#ifdef OVL_BP
                    if (*(s16 *)(r + 0x3E) != 0) {
#else
                    if (*(s16 *)(r + 0x3E) != 0 && *(s32 *)(r + 0x738) == 0) {
#endif
                        *(s32 *)(r + RO(0x88C)) = -1;
                    } else {
                        s32 at34 = *(s16 *)(r + RO(0x88A)) * 0x34;

                        (*(s16 *)(r + RO(0x88A)))++;
                        s_comb_80074F6C(*(u8 **)(r + RO(0x850)) + at34);
                        *(s32 *)(*(u8 **)(r + RO(0x850)) + at34 + 0x28) = from[0];
                        *(s32 *)(*(u8 **)(r + RO(0x850)) + at34 + 0x2C) = from[2];
                        *(s16 *)(*(u8 **)(r + RO(0x850)) + at34 + 0x26) = 0;
#if !defined(OVL_BP) && !defined(OVL_SBC2)
                        *(s32 *)(r + 0x7D8) = 0;
                        *(s32 *)(r + 0x7DC) = 0;
#endif
#ifdef SAY_SCORE
                        if (rider == 0 && human != 0 && *(s32 *)(r + 0x738) == 0) {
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
                *(s16 *)(r + 0x72C) = 2;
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
                *(s16 *)(r + 0x72C) = 1;
                break;
            case 0x2B:
                *(s16 *)(r + 0x72C) = 3;
                break;
            case 0x37:
                if (rider <= 0) {
                    s32 snd = 0x20;

                    if (sd_comb_800A5D5C->unk14 == 2) {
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
                    } else if (sd_comb_800A5D5C->unk14 == 8) {
                        snd = sd_omt_80092A78[rand() % 3];
                    }
                    if (snd >= 0) {
                        SoundQueue_AddEffect(snd, r[RO(0x491F)]);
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
                *(s16 *)(r + 0x730) = kind;
                break;
            case 0x21: case 0x22: case 0x23: case 0x24:
                *(s16 *)(r + 0x732) = kind;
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
                *(s16 *)(r + 0x72C) = 0;
                break;
            case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F:
                *(s16 *)(r + 0x730) = sd_comb_800A5D20;
                break;
            case 0x21: case 0x24:
#ifndef OVL_BP
            case 0x22: case 0x23:
#endif
                *(s16 *)(r + 0x732) = sd_comb_800A5D30;
                break;
            }
        }
    }
    if (*(s16 *)(r + 0x3E) == 0) {
        *(s16 *)(r + 0x72E) = s_comb_80065BA8(r + 0x6DC, *(s16 *)(r + 0x72C));
    }
    if (sd_comb_800A4B90 != 0 && rider <= 0) {
        sd_comb_800A4B90--;
    }
}
#undef SAY_SCORE
#undef SAY_CROWD
#undef LINE_LIST
#undef LINES_CROSSED

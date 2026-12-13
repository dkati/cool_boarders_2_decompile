typedef struct {
    s16 unk0;
    s16 sc[2];
    u8 pad6[0x88];
    u16 gap;          /* 0x8E */
    s32 unk90;
    s16 pts[10];      /* 0x94 */
} S80086EF8_E; /* 0xA8 */
typedef struct {
    s32 n;
    s32 unk4, pad8;
    S80086EF8_E e[8];
} S80086EF8;
extern s32 g_PointsOfPlace[];

/* Rank the 8 riders by score (mode 1: first run, 2: both runs, 3: points
   from the placings). order[k] is the rider in place k, order[8 + i] the
   place of rider i. */
void Contest_Rank(s32 mode, s32 *order, S80086EF8 *t) {
    s32 sc[8];
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    s32 bi;

    switch (mode) {
    case 1:
        for (i = 0; i < 8; i++) {
            sc[i] = t->e[i].sc[0];
        }
        break;
    case 2:
        for (i = 0; i < 8; i++) {
            sc[i] = t->e[i].sc[0] + t->e[i].sc[1];
        }
        break;
    case 3:
        for (i = 0; i < 8; i++) {
            sc[i] = 0;
            for (j = 0; j < t->n; j++) {
                k = sc[i];
                if (t->e[i].pts[j] >= 0) {
                    k += g_PointsOfPlace[t->e[i].pts[j]];
                }
                sc[i] = k;
            }
        }
        break;
    }
    for (i = 0; i < 8; i++) {
        best = -999;
        bi = -1;
        for (j = 0; j < 8; j++) {
            if (best < sc[j]) {
                best = sc[j];
                bi = j;
            }
        }
        order[i] = bi;
        order[bi + 8] = i;
        sc[bi] = -1000;
    }
}

typedef struct {
    s16 unk0;
    s16 sc[2];
    u8 pad6[0x88];
    u16 gap;          /* 0x8E */
    s32 unk90;
    s16 pts[10];      /* 0x94 */
} S80087080_E; /* 0xA8 */
typedef struct {
    s32 n;
    s32 unk4, pad8;
    S80087080_E e[8];
} S80087080;

#ifdef NON_MATCHING
/* Spacing on the results bar: each rider after the first is placed after
   the one before by the score difference + 200 (at most 400) */
void Contest_SpaceBar(S80087080 *t, s32 *order) {
    s32 sc[8];
    s32 i;
    s32 *o;
    s32 d;
    s32 k;
    s16 a;
    s16 b;

    for (i = 0; i < 8; i++) {
        a = t->e[i].sc[0];
        if (t->e[i].sc[0] < 0) {
            a = 0;
        }
        b = t->e[i].sc[1];
        if (t->e[i].sc[1] < 0) {
            b = 0;
        }
        sc[i] = a + b;
    }
    t->e[order[0]].gap = 0;
    d = sc[order[0]];
    for (o = order + 1; o < order + 8; o++) {
        k = d - sc[*o] + 200;
        if (k < 400) {
            t->e[*o].gap = t->e[o[-1]].gap + k;
        } else {
            t->e[*o].gap = t->e[o[-1]].gap + 400;
        }
        d = sc[*o];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_SpaceBar);
#endif

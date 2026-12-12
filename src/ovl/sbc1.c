#define OVL_SBC1
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/sbc1/nonmatchings/sbc1"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_sbc1_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_sbc1_entry);
#endif

#include "ovl/shared/s_comb_8005AEA4.c"

#include "ovl/shared/s_comb_8005AF30.c"

#include "ovl/shared/s_bp_8005B4A4.c"

#include "ovl/shared/s_bp_8005B720.c"

#include "ovl/shared/s_comb_8005B8D0.c"

#include "ovl/shared/s_comb_8005B968.c"

#include "ovl/shared/s_comb_8005B9C0.c"

#include "ovl/shared/s_comb_8005B9E4.c"

#include "ovl/shared/s_comb_8005BA08.c"

#include "ovl/shared/s_comb_8005BA28.c"

#include "ovl/shared/s_comb_8005BB00.c"

#include "ovl/shared/s_comb_8005BBD8.c"

#include "ovl/shared/s_bp_8005BCE0.c"

#include "ovl/shared/s_comb_8005D774.c"

#include "ovl/shared/s_comb_8005D910.c"

#include "ovl/shared/s_comb_8005DE24.c"

#include "ovl/shared/s_comb_8005DEE4.c"

#include "ovl/shared/s_comb_8005DF88.c"

#include "ovl/shared/s_comb_8005E0D8.c"

#include "ovl/shared/s_bp_8005E0E0.c"

#include "ovl/shared/s_comb_8005E9E0.c"

#include "ovl/shared/s_comb_8005EB18.c"

#include "ovl/shared/s_comb_8005EC58.c"

#include "ovl/shared/s_bp_8005E6C0.c"

#include "ovl/shared/s_bp_8005E700.c"

#include "ovl/shared/s_omt_8005E874.c"

#include "ovl/shared/s_comb_8005F23C__omt.c"

#include "ovl/shared/s_bp_8005EA24.c"

#include "ovl/shared/s_bp_8005ECD0.c"

#include "ovl/shared/s_bp_8005F024.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/s_bp_8005F158.c"

#include "ovl/shared/s_comb_8006009C.c"

#include "ovl/shared/s_bp_8005F5BC.c"

extern S8005FBB0 *sd_sbc1_80090BFC; /* the contest */
extern s32 D_8008E620[8]; /* riders in order of placing */
extern s32 D_8008E640[];  /* the place of each rider */
extern s32 func_80068EF0();
extern void s_comb_80086EF8();

#ifdef NON_MATCHING
/* Let computer rider i of the contest jump: his score and trick name of this run */
static void _contest_jump(s32 i) {
    S8005FBB0 *t = sd_sbc1_80090BFC;
    char *name[2];

    name[0] = (char *)&t->e[i].s[t->unk4].unk0;
    name[1] = (char *)&t->e[i].s[t->unk4].unk22;
    t->e[i].unk2[t->unk4] = func_80068EF0(t->e[i].unk2[0], i, name, sd_comb_800A5B10[0] + 0x888);
}

/* The computer riders' jumps in the contest. when == -1, before the player's
   run: in the first round of all everybody jumps, later only those placed
   before the player. Else, after his run: those who did not jump yet. */
void func_8005F5C8(s32 when) {
    S8005FBB0 *t = sd_sbc1_80090BFC;
    s32 who = sd_comb_800A5D5C->unk0;
    s32 run = t->unk4;
    s32 i, before;

    if (when == -1) {
        if (t->unk0 == 0 && run == 0) {
            for (i = 0; i < 8; i++) {
                if (i != who) {
                    _contest_jump(i);
                }
            }
            s_comb_80086EF8(1, D_8008E620, t);
        } else {
            s_comb_80086EF8(t->unk0 > 0 && run == 0 ? 3 : 1, D_8008E620, t);
            before = D_8008E640[who];
            for (i = 0; i < before; i++) {
                _contest_jump(D_8008E620[i]);
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            if (t->e[i].unk2[run] < 0) {
                _contest_jump(i);
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F5C8);
#endif

#include "ovl/shared/s_comb_800605A8__sbc1.c"

#include "ovl/shared/s_sbc1_8005FBB0.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_800606F0);

#include "ovl/shared/s_omt_8005F918.c"

#include "ovl/shared/s_comb_8006076C.c"

#include "ovl/shared/s_comb_800607B4.c"

#include "ovl/shared/s_bp_8005F8F8.c"

#include "ovl/shared/s_comb_80060940.c"

#include "ovl/shared/s_comb_80060BD8.c"

#include "ovl/shared/s_comb_80060C24.c"

#include "ovl/shared/s_bp_8005FE38.c"

#include "ovl/shared/s_bp_80060464.c"

#include "ovl/shared/s_bp_800607F0.c"

#include "ovl/shared/s_comb_80061A64.c"

#include "ovl/shared/s_comb_80061AB0.c"

#include "ovl/shared/s_comb_80061AFC.c"

#include "ovl/shared/s_comb_80061B80.c"

#include "ovl/shared/s_bp_80060C44.c"

#include "ovl/shared/s_bp_80060E6C.c"

#include "ovl/shared/s_bp_800612DC.c"

#include "ovl/shared/s_bp_80061698.c"

#include "ovl/shared/s_bp_80061908.c"

#include "ovl/shared/s_bp_80061ABC.c"

#include "ovl/shared/s_bp_80061C24.c"

#include "ovl/shared/s_bp_80061C88.c"

#include "ovl/shared/s_bp_80061E1C.c"

#include "ovl/shared/s_bp_80061FB0.c"

#include "ovl/shared/s_bp_800623D4.c"

#include "ovl/shared/s_bp_8006268C__sbc1.c"

#include "ovl/shared/s_comb_80063D2C.c"

#include "ovl/shared/s_bp_80062D38.c"

#include "ovl/shared/s_comb_80063DDC.c"

#include "ovl/shared/s_comb_80063E24.c"

#include "ovl/shared/s_comb_8006406C.c"

#include "ovl/shared/s_comb_80064094.c"

#include "ovl/shared/s_bp_80063080.c"

#include "ovl/shared/s_comb_80064418.c"

#include "ovl/shared/s_bp_80063510.c"

#include "ovl/shared/s_bp_8006391C.c"

#include "ovl/shared/s_bp_80063A58.c"

#include "ovl/shared/s_comb_80065278__comb.c"

#include "ovl/shared/s_comb_80065428.c"

#include "ovl/shared/s_comb_800654F0.c"

#include "ovl/shared/s_comb_80065604.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_800657DC);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_800658FC);

#include "ovl/shared/s_comb_80065968.c"

void s_comb_80065BA0(s32 demo) {
}

#include "ovl/shared/s_comb_80065BA8.c"

#include "ovl/shared/s_comb_80065F5C.c"

#include "ovl/shared/s_bp_800685E4.c"

#include "ovl/shared/s_bp_8006865C.c"

#include "ovl/shared/s_omt_80068814.c"

#include "ovl/shared/s_comb_80069ACC.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_80069CE0);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_80069D40);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_omt_80068C64);

extern s16 D_8008AF68[2][3][8]; /* points by difficulty, course and rider */
extern s16 D_8008AFC8[2][3][8]; /* the same when the player is rider 0 */
extern s16 D_8008B028[2][3][8]; /* more or less points by D_80057120 */
extern s16 D_8008B088[2][8];    /* chance in % to land the jump */
extern char D_8008B0A8[];       /* " " */
extern char D_8008B0B0[];       /* "<Miss>" */
extern s16 D_8008FA40[];        /* 0: the rider fell in the first run */
extern s32 sd_bp_80097BA8;      /* difficulty */
extern s32 sd_bp_80097BAC[];    /* points of each grab */
extern u16 sd_bp_80097BE0[];
extern u16 sd_bp_80097C00[];
extern s16 sd_bp_80097C10[];
extern s32 D_80057118, D_80057120;
extern s32 s_comb_8006B920(u8 *t, char *s, s32 part);
extern void s_comb_8006A1A0();
extern s32 s_comb_8006A230();
extern char *strcat();
extern char *strcpy();
extern int rand();

#ifdef NON_MATCHING
/* The trick that grab g counts as: some have two ids */
static s32 _contest_grab(u8 *cmd, s32 g) {
    s32 id = *(s16 *)(cmd + g * 0x48 + 6);
    s32 i;

    for (i = 0; i < 5; i++) {
        if (id == sd_bp_80097C10[i * 2] || id == sd_bp_80097C10[i * 2 + 1]) {
            return sd_bp_80097C10[i * 2];
        }
    }
    return id;
}

/* Make up the jump of computer rider i: choose points near those he should
   get here, build a trick from them (v is laid out like the player's jump, see
   s_bp_80068BA0), write its name and return its points. first: the score of
   his first run, or below 0. Nobody gets the same sum as another rider. */
s32 func_80068EF0(s32 first, u32 i, char **name, u8 *cmd) {
    s32 store[0x34 / 4];
    u8 *v = (u8 *)store;
    s32 second = first >= 0;
    s32 course = sd_comb_800A5D5C->unk14 - 10;
    s32 hard = sd_bp_80097BA8;
    s32 want, left, n, k, points, most1, most2, g, g2, id, sum;

    for (k = 0; k < 0x34 / 4; k++) {
        store[k] = 0;
    }
    *(s16 *)(v + 0x1C) = -1;
    *(s16 *)(v + 0x1E) = -1;
    *(s16 *)(v + 0x26) = -1;
    if (!second) {
        D_8008FA40[i] = -1;
    }
    want = (sd_comb_800A5D5C->unk0 != 0 ? D_8008AF68 : D_8008AFC8)[hard][course][i];
    if (hard != 0) {
        want -= course == 2 ? 150 : 200;
    }
    if (D_80057118 >= 2) {
        want += D_8008B028[hard][course][D_80057120];
    }
    v[1] = want < 701 ? rand() % 2 * 40 : 40;
    v[3] = (rand() % 3 + 3) * 10;
    k = rand() % 8;
    v[6] = sd_bp_80097C00[k];
    if (k != 0 && (want >= 701 || (u32)(want - 501) < 50 || rand() % 2 != 0)) {
        v[2] = 30;
    }
    left = want - (v[1] + v[3] - (v[6] + v[2]));

    /* the more points, the better the two grabs */
    n = (left - 1) / 100 - 1;
    if (n < 0) {
        n = 0;
    }
    switch (i) {
    case 0:
    case 7:
        n = n >= 5 ? 4 : n;
        break;
    case 3:
    case 6:
        n = n >= 4 ? 3 : n;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        n = n >= 3 ? 2 : n;
        break;
    }
    most1 = n == 1 || n == 3 ? 6 : 12;
    most2 = n == 3 || n == 4 ? 12 : n == 1 || n == 2 ? 6 : -1; /* -1: one grab */
    g = rand() % (most1 + 1);
    *(s16 *)(v + 0x1C) = g;
    if (most2 >= 0) {
        id = _contest_grab(cmd, g);
        do {
            do {
                g2 = rand() % (most2 + 1);
            } while (g2 == 0 || g2 == 6);
        } while (_contest_grab(cmd, g2) == id);
        *(s16 *)(v + 0x1E) = g2;
    }
    for (k = 0; k < 2; k++) {
        g = *(s16 *)(v + 0x1C + k * 2);
        n = g >= 0 ? sd_bp_80097BAC[g] : 0;
        v[4 + k] = k != 0 ? n + n / 2 : n;
    }
    n = v[4] + v[5];
    if (left < n) {
        left = n;
    }
    v[0] = sd_bp_80097BE0[rand() % 4 + 12];
    left -= n + v[0];
    *(s16 *)(v + 0x10) = rand() % 30 + 20;

    /* half turns for the rest */
    n = (left - 20) / 50 - 1;
    if (n <= 0) {
        n = 0;
        v[6] = 0;
        v[2] = 0;
    }
    *(s16 *)(v + 0xA) = n * 50;
    *(s16 *)(v + 0x20) = n;

    /* he may fall, but not twice */
    k = second ? D_8008FA40[i] : -1;
    if (rand() % 100 < D_8008B088[hard][i] || k == 0) {
        n = s_comb_8006B920(v, name[0], 0);
        n += s_comb_8006B920(v, name[1], 1);
        if (n + 2 < 0x23) { /* fits on one line */
            if (name[0][0] != 0) {
                strcat(name[0], D_8008B0A8);
            }
            if (name[1][0] != 0) {
                strcat(name[0], name[1]);
                name[1][0] = 0;
            }
        }
        D_8008FA40[i] = -1;
    } else {
        s_comb_8006A1A0(v);
        strcpy(name[0], D_8008B0B0);
        name[1][0] = 0;
        D_8008FA40[i] = 0;
    }
    points = s_comb_8006A230(v);
again:
    for (k = 0; k < 8; k++) {
        if (k != i) {
            sum = 0;
            for (n = 0; n < 2; n++) {
                sum += sd_sbc1_80090BFC->e[k].unk2[n] < 0 ? 0 : sd_sbc1_80090BFC->e[k].unk2[n];
            }
            if (points + (first < 0 ? 0 : first) == sum) {
                points++;
                goto again;
            }
        }
    }
    return points;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80068EF0);
#endif

#include "ovl/shared/s_bp_80068BA0.c"

#include "ovl/shared/s_comb_8006A1A0.c"

#include "ovl/shared/s_comb_8006A230.c"

#include "ovl/shared/s_bp_80069028.c"

#include "ovl/shared/s_comb_8006A4F8.c"

#include "ovl/shared/s_comb_8006A740.c"

#include "ovl/shared/s_comb_8006A874.c"

#include "ovl/shared/s_comb_8006A8A8.c"

#include "ovl/shared/s_comb_8006A9EC.c"

#include "ovl/shared/s_comb_8006AB40.c"

#include "ovl/shared/s_comb_8006AB94.c"

#include "ovl/shared/s_comb_8006AC14.c"

#include "ovl/shared/s_comb_8006AC7C.c"

#include "ovl/shared/s_bp_80069C8C.c"

#include "ovl/shared/s_comb_8006B2D0.c"

#include "ovl/shared/s_comb_8006B370.c"

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920.c"

#include "ovl/shared/s_comb_8006BB20.c"

#include "ovl/shared/s_comb_8006BB5C.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/s_bp_8006A79C.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_free_8006CB5C.c"

#include "ovl/shared/s_comb_8006C2C8.c"

#include "ovl/shared/s_comb_8006C358.c"

#include "ovl/shared/s_comb_8006C8F8.c"

#include "ovl/shared/s_bp_8006B29C.c"

#include "ovl/shared/s_comb_8006D400.c"

#include "ovl/shared/s_bp_8006BCA0.c"

#include "ovl/shared/s_comb_8006E230.c"

#include "ovl/shared/s_comb_8006E534.c"

#include "ovl/shared/s_comb_8006F13C.c"

#include "ovl/shared/s_comb_8006F494.c"

#include "ovl/shared/s_comb_8006FAAC.c"

#include "ovl/shared/s_comb_8006FB98.c"

#include "ovl/shared/s_comb_8006FC8C.c"

#include "ovl/shared/s_comb_8006FEE8.c"

#include "ovl/shared/s_comb_8007007C.c"

#include "ovl/shared/s_comb_800702F4.c"

#include "ovl/shared/s_bp_8006ECA4.c"

#include "ovl/shared/s_comb_80070760.c"

#include "ovl/shared/s_comb_800709BC.c"

#include "ovl/shared/s_comb_80070C78.c"

#include "ovl/shared/s_comb_80070CC4.c"

#include "ovl/shared/s_bp_8006F5A8__omt.c"

#include "ovl/shared/s_bp_8006FB10.c"

#include "ovl/shared/s_bp_8006FF34.c"

#include "ovl/shared/s_comb_80072164.c"

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/s_comb_800722F8.c"

#include "ovl/shared/s_comb_800725EC.c"

#include "ovl/shared/s_comb_800728EC__omt.c"

#include "ovl/shared/s_comb_80073254__omt.c"

#include "ovl/shared/s_omt_80071CD0.c"

#include "ovl/shared/s_bp_80071D78.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_80073AFC);

#include "ovl/shared/s_comb_80073F68.c"

#include "ovl/shared/s_comb_80074230.c"

#include "ovl/shared/s_comb_80074240.c"

#include "ovl/shared/s_comb_800743F0.c"

#include "ovl/shared/s_comb_80074750.c"

#include "ovl/shared/s_comb_80074D0C.c"

#include "ovl/shared/s_comb_80074D58.c"

#include "ovl/shared/s_bp_80073204.c"

#include "ovl/shared/s_comb_80074F6C.c"

#include "ovl/shared/s_bp_80073420.c"

#include "ovl/shared/s_bp_80073470.c"

#include "ovl/shared/s_omt_800739F0.c"

#include "ovl/shared/s_bp_80073600.c"

#include "ovl/shared/s_bp_80073B2C.c"

#include "ovl/shared/s_bp_80073CE4.c"

#include "ovl/shared/s_comb_80075A48.c"

#include "ovl/shared/s_comb_80075A68.c"

#include "ovl/shared/s_comb_80075AFC.c"

#include "ovl/shared/s_bp_80073F74.c"

#include "ovl/shared/s_comb_80076088.c"

#include "ovl/shared/s_bp_800744DC.c"

#include "ovl/shared/s_bp_80074524.c"

#include "ovl/shared/s_comb_8007623C.c"

#include "ovl/shared/s_comb_800762C4.c"

#include "ovl/shared/s_comb_80076310.c"

#include "ovl/shared/s_free_80076A04.c"

#include "ovl/shared/s_free_80076C9C.c"

#include "ovl/shared/s_comb_8007676C.c"

#include "ovl/shared/s_comb_800767C4.c"

#include "ovl/shared/s_comb_80076814.c"

#include "ovl/shared/s_comb_80076864.c"

#include "ovl/shared/s_comb_80076AEC.c"

#include "ovl/shared/s_comb_80076C2C.c"

#include "ovl/shared/s_comb_80076D68.c"

#include "ovl/shared/s_comb_80076EF8.c"

#include "ovl/shared/s_comb_80076F58.c"

#include "ovl/shared/s_comb_80076FA0.c"

#include "ovl/shared/s_comb_8007715C.c"

#include "ovl/shared/s_comb_8007735C.c"

#include "ovl/shared/s_comb_80077548.c"

#include "ovl/shared/s_comb_80077764.c"

#include "ovl/shared/s_comb_80077EE4.c"

#include "ovl/shared/s_comb_80078054.c"

#include "ovl/shared/s_comb_80078470.c"

#include "ovl/shared/s_comb_80078560.c"

void s_comb_8007891C(s32 demo) {
}

#include "ovl/shared/s_comb_80078924.c"

#include "ovl/shared/s_comb_80078A7C.c"

#include "ovl/shared/s_comb_80078BFC.c"

#include "ovl/shared/s_comb_80078D80.c"

#include "ovl/shared/s_comb_80078FAC.c"

#include "ovl/shared/s_comb_80079B90.c"

#include "ovl/shared/s_comb_80079BB8.c"

#include "ovl/shared/s_comb_80079C84.c"

#include "ovl/shared/s_comb_8007A0DC.c"

#include "ovl/shared/s_comb_8007A104.c"

#include "ovl/shared/s_comb_8007A218.c"

#include "ovl/shared/s_comb_8007A648.c"

#include "ovl/shared/s_comb_8007ABC8.c"

#include "ovl/shared/s_comb_8007AC50.c"

#include "ovl/shared/s_comb_8007AC70.c"

#include "ovl/shared/s_comb_8007AF20.c"

#include "ovl/shared/s_comb_8007B0FC.c"

#include "ovl/shared/s_comb_8007B3A8.c"

#include "ovl/shared/s_comb_8007B5C0.c"

#include "ovl/shared/s_comb_8007BF24.c"

#include "ovl/shared/s_comb_8007C2FC.c"

#include "ovl/shared/s_comb_8007C550.c"

#include "ovl/shared/s_comb_8007C8E8.c"

#include "ovl/shared/s_comb_8007CD1C.c"

#include "ovl/shared/s_comb_8007D65C.c"

#include "ovl/shared/s_comb_8007D780.c"

#include "ovl/shared/s_comb_8007D96C.c"

#include "ovl/shared/s_comb_8007DBB8.c"

#include "ovl/shared/s_comb_8007DCE0.c"

#include "ovl/shared/s_comb_8007DD6C.c"

#include "ovl/shared/s_comb_8007DE04.c"

#include "ovl/shared/s_comb_8007DE98.c"

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_8007E048);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_8007E174);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_8007E198);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_8007E6D4);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_8007E728);

INCLUDE_ASM("asm/ovl/sbc1/nonmatchings/sbc1", s_comb_8007E918);

#include "ovl/shared/s_comb_8007E960.c"

#include "ovl/shared/s_comb_8007EA70.c"

#include "ovl/shared/s_comb_8007EAC8.c"

#include "ovl/shared/s_comb_8007F134.c"

#include "ovl/shared/s_comb_8007F280.c"

#include "ovl/shared/s_comb_8007F2D4.c"

#include "ovl/shared/s_comb_8007FAB8.c"

#include "ovl/shared/s_comb_80080068.c"

#include "ovl/shared/s_comb_800800B8.c"

#include "ovl/shared/s_comb_80080770.c"

#include "ovl/shared/s_comb_800807B4.c"

#include "ovl/shared/s_comb_80080808.c"

#include "ovl/shared/s_comb_800808C8.c"

#include "ovl/shared/s_comb_80080938.c"

#include "ovl/shared/s_comb_800809F4.c"

#include "ovl/shared/s_comb_80080AB0.c"

#include "ovl/shared/s_comb_80080D78.c"

#include "ovl/shared/s_comb_80080FD8.c"

#include "ovl/shared/s_comb_800810C4.c"

#include "ovl/shared/s_comb_80081184.c"

#include "ovl/shared/s_omt_8008574C.c"

#include "ovl/shared/s_omt_80085878.c"

#include "ovl/shared/s_omt_80085AB4.c"

#include "ovl/shared/s_omt_80085D54.c"

#include "ovl/shared/s_comb_80086EF8.c"

#include "ovl/shared/s_comb_80087080.c"

#include "ovl/shared/s_comb_800871EC.c"

#include "ovl/shared/s_comb_800874E0.c"

#include "ovl/shared/s_comb_80088C78.c"

#include "ovl/shared/s_comb_80089310.c"

#include "ovl/shared/s_comb_800910E0.c"

#include "ovl/shared/s_comb_80091188.c"

#include "ovl/shared/s_comb_80091220.c"

#include "ovl/shared/s_comb_80091424.c"

#include "ovl/shared/s_comb_80091480.c"

#include "ovl/shared/s_comb_800915B0.c"

#include "ovl/shared/s_comb_80092084.c"

#include "ovl/shared/s_comb_800920FC.c"

#include "ovl/shared/s_comb_800922A8.c"

#include "ovl/shared/s_comb_80092DCC.c"

#include "ovl/shared/s_comb_80093894.c"

#include "ovl/shared/s_comb_80093F20.c"

#include "ovl/shared/s_comb_80094A30.c"

#include "ovl/shared/s_comb_80095448.c"

#include "ovl/shared/s_comb_80095510.c"

#include "ovl/shared/s_comb_80095520.c"

#include "ovl/shared/s_comb_80095530.c"

#include "ovl/shared/s_comb_80095588.c"

#include "ovl/shared/s_comb_800955F0.c"

#include "ovl/shared/s_comb_800956FC.c"

#include "ovl/shared/s_comb_80095AEC.c"

#include "ovl/shared/s_comb_80095C84.c"

#include "ovl/shared/s_comb_80095D20.c"

#include "ovl/shared/s_comb_80095E90.c"

#include "ovl/shared/s_comb_80095F24.c"

#include "ovl/shared/s_comb_80096070.c"

#include "ovl/shared/s_comb_800960E4.c"

#include "ovl/shared/s_comb_8009621C.c"

#include "ovl/shared/s_comb_8009624C.c"

#include "ovl/shared/s_comb_800962A0.c"

#include "ovl/shared/s_comb_80096410.c"

#include "ovl/shared/s_comb_80096580.c"

#include "ovl/shared/s_comb_800966A8.c"

#include "ovl/shared/s_comb_800967EC.c"

#include "ovl/shared/s_comb_800968B4.c"

#include "ovl/shared/s_comb_80096CF4.c"

#include "ovl/shared/s_comb_80096D78.c"

#include "ovl/shared/s_comb_80096DE8.c"

#include "ovl/shared/s_comb_80096FA8.c"

#include "ovl/shared/s_comb_80097074.c"

#include "ovl/shared/s_comb_8009711C.c"

#include "ovl/shared/s_comb_800971C0.c"

#include "ovl/shared/s_comb_800977A8.c"

#include "ovl/shared/s_comb_80097800.c"

#include "ovl/shared/s_comb_800978B0.c"

#include "ovl/shared/s_comb_8009797C.c"

#include "ovl/shared/s_comb_80097A18.c"

#include "ovl/shared/s_comb_80097B44.c"

#include "ovl/shared/s_comb_80097B98.c"

#include "ovl/shared/s_comb_80097C3C.c"

#define OVL_HP
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/hp/nonmatchings/hp"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_hp_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_hp_entry);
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

#include "ovl/shared/s_comb_8005F23C__hp.c"

#include "ovl/shared/s_bp_8005EA24.c"

#include "ovl/shared/s_bp_8005ECD0.c"

#include "ovl/shared/s_bp_8005F024.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/s_bp_8005F158.c"

#include "ovl/shared/s_comb_8006009C.c"

#include "ovl/shared/s_bp_8005F5BC.c"

#include "ovl/shared/s_comb_800605A8__omt.c"

#include "ovl/shared/s_sbc1_8005FBB0__bp.c"

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_800606F0);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_80060728);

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

#include "ovl/shared/s_bp_8006268C.c"

#include "ovl/shared/s_hp_80062EB0__hp.c"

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

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_800657DC);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_800658FC);

#include "ovl/shared/s_comb_80065968.c"

/* The judging of the half-pipe. One record (0x10 bytes) is made for each jump
   (D_8009A86C) and added to the sums of the run (D_8009A87C). */
typedef struct {
    s16 air;     /* points of jumps without flip and spin */
    s16 flip;
    s16 spin;
    s16 height;
    s16 landing; /* 0 to 100, lost for repeated tricks in the sums */
    u8 plain, turned;                              /* number of such jumps */
    u8 plain_again, flip_again, spin_again, both_again; /* same kind as before */
} HpJudge;

extern s16 D_8009BC0C;          /* which wall of the pipe */
extern u16 D_8009A868;          /* jumps of this run */
extern u8 D_8009A86C[], D_8009A87C[];
extern void func_8006A194();

#ifdef NON_MATCHING
/* Clear the judging of the half-pipe */
void s_comb_8007891C(s32 demo) {
    D_8009BC0C = 0;
    if (demo == 0) {
        D_8009A868 = 0;
        func_8006A194(D_8009A86C);
        func_8006A194(D_8009A87C);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007891C);
#endif

#include "ovl/shared/s_comb_80065BA8.c"

#include "ovl/shared/s_comb_80065F5C.c"

#include "ovl/shared/s_bp_800685E4.c"

#include "ovl/shared/s_bp_8006865C.c"

#include "ovl/shared/s_omt_80068814.c"

#include "ovl/shared/s_comb_80069ACC.c"

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_80069CE0);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_80069D40);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_80069D84);

extern s32 D_8009399C[]; /* points of each grab (14) */
extern u16 D_800939D0[]; /* points of the length, per 10%, then per 5% */
extern u16 D_800939F0[]; /* points of the landing angle */
extern void func_80069C30();
extern void func_80069E90();
extern void s_comb_8006A1A0();
extern s32 s_comb_8006A230();

#ifdef NON_MATCHING
/* Points of a jump for the judges, into v: landing angle, the grab of each of
   the two hands (the second counts 1.5x), height, length against the best
   length, flip and spin. Then this jump's record and the sum. */
s32 s_bp_80068BA0(u8 *r, u8 *v) {
    u8 *in = r + 0x734;
    s32 d, i, k, s, pct, n;

    d = *(s32 *)(v + 0x2C);
    if (d < 0) {
        d = -d;
    }
    if (d > 0x400) {
        d = 0x800 - d;
    }
    v[6] = D_800939F0[d >> 7];
    for (i = 0; i < 2; i++) {
        s = *(s16 *)(r + 0xCE8 + i * 4);
        if (s == 0) {
            s = *(s16 *)(r + 0xCE6 + i * 4);
        }
        *(s16 *)(v + 0x1C + i * 2) = -1;
        if (s >= 0) {
            for (k = 0; k < 13; k++) {
                if (s == *(s16 *)(r + 0x93A + k * 0x48)) {
                    *(s16 *)(v + 0x1C + i * 2) = k;
                    break;
                }
            }
            s = D_8009399C[k];
            v[4 + i] = i != 0 ? s + s / 2 : s;
        }
    }
    v[3] = v[4] != 0 ? *(s32 *)(in + 0x24) + 20 : 0;
    *(s16 *)(v + 0x10) = *(u32 *)(v + 0x28) >> 8;
    pct = *(s32 *)(v + 0x18) * 100 / *(s32 *)(r + 0x6DC + 0x20);
    if (pct < 50) {
        k = pct / 10;
    } else {
        if (pct >= 99) {
            pct = 100;
        }
        k = (pct - 50) / 5 + 5;
    }
    v[0] = D_800939D0[k];
    s = *(s32 *)(in + 0x1C); /* half flips; the first one is free */
    *(s16 *)(v + 0x20) = s;
    if (s != 0) {
        s = s < 0 ? s + 1 : s - 1;
    }
    n = s < 0 ? -s : s;
    if (n < 5) {
        *(s16 *)(v + 0xA) = n * 100;
    } else if (n < 8) {
        *(s16 *)(v + 0xA) = (n - 4) * 50 + 400;
    } else {
        *(s16 *)(v + 0xA) = (n - 7) * 30 + 550;
    }
    /* backwards into the jump or out of it, by the wall */
    if (*(s16 *)(v + 0x30) == 0) {
        v[2] = *(s32 *)(r + 0xCFC) == 0 ? 30 : 0;
        v[7] = s < 0 ? 30 : 0;
    } else {
        v[2] = *(s32 *)(r + 0xCFC) != 0 ? 30 : 0;
        v[7] = s > 0 ? 30 : 0;
    }
    s = *(s32 *)(in + 0x18);
    *(s16 *)(v + 0x22) = s;
    *(s16 *)(v + 0xC) = (s >= 0 ? s : -s) * 25 * 16;
    if (*(s32 *)(in + 0x1C) != 0 && *(s32 *)(in + 0x18) != 0) {
        *(s16 *)(v + 0xE) = *(s16 *)(v + 0x24) != 0 ? 100 : 50;
    }
    if (v[1] == 0 && *(s16 *)(v + 0xA) == 0 && *(s16 *)(r + 0xCF8) != 0) {
        v[8] = 40;
    }
    func_80069C30(v, D_8009A86C, *(u8 **)(r + 0x8F4) + (*(s16 *)(r + 0x92E) - 1) * 0x34);
    func_80069E90(v, D_8009A86C, *(s32 *)(in + 4) == 0 ? -1 : 0);
    if (*(s32 *)(in + 4) != 0) {
        s_comb_8006A1A0(v);
    }
    return s_comb_8006A230(v);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80068BA0);
#endif

#include "ovl/shared/s_comb_8006A1A0.c"

#include "ovl/shared/s_comb_8006A230.c"

#include "ovl/shared/s_bp_80069028.c"

#include "ovl/shared/s_comb_8006A4F8.c"

#include "ovl/shared/s_comb_8006A740.c"

#include "ovl/shared/s_comb_8006A874.c"

extern s16 D_80093B18[]; /* voices: spin, by the side and the flip */
extern s16 D_80093B24[]; /* voices: number of flips */
extern s16 D_80093B34[]; /* voices: grabs */
extern s16 D_80093B50[]; /* voices: two cheers */
extern void func_800166DC();
extern int rand();

#ifdef NON_MATCHING
/* The voice names the jump t: direction and flips, then one grab or two.
   For the biggest jumps and for spins to one side it only cheers. */
void func_80069A4C(u8 *t) {
    s32 flip = *(s16 *)(t + 0x20);
    s32 spin = *(s16 *)(t + 0x22);
    s32 grab, n;

    if (spin > 0 || (flip < 0 ? -flip : flip) > 8) {
        func_800166DC(D_80093B50[rand() % 2]);
        return;
    }
    if (t[7] != 0) {
        func_800166DC(0x1F);
    }
    if (spin != 0) {
        n = spin < 0;
        if (flip != 0) {
            n += flip < 0 ? 4 : 2;
        }
        func_800166DC(D_80093B18[n]);
    }
    if (flip != 0) {
        n = (flip < 0 ? -flip : flip) - 1;
        if (n >= 8) {
            n = 7;
        }
        if (n > 0) {
            func_800166DC(D_80093B24[n]);
        }
    }
    grab = *(s16 *)(t + 0x1C);
    if (grab >= 0) {
        func_800166DC(grab == 5 && t[2] != 0 ? 7 : D_80093B34[grab]);
    }
    grab = *(s16 *)(t + 0x1E);
    if (grab >= 0) {
        func_800166DC(0x37); /* "to" */
        func_800166DC(grab == 5 && t[2] != 0 ? 7 : D_80093B34[grab]);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80069A4C);
#endif

#ifdef NON_MATCHING
/* The record of a jump from its points v. A jump of the same kind as the one
   before (prev) is counted, with the same two grabs it gives only 80%. */
void func_80069C30(u8 *v, HpJudge *j, u8 *prev) {
    s32 flip = *(s16 *)(v + 0xA);
    s32 spin = *(s16 *)(v + 0xC);
    s32 flip0 = *(s16 *)(prev + 0xA);
    s32 spin0 = *(s16 *)(prev + 0xC);

    func_8006A194(j);
    if (flip == 0 && spin == 0) {
        j->plain = 1;
        j->air = v[4] + v[5] + v[3] + v[1] + v[8];
        if (flip0 == 0 && spin0 == 0) {
            j->plain_again = 1;
        }
    } else {
        j->turned = 1;
        j->flip = flip + v[7] + v[1] + v[2] + v[4] + v[5] + v[3];
        j->spin = spin + *(s16 *)(v + 0xE);
        if (spin == 0) {
            if (flip0 != 0 && spin0 == 0) {
                j->flip_again = 1;
            }
        } else if (flip == 0) {
            if (flip0 == 0 && spin0 != 0) {
                j->spin_again = 1;
            }
        } else if (flip0 != 0 && spin0 != 0) {
            j->both_again = 1;
        }
    }
    if (*(s16 *)(v + 0x1C) >= 0 && *(s32 *)(v + 0x1C) == *(s32 *)(prev + 0x1C)) {
        j->air = j->air * 80 / 100;
        j->flip = j->flip * 80 / 100;
        j->spin = j->spin * 80 / 100;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80069C30);
#endif

typedef struct {
    struct {
        s32 angle, lost, pad[2];
    } e[5];
} HpAngles;
typedef struct {
    struct {
        s16 points, part;
        s32 pad;
    } e[4];
} HpRisks;
extern HpAngles D_80092130;
extern HpRisks D_80092180;

#ifdef NON_MATCHING
/* The landing of a jump: the steeper the angle and the fewer points of tricks,
   the more is lost. ok: -1 for a good landing (which also gives the height) */
void func_80069E90(u8 *v, HpJudge *j, s32 ok) {
    HpAngles angles = D_80092130;
    HpRisks risks = D_80092180;
    s32 a, i, lost, sum;

    if (ok == -1) {
        j->height = *(u16 *)(v + 0x10) + v[0];
    }
    a = *(s32 *)(v + 0x2C);
    if (a < 0) {
        a = -a;
    }
    if (a > 0x400) {
        a = 0x800 - a;
    }
    lost = 10;
    for (i = 0; i < 5; i++) {
        if (angles.e[i].angle >= a) {
            lost = angles.e[i].lost;
            break;
        }
    }
    if (ok == 0) {
        lost = 10;
    }
    sum = v[4] + v[5] + v[3] + *(s16 *)(v + 0xA) + *(s16 *)(v + 0xC) + *(s16 *)(v + 0xE);
    for (i = 0; i < 4; i++) {
        if (risks.e[i].points >= sum) {
            break;
        }
    }
    lost = lost * (i < 4 ? risks.e[i].part : 6) / 10;
    if (lost < 0) {
        lost = 0;
    }
    j->landing = lost > 100 ? 100 : lost;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80069E90);
#endif

#ifdef NON_MATCHING
/* Add a jump's record to the sums */
void func_8006A0B4(HpJudge *j, HpJudge *sum) {
    sum->air += j->air;
    sum->flip += j->flip;
    sum->spin += j->spin;
    sum->height += j->height;
    sum->landing += j->landing;
    sum->plain += j->plain;
    sum->turned += j->turned;
    sum->plain_again += j->plain_again;
    sum->flip_again += j->flip_again;
    sum->spin_again += j->spin_again;
    sum->both_again += j->both_again;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006A0B4);
#endif

#ifdef NON_MATCHING
void func_8006A194(HpJudge *j) {
    j->air = 0;
    j->flip = 0;
    j->spin = 0;
    j->height = 0;
    j->landing = 0;
    j->plain = 0;
    j->turned = 0;
    j->plain_again = 0;
    j->flip_again = 0;
    j->spin_again = 0;
    j->both_again = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006A194);
#endif

extern u32 *func_800866C4(u32 *ot, u32 *p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 total, s32 x, s32 y, s16 go);

#ifdef NON_MATCHING
#define HP_MOST(v, max) ((v) > (max) ? (max) : (v))
#define HP_LEAST0(v) ((v) < 0 ? 0 : (v))

/* The marks of the five judges, 0 to 100 each; returns the sum */
static s32 _hp_marks(s32 *mark) {
    HpJudge *sum = (HpJudge *)D_8009A87C;
    s32 n;

    n = sum->air / 20;
    mark[0] = HP_MOST(n, 100);
    sum->flip = HP_MOST(sum->flip, 7000);
    n = sum->height / 8;
    mark[1] = HP_MOST(n, 100);
    n = (s16)D_8009A868 * 10;
    n = HP_MOST(n, 100) - sum->landing;
    mark[2] = HP_LEAST0(n);
    n = (sum->flip + sum->spin) / 95;
    mark[3] = HP_MOST(n, 100);
    n = (mark[0] + mark[1] + mark[2] + mark[3]) / 4;
    n = HP_MOST(n, 100) - (sum->plain_again + sum->flip_again + sum->spin_again + sum->both_again) * 3;
    mark[4] = HP_LEAST0(n);
    return mark[0] + mark[1] + mark[2] + mark[3] + mark[4];
}

/* Draw the marks one after the other (hold: -1 starts again from the first)
   and return their sum */
s32 func_8006A1C4(s32 unused, s32 hold) {
    s32 mark[5];
    s32 total = _hp_marks(mark);

    D_80058ACC = func_800866C4(sd_comb_800A5D0C[0]->org + 3, D_80058ACC, mark[0], mark[1], mark[2], mark[3], mark[4],
                               total, 60, 50, hold >= 0);
    return total;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006A1C4);
#endif

#ifdef NON_MATCHING
/* The sum of the marks, for the records */
s32 func_8006A41C(void) {
    s32 mark[5];

    return _hp_marks(mark);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006A41C);
#endif

#include "ovl/shared/s_comb_8006A8A8.c"

#include "ovl/shared/s_comb_8006A9EC.c"

#include "ovl/shared/s_hp_8006A874.c"

#include "ovl/shared/s_comb_8006AB94.c"

#include "ovl/shared/s_comb_8006AC14.c"

#include "ovl/shared/s_comb_8006AC7C.c"

#include "ovl/shared/s_bp_80069C8C.c"

#include "ovl/shared/s_comb_8006B2D0.c"

#include "ovl/shared/s_comb_8006B370.c"

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920__hp.c"

#include "ovl/shared/s_comb_8006BB20.c"

#include "ovl/shared/s_comb_8006BB5C.c"

#include "ovl/shared/s_comb_8006BBB4.c"

#include "ovl/shared/s_comb_8006BC04.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/s_bp_8006A79C.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_hp_8006BCD0.c"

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

#include "ovl/shared/s_comb_80070E10.c"

#include "ovl/shared/s_comb_80071348.c"

#include "ovl/shared/s_bp_8006FF34.c"

#include "ovl/shared/s_comb_80072164.c"

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/s_comb_800722F8.c"

#include "ovl/shared/s_comb_800725EC.c"

#include "ovl/shared/s_comb_800728EC__hp.c"

#include "ovl/shared/s_comb_80073254__hp.c"

#include "ovl/shared/s_omt_80071CD0.c"

#include "ovl/shared/s_comb_8007379C.c"

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_80073AFC);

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

#include "ovl/shared/s_comb_800751B0.c"

#include "ovl/shared/s_comb_800756DC.c"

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

#include "ovl/shared/s_hp_80075B48.c"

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

void s_comb_80065BA0(s32 demo) {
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

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_8007E048);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_8007E174);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_8007E198);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_8007E6D4);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_8007E728);

INCLUDE_ASM("asm/ovl/hp/nonmatchings/hp", s_comb_8007E918);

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

#include "ovl/shared/s_comb_80081270.c"

#include "ovl/shared/s_comb_800812E4.c"

extern s16 D_8009B548; /* frames since the marks began */
extern s16 D_80099448; /* lines that had their sound */
extern void func_80015B70();

#ifdef NON_MATCHING
#include "ovl/shared/panel_sprite.h"

u32 *func_80086A78(u32 *ot, u32 *p, s32 row, s16 mark, s32 x, s32 y);
u32 *func_80086DD4(u32 *ot, u32 *p, s16 total, s32 x, s32 y);

/* The marks at (x, y): a new line every 18 frames, then the total, each with a
   sound. go == 0 starts again. */
u32 *func_800866C4(u32 *ot, u32 *p, s16 a, s16 b, s16 c, s16 d, s16 e, s16 total, s32 x, s32 y, s16 go) {
    s16 mark[5];
    s32 i;

    mark[0] = a;
    mark[1] = b;
    mark[2] = c;
    mark[3] = d;
    mark[4] = e;
    if (go == 0) {
        D_8009B548 = 0;
    }
    for (i = 0; i < D_8009B548 / 18 && i < 5; i++) {
        p = func_80086A78(ot, p, i, mark[i], x, y + i * 16);
    }
    if (D_8009B548 > 120) {
        p = func_80086DD4(ot, p, total, x + 16, y + 92);
    }
    if (i != 0 && D_80099448 != i) {
        func_80015B70(0x1B, 0x80);
        D_80099448 = i;
    }
    if (D_8009B548 == 120) {
        func_80015B70(0x1B, 0x80);
    }
    p = _panel_page(ot, p, GetTPage(0, 0, 0x140, 0));
    D_8009B548++;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800866C4);
#endif

#ifdef NON_MATCHING
/* Sort 5 numbers, biggest first; order: where each one was */
void func_8008698C(s16 *v, s16 *order) {
    s32 i, k;
    s16 w;

    for (i = 0; i < 5; i++) {
        order[i] = i;
    }
    for (i = 0; i < 5; i++) {
        for (k = i + 1; k < 5; k++) {
            if (v[i] < v[k]) {
                w = v[i], v[i] = v[k], v[k] = w;
                w = order[i], order[i] = order[k], order[k] = w;
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008698C);
#endif

u32 *func_800870C0(u32 *ot, u32 *p, s32 digit, s32 x, s32 y, s32 kind);

#ifdef NON_MATCHING
/* The digits of a mark as 12.3 (kind 0 small, 1 big); 10 is the point */
#define HP_NUMBER(p, value, x, y, step, kind)                              \
    if ((value) / 100 != 0) {                                              \
        p = func_800870C0(ot, p, (value) / 100, x, y, kind);               \
    }                                                                      \
    p = func_800870C0(ot, p, (value) / 10 % 10, (x) + (step), y, kind);    \
    p = func_800870C0(ot, p, 10, (x) + (step) * 2, y, kind);               \
    p = func_800870C0(ot, p, (value) % 10, (x) + (step) * 3, y, kind)

/* One judge: what is judged, the mark, and the sign behind it */
u32 *func_80086A78(u32 *ot, u32 *p, s32 row, s16 mark, s32 x, s32 y) {
    static const struct {
        u8 u, v, w, h;
    } labels[5] = {
        {0x00, 0x00, 0x80, 12}, {0x80, 0x00, 0x40, 12}, {0xC0, 0x00, 0x38, 12}, {0x00, 0x0C, 0x40, 12}, {0x40, 0x0C, 0x68, 12},
    };

    p = _panel_sprite(ot, p, x - 160, y - 120, labels[row].u, labels[row].v, labels[row].w, labels[row].h, 0x300, 0x1D2, 0);
    HP_NUMBER(p, mark, x + 0x88, y, 8, 0);
    return _panel_sprite(ot, p, x + 8, y - 116, 0xB0, 0x28, 24, 8, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80086A78);
#endif

#ifdef NON_MATCHING
/* The total */
u32 *func_80086DD4(u32 *ot, u32 *p, s16 total, s32 x, s32 y) {
    p = _panel_sprite(ot, p, x - 160, y - 120, 0xD0, 0x18, 40, 12, 0x300, 0x1D2, 0);
    HP_NUMBER(p, total, x + 0x40, y - 12, 16, 1);
    return _panel_sprite(ot, p, x - 16, y - 124, 0xB0, 0x18, 32, 16, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80086DD4);
#endif

#ifdef NON_MATCHING
/* A digit, small (8 x 12) or big (16 x 24) */
u32 *func_800870C0(u32 *ot, u32 *p, s32 digit, s32 x, s32 y, s32 kind) {
    s32 w = kind == 0 ? 8 : 16;

    return _panel_sprite(ot, p, x - 160, y - 120, (kind == 0 ? 0xA8 : 0) + digit * w, kind == 0 ? 0x0C : 0x18, w,
                         kind == 0 ? 12 : 24, 0x300, 0x1D2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800870C0);
#endif

#include "ovl/shared/s_comb_8008EBB0.c"

#include "ovl/shared/s_comb_8008EE7C.c"

#include "ovl/shared/s_comb_8008F078.c"

#include "ovl/shared/s_hp_8008836C.c"

#include "ovl/shared/s_hp_800884D0.c"

#include "ovl/shared/s_hp_800885D8.c"

#include "ovl/shared/s_comb_8008AFF8.c"

#include "ovl/shared/s_hp_80088E54.c"

#include "ovl/shared/s_hp_80088F20.c"

#include "ovl/shared/s_comb_8008BAC8__omt.c"

#include "ovl/shared/s_comb_8008C29C.c"

#include "ovl/shared/s_hp_8008A054.c"

#include "ovl/shared/s_hp_8008A470.c"

#include "ovl/shared/s_comb_8008B9DC.c"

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

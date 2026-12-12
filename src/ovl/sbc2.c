#define OVL_SBC2
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/sbc2/nonmatchings/sbc2"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_sbc2_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_sbc2_entry);
#endif

#include "ovl/shared/s_comb_8005AEA4.c"

#include "ovl/shared/s_comb_8005AF30__sbc2.c"

#include "ovl/shared/s_bp_8005B4A4.c"

#include "ovl/shared/s_comb_8005B808.c"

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

#include "ovl/shared/s_comb_8005F23C__sbc2.c"

/* One of the 8 riders of the race. Only three of them are full riders (their
   record is at 0x4928); the others just move from triangle to triangle. */
typedef struct {
    s16 tri;     /* triangle of the course */
    u8 pad2;
    u8 who;
    u8 pad4[0x54];
    s16 place;   /* 0x58, 1 to 8 */
    u8 pad5A[2];
    s16 end;     /* 0x5C, the triangle of the finish */
    s16 path;    /* 0x5E, takes the other way where the course forks */
    s16 pace;    /* 0x60, frames per triangle */
    s16 count;   /* 0x62, frames on this triangle */
    s16 delay;   /* 0x64, frames until the start, below 0 in the race */
    s16 time;    /* 0x66, frame of the finish; not above 0: still racing */
    s32 total;   /* 0x68, time he needs for the course, in ms */
    u8 rest[0x1288 - 0x6C];
} Racer;

extern u8 D_80091054[];      /* Racer[8] */
extern u8 D_80091020[];      /* how far away each rider is, in triangles */
extern u8 D_80091027;        /* who is in each place, from [1] */
extern u8 *D_80091030;       /* s16 per place: % by which the others slow down (or hurry, below 0) */
extern u8 *D_8009A540;       /* the places where the course forks: triangle, next, other way (s16) */
extern s32 D_8009A544;       /* how many */
extern s32 sd_comb_8009FFB0; /* frames since the start */
extern u8 *sd_comb_800A5B10[3];
extern s32 sd_comb_800A5AE8;
extern S8005FBB0 *sd_sbc1_80090BFC; /* the championship */
#define RACERS ((Racer *)D_80091054)
#define RECORD(r) (*(Racer **)((r) + 0x4928))

#ifdef NON_MATCHING
/* The player's place in the race, 1 to 8 */
s32 func_8005F26C(void) {
    return *(s16 *)(sd_comb_800A5B10[0] + 0x4924);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F26C);
#endif

extern s16 D_8008E7F0; /* frames until the announcer may talk about places again */
extern s32 s_comb_8007DBB8();
extern s32 s_comb_80069CE0();
extern void s_comb_80069D40();
extern int rand();

#ifdef NON_MATCHING
/* The places in the race: finished riders by time, then by progress along the
   course; on the same triangle who gets to the next one first. Two full riders
   on one triangle: who is ahead in the direction of the course. Then the
   announcer may talk about a place won or lost. */
void s_bp_8005EA24(void) {
    s32 tri[8], rank[8], tri1[8], delay[8], time[8], time1[8], left[8], order[8], full[3], prog[8];
    Racer *racer = RACERS;
    s32 before = racer[0].place;
    s32 course = sd_comb_800A5D5C->unk14;
    s32 i, j, k, n, a, best, p, t, d, l, x;
    u8 *ri, *rj, *c0, *c1;

    for (i = 0; i < 8; i++) {
        rank[i] = i + 1;
        tri[i] = tri1[i] = racer[i].tri;
        left[i] = racer[i].pace - racer[i].count;
        delay[i] = racer[i].delay;
        time[i] = time1[i] = racer[i].time;
        prog[i] = time[i] < 0 ? s_comb_8007DBB8(course, tri[i]) : 0x1FF;
        if (delay[i] < 0) {
            delay[i] = -1;
        }
        for (k = 0; k < 3; k++) {
            if (RECORD(sd_comb_800A5B10[k]) == &racer[i]) {
                full[k] = i;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        n = -1;
        d = 10000;
        t = 10000;
        l = 10000;
        best = -1;
        p = -1;
        for (j = 0; j < 8; j++) {
            if (time1[j] >= 0 ? time1[j] < t : p < 0x100 && p < prog[j]) {
                if (time1[j] >= 0) {
                    t = time1[j];
                    p = 0x1FF;
                } else {
                    p = prog[j];
                }
                best = j;
                n = tri1[j];
                d = delay[j];
                l = left[j];
            } else if (time1[j] < 0 && p < 0x100 && tri1[j] == n) {
                if (delay[j] < d || (delay[j] < 0 && left[j] < l)) {
                    d = delay[j];
                    l = left[j];
                    best = j;
                }
            }
        }
        order[i] = best;
        tri1[best] = -2;
        delay[best] = 20000;
        time1[best] = 20000;
        left[best] = 20000;
        prog[best] = -2;
    }
    for (i = 0; i < 8; i++) {
        rank[order[i]] = i + 1;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (i == j || tri[i] != tri[j] || time[i] >= 0 || time[j] >= 0) {
                continue;
            }
            ri = NULL;
            rj = NULL;
            for (k = 0; k < 3; k++) {
                if (RECORD(sd_comb_800A5B10[k])->delay < 0) {
                    if (full[k] == i) {
                        ri = sd_comb_800A5B10[k];
                    } else if (full[k] == j) {
                        rj = sd_comb_800A5B10[k];
                    }
                }
            }
            if (ri == NULL || rj == NULL) {
                continue;
            }
            n = tri[i];
            c0 = (u8 *)(sd_comb_800A5AE8 + n * 0x38);
            for (k = 0; k < 3; k++) {
                x = ((s16 *)(c0 + 0xC))[k];
                if (n < x) {
                    n = x;
                }
            }
            c1 = (u8 *)(sd_comb_800A5AE8 + n * 0x38);
            a = ratan2(*(s32 *)(rj + 0x84) - *(s32 *)(ri + 0x84), *(s32 *)(rj + 0x8C) - *(s32 *)(ri + 0x8C));
            a -= ratan2(*(s32 *)(c1 + 0) - *(s32 *)(c0 + 0), *(s32 *)(c1 + 8) - *(s32 *)(c0 + 8));
            a = (a << 20) >> 20;
            if ((u32)(a + 0x400) >= 0x801 ? rank[j] < rank[i] : rank[i] < rank[j]) {
                x = rank[i];
                rank[i] = rank[j];
                rank[j] = x;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        racer[i].place = rank[i];
        for (k = 0; k < 3; k++) {
            if (RECORD(sd_comb_800A5B10[k]) == &racer[i]) {
                *(s16 *)(sd_comb_800A5B10[k] + 0x4924) = rank[i];
            }
        }
    }
    for (i = 0; i < 8; i++) {
        (&D_80091027)[rank[i]] = i;
    }
    if (racer[0].delay < 0) {
        if (s_comb_80069CE0(0x20000) == -1 && racer[0].place != before && D_8008E7F0 == 0) {
            s_comb_80069D40(racer[0].place < before ? (rand() & 1 ? 0xB : 0xC) : (rand() & 1 ? 0x17 : 0x18));
            D_8008E7F0 = 60;
        }
        if (D_8008E7F0 != 0) {
            D_8008E7F0--;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005EA24);
#endif

#include "ovl/shared/s_comb_8005F7EC.c"

#include "ovl/shared/s_comb_8005FB48.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/s_bp_8005F158.c"

#include "ovl/shared/s_comb_8006009C.c"

#include "ovl/shared/s_bp_8005F5BC__sbc2.c"

extern s16 *D_8008E7A8[];    /* per course: its length in triangles, for both ways */
extern void func_80060C58();
extern void func_8006094C();

#ifdef NON_MATCHING
/* The triangle after this one; where the course forks, path takes the other way */
static s32 _racer_next(s32 tri, s32 path) {
    s16 *fork = (s16 *)D_8009A540;
    s32 i;

    for (i = 0; i < D_8009A544; i++, fork += 4) {
        if (tri == fork[0]) {
            return fork[2] < 0 || path == 0 ? fork[1] : fork[2];
        }
    }
    return tri + 1;
}

/* One frame of the race for all 8 riders. Those that are full riders are only
   copied (unless alone == -1: then everybody moves in the short form). */
void func_800603F0(s32 paused, s32 alone) {
    Racer *racer = RACERS;
    u8 *me = sd_comb_800A5B10[0];
    s32 place = *(s16 *)(me + 0x4924);
    s32 tri = *(s16 *)(me + 0x3C);
    s32 help = ((s16 *)D_80091030)[place - 1];
    s32 full[4];
    s32 i, k, n, add, count;
    u32 total;
    Racer *w;
    u8 *r;

    /* the pace; riders ahead or behind wait for the player or leave him */
    for (i = 0; i < 8; i++) {
        w = &racer[i];
        total = w->total;
        add = 0;
        if (help > 0 && w->place < place) {
            total += total * help / 100;
            add = 1;
        } else if (help < 0 && place < w->place) {
            total -= total * -help / 100;
            add = -1;
        }
        w->pace = (s32)(total * 30 / (u32)D_8008E7A8[sd_comb_800A5D5C->unk14][w->path]) / 1000 + add;
    }
    if (alone == 0) {
        for (k = 0; k < 3; k++) {
            r = sd_comb_800A5B10[k];
            w = RECORD(r);
            w->tri = *(s16 *)(r + 0x3C);
            w->count = w->pace / 2;
            w->place = *(s16 *)(r + 0x4924);
            full[k] = w->who;
            if ((w->time == 0 || (w->tri >= w->end && w->time < 0)) && (racer[0].time < 0 || k == 0)) {
                w->time = sd_comb_8009FFB0;
                if (k == 0 && *(s16 *)(r + 0xCBE) == 3) {
                    *(s16 *)(r + 0xCBE) = 4;
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        w = &racer[i];
        if (paused != 0) {
            continue;
        }
        if (w->delay >= 0) {
            w->delay--;
        } else if (sd_comb_8009FFB0 < 0 && w->place == 1) {
            sd_comb_8009FFB0 = 0;
        }
        if (alone == 0) {
            for (k = 0; k < 3; k++) {
                if (full[k] == w->who) {
                    break;
                }
            }
            if (k < 3) {
                continue;
            }
        }
        if (w->delay >= 0) {
            continue;
        }
        count = w->count;
        if (alone == 0 && D_80091020[w->who] < 3) { /* too near to be seen missing: put him elsewhere */
            if (w->place < place) {
                n = tri + 3;
                if (w->end < n) {
                    n = w->end - 1;
                }
            } else {
                n = tri - 2;
                if (n < 0) {
                    n = 0;
                }
            }
            if (w->tri < w->end && n >= w->end) {
                w->tri = w->end;
                count = w->pace;
            } else {
                w->tri = n;
                count = 0;
            }
        }
        if (count >= w->pace) {
            n = _racer_next(w->tri, w->path);
            if (n >= w->end) {
                if (w->time <= 0) {
                    w->time = sd_comb_8009FFB0;
                }
                n = w->end;
            }
            w->tri = n;
            w->count = 0;
        } else {
            w->count = count + 1;
        }
    }
    if (racer[0].delay < 0) {
        func_80060C58();
    } else {
        func_8006094C();
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800603F0);
#endif

extern void s_bp_8005F158(u8 *r, u8 *rec, s32 reset, s32 from);

#ifdef NON_MATCHING
/* Before the start: give the two other full riders to the neighbours of the
   rider whose turn it is, keeping those that are there already */
void func_8006094C(void) {
    Racer *racer = RACERS;
    Racer *want[2] = {NULL, NULL};
    s32 slot[2] = {-1, -1};
    s32 place[8], order[8];
    s32 i, k, n, best, who;
    Racer *w;

    for (i = 0; i < 8; i++) {
        place[i] = racer[i].place;
    }
    for (i = 0; i < 8; i++) {
        best = 0x100;
        who = -1;
        for (k = 0; k < 8; k++) {
            if (place[k] < best) {
                best = place[k];
                who = k;
            }
        }
        order[i] = who;
        place[who] = 0x1000;
    }
    for (i = 0; i < 8; i++) {
        if (racer[order[i]].delay >= 0) {
            if (i > 0) {
                i--;
            }
            n = 0;
            for (k = 0; k < 3 && n < 2 && i + k < 8; k++) {
                w = &racer[order[i + k]];
                if (w != RECORD(sd_comb_800A5B10[0])) {
                    want[n] = w;
                    slot[n++] = order[i + k];
                }
            }
            break;
        }
    }
    for (k = 1; k < 3; k++) {
        for (i = 0; i < 2; i++) {
            if (want[i] == RECORD(sd_comb_800A5B10[k])) {
                if (k != i + 1) {
                    n = slot[0], slot[0] = slot[1], slot[1] = n;
                    w = want[0], want[0] = want[1], want[1] = w;
                }
                break;
            }
        }
    }
    for (k = 1; k < 3; k++) {
        if (slot[k - 1] >= 0 && want[k - 1] != RECORD(sd_comb_800A5B10[k])) {
            s_bp_8005F158(sd_comb_800A5B10[k], (u8 *)want[k - 1], -1, 0);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006094C);
#endif

extern void func_80060EB4();

#ifdef NON_MATCHING
/* In the race: when one of the two other full riders is far away, or finished
   a second ago, let him be somebody else */
void func_80060C58(void) {
    s32 other[2];
    s32 i, k, n, who, done;
    Racer *w;

    for (i = 1; i < 3; i++) {
        n = 0;
        for (k = 0; k < 3; k++) {
            w = RECORD(sd_comb_800A5B10[k]);
            if (k == i) {
                who = w->who;
            } else {
                other[n++] = w->who;
            }
        }
        w = RECORD(sd_comb_800A5B10[i]);
        done = w->time >= 0 && sd_comb_8009FFB0 - w->time >= 31;
        if (done || D_80091020[who] >= 3) {
            func_80060EB4(sd_comb_800A5B10[i], other[0], other[1], done ? -1 : 0);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060C58);
#endif

#ifdef NON_MATCHING
/* Is place p no better than `best` for a rider to be shown? Those behind the
   player come first, then the nearest place (player: me) */
static s32 _racer_worse(s32 me, s32 p, s32 best) {
    if (me < p) {
        return best < p || best < me;
    }
    return best < me && p < best;
}

/* Let full rider r be the nearest rider who is still in the race and is not a
   or b (nothing calls this) */
void func_80060D80(u8 *r, s32 a, s32 b) {
    Racer *racer = RACERS;
    s32 me = RECORD(sd_comb_800A5B10[0])->place;
    s32 best = -1, far = 0x40, place = 8;
    s32 i, who;

    for (i = 0; i < 8; i++) {
        who = racer[i].who;
        if (racer[i].time > 0 || who == a || who == b || far < D_80091020[who]) {
            continue;
        }
        if (D_80091020[who] == far && _racer_worse(me, racer[i].place, place)) {
            continue;
        }
        far = D_80091020[who];
        place = racer[i].place;
        best = i;
    }
    if (best >= 0 && RECORD(r) != &racer[best]) {
        s_bp_8005F158(r, (u8 *)&racer[best], -1, -1);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060D80);
#endif

#ifdef NON_MATCHING
/* Let full rider r be the nearest rider who is still in the race and is not a
   or b. One ahead of the player is put a triangle further. done: r finished;
   then the distance is counted from the player's triangle. */
void func_80060EB4(u8 *r, s32 a, s32 b, s32 done) {
    Racer *racer = RACERS;
    s32 me = RECORD(sd_comb_800A5B10[0])->place;
    s32 tri = RECORD(sd_comb_800A5B10[0])->tri;
    s32 best = -1, place = 8;
    s32 far = done == 0 ? 0x40 : RECORD(r)->end;
    s32 i, who, d;
    Racer *w;

    for (i = 0; i < 8; i++) {
        w = &racer[i];
        who = w->who;
        if (w->time >= 0 || who == a || who == b) {
            continue;
        }
        if (done == 0) {
            d = D_80091020[who];
        } else {
            d = w->tri - tri;
            if (d < 0) {
                d = -d;
            }
        }
        if (far < d || (D_80091020[who] == far && _racer_worse(me, w->place, place))) {
            continue;
        }
        far = D_80091020[who];
        place = w->place;
        best = i;
    }
    if (best >= 0 && RECORD(r) != &racer[best]) {
        w = &racer[best];
        if (me < w->place) {
            w->tri = _racer_next(w->tri, w->path);
        }
        if ((u32)(**(u16 **)(r + 0x6D8) - 3) >= 2) {
            s_bp_8005F158(r, (u8 *)w, -1, -1);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060EB4);
#endif

extern s32 func_80061274();

#ifdef NON_MATCHING
/* End of the race: let the others finish, then write everybody's time into the
   championship. state 5: the player finished too, else he has no time. */
void func_80061130(s32 state) {
    Racer *racer = RACERS;
    s32 place = racer[0].place;
    s32 time = *(s32 *)(sd_comb_800A5B10[0] + 0xE24);
    s32 i;

    do {
        if (sd_comb_8009FFB0 >= 0) {
            sd_comb_8009FFB0++;
        }
        func_800603F0(0, -1);
        for (i = 1; i < 8; i++) {
            if (racer[i].time <= 0) {
                break;
            }
        }
    } while (i < 8);
    if (state != 5) {
        time = -1;
    }
    for (i = 0; i < 8; i++) {
        sd_sbc1_80090BFC->e[racer[i].who].unk90 = i == 0 ? time : func_80061274(&racer[i], place, time);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061130);
#endif

#ifdef NON_MATCHING
/* A rider's time in ms: from the frame he finished (but not the player's time,
   mine), or else guessed from his place and the player's */
s32 func_80061274(Racer *w, s32 place, s32 mine) {
    s32 t;

    if (w->time > 0) {
        t = w->time * 33;
        if (t != mine) {
            t += rand() % 33;
        }
        return t;
    }
    t = mine != -1 ? mine + (w->place - place) * 2 * 1000 : w->total;
    return t + rand() % 2000 - 1000;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061274);
#endif

#ifdef NON_MATCHING
/* Run the race until the player's start is 180 frames away */
void func_80061364(void) {
    for (;;) {
        func_800603F0(0, -1);
        if (RACERS[0].delay == 180) {
            return;
        }
        if (sd_comb_8009FFB0 >= 0) {
            sd_comb_8009FFB0++;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061364);
#endif

extern s16 D_80010CD4[]; /* points of each place */

#ifdef NON_MATCHING
/* The first three of the championship by points, into out; the player's place
   there is returned (0 is the first) */
s32 func_800613D0(s16 *out) {
    s32 points[8], order[8];
    s32 races = *(s16 *)((u8 *)sd_comb_800A5D5C + 0x2A);
    s32 me = sd_comb_800A5D5C->unk0;
    s32 place = 0;
    s32 i, k, best, who;

    for (i = 0; i < 8; i++) {
        points[i] = 0;
        for (k = 0; k < races; k++) {
            if (sd_sbc1_80090BFC->e[i].unk94[k] >= 0) {
                points[i] += D_80010CD4[sd_sbc1_80090BFC->e[i].unk94[k]];
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (i != me && points[me] < points[i]) {
            place++;
        }
    }
    for (k = 0; k < 7; k++) {
        best = -1;
        who = -1;
        for (i = 0; i < 8; i++) {
            if (i != me && best < points[i]) {
                best = points[i];
                who = i;
            }
        }
        order[k] = who;
        points[who] = -2;
    }
    k = 0;
    for (i = 0; i < 3; i++) {
        out[i] = i == place ? me : order[k++];
    }
    return place;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800613D0);
#endif

extern s16 D_8008D064[]; /* music of each rider */
extern s16 D_8009B7D4[]; /* the first three of the championship */
extern s32 sd_bp_8009D664; /* how the race ended */
extern void s_comb_800658FC();
extern void func_80015C8C();
extern void SpuSetKey();
extern void func_80081D98();
extern s32 func_800820B8();
extern void s_sbc1_8005FBB0();

#ifdef NON_MATCHING
/* After a race of the championship: times, points and the results screen.
   Returns what comes next: 1 the next race, 0xA or 0xB the choices on the
   screen (0xB: the last three races again), 0xC the end of all races, 0 the
   menu. need: the place that must be reached to go on. */
s32 func_800615B0(s32 need, s32 *places, s32 *points) {
    s32 last = *(s16 *)((u8 *)sd_comb_800A5D5C + 0x2A) - 1;
    s32 me = sd_comb_800A5D5C->unk0;
    s32 next = 2;
    s32 res = -1;
    s32 i, k, first;
    S8005FBB0 *t;

    if (sd_bp_8009D664 != 3) {
        s_comb_800658FC(0x27, 0x28);
        func_80015C8C(0xB9C, 0x800000, 2, 0xC0);
        func_80061130(sd_bp_8009D664);
        func_80081D98(places, points, sd_sbc1_80090BFC, me);
        res = func_800820B8(1, sd_sbc1_80090BFC, me, need, places, points);
        if (sd_sbc1_80090BFC->unk0 >= last
            && (need < 0 || (sd_bp_8009D664 == 5 && need >= RACERS[0].place - 1))) {
            next = 0xC;
        }
        if (next != 0xC) {
            SpuSetKey(0, 0x800000);
            s_comb_800658FC(0x27, 0x28);
        }
    }
    if (res == 0) {
        next = 1;
        s_comb_800658FC(0x1B, D_8008D064[me]);
    } else if (res == 1) {
        next = 0xA;
    } else if (res == 3) {
        next = 0xB;
        t = sd_sbc1_80090BFC;
        first = t->unk0 / 3;
        if (first >= 3) {
            first = 2;
        }
        first *= 3;
        t->unk0 = first - 1;
        t->unk4 = 0;
        for (i = 0; i < 8; i++) {
            t->e[i].unk0 = 0;
            for (k = 0; k < 2; k++) {
                t->e[i].unk2[k] = -1;
                t->e[i].s[k].unk0 = 0;
                t->e[i].s[k].unk22 = 0;
            }
            t->e[i].unk8E = 0;
            t->e[i].unk90 = 0;
            for (k = first; k < 10; k++) {
                t->e[i].unk94[k] = -1;
            }
        }
    } else if (next != 0xC) {
        next = 0;
        s_sbc1_8005FBB0();
    }
    sd_sbc1_80090BFC->pad8 = func_800613D0(D_8009B7D4);
    return next;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800615B0);
#endif

#include "ovl/shared/s_sbc1_8005FBB0.c"

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_800606F0);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_80060728);

#include "ovl/shared/s_comb_8006076C.c"

#include "ovl/shared/s_comb_800607B4.c"

#include "ovl/shared/s_comb_800608D4.c"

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

#include "ovl/shared/s_comb_80063460.c"

#include "ovl/shared/s_bp_8006268C__sbc2.c"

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

#include "ovl/shared/s_comb_80064AC0.c"

#include "ovl/shared/s_comb_80065278__sbc2.c"

#include "ovl/shared/s_comb_80065428.c"

#include "ovl/shared/s_comb_800654F0.c"

#include "ovl/shared/func_80066614.c"

#include "ovl/shared/func_800666A4.c"

#include "ovl/shared/s_sbc2_8006684C.c"

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_800658FC);

#include "ovl/shared/s_comb_80065968.c"

void s_comb_80065BA0(s32 demo) {
}

#include "ovl/shared/s_comb_80065BA8.c"

#include "ovl/shared/s_comb_80065F5C.c"

#include "ovl/shared/s_bp_800685E4.c"

#include "ovl/shared/s_bp_8006865C.c"

#include "ovl/shared/s_bp_80068770.c"

#include "ovl/shared/s_comb_80069ACC.c"

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_80069CE0);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_80069D40);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_omt_80068C64);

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

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920.c"

#include "ovl/shared/s_comb_8006BB20.c"

extern u32 *func_80081A3C();

#ifdef NON_MATCHING
/* The lap sign */
void func_8006C6C0(ShWidget *w, s32 unused, s32 *count, s32 hold, s32 kind) {
    D_80058ACC = func_80081A3C((u32 *)(w->unk4 + 0xC), D_80058ACC, count, kind == 1, hold);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006C6C0);
#endif

#include "ovl/shared/s_comb_8006BBB4.c"

#include "ovl/shared/s_comb_8006BC04.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/s_comb_8006BD38.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_bp_8006A95C.c"

#include "ovl/shared/s_comb_8006C2C8.c"

#include "ovl/shared/s_comb_8006C358.c"

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8006C4AC);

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

#include "ovl/shared/s_bp_8006FB10.c"

#include "ovl/shared/s_bp_8006FF34.c"

#include "ovl/shared/s_comb_80072164.c"

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/s_comb_800722F8.c"

#include "ovl/shared/s_comb_800725EC.c"

#include "ovl/shared/s_comb_800728EC__sbc2.c"

#include "ovl/shared/s_comb_80073254__sbc2.c"

#include "ovl/shared/s_sbc2_80073DE4.c"

#include "ovl/shared/s_bp_80071D78.c"

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_80073AFC);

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

#include "ovl/shared/s_bp_800746A0.c"

#include "ovl/shared/s_bp_800748B0.c"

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

#include "ovl/shared/s_bp_800766E4.c"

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

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8007E048);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8007E174);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8007E198);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8007E6D4);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8007E728);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", s_comb_8007E918);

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

extern void *func_80012950();
extern void *func_80012B6C();
extern void *func_80012C30();
extern void *func_80012EA0();
extern void *func_800129E8();
extern void *func_800130F0();
extern void *func_80013340();
extern void *func_8001DFCC();
extern u32 *func_80013654();
extern s16 sd_comb_8009C50C[11];
extern u16 D_80047DC0;        /* frame counter */
extern s32 D_80047DA0[];      /* points of each place */
extern TexCell D_8008E220;    /* a digit, and the dot */
extern TexCell D_8008E22C;
extern TexCell D_8008E244[2]; /* the signs of func_80081A3C */

#ifdef NON_MATCHING
/* A picture at (x, y), shaded grey, and its texture page */
static void *_res_cell(u32 *ot, void *p, s32 x, s32 y, TexCell *c, s32 shade) {
    p = func_80012950(ot, p, x, y, c, shade & 0xFF);
    return func_80012B6C(ot, p, c->tpage);
}
#endif

#ifdef NON_MATCHING
/* A number, right-aligned: two digits, a dot and up to two more in front */
void *func_80081760(u32 *ot, void *p, s32 value) {
    TexCell digit = D_8008E220;
    s32 x = 0x16;
    s32 i;

    if (value < 0) {
        return p;
    }
    for (i = 0; i < 5; i++) {
        if (i == 4 && value == 0) {
            break;
        }
        if (i == 2) {
            x -= 8;
            p = _res_cell(ot, p, x, -0x30, &D_8008E22C, 0x80);
        } else {
            x -= 0xC;
            /* every digit has its own palette */
            digit.clut = (((value % 10) * 16 + 0x300) >> 4 & 0x3F) | 0x7540;
            p = _res_cell(ot, p, x, -0x40, &digit, 0x80);
            value /= 10;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80081760);
#endif

#include "ovl/shared/s_comb_8008EBB0__sbc2.c"

#ifdef NON_MATCHING
/* The lap sign: it slides in and wobbles; with `two` it slides out again while
   a second one comes in. hold: the time stands still (pause) */
u32 *func_80081A3C(u32 *ot, u32 *p, s32 *count, s32 two, s32 hold) {
    TexCell *c = &D_8008E244[0];
    s32 t = *count;
    s32 step = 0;
    s32 w;

    if (t < 0) {
        return p;
    }
    if (two && t >= 0x24) {
        t -= 0x24;
        if (t < 5) {
            w = c->w / 2;
            p = func_80013654(ot, p, 6, -t * (w + 0xA0) / 5 - w, -0x20 - c->h / 2, c);
        }
        c = &D_8008E244[1];
    }
    if (t < 5) {
        w = c->w / 2;
        p = func_80013654(ot, p, 6, (5 - t) * (w + 0xA0) / 5 - w, -0x20 - c->h / 2, c);
    } else {
        if (t - 5 < 11) {
            step = sd_comb_8009C50C[t - 5];
        }
        p = func_80013654(ot, p, step, -c->w / 2, -0x20 - c->h / 2, c);
    }
    if (!hold) {
        (*count)++;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80081A3C);
#endif

/* An order of the riders: rank[i] is the line of rider i, same[n] the place
   shown on line n (equal results share a place; -1 = retired) */
typedef struct {
    s32 rank[8];
    s32 same[8];
} RankList;

#ifdef NON_MATCHING
/* The order of the last race by time, the places it gives, and the order of the
   championship by the sum of the points; `me` comes first among equals */
void func_80081D98(RankList *places, RankList *points, S8005FBB0 *t, s32 me) {
    s32 in[8], v[8];
    s32 i, j, n, k = 0, last = -1, best;

    for (i = 0; i < 8; i++) {
        v[i] = t->e[i].unk90 > 0 ? t->e[i].unk90 : 999998;
        in[i] = 1;
    }
    for (n = 0; n < 8; n++) {
        best = 999999;
        for (i = 0; i < 8; i++) {
            if (in[i] && v[i] < best) {
                best = v[i];
                k = i;
            }
        }
        places->rank[k] = n;
        in[k] = 0;
        if (best > 999997) {
            places->same[n] = -1;
        } else if (n > 0 && v[k] == v[last]) {
            places->same[n] = places->same[n - 1];
        } else {
            places->same[n] = n;
        }
        last = k;
    }
    for (i = 0; i < 8; i++) {
        j = places->same[places->rank[i]];
        t->e[i].unk94[t->unk0] = j >= 0 ? j : -1;
        v[i] = 0;
        for (j = 0; j <= t->unk0; j++) {
            if (t->e[i].unk94[j] >= 0) {
                v[i] += D_80047DA0[t->e[i].unk94[j]];
            }
        }
        in[i] = 1;
    }
    for (n = 0; n < 8; n++) {
        best = -1;
        for (i = 0; i < 8; i++) {
            if (in[i] && best < v[i]) {
                best = v[i];
                k = i;
            }
        }
        points->rank[k] = n;
        in[k] = 0;
        if (n > 0 && v[k] == v[last]) {
            points->same[n] = points->same[n - 1];
        } else {
            points->same[n] = n;
        }
        last = k;
    }
    for (n = points->rank[me]; n > 0 && points->same[n] == points->same[n - 1]; n--) {
        for (i = 0; i < 8; i++) {
            if (points->rank[i] == n - 1) {
                points->rank[i] = points->rank[me];
                points->rank[me] = n - 1;
                break;
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80081D98);
#endif

/* What the results screen shows */
enum {
    RES_PLACES = 0,  /* the race: times */
    RES_IN = 1,      /* it slides in */
    RES_OUT = 2,     /* the championship slides out */
    RES_COUNT = 3,   /* the points are counted */
    RES_SORT = 4,    /* the lines move to the places of the championship */
    RES_POINTS = 5,  /* the championship */
    RES_RETRY = 6,   /* not good enough: game over, retry? */
    RES_RETRY_OUT = 7,
    RES_MENU = 8,    /* next round, gear select, save */
    RES_LEAVE = 10,
    RES_SAVING = 11,
    RES_FORMAT = 12, /* format the memory card? */
    RES_OVERWRITE = 13
};
typedef struct {
    s32 state;       /* RES_..., below 0 = done */
    S8005FBB0 *t;    /* 0x04, the championship */
    s32 me;          /* 0x08 */
    s32 need;        /* 0x0C, the place that must be reached, below 0 = any */
    s32 pad10[5];
    s32 timer;       /* 0x24, frames left in this state */
    s32 len;         /* 0x28, all its frames */
    s32 pad2C[2];
    s32 save;        /* 0x34, the menu has "save" */
    s32 sel;         /* 0x38 */
    s32 result;      /* 0x3C, 0 next round, 1 gear select, 3 the last races again */
} Results;
/* One of the two display buffers (func_80012868) */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u32 *ot;         /* 0x70 */
    void *packets;   /* 0x74 */
    void *next;      /* 0x78 */
} ResBuffer;

extern s16 D_8004534C;   /* the display buffer to draw into */
extern s32 D_80047D14;   /* save data changed */
extern void func_80012868();
extern void func_80015B70();
extern void func_800166A4();
extern void func_800166DC();
extern void func_80016804();
extern void func_80017074();
extern void func_8001728C();
extern u32 func_8001B320();
void *func_8008244C(u32 *ot, void *p, s32 press, Results *r, RankList *places, RankList *points, s32 x, s32 y);

#ifdef NON_MATCHING
/* The results screen after a race, a loop of its own. Returns Results.result */
s32 func_800820B8(s32 state, S8005FBB0 *t, s32 me, s32 need, RankList *places, RankList *points) {
    ResBuffer db[2];
    u32 ot[2][3];
    Results r;
    ResBuffer *d;
    s32 place = places->same[places->rank[me]];
    s32 draw, pad, old;
    s16 *open;

    if (need >= 0 && (need < place || place < 0)) {
        func_80017074(0x11, 1);
        SpuSetKey(0, 0x800000);
    } else if (g_Setup->unk24 == 0 && g_Setup->unk28 == 0) {
        /* stages 3 and 6 of the championship open new courses */
        open = g_Setup->unk26 != 0 ? &g_Setup->unk36 : &g_Setup->unk34;
        if (t->unk0 == 2 && *open < 6) {
            *open = 6;
            D_80047D14 = 1;
        }
        if (t->unk0 == 5 && *open < 9) {
            *open = 9;
            D_80047D14 = 1;
        }
    }
    func_80016804();
    func_800166A4();
    r.state = state;
    r.t = t;
    r.me = me;
    r.need = need;
    r.sel = 0;
    r.result = -1;
    r.save = t->unk0 == 2 || t->unk0 == 5;
    r.timer = r.len = 0; /* the original sets them for RES_IN and RES_COUNT only */
    if (state == RES_IN) {
        r.timer = r.len = 0x1E;
        if (place == 0) {
            func_800166DC(0);
        }
        func_800166DC(place < 0 ? 9 : place + 1);
    }
    func_80012868(db, 0x2000);
    pad = -1;
    draw = D_8004534C;
    db[0].ot = ot[0];
    db[1].ot = ot[1];
    while (r.state >= 0) {
        old = pad;
        pad = func_8001B320(0, 0);
        d = &db[draw];
        d->next = d->packets;
        ClearOTag((u_long *)d->ot, 3);
        d->next = func_8008244C(d->ot, d->next, pad ^ (old & pad), &r, places, points, 0, 0);
        func_80016748();
        func_80016AEC();
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag((u_long *)d->ot);
        draw = (draw + 1) % 2;
        D_80047DC0++;
    }
    DrawSync(0);
    PutDispEnv(&db[draw].disp);
    D_8004534C = (draw + 1) % 2;
    func_8001F378(db[0].packets);
    func_8001F378(db[1].packets);
    func_8001728C();
    return r.result;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800820B8);
#endif

extern TexCell D_8008E258[8]; /* title, race, -, then the headings of the columns */
extern TexCell D_8008E2A8;    /* title of the championship */
extern TexCell D_8008E2B4[2]; /* in front of and behind the place needed */
extern TexCell D_8008E2C8;    /* places 1 to 6 */
extern TexCell D_8008E2D4;    /* place 7 */
extern RECT D_8008E2E0;       /* digits */
extern u8 D_8008E2E8[8];      /* colour of the frames */
extern s32 D_8008E2F0[5];     /* where the headings are */
extern TexCell D_8008E304[2]; /* buttons for cancel and ok */
extern RECT D_80090F90;       /* the small font */
extern u8 D_80090FA0[4];      /* its colour */
extern s32 D_80090FA4;        /* message of the memory card, below 0 */
extern s32 D_80090FA8;        /* look first whether there is a saved game */
extern char D_8008E318[], D_8008E32C[], D_8008E33C[], D_8008E358[], D_8008E378[];
extern char D_8008E390[], D_8008E3A0[], D_8008E3B0[], D_8008E3C0[];
extern s32 func_80017DE8();
extern s32 func_80085B68();
extern s32 func_80085C04();
extern void *func_800842A0();
extern void *func_800853EC();
extern void *func_800856E4();
extern void *func_80085AD8();

#ifdef NON_MATCHING
/* Height and colour of the line of each rider: blue to green in the race, red
   to blue in the championship; while the lines are sorted, something between */
static void _results_lines(Results *r, RankList *places, RankList *points, s32 *ly, u8 (*col)[4]) {
    s32 i, a, b, t, u;

    for (i = 0; i < 8; i++) {
        a = places->rank[i];
        b = points->rank[i];
        col[i][3] = 0;
        switch (r->state) {
        case RES_SORT:
            t = r->len - r->timer - b * 5;
            if (t < 0) {
                t = 0;
            }
            if (t > 15) {
                t = 15;
            }
            u = 15 - t;
            ly[i] = b * 16 + (a - b) * (u * u * 16) / 225 + 0x4D;
            col[i][0] = u * 32 / 15 + (((7 - b) << 7) / 7 + 0x20) * t / 15;
            col[i][1] = ((a << 6) / 7 + 0x40) * u / 15 + t * 32 / 15;
            col[i][2] = (((7 - a) << 7) / 7 + 0x20) * u / 15 + ((b << 6) / 7 + 0x40) * t / 15;
            break;
        case RES_OUT:
        case RES_POINTS:
        case RES_MENU:
        case RES_LEAVE:
        case RES_SAVING:
        case RES_FORMAT:
        case RES_OVERWRITE:
            ly[i] = b * 16 + 0x4D;
            col[i][0] = ((7 - b) << 7) / 7 + 0x20;
            col[i][1] = 0x20;
            col[i][2] = (b << 6) / 7 + 0x40;
            break;
        default:
            ly[i] = a * 16 + 0x4D;
            col[i][0] = 0x20;
            col[i][1] = (a << 6) / 7 + 0x40;
            col[i][2] = ((7 - a) << 7) / 7 + 0x20;
            break;
        }
    }
}

/* The buttons, the time and the memory card. Returns the next state and puts its
   length in *timer (left alone: this state goes on) */
static s32 _results_next(Results *r, s32 press, RankList *places, s32 *timer, s32 *loading) {
    s32 next = r->state;
    s32 ok = press & 0x840; /* cross or start */
    s32 place, res;

    switch (r->state) {
    case RES_PLACES:
        if (ok) {
            func_80015B70(1, 0x80);
            next = RES_SORT;
            *timer = 0x37;
        }
        break;
    case RES_POINTS:
        if (ok) {
            func_80015B70(1, 0x80);
            if (r->t->unk0 < g_Setup->unk2A - 1) {
                next = RES_MENU;
                *timer = 0xF;
                D_80090FA4 = 0;
            } else {
                next = -1;
                r->result = -1;
                *loading = 0x80;
                *timer = 0;
            }
        }
        break;
    case RES_COUNT:
        if (r->len - r->timer < 0x3C && ok) {
            r->timer = r->len - 0x3C;
        } else if (r->timer == 0) {
            next = RES_PLACES;
            *timer = 0;
        }
        if (r->need >= 0 && r->timer == r->len - 0x3C) {
            place = places->same[places->rank[r->me]];
            if (r->need < place || place < 0) {
                next = RES_RETRY;
                *timer = 0x1E;
                func_800166DC(0xA);
                func_800166DC(0xF);
            }
        }
        break;
    case RES_IN:
        if (r->timer == 0 || (press & 0x800)) {
            next = RES_COUNT;
            *timer = 0x60;
        }
        break;
    case RES_SORT:
        if (r->timer == 0) {
            next = RES_POINTS;
            *timer = 0;
            if (r->t->unk0 < g_Setup->unk2A - 1) {
                func_800166DC(rand() % 4 + 0xB);
            }
        }
        break;
    case RES_OUT:
    case RES_RETRY_OUT:
    case RES_LEAVE:
        if (r->timer == 0) {
            next = -1;
            *timer = 0;
        }
        break;
    case RES_RETRY:
        if (r->timer != 0) {
            break;
        }
        if ((press & 0x1000) && r->sel != 0) {
            func_80015B70(0, 0x80);
            r->sel = 0;
        } else if ((press & 0x4000) && r->sel == 0) {
            func_80015B70(0, 0x80);
            r->sel = 1;
        } else if (ok) {
            func_80015B70(1, 0x80);
            next = RES_RETRY_OUT;
            *timer = 0x1E;
            r->result = r->sel != 0 ? -1 : 3;
        }
        break;
    case RES_MENU:
        if (r->timer != 0) {
            break;
        }
        if ((press & 0x1000) && r->sel != 0) {
            func_80015B70(0, 0x80);
            r->sel--;
        } else if ((press & 0x4000) && r->sel < r->save + 1) {
            func_80015B70(0, 0x80);
            r->sel++;
        } else if (ok) {
            func_80015B70(1, 0x80);
            if (r->sel == 2) {
                next = RES_SAVING;
                *timer = 2;
                D_80090FA8 = 1;
            } else {
                next = RES_LEAVE;
                *timer = 0xF;
                r->result = r->sel != 0 ? 1 : 0;
            }
        }
        break;
    case RES_SAVING:
        if (r->timer == 3 && func_80017DE8() != 0) { /* format the card */
            D_80090FA4 = -6;
            next = RES_MENU;
            *timer = 0;
        }
        if (r->timer != 0) {
            break;
        }
        *timer = 0;
        res = 0;
        if (D_80090FA8 != 0) {
            res = func_80085B68();
            if (res == 1) {
                next = RES_OVERWRITE;
                break;
            }
        }
        if (res >= 0) {
            res = func_80085C04(r->t);
            if (res >= 0) {
                r->save = 0;
                r->sel = 0;
                res = -7; /* saved */
            }
        }
        next = res == -2 ? RES_FORMAT : RES_MENU;
        D_80090FA4 = res;
        break;
    case RES_FORMAT:
        if (press & 0x40) {
            next = RES_SAVING;
            *timer = 5;
            D_80090FA4 = 0;
        } else if (press & 0x30) {
            next = RES_MENU;
            *timer = 0;
            D_80090FA4 = 0;
        }
        break;
    case RES_OVERWRITE:
        if (press & 0x40) {
            next = RES_SAVING;
            *timer = 2;
            D_80090FA4 = 0;
            D_80090FA8 = 0;
        } else if (press & 0x30) {
            next = RES_MENU;
            *timer = 0;
            D_80090FA4 = 0;
        }
        break;
    }
    return next;
}

static void *_res_text(u32 *ot, void *p, s32 x, s32 y, char *s) {
    return func_80012C30(ot, p, &D_80090F90, 0x733E, x, y, s, D_80090FA0, 0);
}
#endif

#ifdef NON_MATCHING
/* One frame of the results screen: buttons, state and the whole picture at
   (x, y). Returns the next free packet */
void *func_8008244C(u32 *ot, void *p, s32 press, Results *r, RankList *places, RankList *points, s32 x, s32 y) {
    TexCell place = D_8008E2C8;
    s32 ly[8];
    u8 col[8][4];
    u8 rgb[4];
    s32 timer = -1;
    s32 loading = 0;
    s32 shade = 0x80;
    s32 slide = 0;   /* the whole screen, in or out */
    s32 out = 0;     /* the title of the race leaves */
    s32 in = 0;      /* the title of the championship comes */
    s32 gain = 0;    /* how many of the new points are counted already */
    s32 mode = 0;    /* columns: 0 the race, 1 between, 2 the championship */
    s32 dx = 0, hx = 0;
    s32 titles = 1;  /* bit 0: of the race, bit 1: of the championship */
    s32 ask = -1, menu = -1;
    s32 line = 0, line_y = -1;
    s32 blink = (0x20 - (D_80047DC0 & 0x1F)) * 0x5F / 32 + 0xA0;
    s32 next, i, k, n, t, q, best, sx, sy;

    _results_lines(r, places, points, ly, col);

    /* a line above the first rider who does not go on */
    if (r->need >= 0 && r->need < 7) {
        k = 9;
        best = 9;
        for (i = 0; i < 8; i++) {
            n = places->rank[i];
            t = places->same[n];
            /* with a retired rider the original compares his line with the
               number of a rider (k), not with the best line */
            if (t < 0 ? n < k : (r->need < t && n < best)) {
                k = i;
                best = n;
            }
        }
        if (k < 8) {
            line_y = ly[k] - 2;
        }
    }

    next = _results_next(r, press, places, &timer, &loading);

    switch (r->state) {
    case RES_OUT:
    case RES_POINTS:
    case RES_MENU:
    case RES_LEAVE:
    case RES_SAVING:
    case RES_FORMAT:
    case RES_OVERWRITE:
        gain = 9;
        mode = 2;
        titles = 2;
        dx = -0x78;
        hx = -0x8E;
        break;
    }
    switch (r->state) {
    case RES_PLACES:
        gain = 9;
        line = blink;
        break;
    case RES_IN:
        slide = r->timer * r->timer * 0x140 / (r->len * r->len);
        line = blink;
        break;
    case RES_COUNT:
        t = r->len - r->timer - 0x3C;
        if (t > 0) {
            gain = t / 4;
            if ((t & 3) == 0) {
                func_80015B70(0, 0x50);
            }
        }
        line = blink;
        break;
    case RES_SORT:
        t = r->len - r->timer;
        q = r->len * r->len;
        out = t * (t * 0x140) / q;
        t = r->timer * r->timer;
        gain = 9;
        mode = 1;
        titles = 3;
        in = -(t * 0x140) / q;
        dx = -0x78 + t * 0x78 / q;
        hx = -0x8E + t * 0x8E / q;
        break;
    case RES_OUT:
        t = r->len - r->timer + 1;
        slide = t * t * 0x140 / (r->len * r->len);
        break;
    case RES_RETRY:
        ask = r->timer;
        shade = r->timer * 0x50 / r->len + 0x30;
        line = blink * shade / 128;
        break;
    case RES_RETRY_OUT:
        t = r->len - r->timer + 1;
        shade = 0x30;
        ask = 0;
        slide = t * t * 0x140 / (r->len * r->len);
        break;
    case RES_MENU:
        menu = r->timer;
        shade = r->timer * 0x50 / r->len + 0x30;
        break;
    case RES_LEAVE:
        if (r->timer >= 3) {
            shade = 0x80 - r->timer * 0x50 / (r->len - 2);
        }
        loading = 0x80;
        break;
    case RES_SAVING:
        shade = 0x30;
        if (r->timer >= 3) {
            p = _res_text(ot, p, 0x60, 0xA0, D_8008E318);
        } else {
            p = _res_text(ot, p, 0x70, 0xA0, D_8008E32C);
        }
        p = _res_text(ot, p, 0x3C, 0xB4, D_8008E33C);
        break;
    case RES_FORMAT:
    case RES_OVERWRITE:
        shade = 0x30;
        if (r->state == RES_FORMAT) {
            p = _res_text(ot, p, 0x2C, 0x8C, D_8008E358);
            p = _res_text(ot, p, 0x48, 0xA0, D_8008E378);
        } else {
            p = _res_text(ot, p, 0x6C, 0xA0, D_8008E3A0);
        }
        p = _res_text(ot, p, 0x64, 0xB4, D_8008E390);
        p = func_80012950(ot, p, 0x64, 0xB2, &D_8008E304[1], 0x80);
        p = func_80012950(ot, p, 0x9C, 0xB2, &D_8008E304[0], 0x80);
        p = func_80012B6C(ot, p, D_8008E304[1].tpage);
        break;
    }

    if (loading > 0) {
        p = _res_text(ot, p, 0x68, 0x2B, D_8008E3B0);
    }
    if (ask >= 0) {
        p = func_800853EC(ot, p, x, y, ask, r);
    }
    if (menu >= 0) {
        p = func_800856E4(ot, p, x, y, menu, r, D_80090FA4);
    }
    if (line > 0 && line_y > 0) {
        p = func_80085AD8(ot, p, x, line_y + y, line);
    }

    /* the titles, and which race it was */
    sy = y + 0x11;
    if (titles & 1) {
        sx = slide + out + 0x10 + x;
        p = _res_cell(ot, p, sx, sy, &D_8008E258[0], shade);
        p = func_8001DFCC(ot, p, sx, sy, D_8008E258[0].w, D_8008E258[0].h, 2, D_8008E2E8, shade, 0);
    }
    if (titles & 2) {
        sx = slide + in + 0x10 + x;
        p = _res_cell(ot, p, sx, sy, &D_8008E2A8, shade);
        p = func_8001DFCC(ot, p, sx, sy, D_8008E2A8.w, D_8008E2A8.h, 2, D_8008E2E8, shade, 0);
    }
    sx = slide + x + 0xB0;
    p = _res_cell(ot, p, sx, sy, &D_8008E258[1], shade);
    rgb[0] = rgb[1] = rgb[2] = shade;
    rgb[3] = 0;
    p = func_80012EA0(ot, p, &D_8008E2E0, 0x7472, slide + x + 0xE4, sy, r->t->unk0 + 1, rgb);
    p = func_8001DFCC(ot, p, sx, sy, D_8008E258[1].w + (r->t->unk0 < 9 ? 8 : 16) + 4, D_8008E258[1].h, 2,
                      D_8008E2E8, shade, 0);

    /* the place needed to go on */
    if (titles & 1) {
        sx = x - slide - out;
        sy = y + 0x27;
        p = _res_cell(ot, p, sx + 0x10, sy, &D_8008E2B4[0], shade);
        if (r->need >= 0) {
            if (r->need < 6) {
                place.u += r->need * 16;
                p = _res_cell(ot, p, sx + 0x66, sy, &place, shade);
            } else {
                p = _res_cell(ot, p, sx + 0x66, sy, &D_8008E2D4, shade);
            }
            p = _res_cell(ot, p, sx + 0x7C, sy, &D_8008E2B4[1], shade);
        } else {
            p = _res_text(ot, p, sx + 0x66, y + 0x29, D_8008E3C0);
        }
        p = func_8001DFCC(ot, p, sx + 0x10, sy, 0x7C, 0x10, 2, D_8008E2E8, shade, 0);
    }

    /* the headings of the columns */
    sx = slide + 0x10 + x;
    sy = y + 0x3D;
    n = mode == 0 ? 5 : 2;
    for (i = 0; i < n; i++) {
        p = _res_cell(ot, p, sx + D_8008E2F0[i], sy, &D_8008E258[3 + i], shade);
    }
    p = _res_cell(ot, p, sx + D_8008E2F0[4] + hx, sy, &D_8008E258[7], shade);
    p = func_8001DFCC(ot, p, sx, sy, 0x120, 0xC, 2, D_8008E2E8, shade, 0);

    /* the eight riders, every other line from the other side */
    for (i = 0; i < 8; i++) {
        n = r->state == RES_IN || r->state == RES_RETRY_OUT ? places->rank[i] : points->rank[i];
        sx = n & 1 ? slide : -slide;
        p = func_800842A0(ot, p, x + sx, ly[i] + y, places->same[places->rank[i]],
                          points->same[points->rank[i]], i, r->t->unk0, &r->t->e[i], gain, mode, dx, shade);
        if (i == r->me) { /* his line is blinking */
            t = ~D_80047DC0 & 0x1F;
            for (k = 0; k < 3; k++) {
                col[i][k] += (0xC0 - col[i][k]) * t / 32;
            }
        }
        p = func_8001DFCC(ot, p, x + 0x10 + sx, ly[i] + y, 0x120, 0xC, 2, col[i], shade, 0);
    }

    if (r->timer > 0) {
        r->timer--;
    }
    if (timer >= 0) {
        r->len = timer != 0 ? timer : 1;
        r->timer = timer;
    }
    r->state = next;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008244C);
#endif

extern TexCell D_8008E470[8]; /* names of the riders */
extern TexCell D_8008E4C0[3]; /* names of the makers of the boards */
extern TexCell D_8008E4E0;    /* "pt" */
extern TexCell D_8008E4EC;    /* plus */
extern TexCell D_8008E4F8;    /* "R": retired, no place */
extern TexCell D_8008E504;    /* a dash between two races */
extern char *D_8008E520[4];   /* names of the boards */
extern u8 D_8008E530[3][4];   /* colours of points, places and units */
extern RECT D_8008E53C;       /* digits */
extern RECT D_8008E544;       /* digits of the times */
extern RECT D_8008E54C;       /* the font of the boards' names */
extern void *func_80084FC0();

#ifdef NON_MATCHING
static u8 *_res_shade(u8 *out, u8 *rgb, s32 shade) {
    out[0] = rgb[0] * shade / 128;
    out[1] = rgb[1] * shade / 128;
    out[2] = rgb[2] * shade / 128;
    out[3] = rgb[3];
    return out;
}
#endif

#ifdef NON_MATCHING
/* One line of the table. mode 0: place, time, board and the points won; 1: only
   name and sum; 2: the place and points of each race of the championship.
   place, rank: in the race and in the championship, from 0, -1 = none */
void *func_800842A0(u32 *ot, void *p, s32 x, s32 y, s32 place, s32 rank, s32 who, s32 race, S8005FBB0_E *e,
                    s32 gain, s32 mode, s32 dx, s32 shade) {
    u8 rgb[4];
    s32 i, total, n;

    if ((mode == 0 && place >= 0) || mode == 2) {
        _res_shade(rgb, D_8008E530[1], shade);
        p = func_80012EA0(ot, p, &D_8008E53C, 0x733E, x + 0x1C, y, (mode == 0 ? place : rank) + 1, rgb);
    } else if (mode == 0) {
        p = _res_cell(ot, p, x + 0x1C, y, &D_8008E4F8, shade);
    }
    p = _res_cell(ot, p, x - (D_8008E470[who].w / 2 - 0x48), y, &D_8008E470[who], shade);

    total = 0;
    for (i = 0; i <= race; i++) {
        if (e->unk94[i] >= 0) {
            total += D_80047DA0[e->unk94[i]];
        }
    }
    if (place >= 0 && D_80047DA0[place] >= gain) {
        total = total - D_80047DA0[place] + gain;
    }
    _res_shade(rgb, D_8008E530[0], shade);
    p = func_800130F0(ot, p, &D_8008E53C, 0x733E, dx + x + 0xDA, y, total, 2, rgb);
    _res_shade(rgb, D_8008E530[2], shade);
    p = func_800129E8(ot, p, dx + x + 0xEB, y, &D_8008E4E0, rgb, 0);
    p = func_80012B6C(ot, p, D_8008E4E0.tpage);

    if (mode == 0) {
        p = func_80084FC0(ot, p, &D_8008E544, 0x7376, x + 0x62, y, e->unk90, shade);
        n = e->unk0 % 4;
        _res_shade(rgb, D_80090FA0, shade);
        p = func_80012C30(ot, p, &D_8008E54C, 0x733E, (n == 3 ? D_80090F90.w / 2 : 0) + x + 0xB0, y, D_8008E520[n],
                          rgb, 0);
        p = _res_cell(ot, p, x + 0xA4, y, &D_8008E4C0[e->unk0 / 4], shade);
        if (place >= 0 && D_80047DA0[place] - gain > 0) {
            _res_shade(rgb, D_8008E530[2], shade);
            p = func_800129E8(ot, p, x + 0xFD, y, &D_8008E4EC, rgb, 0);
            p = func_80012B6C(ot, p, D_8008E4EC.tpage);
            _res_shade(rgb, D_8008E530[0], shade);
            p = func_800130F0(ot, p, &D_8008E53C, 0x733E, x + 0x107, y, D_80047DA0[place] - gain, 2, rgb);
            _res_shade(rgb, D_8008E530[2], shade);
            p = func_800129E8(ot, p, x + 0x118, y, &D_8008E4E0, rgb, 0);
            p = func_80012B6C(ot, p, D_8008E4E0.tpage);
        }
    } else if (mode == 2) {
        _res_shade(rgb, D_8008E530[0], shade);
        for (i = 0; i <= race; i++) {
            if (e->unk94[i] >= 0) {
                p = func_800130F0(ot, p, &D_8008E53C, 0x733E, x + 0x8A + i * 0x11, y, D_80047DA0[e->unk94[i]], 1, rgb);
            } else {
                p = _res_cell(ot, p, x + 0x8A + i * 0x11, y, &D_8008E4F8, shade);
            }
            if (i < race) {
                p = _res_cell(ot, p, x + 0x92 + i * 0x11, y, &D_8008E504, shade);
            }
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800842A0);
#endif

extern RECT D_8008E554; /* the sign in place of the digits of a missing time */

#ifdef NON_MATCHING
/* Character n of a strip */
static SPRT *_res_digit(u32 *ot, SPRT *s, RECT *strip, s32 clut, s32 x, s32 y, s32 n, s32 shade) {
    setSprt(s);
    s->w = strip->w;
    s->h = strip->h;
    setRGB0(s, shade, shade, shade);
    s->x0 = x;
    s->y0 = y;
    s->u0 = strip->x % 64 * 4 + strip->w * n;
    s->v0 = strip->y % 256;
    s->clut = clut;
    addPrim(ot, s);
    return s + 1;
}

static s32 _res_page(RECT *r) {
    return (((u16)r->y >> 4) & 0x10) | (((u16)r->x & 0x3FF) >> 6);
}
#endif

#ifdef NON_MATCHING
/* A time as m:ss.cc in eight characters (10 in the strip is the dot, 11 the
   colon); below 0: no time */
void *func_80084FC0(u32 *ot, void *p, RECT *strip, s32 clut, s32 x, s32 y, s32 time, s32 shade) {
    s32 value = time;
    s32 i, n;

    for (i = 7; i >= 0; i--) {
        if (i == 1) {
            n = 10;
        } else if (i == 4) {
            n = 11;
        } else if (value < 0) {
            continue;
        } else if (i == 2) {
            n = value % 6;
            value /= 6;
        } else {
            n = value % 10;
            value /= 10;
        }
        p = _res_digit(ot, p, strip, clut, x + strip->w * i, y, n, shade);
    }
    p = func_80012B6C(ot, p, _res_page(strip));
    if (time < 0) {
        for (i = 7; i >= 0; i--) {
            if (i != 1 && i != 4) {
                p = _res_digit(ot, p, &D_8008E554, 0x733E, x + D_8008E554.w * i, y, 0, shade);
            }
        }
    }
    return func_80012B6C(ot, p, _res_page(&D_8008E554));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80084FC0);
#endif

extern TexCell D_8008E55C;    /* "Game over" */
extern TexCell D_8008E568[2]; /* retry, exit */
extern TexCell D_8008E57C[2]; /* the arrows beside the selected line */

#ifdef NON_MATCHING
/* The two arrows, moving to and fro */
static void *_res_arrows(u32 *ot, void *p, s32 left, s32 right, s32 y) {
    s32 t = (D_80047DC0 & 0xF) >> 1;

    p = _res_cell(ot, p, left + (t >> 1), y, &D_8008E57C[0], 0x80);
    return _res_cell(ot, p, right - ((t + 1) >> 1), y, &D_8008E57C[1], 0x80);
}

/* How bright the selected line is */
static s32 _res_blink(void) {
    s32 t = (D_80047DC0 & 0x1F) - 0x10;

    return (t < 0 ? -t : t) * 8 + 0x40;
}
#endif

#ifdef NON_MATCHING
/* "Game over", after a race that was not good enough: it comes turning while
   fade goes to 0, then the choice */
void *func_800853EC(u32 *ot, void *p, s32 x, s32 y, s32 fade, Results *r) {
    s32 i;

    p = func_80013340(ot, p, &D_8008E55C, x + 0xA0, y + 0x60, fade * 288, fade * 19 + 0x100, 0);
    if (fade != 0) {
        return p;
    }
    for (i = 0; i < 2; i++) {
        if (r->state != RES_RETRY_OUT || r->sel == i) {
            p = _res_cell(ot, p, 0x8C + i * 4, 0x80 + i * 0x18, &D_8008E568[i], r->sel == i ? _res_blink() : 0x60);
        }
    }
    if (r->state != RES_RETRY_OUT) {
        p = _res_arrows(ot, p, 0x72, 0xBE, 0x80 + r->sel * 0x18);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800853EC);
#endif

extern TexCell D_8008E590[3]; /* next round, gear select, save */
extern s32 D_8008E5B0[3];     /* where they are */
extern char *D_8008E638[7];   /* messages of the memory card */

#ifdef NON_MATCHING
/* The menu of the championship, and below it the message of the memory card
   (msg below 0; -7 = saved) */
void *func_800856E4(u32 *ot, void *p, s32 x, s32 y, s32 fade, Results *r, s32 msg) {
    u8 rgb[4];
    s32 i, n;
    char *s;

    if (fade != 0) {
        return p;
    }
    n = r->save != 0 ? 3 : 2;
    for (i = 0; i < n; i++) {
        p = _res_cell(ot, p, D_8008E5B0[i], 0x60 + i * 0x18, &D_8008E590[i], r->sel == i ? _res_blink() : 0x60);
    }
    p = _res_arrows(ot, p, 0x5E, 0xD2, 0x60 + r->sel * 0x18);
    if (msg < 0) {
        rgb[0] = rgb[1] = rgb[2] = 0x40;
        if (msg >= -6) {
            rgb[0] = 0xC0 - (D_80047DC0 & 0x1F) * 4;
        } else {
            rgb[2] = _res_blink();
        }
        rgb[3] = 0x20;
        s = D_8008E638[~msg];
        p = func_80012C30(ot, p, &D_80090F90, 0x733E, 0xA0 - (strlen(s) - 1) * 4, 0xB4, s, rgb, 0);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800856E4);
#endif

#ifdef NON_MATCHING
/* The line above the riders who do not go on, red */
void *func_80085AD8(u32 *ot, LINE_F2 *l, s32 x, s32 y, s32 bright) {
    setLineF2(l);
    setRGB0(l, bright, bright / 4, bright / 4);
    l->x0 = x;
    l->x1 = x + 0x140;
    l->y0 = l->y1 = y;
    addPrim(ot, l);
    return l + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80085AD8);
#endif

extern char D_8008E654[]; /* the file on the memory card */
extern void func_800178CC(s32 *events);
extern void func_80017A00(s32 *events);
extern s32 func_80017A58(s32 *events);
extern s32 func_80017B64(s32 *events);
extern s32 func_80017CFC(s32 *events);
extern s32 func_80018968(char *name, u8 *buf);
extern u32 func_800181D4(u8 *data, u32 size);

#ifdef NON_MATCHING
/* Is there a saved game? 1 yes, 0 no, -1 no card, -2 not formatted, -6 error */
s32 func_80085B68(void) {
    s32 events[8];
    s32 res = -1;
    s32 t;

    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        t = func_80017CFC(events);
        if (t == 0) {
            res = 0;
            t = open(D_8008E654, 1);
            if (t >= 0) {
                res = 1;
                close(t);
            }
        } else {
            res = t == 1 ? -2 : -6;
        }
    }
    func_80017A00(events);
    return res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80085B68);
#endif

/* A championship in the saved game: places and boards of everybody */
typedef struct {
    s32 size;
    s16 stage;        /* 0x04, the next one */
    s16 sel[5];       /* 0x06 */
    s16 unk10, unk12;
    s16 board[8];     /* 0x14 */
    s16 place[8][10]; /* 0x24 */
} ContestSave; /* 0xC4 */
void func_80085D28(ContestSave *out, S8005FBB0 *t);

#ifdef NON_MATCHING
/* Save the championship, behind the settings and records in the same file.
   0 done, below 0 as above and -3 no room on the card */
s32 func_80085C04(S8005FBB0 *t) {
    u8 buf[0x2000];
    s32 events[8];
    u8 *head = buf + 0x200;
    u8 *body = head + 0x9B4;
    s32 res = -1;
    s32 fd;

    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        fd = func_80017CFC(events);
        if (fd == 0) {
            fd = func_80018968(D_8008E654, buf);
            if (fd >= 0) {
                *(s32 *)(head + 0x10) = 0x9B4;
                func_80085D28((ContestSave *)body, t);
                *(u32 *)(head + 0x18) = func_800181D4(body, 0xC4);
                *(u32 *)(head + 8) = func_800181D4(head + 0xC, 0x10);
                lseek(fd, 0, 0);
                write(fd, buf, 0x2000);
                res = func_80017A58(events) > 0 ? -6 : 0;
                close(fd);
            } else {
                res = -3;
            }
        } else {
            res = fd == 1 ? -2 : -6;
        }
    }
    func_80017A00(events);
    return res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80085C04);
#endif

#ifdef NON_MATCHING
void func_80085D28(ContestSave *out, S8005FBB0 *t) {
    s32 i, k;

    out->size = 0xC4;
    out->stage = t->unk0 + 1;
    out->unk10 = g_Setup->unk24;
    out->unk12 = g_Setup->unk26;
    for (i = 0; i < 5; i++) {
        out->sel[i] = g_Setup->sel[0].v[i];
    }
    for (i = 0; i < 8; i++) {
        out->board[i] = t->e[i].unk0;
        for (k = 0; k < 10; k++) {
            out->place[i][k] = t->e[i].unk94[k];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80085D28);
#endif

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

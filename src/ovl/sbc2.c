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

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80081760);

#include "ovl/shared/s_comb_8008EBB0__sbc2.c"

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80081A3C);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80081D98);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_800820B8);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_8008244C);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_800842A0);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80084FC0);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_800853EC);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_800856E4);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80085AD8);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80085B68);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80085C04);

INCLUDE_ASM("asm/ovl/sbc2/nonmatchings/sbc2", func_80085D28);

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

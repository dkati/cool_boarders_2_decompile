/* for: bp comb free hp omt sbc1 sbc2 tm */
#if OVL_RIDER == 0
#define RL_LOAD s_comb_80063714
#define RL_TMD sd_comb_800A4AA4
#define RL_HEAD sd_comb_800A4AA8
#else
#define RL_LOAD s_bp_8006268C
#define RL_TMD sd_bp_8009E9BC
#define RL_HEAD sd_bp_8009E9C0
#endif
#ifdef OVL_COMB
#define RL_SET sd_comb_800A5D50
#define RL_FLAG sd_comb_8009A500
#else
#define RL_SET sd_bp_8009FC88
#define RL_FLAG sd_bp_80097BA8
#endif
#if defined(OVL_COMB) || defined(OVL_SBC2)
#define RL_START s_comb_80063460
#else
#define RL_START s_bp_800623D4
#endif
#if RIDERS > 1
#define RL_FREE s_comb_8005B808
#else
#define RL_FREE s_bp_8005B720
#endif
#if defined(OVL_SBC2) || defined(OVL_TM)
#define RL_MUSIC s_sbc2_8006684C
#else
#define RL_MUSIC RaceSound_Load
#endif
extern s32 D_80047D58;
extern s32 RL_FLAG;
extern s32 sd_bp_8009EA3C;
extern s16 *RL_SET;
extern s32 RL_TMD, RL_HEAD;
extern s32 sd_comb_800A5EF8;
extern s32 sd_comb_800A5AE8;
extern s32 sd_comb_8009A4FC;
extern s32 RL_LOAD(u8 *f, s16 *pl);
extern s32 s_bp_8005B4A4(void);
extern s32 s_bp_800744DC(void);
extern void RL_START();
extern void RL_FREE(void);
#ifdef OVL_TM
/* The 13 sets of moving parts of the course */
typedef struct {
    s32 parts, head, tmd;
    s32 unkC, unk10;
    u8 models[0x200];
    u8 coords[0x280];
    s32 corner[8][3]; /* first point of the first 8 triangles */
} S80061FB0_T; /* 0x4F4 */
extern S80061FB0_T D_8009DD18[13];
extern void *D_8009C8CC;
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern void s_comb_80070C78();
#elif defined(OVL_FREE)
extern void s_free_80063850(void);
#else
extern void s_bp_80062D38(void);
#endif
#ifdef OVL_FREE
extern u8 *sd_comb_800A5B1C;
extern ShBlock3BF4 *sd_comb_800A5D4C;
extern void s_free_8006514C();
#endif
#ifdef OVL_COMB
extern s32 g_LinkState;
#endif
extern void s_bp_80074524(void);
extern void s_bp_80063080();
extern void s_bp_80073F74();
extern s32 s_bp_8005BCE0();
extern void RL_MUSIC();
extern void s_comb_80060940();
#include "ovl/shared/race_calls.inc"

#ifdef NON_MATCHING
/* Run one course. n: 0 = the player races, < 0 = demo number -n, 2 = ending
   pictures, other > 0 = a replay. Returns what to do next (0..5).
   state: 2..5 = the player races, 6 and 7 = watch the race again, 8 = demo,
   9 = ending pictures; 1 and 10..13 = leave. */
s32 s_bp_80061FB0(u8 *f, s32 n) {
    s32 state = 0, time = 440, ok, first, half, i;
    u16 saved;
    u8 *r;

    SetDispMask(1);
    if (n < 0) {
        sd_bp_8009EA3C = (&D_80047D58)[-n];
    }
#ifndef OVL_FREE
    RL_SET[0] = 0;
    RL_SET[1] = 0;
#endif
    RL_FLAG = ((s16 *)sd_comb_800A5D5C)[0x12] != 0;
    sd_comb_8009A4FC = ((s16 *)sd_comb_800A5D5C)[0x13] != 0 ? -1 : 0;
#ifdef OVL_FREE
    if (n == 1) {
        /* the recorded run says whether the course is mirrored */
        sd_comb_8009A4FC = ((u8 *)sd_comb_800A5D4C)[8] != 0 ? -1 : 0;
    }
    RL_SET[0] = *(s16 *)(sd_comb_800A5B1C + 6);
    RL_SET[1] = *(s16 *)(sd_comb_800A5B1C + 4);
#endif
    ok = RL_LOAD(f, (s16 *)sd_comb_800A5D5C);
    ok &= s_bp_8005B4A4();
    ok &= s_bp_800744DC();
    ok &= s_comb_80076EF8();
    s_comb_800808C8();
    RL_MUSIC();
    s_bp_80073F74();
    s_comb_80076864();
#ifdef OVL_FREE
    for (i = 0; i < RIDERS; i++) {
        s_free_8006514C(sd_comb_800A5B10[i], i, -(((s16 *)sd_comb_800A5D5C)[i * 5] == 6));
    }
#endif
    if ((s16)ok != 0) {
#ifdef OVL_TM
        for (i = 0; i < 13; i++) {
            sd_comb_800A5D18 = D_8009DD18[i].coords;
            sd_comb_800A5B04 = D_8009DD18[i].models;
            s_bp_80063080(D_8009DD18[i].tmd, D_8009DD18[i].parts, *(u16 *)(D_8009DD18[i].head + 4));
        }
        s_comb_80070C78(RL_TMD, D_8009C8CC);
#else
        s_bp_80063080(RL_TMD, sd_comb_800A5AE8, *(u16 *)(RL_HEAD + 4));
#endif
        state = n == 0 ? 4 : n < 0 ? 8 : n == 2 ? 9 : 7;
    }
    first = state;
    while (state >= 2 && state < 10) {
        ShRace *race = sd_comb_800A5D5C;

        half = race->unk14 == 1 || race->unk14 == 6 || race->unk14 == 0xF ? -1 : 0;
        RL_START(race, state, 0, half);
        s_comb_80095448(sd_comb_800A5EF8, 400);
        s_comb_80079BB8(300);
        if (state < 6) {
            state = s_bp_8005BCE0(2, 0);
        }
        if (state >= 6 && state < 10) {
            /* nobody plays */
            if (state == 9) {
                half = -1;
            }
            RL_START(sd_comb_800A5D5C, state, -1, half);
            r = (u8 *)sd_comb_800A5B10[0];
            saved = sd_comb_800A5D5C->pad16;
            if (state == 8) {
                time = 1800;
                s_comb_80060940(r, (rand() & 1) == 0 ? 5 : 0);
            } else {
                time = *(s16 *)(r + RO(0xCD4));
                if (state != 9) {
                    sd_comb_800A5D5C->pad16 = 0x10;
                }
            }
            for (i = 0; i < RIDERS; i++) {
                *(s32 *)((u8 *)sd_comb_800A5B10[i] + RO(0xCBC)) = 0;
            }
            r[RO(0x491E)] = -1;
            state = s_bp_8005BCE0(state, time);
            if (first == 7) {
                state = 1;
            } else if (first == 8 || first == 9) {
                /* seen to the end? */
                state = *(s32 *)((u8 *)sd_comb_800A5B10[0] + RO(0xCBC)) < time ? 13 : 0;
            }
            sd_comb_800A5D5C->pad16 = saved;
        }
        s_comb_8007A0DC();
#ifdef OVL_COMB
        if (g_LinkState == -1) {
            state = 0;
        }
#endif
    }
    VSync(0);
    SpuSetKey(0, 0x7F80FF);
    RL_FREE();
#if defined(OVL_FREE)
    s_free_80063850();
#elif !defined(OVL_TM)
    s_bp_80062D38();
#endif
    s_comb_80076F58();
    s_bp_80074524();
    switch (state) {
    case 1:
        return 2;
    case 10:
        return 3;
    case 11:
        return 4;
    case 12:
        return 5;
    case 13:
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80061FB0);
#endif
#undef RL_LOAD
#undef RL_TMD
#undef RL_HEAD
#undef RL_SET
#undef RL_FLAG
#undef RL_START
#undef RL_FREE
#undef RL_MUSIC

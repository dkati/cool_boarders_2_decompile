#define OVL_TM
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/tm/nonmatchings/tm"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_tm_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_tm_entry);
#endif

#include "ovl/shared/s_comb_8005AEA4.c"

#include "ovl/shared/Race_SetUp.c"

#include "ovl/shared/Race_Alloc.c"

#include "ovl/shared/Race_Free2.c"

#include "ovl/shared/Race_StartFrame.c"

#include "ovl/shared/s_comb_8005B968.c"

#include "ovl/shared/RaceClock_Start.c"

#include "ovl/shared/RaceClock_Step.c"

#include "ovl/shared/s_comb_8005BA08.c"

#include "ovl/shared/s_comb_8005BA28.c"

#include "ovl/shared/s_comb_8005BB00.c"

#include "ovl/shared/s_comb_8005BBD8.c"

#include "ovl/shared/Race_Loop.c"

#include "ovl/shared/Race_DrawFrame.c"

#include "ovl/shared/Rider_DrawView.c"

#include "ovl/shared/s_comb_8005DE24.c"

#include "ovl/shared/s_comb_8005DEE4.c"

#include "ovl/shared/s_comb_8005E0D8.c"

#include "ovl/shared/Rider_Draw2.c"

#include "ovl/shared/s_comb_8005E9E0.c"

#include "ovl/shared/s_comb_8005EB18.c"

#include "ovl/shared/s_comb_8005EC58.c"

#include "ovl/shared/Rider_RefreshParts2.c"

#include "ovl/shared/Rider_UpdateBoardSound2.c"

#include "ovl/shared/s_omt_8005E874.c"

#include "ovl/shared/s_comb_8005F23C__tm.c"

#include "ovl/shared/Race_SetPlaces2.c"

#include "ovl/shared/Race_BumpRiders2.c"

#include "ovl/shared/Race_MeasureSpeeds2.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/Rider_Restart2.c"

#include "ovl/shared/Figure_PlaceAt.c"

#include "ovl/shared/Rider_PassCheckpoint2.c"

#include "ovl/shared/s_sbc1_8005FBB0__bp.c"

#include "ovl/shared/RaceSound_Pause.c"

#include "ovl/shared/RaceSound_Resume.c"

#include "ovl/shared/Rider_SetName.c"

#include "ovl/shared/Camera_Clear.c"

#include "ovl/shared/Camera_NextView2.c"

#include "ovl/shared/Camera_SetView.c"

#include "ovl/shared/Camera_AddPoint.c"

#ifdef NON_MATCHING
/* Move the four last points of the trail n course parts up the hill */
void func_8005FCE8(u8 *trail, s32 n) {
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 *v = (s32 *)(trail + 0x12C + i * 0x18);

        v[1] += n * 0x4CD2;
        v[2] -= n * 0x83D4;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FCE8);
#endif

#include "ovl/shared/Camera_Smooth.c"

#include "ovl/shared/Camera_FollowClose2.c"

#include "ovl/shared/Camera_FollowFar2.c"

#include "ovl/shared/Camera_FollowSteering2.c"

#include "ovl/shared/Camera_SetOffset.c"

#include "ovl/shared/Camera_SetOffsetCopy.c"

#include "ovl/shared/Camera_LookAt.c"

#include "ovl/shared/Camera_LookDown.c"

#include "ovl/shared/Camera_MoveAtStart2.c"

#include "ovl/shared/Camera_Move.c"

#include "ovl/shared/Rider_AddGravity2.c"

#include "ovl/shared/Rider_LimitSpeed2.c"

#include "ovl/shared/Rider_TurnSpeed2.c"

#include "ovl/shared/Rider_GetSlope2.c"

#include "ovl/shared/Rider_JumpUp2.c"

#include "ovl/shared/Rider_Push2.c"

#include "ovl/shared/Rider_PushCopy2.c"

#include "ovl/shared/Race_Run.c"

#include "ovl/shared/Race_Start2.c"

#include "ovl/shared/s_bp_8006268C__tm.c"

#include "ovl/shared/s_comb_80063D2C.c"

void s_comb_80065BA0(s32 demo) {
}

#include "ovl/shared/Race_ClearFlags.c"

#include "ovl/shared/s_comb_80063E24.c"

#include "ovl/shared/s_comb_8006406C.c"

#include "ovl/shared/Camera_Init.c"

#include "ovl/shared/s_bp_80063080.c"

#include "ovl/shared/Rider_PutAtStart.c"

#include "ovl/shared/Rider_FillStart2.c"

#include "ovl/shared/Rider_ClearState2.c"

#include "ovl/shared/Rider_Init2.c"

#include "ovl/shared/Figure_Init__comb.c"

#include "ovl/shared/Figure_Start.c"

#include "ovl/shared/Figure_TakeRoot.c"

#include "ovl/shared/Rider_MirrorPictures.c"

#include "ovl/shared/s_sbc2_8006684C.c"

#include "ovl/shared/RaceSound_LoadFiles.c"

#include "ovl/shared/Figure_Play.c"

void s_comb_8007891C(s32 demo) {
}

#include "ovl/shared/Board_SetSpeeds.c"

#include "ovl/shared/Rider_Move.c"

#include "ovl/shared/Rider_SaveState2.c"

#include "ovl/shared/Rider_LoadState2.c"

#include "ovl/shared/Rider_SetMatrices2.c"

#include "ovl/shared/Rider_PutOnGround.c"

#include "ovl/shared/Voices_AreSilent.c"

#include "ovl/shared/Speaker_Say.c"

INCLUDE_ASM("asm/ovl/tm/nonmatchings/tm", Rider_Cry2);

#include "ovl/shared/s_bp_80068BA0.c"

#include "ovl/shared/s_comb_8006A1A0.c"

#include "ovl/shared/s_comb_8006A230.c"

#include "ovl/shared/s_bp_80069028.c"

#include "ovl/shared/Rider_WindSpins.c"

#include "ovl/shared/Rider_WindSpin.c"

#include "ovl/shared/Camera_ClearSlopes.c"

#ifdef NON_MATCHING
/* The list of tricks is full: go on with only the last one in it */
void func_80069738(u8 *r) {
    typedef struct { s32 w[13]; } Trick;
    s32 n = *(s16 *)(r + RIDER_TRICK_COUNT);
    Trick *list;

    if (n == *(s16 *)(r + RIDER_TRICK_MAX)) {
        list = *(Trick **)(r + RIDER_TRICK_LIST);
        list[0] = list[n - 1];
        *(s16 *)(r + RIDER_TRICK_COUNT) = 1;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80069738);
#endif

#include "ovl/shared/Shadow_Init.c"

#include "ovl/shared/Rider_DrawSpeed.c"

#include "ovl/shared/s_hp_8006A874.c"

#include "ovl/shared/s_comb_8006AB94.c"

#include "ovl/shared/s_comb_8006AC14.c"

#include "ovl/shared/Shadow_Draw.c"

#include "ovl/shared/Rider_DrawArrow2.c"

#include "ovl/shared/s_comb_8006B2D0.c"

#include "ovl/shared/s_comb_8006B370.c"

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920.c"

#include "ovl/shared/s_comb_8006BB20.c"

#include "ovl/shared/s_comb_8006BB5C.c"

#include "ovl/shared/s_comb_8006BBB4.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/Rider_IsOnScreen2.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_hp_8006BCD0.c"

#include "ovl/shared/s_comb_8006C2C8.c"

#include "ovl/shared/s_comb_8006C358.c"

extern char D_80092928[];      /* "%d Combo" */
extern int sprintf();
extern s32 sd_comb_800A5D34;   /* a font */
void s_comb_8009624C(s32 i, s32 on, u8 r, u8 g, u8 b);
void s_comb_80095E90(u32 *ot, s32 i, u8 *a2, s32 a3, s32 a4, s32 a5);

#ifdef NON_MATCHING
/* Show how many tricks in a row were right, from two on */
void func_8006B2F4(s32 widget, s32 n) {
    ShWidget *w = (ShWidget *)widget;
    char text[0x40];

    if (n >= 2) {
        sprintf(text, D_80092928, n);
        s_comb_8009624C(sd_comb_800A5D34, 0, 0x40, 0x80, 0x40);
        s_comb_80095E90((u32 *)(w->unk4 + 0xC), sd_comb_800A5D34, (u8 *)text, 0x38, -0x5C, 0);
        s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006B2F4);
#endif

#include "ovl/shared/s_comb_8006BC04.c"

#include "ovl/shared/Rails_SetUp.c"

#include "ovl/shared/Rider_Grind2.c"

#include "ovl/shared/Rail_FindPart.c"

#include "ovl/shared/Rider_MoveOnGround2.c"

#include "ovl/shared/Ground_Height.c"

#include "ovl/shared/Ground_FindFace.c"

#include "ovl/shared/Rider_HitCourseEdge.c"

#include "ovl/shared/Wall_FindEdge.c"

#include "ovl/shared/Rider_FindGround.c"

#include "ovl/shared/Ground_Find.c"

#include "ovl/shared/Ground_NearestPoint.c"

#include "ovl/shared/Ground_Reflect.c"

#include "ovl/shared/Ground_Slope.c"

#include "ovl/shared/Ground_SlopeTowards.c"

#include "ovl/shared/Rider_CheckGround2.c"

#include "ovl/shared/Rail_PointBeside.c"

#include "ovl/shared/Rail_Slide.c"

#include "ovl/shared/Walls_Set.c"

#include "ovl/shared/Walls_Init.c"

#include "ovl/shared/Rider_HitWalls2__omt.c"

#include "ovl/shared/Rider_CrossLines2.c"

#include "ovl/shared/Rider_HitPost2.c"

#include "ovl/shared/Walls_ClearSeenPosts.c"

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/Lines_Cross.c"

#include "ovl/shared/Lines_Cross16.c"

#include "ovl/shared/Rider_Bounce__tm.c"

#include "ovl/shared/Rider_SlideAlong__bp.c"

#include "ovl/shared/Rider_CrossLines__tm.c"

#include "ovl/shared/Rider_PushOff.c"

#include "ovl/shared/Rider_SetPose2.c"

INCLUDE_ASM("asm/ovl/tm/nonmatchings/tm", s_comb_80073AFC);

#include "ovl/shared/Rider_PoseAtEnd.c"

#include "ovl/shared/s_comb_80074230.c"

#include "ovl/shared/s_comb_80074240.c"

#include "ovl/shared/s_comb_800743F0.c"

#include "ovl/shared/s_comb_80074750.c"

#include "ovl/shared/RespawnSpots_Select.c"

#include "ovl/shared/RespawnSpots_Mirror.c"

#include "ovl/shared/RunRecord_Start2.c"

#include "ovl/shared/s_comb_80074F6C.c"

#include "ovl/shared/RunRecord_Save2.c"

#include "ovl/shared/RunRecord_Load2.c"

#include "ovl/shared/Rider_LeaveCourse2.c"

#include "ovl/shared/Rider_OffCourse2.c"

#include "ovl/shared/Rider_PutBack2.c"

#include "ovl/shared/Rider_WaitToPush2.c"

#include "ovl/shared/RacePads_Clear.c"

#include "ovl/shared/RacePads_Read.c"

#include "ovl/shared/RacePads_Swap.c"

/* The contest: a course without an end, made of four parts taken from 12 models,
   and one wanted trick after the other */
typedef struct {
    s16 unk0, unk2;            /* the grabs; -1 any */
    s16 turn, flip;            /* half turns, flips */
    s8 unk8;                   /* -1: only in the other stance (unk1) */
    s8 unk9;                   /* turn to the other side; with a flip, -1: this side only */
    s8 done;                   /* -1 shown */
    s8 padB;
} TmTrick;
extern s16 D_8009600C;         /* part of the course the rider is in */
extern s16 D_80096010[];       /* which course model each of the 4 parts uses */
extern s16 D_80096018[20];     /* tricks of each level */
extern TmTrick D_80096040[19][10];
extern s16 D_8009CB28;         /* level reached */
extern s16 D_8009CB2C;         /* level of the wanted trick */
extern s16 D_8009CB30;         /* the last level */
extern s16 D_8009CB34;         /* tricks done in this level */
extern s16 D_8009CB38;         /* number of the wanted trick in its level */
extern s32 D_8009CB3C;         /* frames its name has been shown */
extern s32 D_8009CB40;         /* frames to show it */
extern s16 D_8009CB44;         /* -1: show its buttons too */
extern s32 D_8009CB48;         /* made */
extern s32 D_8009CB4C;         /* missed */
extern s32 D_8009CB50;         /* made in a row */
extern s16 D_8009CB54;         /* how many times the turn */
extern s16 D_8009CB58;         /* kind of picture on the screens (func_80087148) */
extern s32 D_8009CB5C;         /* these pictures */
void func_80075030(void);

#ifdef NON_MATCHING
/* Start it; pictures: those of the screens beside the course */
void func_800740E4(s32 pictures) {
    s32 i, j;

    D_80096010[0] = 2;
    D_8009600C = 1;
    D_80096010[1] = 12;
    D_80096010[2] = 0;
    D_80096010[3] = 1;
    func_80075030();
    D_8009CB30 = 99;
    D_8009CB3C = -1;
    D_8009CB28 = 0;
    D_8009CB2C = 0;
    D_8009CB34 = 0;
    D_8009CB38 = 0;
    D_8009CB40 = 60;
    D_8009CB44 = 0;
    D_8009CB48 = 0;
    D_8009CB4C = 0;
    D_8009CB50 = 0;
    D_8009CB54 = 1;
    for (i = 0; i < 19; i++) {
        for (j = 0; j < 10; j++) {
            D_80096040[i][j].done = 0;
        }
    }
    D_8009CB58 = 0;
    D_8009CB5C = pictures;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800740E4);
#endif

#ifdef NON_MATCHING
/* Show the first trick */
void func_800741FC(void) {
    D_8009CB3C = 0;
    D_8009CB44 = -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800741FC);
#endif

#ifdef NON_MATCHING
s32 func_80074218(void) {
    return D_8009CB48;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074218);
#endif

#ifdef NON_MATCHING
s32 func_80074228(void) {
    return D_8009CB4C;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074228);
#endif

#ifdef NON_MATCHING
/* The grade: 10 at the start, one better every two levels, 0 the best */
s32 func_80074238(void) {
    s32 n = D_8009CB28 - 1;

    n = (n < 0 ? 0 : n) / 2;
    return n < 10 ? 10 - n : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074238);
#endif

s32 func_8007452C(s16 ok, s16 pad);

#ifdef NON_MATCHING
/* Half turns wanted, with the number of times */
static s32 _tm_turn(const TmTrick *w) {
    return w->turn * (w->flip == 0 ? D_8009CB54 : (D_8009CB54 + 1) / 2);
}

/* Is the trick t the wanted one? */
static s32 _tm_right(const TmTrick *w, const S80074F6C *t) {
    s32 ok = -1;
    s32 turn, bad;

    if (w->unk8 == -1 && t->unk1 == 0) {
        ok = 0;
    }
    if (w->unk0 != -1 && (w->unk0 != t->unk1C || w->unk2 != t->unk1E)) {
        ok = 0;
    }
    if (w->turn != 0) {
        turn = _tm_turn(w);
        if (w->unk9 != 0) {
            turn = -turn;
        }
        if (t->unk1 == 0) {
            turn = -turn;
        }
        if ((turn > 0 && t->unk20 < turn) || (turn < 0 && turn < t->unk20)) {
            bad = -1;
            if (w->flip != 0 && w->unk9 != -1) { /* with a flip either side will do */
                bad = (t->unk20 < 0 ? -t->unk20 : t->unk20) < (turn < 0 ? -turn : turn);
            }
            if (bad) {
                ok = 0;
            }
        }
    } else if (w->flip != 0 && t->unk20 != 0) {
        ok = 0;
    }
    if (w->flip != 0) {
        if ((w->flip > 0 && t->unk22 < w->flip) || (w->flip < 0 && w->flip < t->unk22)) {
            if (w->turn == 0 || t->unk22 == 0) {
                ok = 0;
            }
        }
    } else if (w->turn != 0 && t->unk22 != 0) {
        ok = 0;
    }
    return ok;
}
#endif

#ifdef NON_MATCHING
/* The trick t is over (unk26 == -1: landed): -1 if it was the wanted one, else 0 */
s32 func_8007428C(s32 unused, S80074F6C *t, s32 pad) {
    TmTrick *w = &D_80096040[D_8009CB2C][D_8009CB38];
    s32 ok = 0;

    if (t != NULL) {
        if (t->unk26 == -1) {
            ok = _tm_right(w, t);
        }
        if (func_8007452C(ok, pad) == -1) {
            w->done = -1;
        }
    }
    return ok;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8007428C);
#endif

extern int rand();
void func_80074854(s32 ok, s32 pad);

#ifdef NON_MATCHING
/* Go on to the next trick: in the first level whatever happened, later only after
   the right one. Returns -1 if it did */
s32 func_8007452C(s16 ok, s16 pad) {
    s32 was = D_8009CB28;
    s32 ret = 0;
    s32 n;

    if (ok == -1 || was == 0) {
        ret = -1;
        D_8009CB34++;
        n = was < 19 ? D_80096018[was] : was < 26 ? 7 : was < 41 ? 8 : 10;
        if (D_8009CB34 >= n) { /* next level */
            if (D_8009CB28 == 0) {
                RaceClock_Start();
            }
            D_8009CB34 = 0;
            D_8009CB28++;
            if (D_8009CB28 > D_8009CB30) {
                D_8009CB28 = D_8009CB30;
            }
            D_8009CB40 = D_8009CB28 < 26 ? 60 : 30;
        }
        if (D_8009CB28 < 19) {
            D_8009CB2C = D_8009CB28;
            D_8009CB38 = D_8009CB34;
        } else { /* any trick but the same again */
            D_8009CB2C = rand() % 18 + 1;
            do {
                n = rand() % D_80096018[D_8009CB2C];
            } while (n == D_8009CB38);
            D_8009CB38 = n;
        }
        D_8009CB54 = D_8009CB28 < 17 ? 1 : rand() % 8 + 1;
    }
    func_80074854(ok, pad);
    if (D_8009CB28 == 0) {
        D_8009CB44 = -1;
        D_8009CB58 = D_8009CB38 != 0;
    } else if (was == 0) {
        D_8009CB44 = 0;
        D_8009CB58 = 2;
    } else {
        D_8009CB58 = 3;
    }
    if (ok == -1) {
        D_8009CB50++;
    } else {
        D_8009CB50 = 0;
    }
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8007452C);
#endif

extern void SoundQueue_AddEffect();

#ifdef NON_MATCHING
/* Count the trick, and show the next one (after a wrong one the buttons) */
void func_80074854(s32 ok, s32 pad) {
    if (ok == -1) {
        D_8009CB44 = 0;
        D_8009CB3C = 0;
        D_8009CB48++;
        SoundQueue_AddEffect(0x1A, pad);
    } else {
        D_8009CB44 = -1;
        D_8009CB4C++;
        if (D_8009CB28 >= 19) {
            D_8009CB3C = 0;
        }
        SoundQueue_AddEffect(0x1B, pad);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074854);
#endif

#include "ovl/shared/s_comb_8005DF88__tm.c"

extern void func_80032908();   /* GsSortObject4 */
extern void s_comb_800915B0();
void func_80074DF8(s32 *obj, ShGsOT *ot, s32 shift, u32 *scr, s32 deep, s32 cut, s32 attr);

#ifdef NON_MATCHING
/* Draw the six objects of a piece of a course model, seen from cam. other: it belongs
   to another part than the rider's. near: its triangles are cut at the screen */
void func_80074B24(ShGsOT *ot, s32 *cam, s32 piece, s32 model, s32 other, s32 near) {
    static const s8 order[6] = {1, 2, 3, 4, 5, 0};
    static const s16 deep[6] = {8, 0x30, 8, 0x18, 8, 0x18};
    s32 **obj = (s32 **)(D_8009DD18[model].parts + piece * 0x38 + 0x20);
    s32 *pos = (s32 *)obj[0][1];
    u32 *scr = (u32 *)(sd_comb_80099ED4 * 4 + 0x1F800000);
    s32 attr = sd_comb_800A5F00 != 0 ? 8 : 0;
    MATRIX m;
    s32 i;

    pos[6] -= cam[0];
    pos[7] -= cam[1];
    pos[8] -= cam[2];
    pos[0] = 0;
    GsGetLs(pos, &m);
    GsSetLsMatrix(&m);
    if (near != 0) {
        attr |= 0x400;
    }
    for (i = 0; i < 6; i++) {
        func_80074DF8(obj[order[i]], ot, 3, scr, deep[i], i != 0 && near != 0, attr);
    }
    pos[6] += cam[0];
    pos[7] += cam[1];
    pos[8] += cam[2];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074B24);
#endif

#ifdef NON_MATCHING
/* Draw an object, deep entries further back in the list */
void func_80074DF8(s32 *obj, ShGsOT *ot, s32 shift, u32 *scr, s32 deep, s32 cut, s32 attr) {
    if (obj == NULL) {
        return;
    }
    obj[0] = attr;
    ot->org += deep;
    if (cut == 0) {
        func_80032908(obj, ot, shift, scr);
    } else if (cut == 1) {
        s_comb_800915B0(obj, ot, shift, scr);
    }
    ot->org -= deep;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074DF8);
#endif

extern void Speaker_Say();
extern void func_80069738();
extern void func_8005FCE8();
s32 func_80075204(void);

#ifdef NON_MATCHING
/* The rider has come into the third part: take the first away, put a new one at the
   end, and move him back by one part. On the ground that also counts as a trick not
   done */
void func_80074E80(u8 *r) {
    S80074F6C *t;
    s32 i, n;

    if (D_8009600C == 2) {
        for (i = 0; i < 3; i++) {
            D_80096010[i] = D_80096010[i + 1];
        }
        D_80096010[3] = func_80075204();
        D_8009600C = 1;
        if (*(s16 *)(r + RIDER_AIR) != 0) {
            *(s32 *)(r + RIDER_IN_JUMP) = -1;
        } else {
            n = *(s16 *)(r + RIDER_TRICK_COUNT);
            if (n < *(s16 *)(r + RIDER_TRICK_MAX)) {
                t = (S80074F6C *)(*(u8 **)(r + RIDER_TRICK_LIST) + n * 0x34);
                *(s16 *)(r + RIDER_TRICK_COUNT) = n + 1;
                s_comb_80074F6C(t);
                t->unk28 = *(s32 *)(r + RIDER_POS);
                t->unk2C = *(s32 *)(r + 0x34);
                t->unk26 = 0;
                *(s32 *)(r + RIDER_JUMP_POINTS) = 0;
                *(s32 *)(r + RIDER_JUMP_RESULT) = 0;
                if (*(s8 *)(r + RIDER_WHO) <= 0) {
                    Speaker_Say(8);
                    SoundQueue_AddEffect(0x1B, r[RIDER_SOUND]);
                }
                func_8007452C(0, r[RIDER_SOUND]);
                Speaker_Say(8);
                func_80069738(r);
            }
        }
        for (i = 0; i < 3; i++) { /* the places on the ground */
            *(s32 *)(r + RIDER_KEYS + i * 0x58 + 8) -= 0x4CD2;
            *(s32 *)(r + RIDER_KEYS + i * 0x58 + 0xC) += 0x83D4;
        }
        func_8005FCE8(*(u8 **)(r + RIDER_CAMERA), -1);
    }
    func_80075030();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80074E80);
#endif

void func_80075114(S80061FB0_T *m, s32 piece, s32 part);

#ifdef NON_MATCHING
/* Put the models of the four parts where they belong, the rider's part is at 0 */
void func_80075030(void) {
    s32 i, k;

    for (i = 0; i < 4; i++) {
        for (k = 0; k < 8; k++) {
            func_80075114(&D_8009DD18[D_80096010[i]], k, i - 1);
        }
        if (i == D_8009600C) {
            Walls_Set(D_8009DD18[D_80096010[i]].head, NULL);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80075030);
#endif

#ifdef NON_MATCHING
/* Move piece of model m by part parts down the hill */
void func_80075114(S80061FB0_T *m, s32 piece, s32 part) {
    s32 *at = (s32 *)(m->parts + piece * 0x38);
    s32 *pos = (s32 *)(m->coords + piece * 0x50);

    at[0] = m->corner[piece][0];
    at[1] = m->corner[piece][1] + part * 0x4CD2;
    at[2] = m->corner[piece][2] - part * 0x83D4;
    pos[0] = 0;
    pos[6] = at[0];
    pos[7] = at[1];
    pos[8] = at[2];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80075114);
#endif

#ifdef NON_MATCHING
/* The model of the next part: in the first level in order, for the eighth trick 3;
   then any of 12 that is not there already */
s32 func_80075204(void) {
    s32 n, i;

    if (D_8009CB28 == 0 && D_8009CB34 < 10) {
        return D_8009CB34 == 7 ? 3 : D_80096010[1] + 2;
    }
    do {
        n = rand() % 12;
        for (i = 0; i < 3 && D_80096010[i] != n; i++) {
        }
    } while (i < 3);
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80075204);
#endif

extern void s_comb_8006B528();
void *func_80086DF0(u_long *ot, void *p, s16 level, s16 n, u16 way);

#ifdef NON_MATCHING
/* Show the wanted trick: its name, in the first levels also its buttons. way: the
   rider's stance */
void func_800752F8(ShWidget *w, s32 way) {
    TmTrick *k = &D_80096040[D_8009CB2C][D_8009CB38];
    S80074F6C t;

    if (D_8009CB44 == -1 && D_8009CB28 < 19) {
        g_NextPrim = func_80086DF0((u_long *)(w->unk4 + 0xC), g_NextPrim, D_8009CB2C, D_8009CB38, way);
    }
    s_comb_80074F6C(&t);
    t.unk1C = k->unk0;
    t.unk1E = k->unk2;
    t.unk20 = _tm_turn(k);
    t.unk22 = k->flip;
    t.unk26 = -1;
    t.unk1 = k->unk8 != 0 ? 0x28 : 0;
    t.unk2 = k->unk9 != 0 ? 0x28 : 0;
    t.unk4 = k->unk0 != -1 ? 0x28 : 0;
    t.unk5 = k->unk2 != -1 ? 0x28 : 0;
    t.unkA = (t.unk20 < 0 ? -t.unk20 : t.unk20) * 40;
    t.unkC = (k->flip < 0 ? -k->flip : k->flip) * 40;
    /* in the first levels the name stays */
    s_comb_8006B528(w, &t, &D_8009CB3C, D_8009CB28 < 19 && D_8009CB3C >= D_8009CB40 / 2 ? -1 : 0, D_8009CB40);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800752F8);
#endif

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

extern void *sd_comb_800A4D10;  /* the digits (sprites) */
extern void *sd_comb_800A4D14;  /* their pages */
extern void *sd_comb_800A4D18;  /* their sizes */
extern void s_comb_80096CF4();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Draw val with n digits from (x, y) on; empty places as `pad` (-1: not) */
static void _tm_digits(u32 *ot, SPRT *s, s32 x, s32 y, s32 n, s32 val, s32 pad, s32 adv) {
    s32 digit[6];
    s32 i = 0;
    u8 u;

    if (val < 0) {
        val = -val;
    }
    do {
        digit[i++] = val % 10;
        val /= 10;
    } while (val > 0 && i < n);
    while (i < n) {
        digit[i++] = pad;
    }
    s->x0 = x;
    s->y0 = y;
    for (i = n - 1; i >= 0; i--) {
        if (digit[i] >= 0) {
            u = s->u0;
            s->u0 = u + s->w * digit[i];
            s_comb_80096CF4(ot, s);
            s->u0 = u;
        }
        s->x0 += adv;
    }
}
#endif

#ifdef NON_MATCHING
/* Draw a time (ms) as minutes:seconds.thousandths */
void func_8007705C(ShWidget *w, s32 x, s32 y, u32 ms) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = (SPRT *)sd_comb_800A4D10;
    s32 adv = *(s16 *)sd_comb_800A4D18;
    s32 u = s->u0;
    s32 marks = u + s->w * 10; /* the colon and the point follow the digits */
    s32 min = ms / 60000 % 1000;

    y -= 4;
    s->r0 = 0x60;
    s->g0 = 0x80;
    s->b0 = 0x60;
    if (min >= 100) {
        _tm_digits(ot, s, x, y, 1, min / 100, -1, adv);
        x += adv;
    }
    if (min >= 10) {
        _tm_digits(ot, s, x, y, 1, min / 10 % 10, -1, adv);
        x += adv;
    }
    _tm_digits(ot, s, x, y, 1, min % 10, -1, adv);
    x += adv;
    s->u0 = marks;
    _tm_digits(ot, s, x, y, 1, 0, -1, adv);
    x += adv;
    s->u0 = u;
    _tm_digits(ot, s, x, y, 2, ms / 1000 % 60, 0, adv);
    x += adv * 2;
    s->u0 = marks;
    _tm_digits(ot, s, x, y, 1, 1, -1, adv);
    x += adv;
    s->u0 = u;
    _tm_digits(ot, s, x, y, 3, ms % 1000, 0, adv);
    s_comb_80096D78(ot, sd_comb_800A4D14);
    s->r0 = s->g0 = s->b0 = 0x80;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8007705C);
#endif

#include "ovl/shared/s_comb_80077EE4.c"

#include "ovl/shared/s_comb_80078054.c"

#include "ovl/shared/s_comb_80078470.c"

#include "ovl/shared/s_comb_80078560.c"

#ifdef NON_MATCHING
/* The panel: the time, tricks made (green), missed (red) */
void func_800784D0(ShWidget *w, s32 x, s32 y, s32 ms, s32 made, s32 missed) {
    u32 *ot = (u32 *)(w->unk4 + 0xC);
    SPRT *s = (SPRT *)sd_comb_800A4D10;
    s32 adv = ((s16 *)sd_comb_800A4D18)[0];
    s32 h = ((s16 *)sd_comb_800A4D18)[1];

    func_8007705C(w, x, y, ms);
    s->r0 = 0x40;
    s->g0 = 0x80;
    s->b0 = 0x80;
    _tm_digits(ot, s, x + adv * 3, y + 0xD, 5, made, -1, adv);
    s->r0 = 0x80;
    s->g0 = 0x40;
    s->b0 = 0x40;
    _tm_digits(ot, s, x + adv * 3, y + 0xE + h, 5, missed, -1, adv);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800784D0);
#endif

#include "ovl/shared/s_comb_80078924.c"

#include "ovl/shared/s_comb_80078A7C.c"

#include "ovl/shared/s_comb_80078BFC.c"

#include "ovl/shared/s_comb_80078D80.c"

#include "ovl/shared/s_comb_80078FAC.c"

#include "ovl/shared/s_comb_80079B90.c"

#include "ovl/shared/s_comb_80079BB8.c"

#include "ovl/shared/s_comb_80079C84.c"

#include "ovl/shared/s_comb_8007A0DC.c"

#include "ovl/shared/SnowSpray_Create.c"

#include "ovl/shared/SnowSpray_Add.c"

#include "ovl/shared/SnowSpray_Draw.c"

#include "ovl/shared/SnowSpray_Clear.c"

#include "ovl/shared/SnowSpray_Free.c"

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

#include "ovl/shared/BoardSound_Start.c"

#include "ovl/shared/BoardSound_Stop.c"

#include "ovl/shared/BoardSound_Update.c"

#include "ovl/shared/FadeSound_Start.c"

#include "ovl/shared/FadeSound_Update.c"

#include "ovl/shared/FadeSound_Stop.c"

#include "ovl/shared/s_comb_8007E960.c"

#include "ovl/shared/Track_Set.c"

#include "ovl/shared/Computer_PressButtons.c"

#include "ovl/shared/Track_Point.c"

#include "ovl/shared/Track_Direction.c"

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

#include "ovl/shared/s_bp_8007F4C8.c"

/* The buttons of the wanted trick: 0 to 9 pictures, then the words + / TO 3D SPIN
   FLIP */
extern s16 D_8009A360[][10][11];
extern s16 D_8009B3B4[][10];   /* how many */
s32 func_8008741C(s16 sign);
void *func_8008745C(u_long *ot, void *p, s16 sign, s16 x, u16 way);
void *func_8008787C(u_long *ot, void *p, s16 sign, s16 x);
void *func_80087948(u_long *ot, void *p, s16 w);

#ifdef NON_MATCHING
/* Show them in the middle of a bar */
void *func_80086DF0(u_long *ot, void *p, s16 level, s16 n, u16 way) {
    s16 *sign = D_8009A360[level][n];
    s32 count = D_8009B3B4[level][n];
    s32 w = 0;
    s32 i, x;

    for (i = 0; i < count; i++) {
        w += func_8008741C(sign[i]);
    }
    x = (0x140 - w) / 2;
    if ((level == 4 && n == 3) || (level == 18 && n == 6)) { /* the same for both stances */
        way = 0;
    }
    w = 0;
    for (i = 0; i < count; i++) {
        if (sign[i] < 10) {
            p = func_8008745C(ot, p, sign[i], x + w, way);
        } else {
            p = func_8008787C(ot, p, sign[i], x + w);
        }
        w += func_8008741C(sign[i]);
    }
    return func_80087948(ot, p, w);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80086DF0);
#endif

extern s16 D_8009D638;         /* frames a picture has been shown */
extern s16 D_8009D63C, D_8009D640; /* which of two */

#ifdef NON_MATCHING
/* The pictures on the screens beside the course, a new one every 11 frames. kind: 0
   to 2 two in turn, 3 any but `not` (0 to 3), else image. set: offsets (words) and
   the pictures */
void func_80087148(s32 kind, u32 *set, u32 *image, s32 not) {
    static const u8 any[4] = {2, 3, 4, 6};
    RECT area;
    s32 n = 0;

    area.x = 0x2C0;
    area.y = 0x1E0;
    area.w = 0x40;
    area.h = 0x20;
    if (D_8009D638 >= 11) {
        D_8009D638 = 0;
    }
    if (D_8009D638 == 0) {
        switch (kind) {
        case 0:
        case 1:
            D_8009D63C = (D_8009D63C + 1) % 2;
            n = D_8009D63C != 0 ? 1 : 5 + kind;
            break;
        case 2:
            D_8009D640 = (D_8009D640 + 1) % 2;
            n = D_8009D640 != 0 ? 2 : 5;
            break;
        case 3:
            do {
                n = rand() % 4;
            } while (n == not);
            n = any[n];
            break;
        }
        if (kind >= 0 && kind <= 3) {
            image = set + set[n];
        }
        LoadImage(&area, (u_long *)(image + 16));
    }
    D_8009D638++;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80087148);
#endif

#ifdef NON_MATCHING
/* The width of a sign */
s32 func_8008741C(s16 sign) {
    return sign < 10 ? 0x10 : sign < 12 ? 0x18 : sign < 14 ? 0x20 : 0x28;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008741C);
#endif

extern s16 D_8009D644;         /* the last sign 8 or 9 */
extern s16 D_8009D648;         /* which of its two pictures */
extern s32 GetGraphType();

#ifdef NON_MATCHING
/* Draw a button. 2 and 3, 8 and 9 change places with the stance; 8 and 9 have two
   pictures each */
void *func_8008745C(u_long *ot, void *p, s16 sign, s16 x, u16 way) {
    static const u8 cell[8] = {6, 7, 4, 5, 2, 3, 0, 1};
    SPRT *s = p;
    DR_TPAGE *d = (DR_TPAGE *)(s + 1);
    s32 n = 0;

    if (sign == 2 || sign == 3) {
        n = cell[way != 0 ? sign ^ 1 : sign];
    } else if (sign >= 0 && sign < 8) {
        n = cell[sign];
    } else if (sign == 8 || sign == 9) {
        if (D_8009D644 != sign) {
            D_8009D648 = rand() % 2;
        }
        D_8009D644 = sign;
        if ((sign == 8) == (way != 0)) {
            n = D_8009D648 != 0 ? 11 : 8;
        } else {
            n = D_8009D648 != 0 ? 10 : 9;
        }
    }
    setlen(s, 4);
    setcode(s, 0x64);
    s->r0 = s->g0 = s->b0 = 0x80;
    if (sign == 4 || sign == 5) {
        s->g0 = s->b0 = 0x30;
    } else if (sign == 6 || sign == 7) {
        s->r0 = s->g0 = 0x30;
    }
    s->clut = GetClut(0x320 + n * 0x10, 0x1D2);
    s->x0 = x - 0xA0;
    s->y0 = 0x38;
    s->u0 = n * 0x10;
    s->v0 = 0x10;
    s->w = 0x10;
    s->h = 0xC;
    addPrim(ot, s);
    setlen(d, 1);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        d->code[0] = 0xE1001000 | (GetTPage(0, 0, 0x140, 0) & 0x27FF);
    } else {
        d->code[0] = 0xE1000400 | (GetTPage(0, 0, 0x140, 0) & 0x9FF);
    }
    addPrim(ot, d);
    return d + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008745C);
#endif

void *s_tm_80087A08(u_long *ot, void *p, char *text, u16 x, u16 y);

#ifdef NON_MATCHING
/* Write one of the words */
void *func_8008787C(u_long *ot, void *p, s16 sign, s16 x) {
    static char *const word[6] = {" + ", " / ", " TO ", " 3D ", " SPIN ", " FLIP "};

    if (sign < 10 || sign >= 16) {
        return p;
    }
    return s_tm_80087A08(ot, p, word[sign - 10], x, 0xB0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008787C);
#endif

#ifdef NON_MATCHING
/* The see-through bar behind them */
void *func_80087948(u_long *ot, void *p, s16 w) {
    POLY_F4 *q = p;
    s32 x = (0x140 - w) / 2;

    setlen(q, 5);
    setcode(q, 0x2A);
    q->r0 = 0x80;
    q->g0 = 0xC0;
    q->b0 = 0x80;
    q->x0 = q->x2 = x - 0xA4;
    q->x1 = q->x3 = x + w - 0x9C;
    q->y0 = q->y1 = 0x36;
    q->y2 = q->y3 = 0x46;
    addPrim(ot, q);
    return q + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80087948);
#endif

#include "ovl/shared/s_tm_80087A08.c"

#include "ovl/shared/s_comb_8008EBB0__tm.c"

#include "ovl/shared/Ranking_Run.c"

#include "ovl/shared/Ranking_Draw.c"

#include "ovl/shared/ParkRecords_DrawTable.c"

#include "ovl/shared/ParkRecords_DrawRow.c"

#include "ovl/shared/ParkRecords_DrawTime.c"

#include "ovl/shared/ParkRecords_DrawGrade.c"

#include "ovl/shared/ParkRecords_DrawTrickCounts.c"

typedef struct {
    u8 name[4];
    u16 grade, made, missed;
    s16 pad;
    u32 time;
} TmRecord;
extern u8 g_ParkRecords[];        /* the best three */
extern s32 g_SaveNeeded;         /* something to save */
extern char D_80093770[];      /* the file of the name entry */
extern void Music_Play();
extern void Music_Stop();
extern void Sound_PlayPhraseOn();
extern s32 func_8001E968();
extern s32 Heap_Free(void *ptr);
extern void s_comb_8008C29C();
extern void Ranking_Run(s32 mark);
extern s32 s_hp_8008A054();
s32 func_8008918C(TmRecord *list, s32 grade, s32 made, u32 time);

#ifdef NON_MATCHING
/* The contest is over: put it in the ranking and let the player write the name, or
   show the ranking; then the menu, whose choice is returned */
s32 func_80088FE0(s32 grade, s32 made, s32 missed, s32 time) {
    TmRecord *list = (TmRecord *)g_ParkRecords;
    s32 rank = func_8008918C(list, grade, made, time);
    void *pictures;
    TmRecord *e;
    s32 i, ret;

    if (rank >= 0) {
        g_SaveNeeded = 1;
        for (i = 2; i > rank; i--) {
            list[i] = list[i - 1];
        }
        e = &list[rank];
        e->grade = grade;
        e->made = made;
        e->missed = missed;
        e->time = time;
        for (i = 0; i < 4; i++) {
            e->name[i] = '@';
        }
        func_8001E968(D_80093770, &pictures, 0);
        Music_Play(0x12, 2);
        Sound_PlayPhraseOn(0x20000, 0x19);
        s_comb_8008C29C(pictures, e, rank);
        Heap_Free(pictures);
    } else {
        Music_Play(0x12, 2);
        Ranking_Run(-1);
    }
    if (grade == 0 && !(g_Setup->ridersOpen & 0x20)) { /* the best grade for the first time */
        g_Setup->ridersOpen |= 0x20;
        g_SaveNeeded = 1;
    }
    ret = s_hp_8008A054(rank, grade, made, missed, time);
    Music_Stop();
    return ret;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80088FE0);
#endif

#ifdef NON_MATCHING
/* The place in the ranking (0 to 2), -1 none: the better grade, then more tricks
   made, then the shorter time */
s32 func_8008918C(TmRecord *list, s32 grade, s32 made, u32 time) {
    s32 i;

    for (i = 0; i < 3; i++) {
        TmRecord *e = &list[i];

        if (grade < e->grade || (grade == e->grade && (made > e->made || (made == e->made && time < e->time)))) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008918C);
#endif

#include "ovl/shared/s_comb_8008C29C.c"

#include "ovl/shared/func_80089C90.c"

#include "ovl/shared/s_hp_8008A054.c"

#include "ovl/shared/s_hp_8008A470__tm.c"

typedef struct { s32 x0, y0, x1, y1, x2, y2; } TmBar;
extern TmBar D_8009388C;       /* the bar: its thin end, its thick end's corners */
extern TexCell D_800938A4;     /* the mark */
extern RECT D_800938B0;        /* letters */
extern char D_800938B8[];      /* the words at its ends */
extern char D_800938C0[];
extern void *Draw_Text();

#ifdef NON_MATCHING
/* The bar of the grade, filled up to fill (0 to 255), moved right by x */
void *func_8008A6E0(u_long *ot, void *p, s32 x, s32 fill) {
    TmBar b = D_8009388C;
    TexCell mark = D_800938A4;
    RECT font = D_800938B0;
    S8008A470_C rgb = D_80093888;
    POLY_F3 *f3;
    POLY_F4 *f4;
    POLY_G3 *g3;

#define BAR_X(t) (b.x0 + (b.x1 - b.x0) * (t) / 287 + x)
#define BAR_Y(t) (b.y0 + (b.y1 - b.y0) * (t) / 287)
    p = Draw_Sprite(ot, p, BAR_X(fill + 0x20) - ((s16)mark.w / 2 + 6), BAR_Y(fill + 0x20) - ((s16)mark.h + 2),
                      &mark, 0x80);
    f3 = Draw_TexturePage(ot, p, mark.tpage);
    setlen(f3, 4);
    setcode(f3, 0x20);
    f3->r0 = 0xC0;
    f3->g0 = f3->b0 = 0;
    f3->x0 = BAR_X(fill + 0x20) - 6;
    f3->y0 = BAR_Y(fill + 0x20) - 2;
    f3->x1 = BAR_X(fill);
    f3->y1 = BAR_Y(fill);
    f3->x2 = f3->x1 - 0xC;
    f3->y2 = f3->y1 - 5;
    addPrim(ot, f3);
    f4 = (POLY_F4 *)(f3 + 1);
    setlen(f4, 5);
    setcode(f4, 0x28);
    f4->r0 = 0xC0;
    f4->g0 = f4->b0 = 0;
    f4->x0 = b.x0 + x - 3;
    f4->y0 = b.y0 - 2;
    f4->x1 = b.x0 + x - 8;
    f4->y1 = b.y0 - 4;
    f4->x2 = BAR_X(fill + 0x18) - 4;
    f4->y2 = BAR_Y(fill + 0x18) - 1;
    f4->x3 = BAR_X(fill + 0x18) - 8;
    f4->y3 = BAR_Y(fill + 0x18) - 4;
    addPrim(ot, f4);
    g3 = (POLY_G3 *)(f4 + 1);
    setlen(g3, 6);
    setcode(g3, 0x30);
    g3->r0 = g3->g0 = g3->b0 = 0xA8;
    g3->r1 = g3->g1 = g3->b1 = 0xA8;
    g3->r2 = g3->g2 = g3->b2 = 0x60;
    g3->x0 = b.x0 + x;
    g3->y0 = b.y0;
    g3->x1 = b.x1 + x;
    g3->y1 = b.y1;
    g3->x2 = b.x2 + x;
    g3->y2 = b.y2;
    addPrim(ot, g3);
    f4 = (POLY_F4 *)(g3 + 1);
    setlen(f4, 5);
    setcode(f4, 0x28);
    f4->r0 = f4->g0 = f4->b0 = 0xE0;
    f4->x0 = b.x0 + x;
    f4->y0 = b.y0;
    f4->x1 = b.x1 + x;
    f4->y1 = b.y1;
    f4->x2 = b.x0 + x - 0xC;
    f4->y2 = b.y0 - 5;
    f4->x3 = b.x1 + x - 0xC;
    f4->y3 = b.y1 - 5;
    addPrim(ot, f4);
    p = Draw_Text(ot, f4 + 1, &font, 0x7330, x + 0xA0, 0x72, D_800938B8, &rgb, 0);
    return Draw_Text(ot, p, &font, 0x7330, x + 0x30, 0xD2, D_800938C0, &rgb, 0);
#undef BAR_X
#undef BAR_Y
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8008A6E0);
#endif

#include "ovl/shared/Records_DrawArrows.c"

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

#include "ovl/shared/RacePads_SetButtons.c"

#include "ovl/shared/s_comb_800968B4.c"

#include "ovl/shared/s_comb_80096CF4.c"

#include "ovl/shared/s_comb_80096D78.c"

#include "ovl/shared/s_comb_80096DE8.c"

#include "ovl/shared/Parts_Init.c"

#include "ovl/shared/Anim_SetPlace.c"

#include "ovl/shared/Anim_PlayFrame.c"

#include "ovl/shared/Anim_DoKey.c"

#include "ovl/shared/Parts_Find.c"

#include "ovl/shared/Parts_FindListed.c"

#include "ovl/shared/Parts_Take.c"

#include "ovl/shared/Parts_Release.c"

#include "ovl/shared/Parts_Swap.c"

#include "ovl/shared/Anim_Relocate.c"

#include "ovl/shared/Anim_PlayFrameBack.c"

#include "ovl/shared/Anim_DoKeyBack.c"

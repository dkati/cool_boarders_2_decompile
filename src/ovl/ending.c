#define OVL_ENDING
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/ending/nonmatchings/ending"

/* The end of a competition: for the first three places the award scene (podium in the
   snow, the three riders, the points of every course scrolling by), the film of the
   staff, and what has been won for the next time */

/* A 3D object (GsCOORDINATE2, GsDOBJ2) */
typedef struct EndCoord {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct EndCoord *super;
    struct EndCoord *sub;
} EndCoord;
typedef struct {
    u32 attribute;
    EndCoord *coord2;
    void *tmd;
    s32 id;
} EndObj;

/* A piece of the scene: where it is, and up to six models (numbers from 1 in the
   file, then pointers) */
typedef struct {
    s32 x, y, z;
    s32 unkC[5];
    EndObj *model[6];
} EndPiece; /* 0x38 */

/* A rider, with four movements one after the other, the last again and again */
typedef struct {
    EndCoord coord;            /* 0x0000 */
    u32 *tmd;                  /* 0x0050 */
    s32 list[3];               /* 0x0054: list of the parts (S80074D10) */
    EndObj part[32];           /* 0x0060 */
    EndCoord bone[32];         /* 0x0260 */
    u8 param[32][0x28];        /* 0x0C60 */
    u32 *move[4];              /* 0x1160 */
    void *cur;                 /* 0x1170: the movement under way */
    s16 len[4];                /* 0x1174 */
    s16 first[4];              /* 0x117C: its first frame */
    s16 time;                  /* 0x1184 */
    s16 no;                    /* 0x1186 */
    VECTOR pos;                /* 0x1188 */
    SVECTOR rot;               /* 0x1198 */
} EndRider; /* 0x11A0 */

typedef struct { s32 w[3]; u8 r, g, b, pad; } EndLight; /* GsF_LIGHT */
typedef struct { s32 vp[3], vr[3], rz; void *super; } EndView; /* GsRVIEW2 */

extern s16 D_80075190;         /* pieces of the scene */
extern EndCoord D_80075198;    /* the world */
extern u32 *D_80064080[2];     /* drawing lists */
extern void *D_80064088[2];    /* space for primitives */
extern s16 D_80064090;         /* VSync every so many frames */
extern s16 D_80064094;         /* show the times */
extern s32 D_800640A8;         /* the longest frame */
extern EndLight D_800640AC[3];
extern EndLight D_800640E0[3];
extern s32 D_800630EC[];
extern u16 D_80047D10;         /* save to the memory card without asking */
extern u16 sd_main_sel_8007CDA6, sd_main_sel_8007CDA8, sd_main_sel_8007CDAA;
extern u16 sd_main_sel_8007CDAC, sd_main_sel_8007CDAE, sd_main_sel_8007CDB0;
extern u32 sd_main_sel_8007AE2C, sd_main_sel_8007AE34;
extern void Sound_LoadFromMemory();   /* sound: load */
extern void Sound_PlayEffectOn();   /* sound: play */
extern void Sound_SetVoiceVolume();   /* sound: volume */
extern void Sound_PlayPhraseOn();   /* sound: voice */
extern void Music_SeekTune();   /* music: find */
extern void Music_Play();   /* music: play */
extern void Music_Stop();   /* music: stop */
extern s32 func_80018808(void); /* save */
extern s32 func_8001F378(void *ptr);
extern void *func_8001F1A0();
extern void func_80012770();
extern void func_8002EE40();   /* SetGeomScreen */
extern void func_8002F688();
extern void func_8002F750();
extern void func_80032908();   /* GsSortObject4 */
extern s32 GetGraphType();
extern MATRIX *TransMatrix();
extern MATRIX *RotMatrix();
extern void FntFlush();
extern void FntPrint();
extern void SetDrawArea();
extern void GsSortClear();
extern void GsSwapDispBuff();
extern void GsClearOt();
extern void GsInitCoordinate2();
extern void GsMapModelingData();
extern void GsLinkObject4();
extern void GsGetLws();
extern void GsSetLsMatrix();
extern void GsSetLightMatrix();
extern void GsSetLightMode();
extern void GsSetRefView2L();
extern void GsSetFlatLight();
extern void GsSetAmbient();
void s_main_sel_8005BE14(void);
void s_main_sel_8005D7D0(u32 *tim);
struct S80069814;
void s_main_sel_80069814(struct S80069814 *lights, s16 n);
void s_main_sel_80074D10();
void *s_comb_8009711C();
void s_mode_sel_800681B0(s32 i);
void s_comb_80078D80(u8 r, u8 g, u8 b, s32 a, s32 el);
void s_comb_80078FAC();
void *s_tm_80087A08(u_long *ot, void *p, char *text, u16 x, u16 y);
void func_8005AEDC(ShGsOT *ot, s32 white);
void func_8005B158(ShGsOT *ot);
void func_8005B644(void);
void func_8005B780(ShGsOT *ot, EndPiece *scene, EndRider *rider);
EndPiece *func_8005C7BC(u32 *file);
void func_8005CCA8(EndRider *r, u32 *file);
void func_8005CECC(ShGsOT *ot);
void func_8005D390(ShGsOT *ot, EndPiece *scene);
void func_8005D4C4(ShGsOT *ot, s32 n, EndPiece *scene);
s32 func_8005D63C(ShGsOT *ot, EndRider *r, s32 move);
void *func_8005D8D4(ShGsOT *ot, void *p);
void *func_8005DB70(ShGsOT *ot, void *p, s32 x, s32 y);
void *func_8005DDA8(ShGsOT *ot, void *p, s32 x, s32 y, s32 n, s32 place);
void *func_8005EA38(ShGsOT *ot, void *p, s32 x, s32 y, s32 points);
void *func_8005F0F4(ShGsOT *ot, void *p, s32 x, s32 y);
void *func_8005F234(ShGsOT *ot, void *p, s32 x, s32 y);
void func_8005F7E0(EndLight *light, s32 n);
void *func_8005F894(ShGsOT *ot, void *p, s32 shade, s32 abr);
void *func_8005FCF0(u_long *ot, void *p, s32 what, s32 x, s32 y);

#ifdef NON_MATCHING
static s32 _file_part(u32 *file, s32 n) {
    return (s32)(file + file[n]);
}
#endif

#ifdef NON_MATCHING
/* state: unk8 the scene, unkC[0] pictures of the boards and clothes, unkC[1] to [3]
   the riders, unkC[4], unkC[5] sounds. Returns the next part of the game */
s32 ovl_ending_entry(GameState *state) {
    ShGsOT ot[2];
    static EndRider rider[3]; /* (on the stack in the original) */
    EndPiece *scene;
    u32 *pictures;
    s32 i, j;

    Sound_LoadFromMemory(state->unkC[4], 0x29, state->unkC[5], 0x2A);
    func_8001F378((void *)state->unkC[4]);
    func_8001F378((void *)state->unkC[5]);
    func_8005B158(ot);
    scene = func_8005C7BC((u32 *)state->unk8);
    for (i = 0; i < 3; i++) {
        func_8005CCA8(&rider[i], (u32 *)state->unkC[1 + i]);
    }
    pictures = (u32 *)state->unkC[0];
    s_main_sel_8005D7D0((u32 *)_file_part(pictures, 1 + g_Setup->sel[0].v[2] * 2));
    s_main_sel_8005D7D0((u32 *)_file_part(pictures, 2 + g_Setup->sel[0].v[3] * 2));
    func_8005B644();
    if (g_Setup->unk58 < 3) {
        func_8005B780(ot, scene, rider);
    }
    s_mode_sel_800681B0(2);
    if (g_Setup->unk58 < 3) {
        func_8005CECC(ot);
    }
    /* the competition is over: a new one starts from nothing */
    g_Setup->stage = 0;
    g_Setup->unk54 = 0;
    g_Setup->unk58 = 0;
    for (i = 0; i < 8; i++) {
        RiderRec *r = &g_Setup->rec[i];

        r->unk0 = 0;
        r->unk2[1] = -1;
        for (j = 0; j < (s32)sizeof(r->name); j++) {
            ((char *)r->name)[j] = 0;
        }
        r->unk8E = 0;
        r->unk90 = 0;
        for (j = 0; j < 10; j++) {
            r->unk94[j] = -1;
        }
    }
    func_8001C130(state, 1);
    return 3;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_ending_entry);
#endif

extern char D_80062EB0[];      /* "Hsync = %03d" */
extern char D_80062EC0[];      /* "Max Hsync = %03d" */
extern char D_80062ED4[];      /* "Wait = %02d" */

#ifdef NON_MATCHING
/* The end of a frame. The second pad can show the times (select) and change the
   speed (L2 with up and down) */
void func_8005AEDC(ShGsOT *ot, s32 white) {
    s32 buf = GsGetActiveBuff();
    s32 c = white ? 0xFF : 0;
    s32 t;

    s_main_sel_8005BE14();
    if (D_80064094 != 0) {
        FntFlush(-1);
    }
    DrawSync(0);
    t = VSync(D_80064090);
    GsSwapDispBuff();
    GsSortClear(c, c, c, &ot[buf]);
    func_8002F688(&ot[buf]);
    buf = GsGetActiveBuff();
    GsClearOt(0, 0, &ot[buf]);
    func_8002F750(D_80064088[buf]);
    if (sd_main_sel_8007CDB0 & 0x100) {
        D_80064094 = (D_80064094 + 1) % 2;
    }
    if (sd_main_sel_8007CDB0 & 0x800) {
        D_800640A8 = 0;
    }
    if (sd_main_sel_8007CDA8 & 4) {
        if ((sd_main_sel_8007CDB0 & 0x1000) && ++D_80064090 >= 31) {
            D_80064090 = 30;
        }
        if ((sd_main_sel_8007CDB0 & 0x4000) && --D_80064090 < 0) {
            D_80064090 = 0;
        }
    }
    if (D_800640A8 < t) {
        D_800640A8 = t;
    }
    FntPrint(D_80062EB0, t);
    FntPrint(D_80062EC0, D_800640A8);
    FntPrint(D_80062ED4, D_80064090);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005AEDC);
#endif

#ifdef NON_MATCHING
/* Make the screen, the drawing lists and the lights ready */
void func_8005B158(ShGsOT *ot) {
    static const EndLight light[3] = {
        {{0, 1, -1}, 0x40, 0x40, 0x40, 0},
        {{1, 1, 1}, 0x40, 0x40, 0x40, 0},
        {{-1, 1, 0}, 0x40, 0x40, 0x40, 0},
    };
    s32 i;

    func_80012770(0x140, 0xF0);
    func_8002EE40(0x200);
    GsInitCoordinate2(0, &D_80075198);
    for (i = 0; i < 2; i++) {
        D_80064080[i] = func_8001F1A0(0x4180);
        ot[i].length = 12;
        ot[i].org = D_80064080[i];
        ot[i].offset = 0;
        ot[i].point = 0;
        ot[i].tag = D_80064080[i] + 0xFFF;
    }
    i = GsGetActiveBuff();
    GsClearOt(0, 0, &ot[i]);
    D_80064088[0] = func_8001F1A0(0x1D4C0);
    D_80064088[1] = func_8001F1A0(0x1D4C0);
    func_8002F750(D_80064088[i]);
    D_80064090 = 3;
    D_80064094 = 0;
    GsSetLightMode(0);
    for (i = 0; i < 3; i++) {
        D_800640AC[i] = light[i];
    }
    s_main_sel_80069814((struct S80069814 *)D_800640AC, 4);
    sd_main_sel_8007AE2C = 0;
    sd_main_sel_8007AE34 = 0;
    D_800640A8 = 0;
    sd_main_sel_8007CDAE = 0;
    sd_main_sel_8007CDA6 = 0;
    sd_main_sel_8007CDB0 = 0;
    sd_main_sel_8007CDA8 = 0;
    sd_main_sel_8007CDAA = 0;
    sd_main_sel_8007CDAC = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B158);
#endif

#include "ovl/shared/s_main_sel_8005BE14.c"

#include "ovl/shared/s_main_sel_80069814.c"

#include "ovl/shared/s_main_sel_8005D7D0.c"

#ifdef NON_MATCHING
/* The winner's clothes have three colours below each other in the picture: turn them
   until the chosen one is on top */
void func_8005B644(void) {
    static const s16 x[4] = {0x200, 0x240, 0x180, 0x1C0};
    u_long row[0x30 * 0x20 / 2];
    s32 px = x[g_Setup->sel[0].v[0]];
    RECT r;
    s32 i;

    r.x = px;
    r.w = 0x30;
    r.h = 0x20;
    for (i = 0; i < g_Setup->sel[0].v[2]; i++) {
        r.y = 0xA0;
        StoreImage(&r, row);
        r.y = 0xC0;
        MoveImage(&r, px, 0xA0);
        r.y = 0xE0;
        MoveImage(&r, px, 0xC0);
        r.y = 0xE0;
        LoadImage(&r, row);
    }
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B644);
#endif

extern VECTOR D_80062EEC[3];   /* where the riders stand at first */
extern VECTOR D_80062F1C[3];   /* and on the podium */

#ifdef NON_MATCHING
/* A frame of the scene but for what is written over it. at: the camera; move: which
   riders move */
static void _award_scene(ShGsOT *ot, EndPiece *scene, EndRider *rider, EndView *view, s32 *at, s16 *move,
                         s32 once) {
    ShGsOT *o = &ot[GsGetActiveBuff()];
    s32 i;

    view->vp[0] = at[0];
    view->vp[1] = at[1];
    view->vp[2] = at[2];
    GsSetRefView2L(view);
    func_8005D390(ot, scene);
    for (i = 0; i < 3; i++) {
        D_800640E0[i].r = D_800640E0[i].g = D_800640E0[i].b = 0xA0;
    }
    func_8005F7E0(D_800640E0, 2);
    for (i = 0; i < 3; i++) {
        if (func_8005D63C(o, &rider[i], move[i]) == 2 && once) {
            move[i] = 0;
        }
    }
}

static void _camera(s32 *at, const VECTOR *pos, s32 x, s32 y, s32 z) {
    at[0] = pos->vx + x;
    at[1] = pos->vy + y;
    at[2] = pos->vz + z;
}

static s32 _skip(void) {
    return (sd_main_sel_8007CDAE & 0x800) != 0;
}
#endif

#ifdef NON_MATCHING
/* The award scene; start ends it */
void func_8005B780(ShGsOT *ot, EndPiece *scene, EndRider *rider) {
    const VECTOR *winner = &D_80062F1C[g_Setup->unk58];
    s32 who = g_Setup->sel[0].v[0];
    struct { u32 tag, code[2]; } list_area[2], full_area[2]; /* DR_AREA */
    s16 move[3] = {0, 0, 0};
    EndView view;
    RECT r;
    ShGsOT *o;
    s32 at[3];
    s32 vol = 0, skip = 0, scroll = 0;
    s32 buf, i, t, y;

    /* the list of points is cut off below its title */
    for (i = 0; i < 2; i++) {
        r.x = 0;
        r.y = i == 0 ? 0x148 : 0x48;
        r.w = 0x140;
        r.h = 0x88;
        SetDrawArea(&list_area[i], &r);
        r.y = i == 0 ? 0x100 : 0;
        r.h = 0xF0;
        SetDrawArea(&full_area[i], &r);
    }
    s_comb_80078D80(0x2A, 0x59, 0xB0, 0, 0);
    for (i = 0; i < 3; i++) {
        rider[i].pos.vx = D_80062EEC[i].vx;
        rider[i].pos.vy = D_80062EEC[i].vy;
        rider[i].pos.vz = D_80062EEC[i].vz;
        rider[i].rot.vx = 0;
        rider[i].rot.vy = 0x800;
        rider[i].rot.vz = 0;
    }
    /* look at the winner (all three moved by the height of piece 1, as the original
       does) */
    view.vp[0] = view.vp[1] = view.vp[2] = 0;
    view.vr[0] = scene[1].y + winner->vx;
    view.vr[1] = scene[1].y + winner->vy - 0x190;
    view.vr[2] = scene[1].y + winner->vz;
    view.rz = 0;
    view.super = 0;
    GsSetRefView2(&view);
    Music_SeekTune(0x13);
    CdSync(0, 0);
    _camera(at, winner, -0x1C00, -0x380, -0xC00);
    Sound_PlayEffectOn(0x5CE, 0x100000, 0, 0); /* the crowd */

    /* out of the white, past the podium */
    for (t = 0; !skip; t++) {
        _award_scene(ot, scene, rider, &view, at, move, 0);
        if (t <= 0x40) {
            D_80058ACC = func_8005F894(&ot[GsGetActiveBuff()], D_80058ACC, 0xFF - t * 4, 1);
        }
        func_8005AEDC(ot, 1);
        if (t == 0x37) {
            Music_Play(0x13, 1);
        }
        if (t < 0x40) {
            vol = t * 16 / 30;
            Sound_SetVoiceVolume(0x100000, vol);
        } else if (t < 0x108) {
            at[0] += 0x1C;
            at[2] += 2;
        } else {
            break;
        }
        skip = _skip();
    }

    /* the riders walk to it */
    if (!skip) {
        _camera(at, winner, 0x140, 0x280, -0x500);
    }
    move[0] = move[1] = move[2] = 1;
    for (t = 0; !skip;) {
        _award_scene(ot, scene, rider, &view, at, move, 1);
        func_8005AEDC(ot, 1);
        if (++t == 50) {
            Sound_PlayPhraseOn(0x10000, g_Setup->unk58 + 4);
        }
        if (t >= 61) {
            break;
        }
        vol = vol > 2 ? vol - 2 : 0;
        Sound_SetVoiceVolume(0x100000, vol);
        skip = _skip();
    }

    /* they stand on it, seen from three places */
    if (!skip) {
        _camera(at, winner, -0x800, -0xC0, -0x780);
        for (i = 0; i < 3; i++) {
            rider[i].pos.vx = D_80062F1C[i].vx;
            rider[i].pos.vy = D_80062F1C[i].vy;
            rider[i].pos.vz = D_80062F1C[i].vz;
            move[i] = 1;
        }
        _award_scene(ot, scene, rider, &view, at, move, 0);
        func_8005AEDC(ot, 1);
    }
    move[0] = move[1] = move[2] = 0;
    for (t = 0; !skip;) {
        _award_scene(ot, scene, rider, &view, at, move, 0);
        func_8005AEDC(ot, 1);
        if (t < 5) {
            at[0] += 0xC8;
            at[2] += 0xC8;
        } else if (t < 10) {
            at[0] -= 0xC8;
            at[2] += 0xC8;
            at[1] += 0xC8;
        } else if (t < 15) {
            at[1] += 0x64;
            at[2] += 0x320 - t % 10 * 0x64;
        }
        t++;
        if (t == 5) {
            _camera(at, winner, 0x800, -0x600, -0x780);
        } else if (t == 10) {
            _camera(at, winner, 0, -0x300, -0x1400);
        } else if (t == 15) {
            Sound_PlayPhraseOn(0x10000, who);
        } else if (t == 25) {
            move[0] = move[1] = move[2] = 1;
        } else if (t >= 41) {
            break;
        }
        skip = _skip();
    }

    /* the points of all courses scroll up while the camera leaves */
    if (!skip) {
        Sound_PlayEffectOn(0x5CE, 0x100000, 1, 0x40);
        Sound_PlayPhraseOn(0x10000, who + 7);
    }
    for (t = 0; !skip; t++) {
        buf = GsGetActiveBuff();
        o = &ot[buf];
        if (t >= 861) {
            D_80058ACC = func_8005F894(o, D_80058ACC, (t - 860) * 5, 2);
        }
        D_80058ACC = func_8005D8D4(o, D_80058ACC);
        addPrim(&o->org[3], &full_area[buf]);
        y = scroll / 100 + 0xD0;
        D_80058ACC = func_8005DB70(o, D_80058ACC, 0, y);
        addPrim(&o->org[3], &list_area[buf]);
        if (y >= -0x1C8) {
            scroll -= 0x53;
        }
        _award_scene(ot, scene, rider, &view, at, move, 0);
        func_8005AEDC(ot, 1);
        if (t < 40) {
            at[0] += t - 30;
            at[2] += t - 50;
        } else if (t < 400) {
            at[0] += 0x14;
            at[1] -= 5;
            at[2] -= 10;
        } else if (t < 921) {
            Sound_SetVoiceVolume(0x100000, 0x40 - (t - 400) / 2);
            at[2] -= 4;
            view.vr[1] -= 4 + (t - 400) / 10;
        } else {
            break;
        }
        skip = _skip() || ((sd_main_sel_8007CDA6 & 0x100) && (sd_main_sel_8007CDA6 & 0x800));
    }
    Music_Stop();
    Sound_SetVoiceVolume(0x100000, 0);
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B780);
#endif

#ifdef NON_MATCHING
/* Make the models of the scene ready */
EndPiece *func_8005C7BC(u32 *file) {
    static const s16 attr1[6] = {0x400, 0x200, 0, 0, 0x400, 0x400}; /* of piece 1 */
    u32 *tmd = file + file[1] + 1;
    u32 *head = file + file[2] + 1;
    EndPiece *scene = (EndPiece *)(head + 1);
    EndCoord *coord;
    EndObj *obj[6];
    SVECTOR rot;
    VECTOR pos;
    s32 i, k, n;

    D_80075190 = head[0];
    GsMapModelingData(tmd);
    coord = func_8001F1A0(D_80075190 * sizeof(EndCoord));
    for (k = 0; k < 6; k++) {
        obj[k] = func_8001F1A0(D_80075190 * sizeof(EndObj));
    }
    for (i = 0; i < D_80075190; i++) {
        EndPiece *e = &scene[i];

        GsInitCoordinate2(&D_80075198, &coord[i]);
        for (k = 0; k < 6; k++) {
            n = (s32)e->model[k];
            e->model[k] = NULL;
            if (n != 0) {
                e->model[k] = &obj[k][i];
                GsLinkObject4(tmd + 2, e->model[k], n - 1);
                e->model[k]->coord2 = &coord[i];
                e->model[k]->attribute = i == 1 ? attr1[k] : 0;
            }
        }
        pos.vx = e->x;
        pos.vy = e->y;
        pos.vz = e->z;
        TransMatrix(&coord[i].coord, &pos);
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = 0;
        RotMatrix(&rot, &coord[i].coord);
        coord[i].flg = 0;
    }
    return scene;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C7BC);
#endif

#ifdef NON_MATCHING
/* Make a rider ready. file: its models and four movements */
void func_8005CCA8(EndRider *r, u32 *file) {
    static const s8 dir[3][3] = {{0, 1, 1}, {1, 1, 1}, {-1, 1, 1}};
    u32 *p;
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800640E0[i].w[0] = dir[i][0];
        D_800640E0[i].w[1] = dir[i][1];
        D_800640E0[i].w[2] = dir[i][2];
    }
    r->tmd = file + file[1] + 1;
    GsMapModelingData(r->tmd);
    for (i = 0; i < 4; i++) {
        p = file + file[2 + i] + 1;
        r->len[i] = p[0];
        r->move[i] = p + 1;
        r->first[i] = p[2];
    }
    r->cur = r->move[0];
    GsInitCoordinate2(&D_80075198, &r->coord);
    s_main_sel_80074D10(r->list, r->part, r->bone, r->param, 32);
    s_comb_8009711C(0, r->move[0], r->list, D_800630EC, r->tmd, 0);
    /* the part that hangs on no other one hangs on the rider */
    for (i = 0; i < 31 && (r->part[i].id == -1 || r->part[i].coord2->super != 0); i++) {
    }
    r->part[i].coord2->super = &r->coord;
    r->no = 0;
    r->time = r->first[0];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CCA8);
#endif

extern char *D_80062F70[3];    /* "HARD MODE", "MIRROR MODE", "BOOST MODE" */
extern char D_80062F7C[];      /* "NICE SHREADING!!" */
extern char D_80062F90[];      /* "NOW TAKE IT TO THE NEXT LEVEL" */
extern char D_80062FB0[];      /* "Now saving!" */
extern char D_80062FBC[];      /* "Save Successful!" */

#ifdef NON_MATCHING
static void _prize(ShGsOT *ot, s32 what, char *below) {
    u_long *org = (u_long *)&ot[GsGetActiveBuff()].org[1];

    if (what != 2) {
        D_80058ACC = s_tm_80087A08(org, D_80058ACC, D_80062F7C, 0x3C, 0x60);
        D_80058ACC = s_tm_80087A08(org, D_80058ACC, D_80062F90, 0x3C, 0x70);
        D_80058ACC = s_tm_80087A08(org, D_80058ACC, D_80062F70[what], 0x44, 0x88);
        D_80058ACC = func_8005FCF0(org, D_80058ACC, what, 0xA4, 0x86);
    }
    if (below != NULL) {
        D_80058ACC = s_tm_80087A08(org, D_80058ACC, below, 0x74, 0xD0);
    }
    func_8005AEDC(ot, 0);
}
#endif

#ifdef NON_MATCHING
/* What the place has won: 0 after the hard mode (unk26) the next one (unk3E), 1 the
   hard mode (unk3C) and all courses, 2 nothing new to show, only to save */
void func_8005CECC(ShGsOT *ot) {
    s32 what = 0;
    s32 i;

    if (g_Setup->unk58 == 0) {
        if (g_Setup->unk26 != 0) {
            g_Setup->unk38 |= 0x10;
        } else if (g_Setup->unk3E != 0 && !(g_Setup->unk38 & 0x40)) {
            g_Setup->unk38 |= 0x40;
            what = 3;
        }
    }
    if (g_Setup->unk58 < 3) {
        if (g_Setup->unk26 != 0) {
            if (g_Setup->unk3E == 0) {
                g_Setup->unk3E = 1;
                g_Setup->unk36 = 10;
                what = 0;
            } else {
                what = -1;
            }
        } else if (g_Setup->unk3C == 0) {
            g_Setup->unk3C = 1;
            g_Setup->unk36 = 3;
            g_Setup->unk34 = 10;
            what = 1;
        } else {
            what = what == 3 ? 2 : -1;
        }
    }
    if (what >= 0) {
        for (i = 0; i < 90; i++) {
            _prize(ot, what, i > 60 && D_80047D10 != 0 ? D_80062FB0 : NULL);
        }
        if (D_80047D10 != 0) {
            func_80018808();
            if (D_80047D10 != 0) {
                for (i = 0; i < 45; i++) {
                    _prize(ot, what, D_80062FBC);
                }
            }
        }
    }
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CECC);
#endif

#ifdef NON_MATCHING
/* Draw the scene and the sky, with weak light */
void func_8005D390(ShGsOT *ot, EndPiece *scene) {
    ShGsOT *o = &ot[GsGetActiveBuff()];
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800640E0[i].r = D_800640E0[i].g = D_800640E0[i].b = 0x30;
    }
    func_8005F7E0(D_800640E0, 4);
    for (i = 0; i < D_80075190; i++) {
        func_8005D4C4(o, i, scene);
    }
    s_comb_80078FAC(o, 0x1F800000, 0xC0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D390);
#endif

#ifdef NON_MATCHING
/* Draw piece n; its models go to different depths of the list */
void func_8005D4C4(ShGsOT *ot, s32 n, EndPiece *scene) {
    static const s16 deep[6] = {0x60, 0x60, 0x20, 4, 0x60, 0x20};
    EndPiece *e = &scene[n];
    MATRIX lw, ls;
    s32 k;

    GsGetLws(e->model[0]->coord2, &lw, &ls);
    GsSetLsMatrix(&ls);
    GsSetLightMatrix(&lw);
    for (k = 0; k < 6; k++) {
        if (e->model[k] != NULL) {
            ot->org += deep[k];
            func_80032908(e->model[k], ot, 2, 0x1F800000);
            ot->org -= deep[k];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D4C4);
#endif

#ifdef NON_MATCHING
/* Draw a rider; move: go on with his movement. Returns its number */
s32 func_8005D63C(ShGsOT *ot, EndRider *r, s32 move) {
    MATRIX m, lw;
    s32 i;

    if (move) {
        r->cur = s_comb_8009711C(r->time, r->cur, r->list, D_800630EC, r->tmd, 2);
    }
    m = D_80058E20;
    RotMatrix(&r->rot, &m);
    TransMatrix(&m, &r->pos);
    r->coord.coord = m;
    r->coord.flg = 0;
    for (i = 0; i < 32; i++) {
        r->part[i].coord2->flg = 0;
        if (r->part[i].id != -1 && r->part[i].tmd != NULL) {
            GsGetLws(r->part[i].coord2, &lw, &m);
            GsSetLsMatrix(&m);
            GsSetLightMatrix(&lw);
            func_80032908(&r->part[i], ot, 2, 0x1F800000);
        }
    }
    if (move) {
        r->time++;
        if (r->time == r->first[r->no] + r->len[r->no]) {
            if (++r->no >= 4) {
                r->no = 3;
            }
            r->time = r->first[r->no];
            r->cur = r->move[r->no];
        }
    }
    if (sd_main_sel_8007CDB0 & 0x800) { /* pad 2: start */
        r->no = 1;
        r->time = r->first[1];
        r->cur = r->move[1];
    }
    return r->no;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D63C);
#endif

#ifdef NON_MATCHING
/* A picture: page, palette, corner and size in the page, place from the middle of the
   screen */
typedef struct {
    s16 cx, cy, u, v, x, y, w, h;
} EndPic;

/* Draw it moved by (x, y) in list entry n. in: 1 = its last column and row are not
   repeated */
static void *_end_pic(ShGsOT *ot, void *p, const EndPic *c, s32 x, s32 y, s32 du, s32 in, s32 n) {
    POLY_FT4 *q = p;

    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(0, 0, 0x140, 0x100);
    q->clut = GetClut(c->cx, c->cy);
    q->r0 = q->g0 = q->b0 = 0x80;
    q->u0 = q->u2 = c->u + du;
    q->u1 = q->u3 = c->u + du + c->w - in;
    q->v0 = q->v1 = c->v;
    q->v2 = q->v3 = c->v + c->h - in;
    q->x0 = q->x2 = x + c->x;
    q->x1 = q->x3 = x + c->x + c->w;
    q->y0 = q->y1 = y + c->y;
    q->y2 = q->y3 = y + c->y + c->h;
    addPrim(&ot->org[n], q);
    return q + 1;
}
#endif

#ifdef NON_MATCHING
/* The title over the points */
void *func_8005D8D4(ShGsOT *ot, void *p) {
    static const EndPic t[2] = {
        {0x390, 0x1CC, 0, 0x60, -0x34, -0x68, 0x68, 0x18},
        {0x300, 0x1CC, 0, 0x18, -0x40, -0x40, 0xB0, 0x10},
    };

    p = _end_pic(ot, p, &t[0], 0, 0, 0, 0, 4);
    return _end_pic(ot, p, &t[1], 0, 0, 0, 0, 4);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D8D4);
#endif

#ifdef NON_MATCHING
/* The player's places in all stages, the points, the result; what is on the screen */
void *func_8005DB70(ShGsOT *ot, void *p, s32 x, s32 y) {
    static const s16 points[10] = {0, 9, 7, 5, 4, 3, 2, 1, 0, 0}; /* of places -1 to 8 */
    s16 *place = g_Setup->rec[g_Setup->sel[0].v[0]].unk94;
    s32 sum = 0;
    s32 i;

    for (i = 0; i < 10; i++) {
        sum += points[place[i] + 1];
    }
    for (i = 0; i < g_Setup->unk2A; i++) {
        if (y + i * 0x30 < 0xF1 && y + i * 0x30 >= 0x38) {
            p = func_8005DDA8(ot, p, x, y, i, place[i]);
        }
    }
    p = func_8005EA38(ot, p, x, y, sum);
    if (y + 0x1C8 < 0xF0) {
        p = func_8005F0F4(ot, p, x, y);
    }
    if (y + 0x260 < 0xF0) {
        p = func_8005F234(ot, p, x, y);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005DB70);
#endif

#ifdef NON_MATCHING
/* Stage n: its number (the last one a word), the name of the course, the place */
void *func_8005DDA8(ShGsOT *ot, void *p, s32 x, s32 y, s32 n, s32 place) {
    static const EndPic name[10] = {
        {0x350, 0x1CD, 0, 0xC0, -0x3C, -0x78, 0x58, 0x10},
        {0x3D0, 0x1CC, 0x50, 0x80, -0x3C, -0x48, 0x70, 0x10},
        {0x3F0, 0x1CC, 0x60, 0x90, -0x3C, -0x18, 0x80, 0x10},
        {0x3E0, 0x1CC, 0, 0x90, -0x3C, 0x18, 0x60, 0x10},
        {0x330, 0x1CD, 0x78, 0xB0, -0x3C, 0x48, 0x50, 0x10},
        {0x300, 0x1CD, 0, 0xA0, -0x3C, 0x78, 0x70, 0x10},
        {0x310, 0x1CD, 0x70, 0xA0, -0x3C, 0xA8, 0x68, 0x10},
        {0x360, 0x1CD, 0x58, 0xC0, -0x3C, 0xD8, 0x60, 0x10},
        {0x340, 0x1CD, 0, 0x80, -0x3C, 0x108, 0x50, 0x10},
        {0x320, 0x1CD, 0, 0xB0, -0x3C, 0x138, 0x78, 0x10},
    };
    static const EndPic stage = {0x360, 0x1CC, 0xA0, 0x38, -0x90, -0x78, 0x30, 0x10};
    static const EndPic final = {0x3A0, 0x1CC, 0x70, 0x38, -0x88, -0x78, 0x30, 0x10};
    static const EndPic rank = {0x310, 0x1CC, 0, 0x28, 0x64, -0x78, 0x18, 0x10};
    static const EndPic none = {0x320, 0x1CC, 0xC0, 0x48, 0x54, -0x78, 0x30, 0x10};
    s32 last = g_Setup->unk2A == 9 ? 8 : 9;
    s32 row = y + n * 0x30;
    SPRT *s;
    DR_TPAGE *d;

    p = _end_pic(ot, p, n == last ? &final : &stage, x, row, 0, 0, 3);
    if (n != last) {
        s = p;
        setlen(s, 4);
        setcode(s, 0x64);
        s->r0 = s->g0 = s->b0 = 0x80;
        s->clut = GetClut(0x370, 0x1CC);
        s->u0 = 0xB0 + (n + 1) * 8;
        s->v0 = 0x18;
        s->x0 = x - 0x58;
        s->y0 = row - 0x78;
        s->w = 8;
        s->h = 0x10;
        addPrim(&ot->org[3], s);
        d = (DR_TPAGE *)(s + 1);
        setlen(d, 1);
        d->code[0] = 0xE1000000 | (GetTPage(0, 0, 0x140, 0x100) &
                                   (GetGraphType() == 1 || GetGraphType() == 2 ? 0x27FF : 0x9FF));
        addPrim(&ot->org[3], d);
        p = d + 1;
    }
    p = _end_pic(ot, p, &name[n], x, y, 0, 0, 3);
    if (place != -1) {
        return _end_pic(ot, p, &rank, x, row, place * rank.w, 0, 3);
    }
    return _end_pic(ot, p, &none, x, row, 0, 0, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005DDA8);
#endif

#ifdef NON_MATCHING
/* The sum of the points */
void *func_8005EA38(ShGsOT *ot, void *p, s32 x, s32 y, s32 points) {
    static const EndPic t[2] = {
        {0x330, 0x1CC, 0, 0x38, -0x3C, 0x178, 0x70, 0x10},
        {0x3C0, 0x1CC, 0xC8, 0x60, 0x54, 0x178, 0x18, 0x10},
    };
    static const EndPic digit = {0x3B0, 0x1CC, 0x68, 0x60, 0x3C, 0x178, 8, 0x10};

    p = _end_pic(ot, p, &t[0], x, y, 0, 0, 3);
    p = _end_pic(ot, p, &t[1], x, y, 0, 0, 3);
    if (points / 10 != 0) {
        p = _end_pic(ot, p, &digit, x, y, points / 10 * 8, 0, 3);
    }
    return _end_pic(ot, p, &digit, x + 8, y, points % 10 * 8, 0, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EA38);
#endif

#ifdef NON_MATCHING
void *func_8005F0F4(ShGsOT *ot, void *p, s32 x, s32 y) {
    static const EndPic t = {0x380, 0x1CC, 0, 0x48, -0x60, 0x1C8, 0xC0, 0x18};

    return _end_pic(ot, p, &t, x, y, 0, 0, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F0F4);
#endif

#ifdef NON_MATCHING
/* The final place */
void *func_8005F234(ShGsOT *ot, void *p, s32 x, s32 y) {
    static const EndPic t[4] = {
        {0x340, 0x1CC, 0x68, 0x70, -0x5C, 0x1E8, 0x58, 0x10},
        {0x340, 0x1CC, 0xD0, 0x38, 0x34, 0x1E8, 0x28, 0x10},
        {0x350, 0x1CC, 0, 0, 0xC, 0x1E0, 0x20, 0x18}, /* 1st, 2nd, 3rd ... */
        {0x340, 0x1CC, 0, 0xD0, -0x70, 0x200, 0xE0, 0x20},
    };

    p = _end_pic(ot, p, &t[0], x, y, 0, 1, 3);
    p = _end_pic(ot, p, &t[1], x, y, 0, 1, 3);
    p = _end_pic(ot, p, &t[2], x, y, g_Setup->unk58 * 0x20, 0, 3);
    return _end_pic(ot, p, &t[3], x, y, 0, 0, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F234);
#endif

#ifdef NON_MATCHING
/* Three flat lights and an ambient level of 1/n */
void func_8005F7E0(EndLight *light, s32 n) {
    s32 i;

    for (i = 0; i < 3; i++) {
        GsSetFlatLight(i, &light[i]);
    }
    GsSetAmbient(0x1000 / n, 0x1000 / n, 0x1000 / n);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F7E0);
#endif

#ifdef NON_MATCHING
/* Cover the screen with a grey that is added (abr 1) or taken away (2) */
void *func_8005F894(ShGsOT *ot, void *p, s32 shade, s32 abr) {
    POLY_F4 *q = p;
    DR_TPAGE *d;
    s32 i;

    shade = shade > 0xFF ? 0xFF : shade < 0 ? 0 : shade;
    for (i = 0; i < 2; i++, q++) {
        setlen(q, 5);
        setcode(q, 0x2A);
        q->r0 = q->g0 = q->b0 = shade;
        q->x0 = q->x2 = i * 0xA0 - 0xA0;
        q->x1 = q->x3 = i * 0xA0;
        q->y0 = q->y1 = -0x78;
        q->y2 = q->y3 = 0x78;
        addPrim(&ot->org[2], q);
    }
    d = (DR_TPAGE *)q;
    setlen(d, 1);
    d->code[0] = 0xE1000000 | (GetTPage(0, abr, 0x140, 0xF0) &
                               (GetGraphType() == 1 || GetGraphType() == 2 ? 0x27FF : 0x9FF));
    addPrim(&ot->org[2], d);
    return d + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F894);
#endif

#include "ovl/shared/s_tm_80087A08.c"

#ifdef NON_MATCHING
/* The buttons to hold for the prize: what 0 to 2 */
void *func_8005FCF0(u_long *ot, void *p, s32 what, s32 x, s32 y) {
    static const s16 list[3][3] = {{1, 0, 6}, {3, 0, 6}, {2, 0, 6}};
    static const struct { s16 cx; u8 u, v, w; } cell[9] = {
        {0x350, 0x80, 0x60, 0x10}, {0x310, 0x80, 0x50, 0x20}, {0x320, 0xA0, 0x50, 0x20},
        {0x330, 0xC0, 0x50, 0x20}, {0x340, 0xE0, 0x50, 0x20}, {0x360, 0x90, 0x60, 0x10},
        {0x370, 0xA0, 0x60, 0x10}, {0x380, 0xB0, 0x60, 0x10}, {0x390, 0xC0, 0x60, 0x10},
    };
    SPRT *s = p;
    DR_TPAGE *d;
    s32 i, n;

    for (i = 0; i < 3; i++, s++) {
        n = list[what][i];
        setlen(s, 4);
        setcode(s, 0x64);
        s->r0 = s->g0 = s->b0 = 0x80;
        s->clut = GetClut(cell[n].cx, 0x1CE);
        s->u0 = cell[n].u;
        s->v0 = cell[n].v;
        s->x0 = x - 0xA0;
        s->y0 = y - 0x78;
        s->w = cell[n].w;
        s->h = 0x10;
        addPrim(ot, s);
        x += cell[n].w + 8;
    }
    d = (DR_TPAGE *)s;
    setlen(d, 1);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        d->code[0] = 0xE1001000 | (GetTPage(0, 0, 0x1C0, 0x100) & 0x27FF);
    } else {
        d->code[0] = 0xE1000400 | (GetTPage(0, 0, 0x1C0, 0x100) & 0x9FF);
    }
    addPrim(ot, d);
    return d + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FCF0);
#endif

#include "ovl/shared/s_comb_80078D80.c"

#include "ovl/shared/s_comb_80078FAC.c"

#include "ovl/shared/s_comb_80079B90.c"

#include "ovl/shared/s_main_sel_80074AE0.c"

#include "ovl/shared/s_main_sel_80074B38.c"

#include "ovl/shared/s_main_sel_80074C28.c"

#include "ovl/shared/s_main_sel_80074CC8.c"

#include "ovl/shared/s_main_sel_80074D10.c"

#include "ovl/shared/s_comb_80097074.c"

#include "ovl/shared/s_comb_8009711C.c"

#include "ovl/shared/s_comb_800971C0.c"

#include "ovl/shared/s_mode_sel_800681B0.c"

extern s16 g_CdVolume; /* CD volume */
#include "ovl/shared/Movie_Play.c"

#include "ovl/shared/s_mode_sel_800685A8.c"

#include "ovl/shared/s_mode_sel_8006864C.c"

#include "ovl/shared/s_mode_sel_80068708.c"

#include "ovl/shared/s_mode_sel_80068788.c"

#include "ovl/shared/s_mode_sel_800688FC.c"

#include "ovl/shared/s_mode_sel_8006898C.c"

#include "ovl/shared/s_mode_sel_80068AB4.c"

#include "ovl/shared/s_mode_sel_8006EFA4.c"

#include "ovl/shared/s_mode_sel_8006EFDC.c"

#include "ovl/shared/s_mode_sel_8006F068.c"

#include "ovl/shared/s_mode_sel_8006F104.c"

#include "ovl/shared/s_mode_sel_8006F110.c"

#include "ovl/shared/s_mode_sel_8006F18C.c"

#include "ovl/shared/s_mode_sel_8006F1AC.c"

#include "ovl/shared/s_mode_sel_8006F1E8.c"

#include "ovl/shared/s_mode_sel_8006F224.c"

#include "ovl/shared/s_mode_sel_8006F248.c"

#include "ovl/shared/s_mode_sel_8006F26C.c"

#include "ovl/shared/s_mode_sel_8006F368.c"

#include "ovl/shared/s_mode_sel_8006F3FC.c"

#include "ovl/shared/s_mode_sel_8006F48C.c"

#include "ovl/shared/s_mode_sel_8006F524.c"

#include "ovl/shared/s_mode_sel_8006F5BC.c"

#include "ovl/shared/s_mode_sel_8006F5D4.c"

INCLUDE_ASM("asm/ovl/ending/nonmatchings/ending", s_mode_sel_8006F704);

INCLUDE_ASM("asm/ovl/ending/nonmatchings/ending", s_mode_sel_8006F738);

#include "ovl/shared/s_mode_sel_8006FA98.c"

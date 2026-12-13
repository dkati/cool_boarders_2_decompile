/* for: bp comb free hp omt sbc1 tm */
#if defined(OVL_COMB) || defined(OVL_FREE)
#define RS_CAMS sd_comb_8009FFB8
#define RS_RECS 4
#define RS_FFB0 0
#define RS_SIZE sd_comb_8009FF88
extern void *sd_comb_800A4A0C[1][2];
extern void *sd_comb_8009FFB8[RIDERS];
#define RS_BUFS sd_comb_800A4A0C
extern s16 D_80010CE4[];
extern void s_comb_80064AC0(u8 *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5);
extern void s_comb_8005FC84(u8 *r, u8 *rec, s32 reset, s32 from);
#else
#define RS_CAMS sd_bp_8009D670
#define RS_RECS 1
#ifdef OVL_HP
#define RS_FFB0 0
#else
#define RS_FFB0 -1
#endif
#define RS_SIZE sd_bp_8009D658
#define RS_BUFS sd_bp_8009E928
extern void *sd_bp_8009E928[1][2];
extern void *sd_bp_8009D670[1];
extern void s_bp_80063A58(u8 *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5);
extern void s_bp_8005F158(u8 *r, u8 *rec, s32 reset, s32 from);
#endif
#ifdef OVL_COMB
extern void s_comb_8006457C();
extern s32 g_LinkState;
extern s32 sd_comb_8009FF98, sd_comb_8009FFA0, sd_comb_8009FFA4;
#else
extern void s_bp_80063510();
#endif
#ifdef OVL_SBC1
extern S8005FBB0 *sd_sbc1_80090BFC;
extern s16 D_8008A680[]; /* the other riders' boards */
#define RS_LAP4 D_8008F9A8
#else
extern s32 RS_SIZE[];    /* model scale per rider */
#define RS_LAP4 sd_comb_800A4A8C
#endif
#if defined(OVL_COMB) || defined(OVL_BP)
extern s32 sd_comb_8009FF9C;
#endif
extern u8 sd_comb_8009FFC4[];   /* records of 0x1288 bytes */
extern u8 *sd_comb_800A5B10[3]; /* the riders */
extern s32 RS_LAP4;             /* the last of 5 lap times */
extern s16 sd_comb_80099ED8[];  /* 10 lines of 3 per course */
extern s32 sd_comb_800A4A38;
extern u8 sd_comb_800980EC[], sd_comb_800980F8[], sd_bp_800958F4[], sd_bp_800958FC[];
extern s32 sd_bp_8009D664;
extern s32 sd_comb_8009FFB0;
extern s32 sd_comb_80099ED0;
extern s32 sd_comb_80099ED4;
extern s16 *sd_comb_800A4A34;    /* the announcer's lines of this course */
extern u8 sd_comb_800A5D90;
extern ShTile sd_comb_800A4A40;  /* the two halves of fading the screen */
extern ShTile sd_comb_800A4A50;
extern ShPrim3 sd_comb_800A4A60;
extern ShPrim3 sd_comb_800A4A6C;
extern u8 sd_comb_800A5D58;
extern u8 *sd_comb_800A5EE0[6];
extern s16 sd_omt_8009AC60;      /* half pipe or not */
extern s32 sd_omt_8009ACA8;      /* draw the snow particles */
extern s32 sd_comb_800A5D64;     /* how many triangles ahead are drawn */
extern u8 sd_comb_8009FF78[], sd_comb_8009FF80[]; /* screen scales near / far */
extern void *sd_comb_8009FFC0;   /* the camera in use */
extern s32 D_80058E10, D_80058E18; /* screen size */
extern u16 GetTPage(int tp, int abr, int x, int y);
extern u32 s_comb_8005B968(u32 n, s32 mode);
extern void s_comb_8005BA08(s32 arg0);
extern void s_comb_8005BBD8(s32 split);
extern void s_comb_8006406C();
/* a black tile over the whole screen, half see-through */
#define FADE(p)                    \
    ((u8 *)&(p)->tag)[3] = 3;      \
    (p)->code = 0x62;              \
    (p)->r = (p)->g = (p)->b = 0;  \
    (p)->x = -D_80058E10 / 2;      \
    (p)->y = -D_80058E18 / 2;      \
    (p)->w = D_80058E10;           \
    (p)->h = D_80058E18;

#ifdef NON_MATCHING
/* Set up a race on course `mode`: drawing tables, the records the riders
   are drawn from (rec), their cameras, the announcer's lines, the fade and
   the sizes. back: rider 1 faces backwards; play: 1 = not a demo. */
void s_comb_8005AF30(s32 mode, s32 back, s16 halfpipe, s32 snow, s32 play) {
    s32 i;
    s16 *talk;
#if defined(OVL_SBC1)
    s32 me = sd_comb_800A5D5C->unk0;
#endif

    sd_bp_8009D664 = 0;
    s_comb_8005B968(0, 0);
    sd_comb_8009FFB0 = RS_FFB0;
    s_comb_8005BA08(2);
    sd_comb_80099ED4 = 0;
    s_comb_8006406C(&sd_comb_800A49E4[0][0], RS_BUFS[0][0], 0xB);
    s_comb_8006406C(&sd_comb_800A49E4[0][1], RS_BUFS[0][1], 0xB);
    s_comb_8005BBD8(0);
#ifdef OVL_SBC1
    for (i = 0; i < 8; i++) {
        sd_sbc1_80090BFC->e[i].unk0 = i == me ? sd_comb_800A5D5C->unk2 : D_8008A680[i];
    }
#endif
    for (i = 0; i < RS_RECS; i++) {
        s16 *pl = (s16 *)sd_comb_800A5D5C + (i != 0 && i != 2 ? 5 : 0);
        u8 *rec = sd_comb_8009FFC4 + i * 0x1288;

#ifdef OVL_COMB
        s_comb_8006457C(rec, i, i >= 2 ? ~pl[0] : pl[0], pl[1], -1, rec + 0x80, rec + 0x380, rec + 0xD80);
#elif defined(OVL_TM)
        s_bp_80063510(rec, i, i != 0 ? ~pl[0] : pl[0], pl[1], 0xB4, rec + 0x80, rec + 0x380, rec + 0xD80);
#else
        s_bp_80063510(rec, i, i != 0 ? ~pl[0] : pl[0], pl[1], -1, rec + 0x80, rec + 0x380, rec + 0xD80);
#endif
        if (i == 0) {
            rec[0x5B] = 0x80;
        }
    }
    sd_comb_8009FFC0 = RS_CAMS[0];
    for (i = 0; i < RIDERS; i++) {
        u8 *rec = sd_comb_8009FFC4 + i * 0x1288;
#if defined(OVL_COMB)
        s32 side = g_LinkState == 2;
        s32 b = back;

        if (i != 0) {
            side = !side;
        }
        if (i == 1) {
            b = -(D_80010CE4[((s16 *)sd_comb_800A5D5C)[5]] != 0);
        }
        s_comb_80064AC0(sd_comb_800A5B10[i], RS_CAMS[i], b, 6, side ? 1 : -1, play);
        s_comb_8005FC84(sd_comb_800A5B10[i], rec, 0, 0);
#elif defined(OVL_FREE)
        s32 b = back;

        if (i == 1) {
            b = -(D_80010CE4[((s16 *)sd_comb_800A5D5C)[*(s32 *)(sd_comb_800A5B10[1] + 0xCC8) == 1 ? 5 : 0]] != 0);
        }
        s_comb_80064AC0(sd_comb_800A5B10[i], RS_CAMS[i], b, 6, 1, play);
        s_comb_8005FC84(sd_comb_800A5B10[i], rec, 0, 0);
#else
        s_bp_80063A58(sd_comb_800A5B10[i], RS_CAMS[i], back, REC_TRACKS, 0, play);
        s_bp_8005F158(sd_comb_800A5B10[i], rec, 0, 0);
#endif
    }
#ifdef OVL_FREE
    /* rider 2 is drawn from record 3, or from record 2 with rider 1's
       tables of 101 words copied */
    if (*(s32 *)(sd_comb_800A5B10[1] + 0xCC8) == 1) {
        s_comb_8005FC84(sd_comb_800A5B10[1], sd_comb_8009FFC4 + 3 * 0x1288, 0, 0);
    } else {
        s32 *from, *to;

        s_comb_8005FC84(sd_comb_800A5B10[1], sd_comb_8009FFC4 + 2 * 0x1288, 0, 0);
        from = (s32 *)(sd_comb_800A5B10[0] + 0x200);
        to = (s32 *)(sd_comb_800A5B10[1] + 0x200);
        to[0x65] = from[0x65];
        for (i = 0; i < 0x65; i++) {
            to[0x66 + i] = from[0x66 + i];
            to[0xCB + i] = from[0xCB + i];
            to[i] = from[i];
        }
    }
#endif
    talk = sd_comb_80099ED8 + mode * 0x1E;
    sd_comb_800A4A34 = talk;
    for (i = 0; i < 10; i++) {
        talk[i * 3 + 2] = ~talk[i * 3] >> 31;
    }
    sd_comb_800A4A38 = -1;
    sd_comb_800A5D90 = 0;
    FADE(&sd_comb_800A4A40)
    SetDrawMode((DR_MODE *)&sd_comb_800A4A60, 0, 0, GetTPage(0, 1, 0, 0), 0);
    sd_comb_800A5D58 = 0;
    FADE(&sd_comb_800A4A50)
    SetDrawMode((DR_MODE *)&sd_comb_800A4A6C, 0, 0, GetTPage(0, 2, 0, 0), 0);
    for (i = 5; i >= 0; i--) {
        sd_comb_800A5EE0[i] = NULL;
    }
#ifdef OVL_TM
    sd_comb_800A5EE0[2] = sd_comb_800980F8;
    sd_comb_800A5EE0[5] = sd_bp_800958F4;
    sd_comb_800A5EE0[3] = sd_bp_800958FC;
#else
    sd_comb_800A5EE0[2] = sd_comb_800980EC;
#ifdef OVL_COMB
    sd_comb_800A5EE0[3] = sd_comb_800980F8;
#else
    sd_comb_800A5EE0[5] = sd_comb_800980F8;
#endif
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_BP)
    sd_comb_800A5EE0[3] = sd_bp_800958F4;
    sd_comb_800A5EE0[4] = sd_bp_800958FC;
#endif
#endif
    sd_omt_8009AC60 = halfpipe;
    sd_omt_8009ACA8 = snow;
#if defined(OVL_HP) || defined(OVL_OMT)
    sd_comb_800A5D64 = 0x12;
#elif defined(OVL_TM)
    sd_comb_800A5D64 = 8;
#else
    sd_comb_800A5D64 = mode == 2 ? 6 : mode == 8 ? 0xA : 0xC;
#endif
    for (i = 0; i < 3; i++) {
        ((s16 *)sd_comb_8009FF78)[i] = 0x1000;
        ((s16 *)sd_comb_8009FF80)[i] = 0x1000 >> sd_comb_80099ED0;
    }
#ifndef OVL_SBC1
    for (i = 0; i < RIDERS; i++) {
        RS_SIZE[i] = (*(u8 **)(sd_comb_800A5B10[i] + RO(0x4920)))[3] == 5 ? 0xC00 : 0x1000;
    }
#endif
    for (i = 4; i >= 0; i--) {
        (&RS_LAP4)[i - 4] = 0;
    }
#if defined(OVL_COMB)
    sd_comb_8009FFA4 = 0;
    switch (sd_comb_800A5D5C->unk1C) {
    case 0:
        sd_comb_8009FF98 = 2;
        break;
    case 1:
        sd_comb_8009FF98 = 1;
        break;
    case 2:
        sd_comb_8009FF98 = 3;
        break;
    default:
        sd_comb_8009FF98 = 4;
        break;
    }
    sd_comb_8009FFA0 = 0;
    sd_comb_8009FF9C = ((s16 *)sd_comb_800A5D5C)[0xF] != 0;
#elif defined(OVL_BP)
    sd_comb_8009FF9C = 0;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005AF30);
#endif
#undef FADE
#undef RS_CAMS
#undef RS_RECS
#undef RS_FFB0
#undef RS_SIZE
#undef RS_BUFS
#undef RS_LAP4

/* for: comb free sbc2 vs */
#ifdef OVL_SBC2
#define KIND_TABLE sd_bp_80097AB8
#define HIT_LIST sd_bp_8009E9D8
#define HIT_COORD sd_bp_8009E9E8
#define RIDER_FEET s_bp_8006391C
#else
#define KIND_TABLE sd_comb_8009A410
#define HIT_LIST sd_comb_800A4AC0
#define HIT_COORD sd_comb_800A4AD0
#define RIDER_FEET s_comb_80064984
#endif
extern u8 KIND_TABLE[];
extern u32 HIT_LIST[];
extern u8 HIT_COORD[];
extern u16 sd_comb_8009FF6E, sd_comb_8009FF70, sd_comb_8009FF72, sd_comb_8009FF74; /* the d-pad keys */
extern s32 sd_comb_800A5D20;
extern s32 sd_comb_800A5D30;
extern s32 sd_comb_800A5EF8;
extern s16 s_comb_80065BA8();
extern s32 s_comb_80069ACC();
extern void s_comb_80060940();
extern void RIDER_FEET();
typedef struct { u8 b[0x58]; } S80063A58_B;

#ifdef NON_MATCHING
/* Set up a rider (comb layout: fields from 0x7FC are 8 bytes higher than bp's) at the start of a run: coordinate systems,
   the 3 body parts, the start angle and height for the course
   (side: 0 normal, -1 / other: the two neighbour slots), the camera rig
   `cam`, the trick and button tables, and every state field. back != 0
   starts the run riding fakie; b5 is kept at 0x4910. */
void s_comb_80064AC0(u8 *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5) {
    s32 ang[16][3];
    s32 hgt[16][3];
    s32 i, k, a;
    u8 *p;

    GsInitCoordinate2(NULL, r + 0x188);
    GsInitCoordinate2(r + 0x188, r + RO(0xC60));
    *(s32 *)(r + RO(0xC7C)) = -0x78;
    *(s32 *)(r + 0x138) = 0x800;
    *(s16 *)(r + 0x144) = -1;
    *(s32 *)(r + RO(0xC60)) = 0;
    *(s32 *)(r + 0x130) = 0;
    *(s32 *)(r + 0x134) = 0;
    *(s32 *)(r + 0x13C) = 0;
    *(s16 *)(r + 0x146) = 2;
    *(s32 *)(r + 0x17C) = 0;
    *(s32 *)(r + 0x148) = 0;
    *(s32 *)(r + 0x184) = 0;
    *(s32 *)(r + 0x180) = 0;
    for (i = 0, p = r; i < 3; i++, p += 0x58) {
        *(s32 *)(p + 0x28) = 0;
        *(s32 *)(p + 0x2C) = 0;
        *(s32 *)(p + 0x30) = 0x800;
        *(s32 *)(p + 0x34) = 0;
        *(s16 *)(p + 0x3C) = -1;
        *(s16 *)(p + 0x3E) = 2;
        *(s32 *)(p + 0x74) = 0;
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x7C) = 0;
        *(s32 *)(p + 0x78) = 0;
    }
    *(S80064418_T *)ang = sd_comb_80098374; /* start angle per course: [side] */
    *(S80064418_T *)hgt = sd_comb_80098434; /* start height */
    k = side != 0 ? (side != -1) * 2 : 1;
    a = ang[sd_comb_800A5D5C->unk14][k];
    if (sd_comb_8009A4FC == -1) {
        a = -a;
    }
    s_comb_80069ACC(r, 1, (s16)a, 0, (s16)hgt[sd_comb_800A5D5C->unk14][k]);
    *(S80063A58_B *)(r + 0x80) = *(S80063A58_B *)(r + 0x28);
    *(s32 *)(r + 0x1A0) = 0;
    *(s32 *)(r + 0x1A4) = 0;
    *(s32 *)(r + 0x1A8) = 0;
    *(s32 *)(r + 0x188) = 0;
    *(u8 **)(r + 0x6D8) = cam;
    sd_comb_800A5EF8 = 0;
    GsInitCoordinate2(NULL, cam + 0x34);
    s_comb_80060940(r, 0);
    GsSetRefView2(cam + 0xC);
    s_comb_800607B4((struct S800607B4 *)cam, 0, 0, 0, 0, 0);
    *(s16 *)(cam + 0x6) = 0;
    *(s16 *)(cam + 0x8) = -1;
    *(s16 *)(cam + 0x2) = *(s16 *)cam;
    *(s16 *)(cam + 0x4) = *(s16 *)cam;
    *(s32 *)(cam + 0x1A8) = 0;
    *(s32 *)(cam + 0x1AC) = 0;
    *(s32 *)(cam + 0x1B0) = 0;
    *(s32 *)(cam + 0x1A4) = *(s32 *)(r + 0x3C);
    *(s16 *)(r + 0x72C) = 0;
    *(s16 *)(r + 0x72E) = 0;
    *(s16 *)(r + 0x732) = sd_comb_800A5D30;
    *(s32 *)(r + 0x6DC) = 0;
    *(s32 *)(r + 0x720) = 0;
    *(s32 *)(r + 0x724) = 0;
    *(s16 *)(r + 0x730) = sd_comb_800A5D20;
    *(s16 *)(r + 0x72E) = s_comb_80065BA8(r + 0x6DC, *(s16 *)(r + 0x72C));
    *(u8 *)(r + 0x7AC) = 0;
    *(s16 *)(r + 0x7B6) = 0;
    *(s32 *)(r + 0x7B0) = -1;
    *(s16 *)(r + 0x7B8) = 0x400;
    *(s16 *)(r + 0x7B4) = -0x400;
    *(s16 *)(r + 0x7BA) = 0x400;
    *(s16 *)(r + 0x7BC) = 0x400;
    *(s16 *)(r + 0x7BE) = 0;
    *(s16 *)(r + 0x7C0) = 0;
    *(s16 *)(r + 0x7C2) = 0;
    *(s16 *)(r + 0x7C4) = 0;
    *(s16 *)(r + 0x7C6) = 0;
    *(s32 *)(r + 0x7C8) = -1;
    *(s32 *)(r + 0x7CC) = -1;
    *(s32 *)(r + 0x7D0) = 0;
    *(s32 *)(r + 0x7D4) = -1;
    *(s32 *)(r + 0x7D8) = -1;
    *(s32 *)(r + 0x7E0) = -1;
    *(s32 *)(r + 0x7E4) = -1;
    *(s32 *)(r + 0x7E8) = 0;
    *(s32 *)(r + 0x7EC) = -1;
    *(s32 *)(r + 0x7F0) = -1;
    *(s32 *)(r + 0x7F4) = -1;
    *(s32 *)(r + 0x7F8) = 0;
    for (i = 0, p = r; i < RIDERS - 1; i++, p += 8) {
        *(s32 *)(p + 0x7FC) = -1;
        *(s16 *)(p + 0x800) = 0x1E;
        *(s16 *)(p + 0x802) = 0;
    }
    *(s32 *)(r + RO(0x808)) = -1;
    *(s32 *)(r + RO(0x814)) = -1;
    *(s32 *)(r + RO(0x804)) = 0;
    *(s32 *)(r + RO(0x80C)) = 0;
    *(s32 *)(r + RO(0x810)) = 0;
    *(s32 *)(r + RO(0x818)) = 0;
    *(s32 *)(r + RO(0x81C)) = 0;
    *(s32 *)(r + RO(0x820)) = 0;
    *(void **)(r + RO(0x824)) = HIT_LIST;
    GsInitCoordinate2(NULL, HIT_COORD);
    *(s16 *)(r + RO(0x840)) = 0;
    for (i = 11; i >= 0; i--) {
        *(s16 *)(r + RO(0x828) + i * 2) = -1;
    }
    *(s16 *)(r + RO(0x84C)) = 0;
    for (i = 4; i >= 0; i--) {
        *(s16 *)(r + RO(0x842) + i * 2) = -1;
    }
    *(u8 *)(r + RO(0x858)) = 0;
    *(u8 *)(r + RO(0x859)) = 0;
    *(u8 *)(r + RO(0x857)) = 0;
    *(u8 *)(r + RO(0x85A)) = 0;
    *(u8 *)(r + RO(0x856)) = 0;
    *(u8 *)(r + RO(0x85B)) = 0;
    *(u8 *)(r + RO(0x85C)) = 0;
    *(s16 *)(r + RO(0x85E)) = 0;
    *(s16 *)(r + RO(0x860)) = 0;
    *(s16 *)(r + RO(0x862)) = 0;
    *(s16 *)(r + RO(0x864)) = 0;
    *(s32 *)(r + RO(0x868)) = 0;
    *(s32 *)(r + RO(0x86C)) = 0;
    *(s16 *)(r + RO(0x870)) = -1;
    *(s16 *)(r + RO(0x872)) = -1;
    *(s16 *)(r + RO(0x874)) = 0;
    *(s16 *)(r + RO(0x876)) = 0;
    *(s16 *)(r + RO(0x884)) = 0;
    *(s16 *)(r + RO(0x878)) = 0;
    *(s16 *)(r + RO(0x87A)) = -1;
    *(s32 *)(r + RO(0x87C)) = 0;
    *(s32 *)(r + RO(0x880)) = 0;
    *(u8 *)(r + RO(0x855)) = 0;
    *(s16 *)(r + RO(0x888)) = a3;
    *(s16 *)(r + RO(0x88A)) = 0;
    *(s32 *)(r + RO(0x88C)) = 0;
    for (i = 0, p = r; i < 13; i++, p += 0x48) {
        *(u8 *)(p + RO(0x890)) = 0;
        *(u8 *)(p + RO(0x892)) = 0;
        *(s16 *)(p + RO(0x894)) = 0;
    }
    *(u8 *)(r + RO(0x891)) = 0xF;
    *(u8 *)(r + RO(0x893)) = 1;
    *(u8 *)(r + RO(0x8D9)) = 0xF;
    *(u8 *)(r + RO(0x8DB)) = 2;
    *(u8 *)(r + RO(0x921)) = 0xF;
    *(u8 *)(r + RO(0x923)) = 2;
    *(u8 *)(r + RO(0x969)) = 0xF;
    *(u8 *)(r + RO(0x96B)) = 2;
    *(u8 *)(r + RO(0x9B1)) = 0xF;
    *(u8 *)(r + RO(0x9B3)) = 2;
    *(s16 *)(r + RO(0x896)) = 0x17;
    *(s16 *)(r + RO(0x8DE)) = 0x18;
    *(s16 *)(r + RO(0x926)) = 0x19;
    *(s16 *)(r + RO(0x96E)) = 0x1A;
    *(s16 *)(r + RO(0x9B6)) = 0x1C;
    *(s32 *)(r + RO(0x898)) = sd_comb_8009FF72;
    *(s32 *)(r + RO(0x8E0)) = sd_comb_8009FF72;
    *(s32 *)(r + RO(0x8E4)) = sd_comb_8009FF74;
    *(s32 *)(r + RO(0x928)) = sd_comb_8009FF58[0];
    *(s32 *)(r + RO(0x92C)) = sd_comb_8009FF6E;
    *(s32 *)(r + RO(0x970)) = sd_comb_8009FF58[0];
    *(s32 *)(r + RO(0x974)) = sd_comb_8009FF70;
    *(s32 *)(r + RO(0x9B8)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0x9BC)) = sd_comb_8009FF6E;
    *(u8 *)(r + RO(0x9F9)) = 0xF;
    *(u8 *)(r + RO(0x9FB)) = 2;
    *(u8 *)(r + RO(0xA41)) = 0xF;
    *(u8 *)(r + RO(0xA43)) = 2;
    *(u8 *)(r + RO(0xA89)) = 0xF;
    *(u8 *)(r + RO(0xA8B)) = 3;
    *(u8 *)(r + RO(0xAD1)) = 0xF;
    *(u8 *)(r + RO(0xAD3)) = 3;
    *(s16 *)(r + RO(0x9FE)) = 0x1D;
    *(s16 *)(r + RO(0xA46)) = 0x1B;
    *(s16 *)(r + RO(0xA8E)) = 0x1E;
    *(s16 *)(r + RO(0xAD6)) = 0x1F;
    *(u8 *)(r + RO(0xB19)) = 0xF;
    *(u8 *)(r + RO(0xB1B)) = 3;
    *(s32 *)(r + RO(0xA00)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0xA04)) = sd_comb_8009FF70;
    *(s32 *)(r + RO(0xA48)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0xA4C)) = sd_comb_8009FF74;
    *(s32 *)(r + RO(0xA90)) = sd_comb_8009FF58[0];
    *(s32 *)(r + RO(0xA94)) = sd_comb_8009FF6E;
    *(s32 *)(r + RO(0xA98)) = sd_comb_8009FF74;
    *(s32 *)(r + RO(0xAD8)) = sd_comb_8009FF58[0];
    *(s32 *)(r + RO(0xADC)) = sd_comb_8009FF70;
    *(s32 *)(r + RO(0xAE0)) = sd_comb_8009FF74;
    *(s16 *)(r + RO(0xB1E)) = 0x20;
    *(u8 *)(r + RO(0xB61)) = 0xF;
    *(u8 *)(r + RO(0xB63)) = 3;
    *(u8 *)(r + RO(0xBA9)) = 0xF;
    *(u8 *)(r + RO(0xBAB)) = 3;
    *(u8 *)(r + RO(0xBF1)) = 0xF;
    *(u8 *)(r + RO(0xBF3)) = 3;
    *(s16 *)(r + RO(0xB66)) = 0x21;
    *(s16 *)(r + RO(0xBAE)) = 0x22;
    *(s16 *)(r + RO(0xBF6)) = 0x23;
    *(void **)(r + RO(0xC38)) = KIND_TABLE;
    *(s16 *)(r + RO(0xC3C)) = 0;
    *(s32 *)(r + RO(0xB20)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0xB24)) = sd_comb_8009FF6E;
    *(s32 *)(r + RO(0xB28)) = sd_comb_8009FF72;
    *(s32 *)(r + RO(0xB68)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0xB6C)) = sd_comb_8009FF6E;
    *(s32 *)(r + RO(0xB70)) = sd_comb_8009FF74;
    *(s32 *)(r + RO(0xBB0)) = sd_comb_8009FF58[0];
    *(s32 *)(r + RO(0xBB4)) = sd_comb_8009FF58[0];
    *(s32 *)(r + RO(0xBB8)) = sd_comb_8009FF6E;
    *(s32 *)(r + RO(0xBF8)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0xBFC)) = sd_comb_8009FF58[1];
    *(s32 *)(r + RO(0xC00)) = sd_comb_8009FF70;
    *(s16 *)(r + RO(0xC3E)) = 0;
    *(s16 *)(r + RO(0xC40)) = -1;
    *(s16 *)(r + RO(0xC42)) = 0;
    *(s16 *)(r + RO(0xC44)) = 0;
    *(s16 *)(r + RO(0xC46)) = 0;
    *(s16 *)(r + RO(0xC48)) = 0;
    *(s16 *)(r + RO(0xC4A)) = 0;
    *(s16 *)(r + RO(0xC4C)) = 0;
    *(s16 *)(r + RO(0xC4E)) = 0;
    *(s16 *)(r + RO(0xC50)) = 0;
    *(s16 *)(r + RO(0xC52)) = -1;
    *(s32 *)(r + RO(0xC5C)) = 0;
    if (back != 0) {
        *(s16 *)(r + RO(0xC54)) = 0x2A;
    } else {
        *(s16 *)(r + RO(0xC54)) = 0;
    }
    *(s16 *)(r + RO(0x491C)) = 1;
    *(s32 *)(r + RO(0x48B8)) = 0;
    *(s32 *)(r + RO(0x48BC)) = 0;
    *(s16 *)(r + RO(0x48C0)) = 0;
    *(s32 *)(r + RO(0x48C4)) = 0;
    *(s32 *)(r + RO(0x48C8)) = 0;
    *(s32 *)(r + RO(0x48CC)) = 0;
    *(s32 *)(r + RO(0x48D4)) = 0;
    *(s16 *)(r + RO(0x4918)) = b5;
    *(s16 *)(r + RO(0x491A)) = 0;
    *(u8 **)(r + RO(0x850)) = r + RO(0xCD8);
    *(u8 *)(r + RO(0x491E)) = 0;
    *(u8 *)(r + RO(0x491F)) = 0;
    *(s16 *)(r + RO(0xCB6)) = 0;
    *(s16 *)(r + RO(0xCB8)) = 0;
    *(s32 *)(r + RO(0x4920)) = 0;
    *(s32 *)(r + RO(0xC58)) = *(s16 *)(r + RO(0xC54));
    RIDER_FEET(r, back); /* the original also passes two unused values */

}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80064AC0);
#endif
#undef KIND_TABLE
#undef HIT_LIST
#undef HIT_COORD
#undef RIDER_FEET

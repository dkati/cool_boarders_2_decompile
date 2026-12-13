/* for: comb free sbc2 vs */
#ifdef OVL_SBC2
#define SKILLS g_RiderSkills2
#define ARROW_OBJECT g_ArrowObject2
#define ARROW_PLACE g_ArrowPlace2
#define CLEAR_STATE Rider_ClearState2
#else
#define SKILLS g_RiderSkills
#define ARROW_OBJECT g_ArrowObject
#define ARROW_PLACE g_ArrowPlace
#define CLEAR_STATE Rider_ClearState
#endif
extern u8 SKILLS[];
extern u32 ARROW_OBJECT[];
extern u8 ARROW_PLACE[];
extern u16 g_ButtonR1, g_ButtonR2, g_ButtonL1, g_ButtonL2; /* the four shoulder buttons */
extern s32 g_StartZone;
extern s32 g_StartZone2;
extern s32 sd_comb_800A5EF8;
extern s16 Board_SetSpeeds();
extern s32 Rider_PutOnGround();
extern void Camera_SetView();
extern void CLEAR_STATE();
typedef struct { u8 b[0x58]; } S80063A58_B;

#ifdef NON_MATCHING
/* Set up a rider at the start of a run: coordinate systems,
   the 3 body parts, the start place (x and z) for the course
   (side: 0 normal, -1 / other: the two neighbour slots), the camera rig
   `cam`, the trick and button tables, and every state field. back != 0
   starts the run riding fakie; b5 is kept at RIDER_COUNT_FALLS. */
void Rider_Init(u8 *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5) {
    s32 ang[16][3];
    s32 hgt[16][3];
    s32 i, k, a;
    u8 *p;

    GsInitCoordinate2(NULL, r + RIDER_COORD);
    GsInitCoordinate2(r + RIDER_COORD, r + RIDER_BOARD_COORD);
    *(s32 *)(r + RO(0xC7C)) = -0x78;
    *(s32 *)(r + 0x138) = 0x800;
    *(s16 *)(r + 0x144) = -1;
    *(s32 *)(r + RIDER_BOARD_COORD) = 0;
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
    *(S80064418_T *)ang = g_StartX; /* x of the start per course: [side] */
    *(S80064418_T *)hgt = g_StartZ; /* and z */
    k = side != 0 ? (side != -1) * 2 : 1;
    a = ang[g_Race->course][k];
    if (g_Mirrored == -1) {
        a = -a;
    }
    Rider_PutOnGround(r, 1, (s16)a, 0, (s16)hgt[g_Race->course][k]);
    *(S80063A58_B *)(r + RIDER_LAST) = *(S80063A58_B *)(r + RIDER_KEYS);
    *(s32 *)(r + 0x1A0) = 0;
    *(s32 *)(r + 0x1A4) = 0;
    *(s32 *)(r + 0x1A8) = 0;
    *(s32 *)(r + RIDER_COORD) = 0;
    *(u8 **)(r + RIDER_CAMERA) = cam;
    sd_comb_800A5EF8 = 0;
    GsInitCoordinate2(NULL, cam + 0x34);
    Camera_SetView(r, 0);
    GsSetRefView2(cam + 0xC);
    Camera_Clear((struct S800607B4 *)cam, 0, 0, 0, 0, 0);
    *(s16 *)(cam + 0x6) = 0;
    *(s16 *)(cam + 0x8) = -1;
    *(s16 *)(cam + 0x2) = *(s16 *)cam;
    *(s16 *)(cam + 0x4) = *(s16 *)cam;
    *(s32 *)(cam + 0x1A8) = 0;
    *(s32 *)(cam + 0x1AC) = 0;
    *(s32 *)(cam + 0x1B0) = 0;
    *(s32 *)(cam + 0x1A4) = *(s32 *)(r + 0x3C);
    *(s16 *)(r + RIDER_SNOW) = 0;
    *(s16 *)(r + RIDER_SNOW_NOW) = 0;
    *(s16 *)(r + RIDER_ZONE2) = g_StartZone2;
    *(s32 *)(r + RIDER_BOARD) = 0;
    *(s32 *)(r + RIDER_TURN_HELD) = 0;
    *(s32 *)(r + RIDER_EDGE_HELD) = 0;
    *(s16 *)(r + RIDER_ZONE) = g_StartZone;
    *(s16 *)(r + RIDER_SNOW_NOW) = Board_SetSpeeds(r + RIDER_BOARD, *(s16 *)(r + RIDER_SNOW));
    *(u8 *)(r + RIDER_DARK) = 0;
    *(s16 *)(r + 0x7B6) = 0;
    *(s32 *)(r + 0x7B0) = -1;
    *(s16 *)(r + 0x7B8) = 0x400;
    *(s16 *)(r + 0x7B4) = -0x400;
    *(s16 *)(r + 0x7BA) = 0x400;
    *(s16 *)(r + 0x7BC) = 0x400;
    *(s16 *)(r + 0x7BE) = 0;
    *(s16 *)(r + RIDER_FAKIE) = 0;
    *(s16 *)(r + 0x7C2) = 0;
    *(s16 *)(r + 0x7C4) = 0;
    *(s16 *)(r + 0x7C6) = 0;
    *(s32 *)(r + RIDER_START_SIGN) = -1;
    *(s32 *)(r + RIDER_BIG_WORD) = -1;
    *(s32 *)(r + RIDER_BIG_WORD_KIND) = 0;
    *(s32 *)(r + RIDER_SIGN) = -1;
    *(s32 *)(r + RIDER_JUMP_POINTS) = -1;
    *(s32 *)(r + RIDER_CHECKPOINT_SIGN) = -1;
    *(s32 *)(r + RIDER_GAP) = -1;
    *(s32 *)(r + RIDER_GAP_TIME) = 0;
    *(s32 *)(r + RIDER_END_SIGN) = -1;
    *(s32 *)(r + RIDER_RESULT_SIGN) = -1;
    *(s32 *)(r + 0x7F4) = -1;
    *(s32 *)(r + 0x7F8) = 0;
    for (i = 0, p = r; i < RIDERS - 1; i++, p += 8) {
        *(s32 *)(p + RIDER_NEAR) = -1;
        *(s16 *)(p + 0x800) = 0x1E;
        *(s16 *)(p + RIDER_NEAR + 0x6) = 0;
    }
    *(s32 *)(r + RIDER_TIME_LEFT) = -1;
    *(s32 *)(r + RIDER_TRICK_NAME) = -1;
    *(s32 *)(r + RIDER_FALLS_SIGN) = 0;
    *(s32 *)(r + RIDER_TURNS_SIGN) = 0;
    *(s32 *)(r + RIDER_TURNS_LEAVE) = 0;
    *(s32 *)(r + RIDER_ARROW_GROW) = 0;
    *(s32 *)(r + RIDER_ARROW_LEFT) = 0;
    *(s32 *)(r + RIDER_ARROW_DIR) = 0;
    *(void **)(r + RIDER_ARROW) = ARROW_OBJECT;
    GsInitCoordinate2(NULL, ARROW_PLACE);
    *(s16 *)(r + RIDER_LINE_COUNT) = 0;
    for (i = 11; i >= 0; i--) {
        *(s16 *)(r + RIDER_LINES_USED + i * 2) = -1;
    }
    *(s16 *)(r + RIDER_CROWD_COUNT) = 0;
    for (i = 4; i >= 0; i--) {
        *(s16 *)(r + RIDER_CROWDS_USED + i * 2) = -1;
    }
    *(u8 *)(r + RIDER_JUMP + TRICK_GRABS) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_GRABS + 1) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_HOLD) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_LANDING) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_BACKSIDE) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_ALLEYOOP) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_TO_FAKIE) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_SPIN) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_FLIP) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_BOTH) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_LENGTH) = 0;
    *(s32 *)(r + RIDER_JUMP + TRICK_TOTAL) = 0;
    *(s32 *)(r + RIDER_JUMP + TRICK_TAKEOFF) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_GRAB1) = -1;
    *(s16 *)(r + RIDER_JUMP + TRICK_GRAB2) = -1;
    *(s16 *)(r + RIDER_JUMP + TRICK_HALF_TURNS) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_FLIPS) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_LIP) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_WOUND_UP) = 0;
    *(s16 *)(r + RIDER_JUMP + TRICK_MADE) = -1;
    *(s32 *)(r + RIDER_JUMP + TRICK_FROM_X) = 0;
    *(s32 *)(r + RIDER_JUMP + TRICK_FROM_Z) = 0;
    *(u8 *)(r + RIDER_JUMP + TRICK_FAKIE) = 0;
    *(s16 *)(r + RIDER_TRICK_MAX) = a3;
    *(s16 *)(r + RIDER_TRICK_COUNT) = 0;
    *(s32 *)(r + RIDER_IN_JUMP) = 0;
    for (i = 0, p = r; i < 13; i++, p += 0x48) {
        *(u8 *)(p + RIDER_COMMANDS) = 0;
        *(u8 *)(p + RIDER_COMMANDS + 0x2) = 0;
        *(s16 *)(p + RIDER_COMMANDS + 0x4) = 0;
    }
    *(u8 *)(r + RIDER_COMMANDS + 0x1) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x3) = 1;
    *(u8 *)(r + RIDER_COMMANDS + 0x49) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x4B) = 2;
    *(u8 *)(r + RIDER_COMMANDS + 0x91) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x93) = 2;
    *(u8 *)(r + RIDER_COMMANDS + 0xD9) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0xDB) = 2;
    *(u8 *)(r + RIDER_COMMANDS + 0x121) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x123) = 2;
    *(s16 *)(r + RIDER_COMMANDS + 0x6) = 0x17;
    *(s16 *)(r + RIDER_COMMANDS + 0x4E) = 0x18;
    *(s16 *)(r + RIDER_COMMANDS + 0x96) = 0x19;
    *(s16 *)(r + RIDER_COMMANDS + 0xDE) = 0x1A;
    *(s16 *)(r + RIDER_COMMANDS + 0x126) = 0x1C;
    *(s32 *)(r + RIDER_COMMANDS + 0x8) = g_ButtonL1;
    *(s32 *)(r + RIDER_COMMANDS + 0x50) = g_ButtonL1;
    *(s32 *)(r + RIDER_COMMANDS + 0x54) = g_ButtonL2;
    *(s32 *)(r + RIDER_COMMANDS + 0x98) = g_Buttons[0];
    *(s32 *)(r + RIDER_COMMANDS + 0x9C) = g_ButtonR1;
    *(s32 *)(r + RIDER_COMMANDS + 0xE0) = g_Buttons[0];
    *(s32 *)(r + RIDER_COMMANDS + 0xE4) = g_ButtonR2;
    *(s32 *)(r + RIDER_COMMANDS + 0x128) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x12C) = g_ButtonR1;
    *(u8 *)(r + RIDER_COMMANDS + 0x169) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x16B) = 2;
    *(u8 *)(r + RIDER_COMMANDS + 0x1B1) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x1B3) = 2;
    *(u8 *)(r + RIDER_COMMANDS + 0x1F9) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x1FB) = 3;
    *(u8 *)(r + RIDER_COMMANDS + 0x241) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x243) = 3;
    *(s16 *)(r + RIDER_COMMANDS + 0x16E) = 0x1D;
    *(s16 *)(r + RIDER_COMMANDS + 0x1B6) = 0x1B;
    *(s16 *)(r + RIDER_COMMANDS + 0x1FE) = 0x1E;
    *(s16 *)(r + RIDER_COMMANDS + 0x246) = 0x1F;
    *(u8 *)(r + RIDER_COMMANDS + 0x289) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x28B) = 3;
    *(s32 *)(r + RIDER_COMMANDS + 0x170) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x174) = g_ButtonR2;
    *(s32 *)(r + RIDER_COMMANDS + 0x1B8) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x1BC) = g_ButtonL2;
    *(s32 *)(r + RIDER_COMMANDS + 0x200) = g_Buttons[0];
    *(s32 *)(r + RIDER_COMMANDS + 0x204) = g_ButtonR1;
    *(s32 *)(r + RIDER_COMMANDS + 0x208) = g_ButtonL2;
    *(s32 *)(r + RIDER_COMMANDS + 0x248) = g_Buttons[0];
    *(s32 *)(r + RIDER_COMMANDS + 0x24C) = g_ButtonR2;
    *(s32 *)(r + RIDER_COMMANDS + 0x250) = g_ButtonL2;
    *(s16 *)(r + RIDER_COMMANDS + 0x28E) = 0x20;
    *(u8 *)(r + RIDER_COMMANDS + 0x2D1) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x2D3) = 3;
    *(u8 *)(r + RIDER_COMMANDS + 0x319) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x31B) = 3;
    *(u8 *)(r + RIDER_COMMANDS + 0x361) = 0xF;
    *(u8 *)(r + RIDER_COMMANDS + 0x363) = 3;
    *(s16 *)(r + RIDER_COMMANDS + 0x2D6) = 0x21;
    *(s16 *)(r + RIDER_COMMANDS + 0x31E) = 0x22;
    *(s16 *)(r + RIDER_COMMANDS + 0x366) = 0x23;
    *(void **)(r + RIDER_SKILLS) = SKILLS;
    *(s16 *)(r + RIDER_SIDE_HELD) = 0;
    *(s32 *)(r + RIDER_COMMANDS + 0x290) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x294) = g_ButtonR1;
    *(s32 *)(r + RIDER_COMMANDS + 0x298) = g_ButtonL1;
    *(s32 *)(r + RIDER_COMMANDS + 0x2D8) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x2DC) = g_ButtonR1;
    *(s32 *)(r + RIDER_COMMANDS + 0x2E0) = g_ButtonL2;
    *(s32 *)(r + RIDER_COMMANDS + 0x320) = g_Buttons[0];
    *(s32 *)(r + RIDER_COMMANDS + 0x324) = g_Buttons[0];
    *(s32 *)(r + RIDER_COMMANDS + 0x328) = g_ButtonR1;
    *(s32 *)(r + RIDER_COMMANDS + 0x368) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x36C) = g_Buttons[1];
    *(s32 *)(r + RIDER_COMMANDS + 0x370) = g_ButtonR2;
    *(s16 *)(r + RIDER_AIR_FRAMES) = 0;
    *(s16 *)(r + RIDER_SOFT_LANDING) = -1;
    *(s16 *)(r + RIDER_TRICKS) = 0;
    *(s16 *)(r + RIDER_TRICKS + 0x2) = 0;
    *(s16 *)(r + RIDER_TRICKS + 0x4) = 0;
    *(s16 *)(r + RIDER_TRICKS + 0x6) = 0;
    *(s16 *)(r + RIDER_TRICK_PART) = 0;
    *(s16 *)(r + RIDER_TRICK_PART + 0x2) = 0;
    *(s16 *)(r + RIDER_TRICK_NOW) = 0;
    *(s16 *)(r + RIDER_LET_GO) = 0;
    *(s16 *)(r + RIDER_TRICK_NEW) = -1;
    *(s32 *)(r + RIDER_LEAN) = 0;
    if (back != 0) {
        *(s16 *)(r + RIDER_SWITCH) = 0x2A;
    } else {
        *(s16 *)(r + RIDER_SWITCH) = 0;
    }
    *(s16 *)(r + RIDER_PLACE) = 1;
    *(s32 *)(r + RIDER_OUTSIDE) = 0;
    *(s32 *)(r + RIDER_OUT_LEFT) = 0;
    *(s16 *)(r + RIDER_GONE) = 0;
    *(s32 *)(r + RIDER_GONE_POS) = 0;
    *(s32 *)(r + RIDER_GONE_POS + 0x4) = 0;
    *(s32 *)(r + RIDER_GONE_POS + 0x8) = 0;
    *(s32 *)(r + RIDER_GONE_PIECE) = 0;
    *(s16 *)(r + RIDER_COUNT_FALLS) = b5;
    *(s16 *)(r + RIDER_TURNING) = 0;
    *(u8 **)(r + RIDER_TRICK_LIST) = r + RO(0xCD8);
    *(u8 *)(r + RIDER_WHO) = 0;
    *(u8 *)(r + RIDER_SOUND) = 0;
    *(s16 *)(r + RIDER_CHECKPOINT) = 0;
    *(s16 *)(r + RIDER_LAST_CHECKPOINT) = 0;
    *(s32 *)(r + RIDER_START) = 0;
    *(s32 *)(r + RIDER_START_SWITCH) = *(s16 *)(r + RIDER_SWITCH);
    CLEAR_STATE(r, back); /* the original also passes two unused values */

}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Init);
#endif
#undef SKILLS
#undef ARROW_OBJECT
#undef ARROW_PLACE
#undef CLEAR_STATE

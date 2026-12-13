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
extern s32 g_StartZone;
extern s32 g_StartZone2;
extern s32 g_NearestWanted;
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
void Rider_Init(Rider *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5) {
    s32 ang[16][3];
    s32 hgt[16][3];
    s32 i, k, a;
    RiderStep *s;

    GsInitCoordinate2(NULL, &r->coord);
    GsInitCoordinate2(&r->coord, &r->boardCoord);
    r->boardCoord.coord.t[1] = -0x78;
    r->slide.pos[1] = 0x800;
    r->slide.piece = -1;
    r->boardCoord.flag = 0;
    r->slide.keys = 0;
    r->slide.pos[0] = 0;
    r->slide.pos[2] = 0;
    r->slide.air = 2;
    r->slide.height = 0;
    r->slide.slope = 0;
    r->slide.unk54 = 0;
    r->slide.unk50 = 0;
    for (i = 0, s = &r->now; i < 3; i++, s++) {
        s->keys = 0;
        s->pos[0] = 0;
        s->pos[1] = 0x800;
        s->pos[2] = 0;
        s->piece = -1;
        s->air = 2;
        s->height = 0;
        s->slope = 0;
        s->unk54 = 0;
        s->unk50 = 0;
    }
    *(S80064418_T *)ang = g_StartX; /* x of the start per course: [side] */
    *(S80064418_T *)hgt = g_StartZ; /* and z */
    k = side != 0 ? (side != -1) * 2 : 1;
    a = ang[g_Race->course][k];
    if (g_Mirrored == -1) {
        a = -a;
    }
    Rider_PutOnGround(r, 1, (s16)a, 0, (s16)hgt[g_Race->course][k]);
    r->last = r->now;
    r->coord.coord.t[0] = 0;
    r->coord.coord.t[1] = 0;
    r->coord.coord.t[2] = 0;
    r->coord.flag = 0;
    r->camera = cam;
    g_NearestWanted = 0;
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
    *(s32 *)(cam + 0x1A4) = *(s32 *)&r->now.piece;
    r->snow = 0;
    r->snowNow = 0;
    r->zone2 = g_StartZone2;
    r->speeds.board = 0;
    r->speeds.turnHeld = 0;
    r->speeds.edgeHeld = 0;
    r->zone = g_StartZone;
    r->snowNow = Board_SetSpeeds(&r->speeds, r->snow);
    r->dark = 0;
    r->unk7B6 = 0;
    r->unk7B0 = -1;
    r->unk7B8 = 0x400;
    r->unk7B4 = -0x400;
    r->fakieSign = 0x400;
    r->unk7BC = 0x400;
    r->unk7BE = 0;
    r->fakie = 0;
    r->unk7C2 = 0;
    r->unk7C4 = 0;
    r->unk7C6 = 0;
    r->startSign = -1;
    r->bigWord = -1;
    r->bigWordKind = 0;
    r->sign = -1;
    r->jumpPoints = -1;
    r->checkpointSign = -1;
    r->gap = -1;
    r->gapTime = 0;
    r->endSign = -1;
    r->resultSign = -1;
    r->parkEndSign = -1;
    r->parkEndItem = 0;
#if OVL_RIDER == 0 || OVL_RIDER == 2
    for (i = 0; i < RIDERS - 1; i++) {
        r->near[i].frames = -1;
        r->near[i].distance = 0x1E;
        r->near[i].who = 0;
    }
#endif
    r->timeLeft = -1;
    r->trickName = -1;
    r->fallsSign = 0;
    r->turnsSign = 0;
    r->turnsLeave = 0;
    r->arrowGrow = 0;
    r->arrowLeft = 0;
    r->arrowDir = 0;
    r->arrow = ARROW_OBJECT;
    GsInitCoordinate2(NULL, ARROW_PLACE);
    r->lineCount = 0;
    for (i = 11; i >= 0; i--) {
        r->linesUsed[i] = -1;
    }
    r->crowdCount = 0;
    for (i = 4; i >= 0; i--) {
        r->crowdsUsed[i] = -1;
    }
    r->jump.grabs[0] = 0;
    r->jump.grabs[1] = 0;
    r->jump.hold = 0;
    r->jump.landing = 0;
    r->jump.backside = 0;
    r->jump.alleyoop = 0;
    r->jump.toFakie = 0;
    r->jump.spin = 0;
    r->jump.flip = 0;
    r->jump.both = 0;
    *(s16 *)&r->jump.length = 0;
    r->jump.total = 0;
    r->jump.takeoff = 0;
    r->jump.grab1 = -1;
    r->jump.grab2 = -1;
    r->jump.halfTurns = 0;
    r->jump.flips = 0;
    r->jump.lip = 0;
    r->jump.woundUp = 0;
    r->jump.made = -1;
    r->jump.fromX = 0;
    r->jump.fromZ = 0;
    r->jump.fakie = 0;
    r->trickMax = a3;
    r->trickCount = 0;
    r->inJump = 0;
    for (i = 0; i < 13; i++) {
        r->commands[i].done = 0;
        r->commands[i].unk2 = 0;
        r->commands[i].unk4 = 0;
    }
    r->commands[0].frames = 0xF;
    r->commands[0].count = 1;
    r->commands[1].frames = 0xF;
    r->commands[1].count = 2;
    r->commands[2].frames = 0xF;
    r->commands[2].count = 2;
    r->commands[3].frames = 0xF;
    r->commands[3].count = 2;
    r->commands[4].frames = 0xF;
    r->commands[4].count = 2;
    r->commands[0].trick = 0x17;
    r->commands[1].trick = 0x18;
    r->commands[2].trick = 0x19;
    r->commands[3].trick = 0x1A;
    r->commands[4].trick = 0x1C;
    r->commands[0].keys[0] = g_Buttons[13];
    r->commands[1].keys[0] = g_Buttons[13];
    r->commands[1].keys[1] = g_Buttons[14];
    r->commands[2].keys[0] = g_Buttons[0];
    r->commands[2].keys[1] = g_Buttons[11];
    r->commands[3].keys[0] = g_Buttons[0];
    r->commands[3].keys[1] = g_Buttons[12];
    r->commands[4].keys[0] = g_Buttons[1];
    r->commands[4].keys[1] = g_Buttons[11];
    r->commands[5].frames = 0xF;
    r->commands[5].count = 2;
    r->commands[6].frames = 0xF;
    r->commands[6].count = 2;
    r->commands[7].frames = 0xF;
    r->commands[7].count = 3;
    r->commands[8].frames = 0xF;
    r->commands[8].count = 3;
    r->commands[5].trick = 0x1D;
    r->commands[6].trick = 0x1B;
    r->commands[7].trick = 0x1E;
    r->commands[8].trick = 0x1F;
    r->commands[9].frames = 0xF;
    r->commands[9].count = 3;
    r->commands[5].keys[0] = g_Buttons[1];
    r->commands[5].keys[1] = g_Buttons[12];
    r->commands[6].keys[0] = g_Buttons[1];
    r->commands[6].keys[1] = g_Buttons[14];
    r->commands[7].keys[0] = g_Buttons[0];
    r->commands[7].keys[1] = g_Buttons[11];
    r->commands[7].keys[2] = g_Buttons[14];
    r->commands[8].keys[0] = g_Buttons[0];
    r->commands[8].keys[1] = g_Buttons[12];
    r->commands[8].keys[2] = g_Buttons[14];
    r->commands[9].trick = 0x20;
    r->commands[10].frames = 0xF;
    r->commands[10].count = 3;
    r->commands[11].frames = 0xF;
    r->commands[11].count = 3;
    r->commands[12].frames = 0xF;
    r->commands[12].count = 3;
    r->commands[10].trick = 0x21;
    r->commands[11].trick = 0x22;
    r->commands[12].trick = 0x23;
    r->skills = SKILLS;
    r->sideHeld = 0;
    r->commands[9].keys[0] = g_Buttons[1];
    r->commands[9].keys[1] = g_Buttons[11];
    r->commands[9].keys[2] = g_Buttons[13];
    r->commands[10].keys[0] = g_Buttons[1];
    r->commands[10].keys[1] = g_Buttons[11];
    r->commands[10].keys[2] = g_Buttons[14];
    r->commands[11].keys[0] = g_Buttons[0];
    r->commands[11].keys[1] = g_Buttons[0];
    r->commands[11].keys[2] = g_Buttons[11];
    r->commands[12].keys[0] = g_Buttons[1];
    r->commands[12].keys[1] = g_Buttons[1];
    r->commands[12].keys[2] = g_Buttons[12];
    r->airFrames = 0;
    r->softLanding = -1;
    r->grabs[0][0] = 0;
    r->grabs[0][1] = 0;
    r->grabs[1][0] = 0;
    r->grabs[1][1] = 0;
    r->grabPart[0] = 0;
    r->grabPart[1] = 0;
    r->grabNow = 0;
    r->letGo = 0;
    r->grabNew = -1;
    r->lean = 0;
    if (back != 0) {
        r->switched = 0x2A;
    } else {
        r->switched = 0;
    }
    r->place = 1;
    r->outside = 0;
    r->outLeft = 0;
    r->gone = 0;
    r->gonePos[0] = 0;
    r->gonePos[1] = 0;
    r->gonePos[2] = 0;
    r->gonePiece = 0;
    r->countFalls = b5;
    r->turning = 0;
    r->tricks = r->record.tracks;
    *(u8 *)&r->who = 0;
    r->sound = 0;
    r->checkpoint = 0;
    r->lastCheckpoint = 0;
    *(s32 *)&r->start = 0;
    r->startSwitched = r->switched;
    CLEAR_STATE(r, back); /* the original also passes two unused values */

}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Init);
#endif
#undef SKILLS
#undef ARROW_OBJECT
#undef ARROW_PLACE
#undef CLEAR_STATE

/* for: bp hp omt sbc1 sbc2 tm */
extern s32 g_CoursePieces;
extern s16 Board_SetSpeeds();
extern void Camera_Init();
extern void Figure_PlaceAt();
extern s16 Track_Point(s16 i, s16 j, s16 k, VECTOR *out, s16 flip);
extern void SnowSpray_Clear();
extern s32 Rider_PutOnGround();
extern void Rider_PutAtStart();
extern void Rider_ClearState2();

#ifdef NON_MATCHING
/* (Re)start the rider from a start record: copy its settings, reset the
   camera and the model. from == -1 places the rider on the course line
   (position along triangle `tri`, moving downhill at the start speed),
   else at rest. reset == -1 also clears the ground queries and motion
   states and either drops the rider at the spot or, for a fixed start,
   puts it on its start line. */
void Rider_Restart2(u8 *r, u8 *rec, s32 reset, s32 from) {
    s16 tri = *(s16 *)(rec + 0);
    void *cam = *(void **)(r + RIDER_CAMERA);
    u8 *ln = r + RIDER_BOARD;
    s16 *t = (s16 *)(g_CoursePieces + tri * 0x38);
    s32 ang = (*(s16 *)(r + RIDER_SWITCH) != 0) << 11;
    s32 spd = 0;
    VECTOR pos, vel;
    s32 i, n, k;
    u8 *m;

    *(u8 **)(r + RIDER_START) = rec;
    *(s32 *)(r + RIDER_SKILLS) = *(s32 *)(rec + 0x54);
    *(s16 *)(r + RIDER_PLACE) = *(s16 *)(rec + 0x58);
    *(u8 *)(r + RIDER_PLACE + 2) = rec[0x5A];
    *(u8 *)(r + RIDER_PLACE + 3) = rec[0x5B];
    *(s32 *)(r + RIDER_TURN_HELD) = 0;
    *(s32 *)(r + RIDER_EDGE_HELD) = 0;
    *(s16 *)(r + RIDER_SNOW) = 0;
    *(s32 *)(r + RIDER_BOARD) = *(s32 *)(rec + 4);
    *(s16 *)(r + RIDER_SNOW_NOW) = Board_SetSpeeds(ln, 0, g_CoursePieces);
    Camera_Init((void *)r);
    Camera_Clear(cam, 0, 0, 0, 0, 0);
    *(s16 *)((u8 *)cam + 6) = 0;
    *(s16 *)((u8 *)cam + 8) = -1;
    *(s16 *)((u8 *)cam + 2) = 0;
    *(s16 *)((u8 *)cam + 4) = 0;
    *(s32 *)((u8 *)cam + 0x1A4) = tri;
    *(s32 *)((u8 *)cam + 0x1A8) = 0;
    *(s32 *)((u8 *)cam + 0x1AC) = 0;
    *(s32 *)((u8 *)cam + 0x1B0) = 0;
    Figure_PlaceAt((void *)(r + RIDER_FIGURE), (void *)rec, (s32)(r + RIDER_BOARD_COORD));
    *(s32 *)(r + RIDER_POSE) = 1;
    if (from == -1) {
        n = -1;
        for (i = 0; i < 3; i++) {
            if (n < t[6 + i]) {
                n = t[6 + i];
            }
        }
        ang = Track_Point(rec[3], tri, n, &pos, (s16)g_Mirrored);
        pos.vy = 0;
        pos.vx -= ((s32 *)t)[0];
        pos.vz -= ((s32 *)t)[2];
        spd = *(s32 *)(ln + 0x20);
        k = -(spd >> 6);
        vel.vx = k * (rsin(ang) >> 6);
        vel.vy = 0;
        vel.vz = k * (rcos(ang) >> 6);
        vel.pad = 0;
        if (*(s16 *)(r + RIDER_AIR) == 0) {
            vel.vy = *(s32 *)(r + RIDER_VELOCITY + 4);
        }
        if (*(s16 *)(r + RIDER_SWITCH) != 0) {
            ang = ((ang + 0x800) << 20) >> 20;
        }
    } else {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        pos.pad = 0;
        vel = pos;
    }
    if (reset == -1) {
        SnowSpray_Clear(*(void **)(r + RIDER_SPRAY));
        *(s32 *)(r + 0x138) = 0x800;
        *(s16 *)(r + 0x144) = -1;
        *(s32 *)(r + 0x130) = 0;
        *(s32 *)(r + 0x134) = 0;
        *(s32 *)(r + 0x13C) = 0;
        *(s16 *)(r + 0x146) = 2;
        *(s32 *)(r + 0x17C) = 0;
        *(s32 *)(r + 0x148) = 0;
        *(s32 *)(r + 0x184) = 0;
        *(s32 *)(r + 0x180) = 0;
        for (i = 0; i < 3; i++) {
            m = r + i * 0x58;
            *(s32 *)(m + 0x28) = 0;
            *(s32 *)(m + 0x2C) = 0;
            *(s32 *)(m + 0x30) = 0x800;
            *(s32 *)(m + 0x34) = 0;
            *(s16 *)(m + 0x3C) = -1;
            *(s16 *)(m + 0x3E) = 2;
            *(s32 *)(m + 0x74) = 0;
            *(s32 *)(m + 0x40) = 0;
            *(s32 *)(m + 0x7C) = 0;
            *(s32 *)(m + 0x78) = 0;
        }
        if (*(s16 *)(rec + 0x64) < 0) {
            Rider_PutOnGround(r, *(s16 *)(rec + 0), (s16)pos.vx, (s16)pos.vy, (s16)pos.vz);
            for (i = 0; i < 0x58 / 4; i++) {
                ((s32 *)(r + RIDER_LAST))[i] = ((s32 *)(r + RIDER_KEYS))[i];
            }
        } else {
            /* the PS1 code passes a 4th argument, 0x800, that the callee ignores */
            Rider_PutAtStart((void *)r, g_Race->course,
                            (*(s16 *)(*(u8 **)(r + RIDER_START) + 0x58) % 2) != 0 ? -1 : 1);
        }
    }
    Rider_ClearState2((void *)r, *(s16 *)(r + RIDER_SWITCH));
    *(s16 *)(r + RIDER_YAW) = ang;
    *(s32 *)(r + RIDER_VELOCITY + 0x10) = spd;
    *(VECTOR *)(r + RIDER_VELOCITY) = vel;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Restart2);
#endif

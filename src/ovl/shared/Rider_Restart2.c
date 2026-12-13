/* for: bp hp omt sbc1 sbc2 tm */
extern u8 *g_CoursePieces;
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
void Rider_Restart2(Rider *r, u8 *rec, s32 reset, s32 from) {
    s16 tri = *(s16 *)(rec + 0);
    void *cam = r->camera;
    BoardSpeeds *ln = &r->speeds;
    s16 *t = (s16 *)(g_CoursePieces + tri * 0x38);
    s32 ang = (r->switched != 0) << 11;
    s32 spd = 0;
    VECTOR pos, vel;
    s32 i, n, k;
    RiderStep *s;

    r->start = rec;
    *(s32 *)&r->skills = *(s32 *)(rec + 0x54);
    r->place = *(s16 *)(rec + 0x58);
    *(u8 *)&r->who = rec[0x5A];
    r->sound = rec[0x5B];
    r->speeds.turnHeld = 0;
    r->speeds.edgeHeld = 0;
    r->snow = 0;
    r->speeds.board = *(s32 *)(rec + 4);
    r->snowNow = Board_SetSpeeds(ln, 0, g_CoursePieces);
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
    Figure_PlaceAt((void *)&r->figure, (void *)rec, &r->boardCoord);
    r->figure.pose = 1;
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
        spd = ln->topSpeed;
        k = -(spd >> 6);
        vel.vx = k * (rsin(ang) >> 6);
        vel.vy = 0;
        vel.vz = k * (rcos(ang) >> 6);
        vel.pad = 0;
        if (r->now.air == 0) {
            vel.vy = r->velocity[1];
        }
        if (r->switched != 0) {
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
        SnowSpray_Clear(r->spray);
        r->slide.pos[1] = 0x800;
        r->slide.piece = -1;
        r->slide.keys = 0;
        r->slide.pos[0] = 0;
        r->slide.pos[2] = 0;
        r->slide.air = 2;
        r->slide.height = 0;
        r->slide.slope = 0;
        r->slide.unk54 = 0;
        r->slide.unk50 = 0;
        for (i = 0; i < 3; i++) {
            s = &r->now + i;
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
        if (*(s16 *)(rec + 0x64) < 0) {
            Rider_PutOnGround(r, *(s16 *)(rec + 0), (s16)pos.vx, (s16)pos.vy, (s16)pos.vz);
            for (i = 0; i < 0x58 / 4; i++) {
                (&r->last.keys)[i] = (&r->now.keys)[i];
            }
        } else {
            /* the PS1 code passes a 4th argument, 0x800, that the callee ignores */
            Rider_PutAtStart((void *)r, g_Race->course,
                            (*(s16 *)((u8 *)r->start + 0x58) % 2) != 0 ? -1 : 1);
        }
    }
    Rider_ClearState2((void *)r, r->switched);
    r->turn.vy = ang;
    r->speed = spd;
    *(VECTOR *)r->velocity = vel;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Restart2);
#endif

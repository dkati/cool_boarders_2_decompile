/* The cameras beside the course: TrackCamera_Move (comb free hp vs) and
   TrackCamera_Move2 (bp omt tm) are the same function; CAMERA is its name. */
#if OVL_RIDER == 0
#define SAVED_X g_TrackCameraX
#define SAVED_Y g_TrackCameraY
#define SAVED_Z g_TrackCameraZ
#define SAVED_PIECE g_TrackCameraPiece
#define SIDE g_TrackCameraSide
#define KIND g_TrackCameraKind
#else
#define SAVED_X g_TrackCameraX2
#define SAVED_Y g_TrackCameraY2
#define SAVED_Z g_TrackCameraZ2
#define SAVED_PIECE g_TrackCameraPiece2
#define SIDE g_TrackCameraSide2
#define KIND g_TrackCameraKind2
#endif
#define COUNT g_TrackCameraCount  /* cameras of this course */
#define N g_TrackCameraFrame      /* frames of this movement */
#define TIME g_TrackCameraTime   /* frames since the start */
#define MIRROR g_TrackCameraMirror /* 1, or -1 on a mirrored course */
#define TAPE g_TrackCameraReplay   /* goes up with each replay */

/* one camera of the course */
typedef struct {
    s16 from, to;       /* pieces of the course it films */
    u8 move;            /* how the eye moves */
    s8 look;            /* how the point looked at moves */
    s16 pad;
    s32 x, y, z;        /* for the eye */
    s32 tx, ty, tz;     /* for the point looked at */
    s16 piece, pad2;    /* piece that is drawn around, -1 = the rider's */
} TrackCamera;

extern s32 g_TrackCameraCount;
extern s32 g_TrackCameraList;
extern s32 g_TrackCameraFrame;
extern s32 g_TrackCameraTime;
extern s16 g_TrackCameraMirror;
extern u16 g_TrackCameraReplay;
extern s32 SAVED_X, SAVED_Y, SAVED_Z;
extern s16 SAVED_PIECE;
extern s16 SIDE;
extern s16 KIND;
extern int rcos(int a);
extern int rsin(int a);

/* the rider */
#define PX r->last.pos[0]
#define PY r->last.pos[1]
#define PZ r->last.pos[2]
/* the camera, seen from the rider: the eye and the point looked at */
#define EX *(s32 *)((u8 *)cam + 0xC)
#define EY *(s32 *)((u8 *)cam + 0x10)
#define EZ *(s32 *)((u8 *)cam + 0x14)
#define EYE(x, y, z) (EX = (x), EY = (y), EZ = (z))
#define LOOK(x, y, z) (*(s32 *)((u8 *)cam + 0x18) = (x), *(s32 *)((u8 *)cam + 0x1C) = (y), *(s32 *)((u8 *)cam + 0x20) = (z))
#define ROLL *(s32 *)((u8 *)cam + 0x24)
#define AT(x, y, z) EYE((x) - PX, (y) - PY, (z) - PZ)   /* a fixed place */
#define PIECE(n) (*(s32 *)((u8 *)cam + 0x120) = *(s32 *)((u8 *)cam + 0x1A4) = (n))
#define SAVE() (SAVED_X = EX + PX, SAVED_Y = EY + PY, SAVED_Z = EZ + PZ)
#define STAY() AT(SAVED_X, SAVED_Y, SAVED_Z)
/* n steps of 1 / div on the way from a place to the rider */
#define NEAR(a, p, div, n) ((a) - ((a) - (p)) / (div) * (n) - (p))
#define COME(x, y, z, div, n) EYE(NEAR(x, PX, div, n), NEAR(y, PY, div, n), NEAR(z, PZ, div, n))
/* n steps of 1 / div on the way from one place to another */
#define PAN(a, b, div, n) ((a) - ((a) - (b)) / (div) * (n))
#define UP_TO(max) if (N < (max)) N++
#define MUL(a, b) ((a) * (b) / 4096)
/* shaking, more at speed */
#define SHAKE(k, s) MUL(MUL(k, speed), s)
/* the numbers of the camera */
#define X (MIRROR * c->x)
#define Y (c->y)
#define Z (c->z)
#define TX (MIRROR * c->tx)
#define TY (c->ty)
#define TZ (c->tz)

/* One frame of the cameras beside the course. The rider's piece of the course
   picks the camera, its `move` and `look` say what it does. Returns the number
   of the camera + 1, or the number of cameras if none films this piece. */
s32 CAMERA(Rider *r) {
    u8 *cam = (u8 *)r->camera;
    s16 yaw = r->turn.vy;
    s32 piece = r->last.piece;
    s32 ground = r->last.height;  /* height of the course here */
    s32 speed = r->speed;
    u8 *list = (u8 *)r->tricks;
    s32 seed = list != 0 ? *(s32 *)((u8 *)list + 0x14) : 0;
    TrackCamera *c = FROM32(TrackCamera *, g_TrackCameraList);
    s32 i, n, k;

    for (i = 0; i < COUNT; i++, c++) {
        if (piece >= c->from && piece <= c->to) {
            break;
        }
    }
    if (i >= COUNT) {
        TIME++;
        return i;
    }
    PIECE(c->piece == -1 ? piece : c->piece);

    switch (c->move) {
    /* 0 to 7: each of x, y, z fixed to the course or to the rider */
    case 0x0:
        AT(X, Y, Z);
        N = 0;
        break;
    case 0x1:
        EYE(X - PX, Y - 0x96, Z);
        N = 0;
        break;
    case 0x2:
        EYE(X, Y - PY, Z);
        N = 0;
        break;
    case 0x3:
        EYE(X, Y - 0x96, Z - PZ);
        N = 0;
        break;
    case 0x4:
        EYE(X - PX, Y - PY, Z);
        N = 0;
        break;
    case 0x5:
        EYE(X, Y - PY, Z - PZ);
        N = 0;
        break;
    case 0x6:
        EYE(X - PX, Y - 0x96, Z - PZ);
        N = 0;
        break;
    case 0x7:
        EYE(X, Y - 0x96, Z);
        N = 0;
        break;
    case 0x8:
        if (piece < 9) {
            EYE((PX - TX) * c->x, (PY - TY) * c->y, (PZ - TZ) * c->z);
            N = 0;
            SAVE();
        } else {
            AT(SAVED_X, SAVED_Y - N * 0x28, SAVED_Z);
            UP_TO(0x3C);
        }
        LOOK(0, -0x96, 0);
        SIDE = 0;
        break;
    case 0x9:
        EYE((TX - PX) / c->x, (TY - PY) / c->y, (TZ - PZ) / c->z);
        N = 0;
        LOOK(0, 0, 0);
        break;
    case 0xA:
        EYE(N * X, N * Y - 0x226, N * Z);
        N++;
        break;
    case 0x12:
        AT(X, Y - N * 10, Z);
        N++;
        break;
    case 0x19:
        AT(X + MUL(rcos(TIME * 0x12), 0xFA0), Y, Z - MUL(rsin(TIME * 0x20), 0xFA0));
        N = 0;
        break;
    case 0x1A:
        EYE(MUL(X, rcos(TIME * 0x24)), Y, MUL(Z, rsin(TIME * 0xC)));
        N = 0;
        break;
    case 0x1B:
        EYE(X + MUL(rcos(TIME), 0xBB8), Y, Z - MUL(rsin(TIME), 0xBB8));
        N = 0;
        break;
    case 0x1E:
        AT(X + TX * N, Y + TY * N, Z + TZ * N);
        UP_TO(0x79);
        LOOK(0, -0x96, 0);
        break;
    case 0x29: /* five ways, a new one each time the rider crosses the middle */
        if (piece == 1) {
            KIND = seed % 4;
            N = 0;
        }
        if (r->last2.pos[0] < -0xBB7 && PX >= -0xBB7) {
            N = 0;
            SIDE = 1;
            KIND = TIME % 5;
        }
        if (r->last2.pos[0] >= 0xBB8 && PX < 0xBB8) {
            N = 0;
            SIDE = -1;
            KIND = TIME % 5;
        }
        n = ground - PY; /* height of the rider above the course */
        switch (KIND) {
        case 0:
        case 1:
        case 2:
            EX = SIDE * (KIND == 0 ? c->x : KIND == 1 ? 0xBB8 : 0x1770) - PX;
            SAVED_X = EX + PX;
            if (n < 0x3E9 && N <= 0) {
                EY = n + (KIND == 2 ? -0xBB8 : Y);
                EZ = Z;
                SAVED_PIECE = piece;
                N = 0;
                PIECE(piece);
                SAVED_Y = EY + PY;
                SAVED_Z = EZ + PZ;
                break;
            }
            EY = SAVED_Y - PY + (PY - ground) / (KIND == 0 ? 2 : 3);
            EZ = SAVED_Z - PZ;
            PIECE(SAVED_PIECE + 1);
            if (n >= 0x3E9) {
                N++;
            } else if (piece - SAVED_PIECE >= 6) {
                N = 0;
                PIECE(piece);
            }
            break;
        case 3:
            if (n < 0x3E9 && N <= 0) {
                EYE(-PX, n - 0xBB8, -0x7D0);
                SAVED_PIECE = piece;
                N = 0;
                PIECE(piece);
                SAVE();
                break;
            }
            k = SAVED_Y + (PY - ground) / 2;
            EYE(NEAR(SAVED_X, PX, 80, N), NEAR(k, PY, 100, N) - N * (n < 0x3E9 ? 0x14 : 0x19), SAVED_Z - PZ);
            PIECE(SAVED_PIECE + 1);
            if (n >= 0x3E9) {
                UP_TO(0x46);
            } else if (piece - SAVED_PIECE >= 6) {
                N = 0;
                PIECE(piece + 1);
            }
            break;
        default:
            if (n < 0x3E9 && N <= 0) {
                EYE(-PX, 0x3E8, -0x1770);
                SAVED_PIECE = piece;
                N = 0;
                PIECE(piece + 3);
            } else if (n >= 0x3E9 && PY < r->last2.pos[1]) { /* still going up */
                EYE(SIDE * (N * 100) - PX, N * 0x28 + 0x3E8, N * 0xC8 - 0x1770);
                UP_TO(0x29);
                SAVED_PIECE = piece;
                SAVE();
            } else {
                STAY();
                PIECE(SAVED_PIECE);
                if (n < 0x3E9 && piece - SAVED_PIECE >= 5) {
                    N = 0;
                }
            }
            break;
        }
        if (piece < 5) {
            N = 0;
            AT(-0x43E, 0x21C, -0x121F);
            PIECE(2);
        }
        break;
    case 0x31:
        if (piece < 7) {
            if (seed & 1) {
                AT(0x71E, 0xB70, -0x2B03);
            } else {
                AT(-0x1A3F, -0x1696, -0x2E87);
            }
            PIECE(3);
            SIDE++;
        } else if (ground - PY < 0x5DC) {
            if (SIDE == 0) {
                STAY();
                PIECE(piece);
            } else if ((s16)TAPE / 2 % 2 == 0) {
                KIND = 0;
                AT(-0x20CE, 0x4694, -0x7A28);
                PIECE(0xA);
            } else if ((s16)TAPE / 2 % 2 == 1) {
                KIND = 1;
                AT(-0x4BC, 0x3D84, -0x8521);
                PIECE(9);
            }
        } else {
            if (KIND == 0) {
                AT(-0x20CE + N * 0x5A, 0x4694 - N * 0x31, -0x7CDE);
                UP_TO(0x46);
            } else if (KIND == 1) {
                AT(-0x4BC - N * 0x57, 0x3D84, -0x8521 + N * 0x1D);
                UP_TO(0x46);
            }
            SIDE = 0;
            SAVE();
            PIECE(piece);
        }
        break;
    case 0x32: /* the half pipe: seven sets, a new one each replay */
        switch ((s16)TAPE % 7) {
        case 0:
            if (piece < 4) {
                AT(-0x3FE, -0x7DC, -0xE8D);
                PIECE(1);
            } else {
                AT(-0x390, 0x1BE3, -0x5FBD);
                PIECE(7);
            }
            break;
        case 1:
            if (piece < 5) {
                COME(-0x612, -0x18F, -0x2883, 50, 0x19);
                PIECE(piece);
            } else {
                AT(0x28E, 0x25B1, -0x640F);
                PIECE(7);
            }
            break;
        case 2:
            if (piece < 6) {
                AT(0x515, 0x7F9, -0x34A6);
                PIECE(3);
            } else {
                COME(-0x2BE, 0x24FB, -0x6180, 50, 0x14);
                PIECE(piece);
            }
            break;
        case 3:
            if (piece < 4) {
                AT(0x6F3, 0x45, -0x1D22);
                PIECE(2);
            } else {
                COME(0x6C6, 0x1C30, -0x75A7, 50, 0x23);
                PIECE(piece);
            }
            break;
        case 4:
            EYE(0xAA - PX, PY < 0x177B ? 0x5DC : 0x1D56 - PY, -0x61B3 - PZ);
            PIECE(7);
            break;
        case 5:
            if (piece == 1) {
                COME(0, 0x1B58, -0xBB80, 60, 0x38);
                N = 4;
                PIECE(2);
            } else if (piece >= 4) {
                COME(0, 0x1B58, -0xBB80, 70, N - 0x3C);
                PIECE(piece);
                UP_TO(0x7D);
            } else if (N < 0x3C) {
                COME(0, 0x1B58, -0xBB80, 60, 0x3C - N);
                PIECE(N / 5);
                N++;
            } else {
                AT(0, 0x1B58, -0xBB80);
                PIECE(0xB);
            }
            break;
        case 6:
            if (piece < 3) {
                AT(0, -0x15BB, -0x71E);
                PIECE(0);
            } else if (piece < 6) {
                COME(0, -0x15BB, -0x71E, 80, N);
                PIECE(piece);
                SAVE();
                UP_TO(0x4B);
            } else {
                n = N - 0x4B;
                AT(PAN(SAVED_X, 0x7EA, 40, n), PAN(SAVED_Y, 0x2756, 40, n), PAN(SAVED_Z, -0x7741, 40, n));
                UP_TO(0x73);
            }
            break;
        }
        break;
    case 0x33:
        switch ((s16)TAPE % 7) {
        case 0:
            if (piece < 6) {
                AT(-0x3A3, 0xFE7, -0x2EF7);
                PIECE(3);
            } else {
                AT(0x57F, 0x519F, -0x9E88);
                PIECE(0xB);
            }
            break;
        case 1:
            if (piece < 9) {
                EYE(-0x7D0 - PX, 0, NEAR(-0xFE1A, PZ, 100, 0x50));
            } else {
                EYE(-0x7D0 - PX, 0, NEAR(-0xFE1A, PZ, 100, N / 2 + 0x50));
                UP_TO(0x1F);
            }
            PIECE(piece);
            break;
        case 2:
            if (piece < 9) {
                COME(0xAAC, 0xD69, -0x3E2E, 50, 0x23);
                PIECE(piece);
            } else {
                AT(-0x96F, 0x5A91, -0xA3D5);
                PIECE(0xB);
            }
            break;
        case 3:
            EYE(-PX, PY < 0x55FA ? 0x5DC : 0x5BD6 - PY, -0x9A4C - PZ);
            PIECE(0xB);
            break;
        case 4:
            if (piece < 0xA) {
                COME(0x857, 0x343F, -0x9A21, 50, 0x1E);
            } else {
                EYE(NEAR(0x857, PX, 50, 0x1E), NEAR(0x343F, PY, 50, 0x1E) + N * 0x50,
                    NEAR(-0x9A21, PZ, 50, N + 0x1E));
                UP_TO(0x29);
            }
            PIECE(piece);
            break;
        case 5:
            if (piece < 5) {
                AT(0, -0x157B, -0x496);
                PIECE(0);
            } else if (piece < 0xA) {
                COME(0, -0x157B, -0x496, 80, N);
                PIECE(piece);
                SAVE();
                UP_TO(0x4B);
            } else {
                n = N - 0x4B;
                AT(PAN(SAVED_X, -0x7D0, 30, n), PAN(SAVED_Y, 0x5B53, 30, n), PAN(SAVED_Z, -0xADEF, 30, n));
                UP_TO(0x69);
            }
            break;
        case 6:
            if (piece < 9) {
                AT(-0xD5C, 0xD0A, -0x3EF2);
                PIECE(4);
            } else {
                COME(-0x276, 0x5C3D, -0x9C3E, 50, 10);
                PIECE(0xB);
            }
            break;
        }
        break;
    case 0xA7:
        AT(X, Y, Z);
        LOOK(TX, TY - PY, TZ);
        UP_TO(0x65);
        break;
    case 0xA8:
        EYE(NEAR(X, PX, 50, 0x14), Y, NEAR(Z, PZ, 50, 0x14));
        N = 0;
        break;
    case 0xA9:
        if (piece < 0xAA) {
            EYE(MUL(X, rcos(TIME * 0x24)), Y, MUL(Z, rsin(TIME * 0xC)));
            PIECE(piece);
            N = 0;
            SAVE();
        } else {
            AT(SAVED_X, SAVED_Y - N * 0x1E, SAVED_Z);
            UP_TO(0x33);
            PIECE(0xAA);
        }
        break;
    case 0xAB:
        AT(X, Y, Z);
        LOOK(0, 0, 0xFA0 - MUL(rsin(TIME * 0x30), 0xFA0));
        N = 0;
        break;
    case 0xAC:
        if (piece < 0xA) {
            EYE(X, Y - PY, Z - PZ);
            SAVE();
        } else {
            STAY();
        }
        N = 0;
        break;
    case 0xAD:
        COME(X, Y, Z, 50, 0x1E);
        EY -= 0x3E8;
        N = 0;
        break;
    case 0xAE:
        if (piece < 0x25) {
            EYE(X, Y - 0x96, Z - PZ);
            SAVE();
        } else {
            STAY();
        }
        N = 0;
        break;
    case 0xAF:
        if (piece < 0x4E) {
            EYE(N * X + 0x12C, N * Y - 0x2EE, N * Z - 0x12C);
            UP_TO(0x97);
            SAVE();
        } else {
            STAY();
        }
        break;
    case 0xB0:
        if (piece < 0xE) {
            EYE(X, Y - 0x96, Z - PZ);
            PIECE(piece);
            SAVE();
        } else {
            STAY();
            PIECE(0xD);
        }
        N = 0;
        break;
    case 0xB1:
        if (piece < 0x13) {
            EYE(X - PX, Y - 0x96, Z);
            PIECE(piece);
            SAVE();
        } else {
            STAY();
            PIECE(0x13);
        }
        N = 0;
        break;
    case 0xB4:
        if (ground - PY >= 0x321) {
            EYE(MUL(c->tx, rsin(c->tz)), TY - 0x96, MUL(c->tx, rcos(c->tz)));
        } else {
            AT(X, Y, Z);
        }
        n = MUL(speed, 5);
        LOOK(MUL(n, rcos(TIME * 0x30)), MUL(n, rsin(TIME * 0x24)) - 0x96, MUL(n, rsin(TIME * 0x20)));
        N = 0;
        break;
    case 0xB5:
        EYE(X - PX, Y >= PY ? 0 : Y - PY, Z - PZ);
        LOOK(0, N * 0x78 - 0x1CB6, SHAKE(0x2D0 - N * 0xC, rcos(TIME * 0x1E)));
        UP_TO(0x3C);
        break;
    case 0xB6:
        if (piece < c->piece) {
            EYE(X, Y - PY, Z - PZ);
            SAVE();
        } else {
            STAY();
        }
        N = 0;
        break;
    case 0xB7:
        AT(X, Y, Z);
        LOOK(TX * N, TY * N - 0x96, TZ * N);
        if (piece < 0x14) {
            UP_TO(0x96);
        }
        if (piece == 0x92) {
            UP_TO(0x32);
        }
        if (piece >= 0xAB) {
            UP_TO(0x96);
        }
        break;
    case 0xB9:
        COME(X, Y, Z, 100, 0x46);
        N = 0;
        break;
    case 0xBA:
    case 0xD1:
        COME(X, Y, Z, 100, N);
        UP_TO(0x50);
        break;
    case 0xBB:
        if (PZ <= -0x128E0) {
            AT(X, Y, Z);
            PIECE(0x3A);
        } else {
            AT(TX, TY, TZ);
            PIECE(0x36);
        }
        LOOK(0, -0x96, 0);
        N = 0;
        break;
    case 0xBC:
        EYE(X - PX, Y >= PY ? 0x3E8 : Y - PY + 0x3E8, Z - PZ);
        N = 0;
        break;
    case 0xBD:
        EYE(MIRROR * 0xBB8, 0, 0);
        n = 0;
        switch (piece) {
        case 35:
            n = MIRROR * 0x3A98 < PX;
            if (!n) {
                *(s32 *)((u8 *)cam + 0x1C) = -0x1C2;
            }
            break;
        case 36:
            n = MIRROR * 0x48DA < PX;
            *(s32 *)((u8 *)cam + 0x1C) = -0x1C2;
            break;
        case 37:
            n = MIRROR * 0x50D2 < PX;
            if (!n) {
                *(s32 *)((u8 *)cam + 0x1C) = -0x1C2;
            }
            break;
        }
        if (n) {
            AT(MIRROR * 0x33C5, 0xF4BB, -0x27873);
            PIECE(0x24);
        }
        N = 0;
        break;
    case 0xBE:
        COME(X, Y, Z, 70, 0x46 - N);
        LOOK(TX, TY + N * 0x14 - 0x96, TZ);
        UP_TO(0x46);
        break;
    case 0xBF:
        AT(X, Y, Z);
        LOOK(TX, N * TY - 0x96, TZ);
        UP_TO(0x50);
        break;
    case 0xC0:
        COME(X, Y, Z, 50, 0x1E);
        N = 0;
        break;
    case 0xC1: /* swings round the rider, then goes to a place */
        if (piece < 0x9A) {
            n = MUL(yaw, rcos(TIME * 0xC));
            if (r->switched != 0) {
                n += 0x7FF;
            }
            EYE(MIRROR * 0xBB8 + MUL(c->x, rsin(n)), Y - 0x96, MUL(c->x, rcos(n)) + 0x64);
            LOOK(SHAKE(c->tx, rcos(TIME * 0x30)), SHAKE(c->tx, rsin(TIME * 0x24)) - 0x96,
                 SHAKE(c->tz, rsin(TIME * 0x20)));
            N = 0;
            SAVE();
        } else {
            AT(PAN(SAVED_X, -(MIRROR * 0x394E4), 50, N), PAN(SAVED_Y, 0x414F7, 50, N),
               PAN(SAVED_Z, -0x37380, 50, N));
            UP_TO(0x32);
            LOOK(SHAKE(c->tx, rcos(TIME * 0x30)), SHAKE(c->tx - N / 2, rsin(TIME * 0x24)) - 0x96,
                 SHAKE(c->tz, rsin(TIME * 0x20)));
            PIECE(piece);
        }
        break;
    case 0xC2:
        EYE(X - PX, Y >= PY ? 0 : Y - PY, Z - PZ);
        N = 0;
        break;
    case 0xC3:
        COME(X, Y, Z, c->tx, N);
        if (N < TY) {
            N++;
        } else {
            *(s32 *)((u8 *)cam + 0x18) = 0;
        }
        *(s32 *)((u8 *)cam + 0x1C) = -0x96;
        *(s32 *)((u8 *)cam + 0x20) = 0;
        break;
    case 0xC4: /* back and forth between two places, in 45 steps */
    case 0xC5:
    case 0xC6:
        k = c->move == 0xC4 ? 0x5A : c->move == 0xC5 ? 0x2D : 0;
        if ((u32)(N - k) >= 0x2E) {
            N = k;
        }
        n = N % 45;
        AT(PAN(X, TX, 45, n), PAN(Y, TY, 45, n), PAN(Z, TZ, 45, n));
        UP_TO(k + 0x2C);
        LOOK(0, -0x96, 0);
        break;
    case 0xC7:
        if (Y >= PY) {
            EYE(X - PX, 0x7D0, Z - PZ);
            N = 0;
        } else {
            AT(X + TX * N, Y + TY * N + 0x7D0, Z + TZ * N);
            UP_TO(0x50);
        }
        ROLL = MUL(rsin(TIME * 0x1E), 0x1E) << 12;
        LOOK(0, -0x96, 0);
        break;
    case 0xC9:
        if (piece < 0x51) {
            EYE(X, Y, Z - PZ);
            N = 0;
        } else {
            EYE(X, Y - N * 100, Z - PZ - N * 0x50);
            UP_TO(0x78);
        }
        break;
    case 0xCA:
        AT(c->x, Y, Z);
        ROLL = MUL(rcos(N * 0x30), 0x1E) << 12;
        N = 1;
        break;
    case 0xCB:
        if (PY < Y) {
            EYE(X - PX, TY, Z);
            SAVED_Z = PZ;
        } else {
            EYE(X - PX, Y - PY + TY, SAVED_Z - PZ + Z);
        }
        LOOK(0, -0x96, 0);
        N = 0;
        break;
    case 0xCC:
        if (PX < -0x190) {
            AT(X, Y, Z);
        } else {
            AT(TX, TY, TZ);
        }
        LOOK(0, -0x96, 0);
        N = 0;
        break;
    case 0xCD:
        EYE((c->x - N * 10) * MIRROR - MUL(MIRROR * 0xBB8 - N * 6, rcos(N * 0x1E)), Y, Z + 0x12C);
        UP_TO(0x190);
        break;
    case 0xCE:
        EYE(X - PX, Y >= PY ? -0x96 : Y - PY - 0x96, Z - PZ);
        N = 0;
        break;
    case 0xCF:
        if (PY - ground < -0x190) {
            EYE(TX, TY, TZ);
            PIECE(piece);
        } else {
            AT(X, Y, Z);
            PIECE(c->piece);
        }
        LOOK(0, -0x96, 0);
        N = 0;
        break;
    case 0xD0:
        EYE(X, Y - PY + N * 0x3C, Z - PZ - N * 100);
        UP_TO(100);
        break;
    case 0xD2:
        n = N * 0x28;
        k = Z * N + TIME;
        EYE((MIRROR * 0x12C + MUL(rsin(n), 0x7D0) * rsin(k)) / 4096, Y - 0x96,
            (MUL(rcos(n), 0x7D0) * rcos(k) + 0x12C) / 4096 + 0xFA0);
        N++;
        break;
    case 0xD3:
        AT(X, Y + N * 0x28, Z);
        UP_TO(0x97);
        break;
    case 0xD5:
        if (piece < 0x17) {
            EYE(X, Y * N - 0x12C, Z - PZ);
            SAVE();
            UP_TO(100);
            PIECE(piece);
        } else {
            n = N - 100;
            AT(SAVED_X - MIRROR * (n * 0x28), SAVED_Y, SAVED_Z - n * 0x3C);
            UP_TO(200);
            PIECE(0x17);
        }
        break;
    case 0xD6:
        EYE(X - MUL(MIRROR, rcos(TIME * 0x14) * 0xBB8), Y, Z);
        N++;
        break;
    case 0xD7:
        AT(X + MUL(rcos(TIME * 8), 0x5DC), Y, Z - MUL(rcos(TIME * 0xC), 0x5DC));
        N = 0;
        break;
    case 0xD8:
        AT(X + MUL(rsin(TIME * 0x1C), 0x1770), Y, Z - MUL(rcos(TIME * 0x12), 0x9C4));
        N = 0;
        break;
    case 0xD9:
        EYE(X - PX, Y - PY + N, Z * N);
        if (piece != 0x14) {
            UP_TO(0xC9);
        }
        break;
    case 0xDA:
        EYE(N * X + 0x12C, N * Y - 0x2EE, N * Z - 0x12C);
        UP_TO(0x97);
        break;
    case 0xDB:
        if (N < 0x79) {
            n = N * N;
            EYE(n * X, n * Y - 0x96, n * Z - 0x12C);
            N++;
            SAVE();
        } else {
            STAY();
        }
        break;
    case 0xDC:
        EYE(X - PX - N * 0x32, Y - PY + N * 100, NEAR(Z, PZ, 50, N));
        N++;
        break;
    case 0xDD:
        EYE(X - PX, Y - PY + N * 100, NEAR(Z, PZ, 50, N));
        UP_TO(0x65);
        break;
    case 0xDE:
        EYE(N * 5 - MIRROR * 0xBB8, NEAR(Y, PY, 200, N) - 0xC8, NEAR(Z, PZ, 60, N));
        N++;
        break;
    }

    switch (c->look) {
    case 0: /* a fixed place */
        LOOK(TX - PX, TY - PY, TZ - PZ);
        break;
    case 7: /* a place beside the rider */
        LOOK(TX, TY - 0x96, TZ);
        break;
    /* shaking round the rider */
    case 12:
        LOOK(SHAKE(c->tx, rcos(TIME * 0x30)), SHAKE(c->ty, rsin(TIME * 0x24)) - 0x96,
             SHAKE(c->tz, rsin(TIME * 0x20)));
        break;
    case 13:
        LOOK(SHAKE(c->tx, rcos(TIME * 0x30)), c->ty + SHAKE(c->tx, rsin(TIME * 0x24)) - 0x96,
             SHAKE(c->tz, rsin(TIME * 0x20)));
        break;
    case 14:
        LOOK(SHAKE(c->tx, rcos(TIME * 0x30)), SHAKE(c->ty, rsin(TIME * 0x24)) - 0x96,
             c->tz + SHAKE(c->tx, rsin(TIME * 0x20)));
        break;
    case 15:
        LOOK(SHAKE(c->tx, rcos(TIME * 0x30)), SHAKE(c->ty, rsin(TIME * 0x24)) - 0x1C2,
             SHAKE(c->tz, rsin(TIME * 0x20)));
        break;
    }
    *(s32 *)((u8 *)cam + 0x1A8) = PX + EX;
    *(s32 *)((u8 *)cam + 0x1AC) = PY + EY;
    *(s32 *)((u8 *)cam + 0x1B0) = PZ + EZ;
    *(s32 *)((u8 *)cam + 0x28) = 0;
    TIME++;
    return i + 1;
}
#undef PX
#undef PY
#undef PZ
#undef EX
#undef EY
#undef EZ
#undef EYE
#undef LOOK
#undef ROLL
#undef AT
#undef PIECE
#undef SAVE
#undef STAY
#undef NEAR
#undef COME
#undef PAN
#undef UP_TO
#undef MUL
#undef SHAKE
#undef X
#undef Y
#undef Z
#undef TX
#undef TY
#undef TZ
#undef SAVED_X
#undef SAVED_Y
#undef SAVED_Z
#undef SAVED_PIECE
#undef SIDE
#undef KIND
#undef COUNT
#undef N
#undef TIME
#undef MIRROR
#undef TAPE

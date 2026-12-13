/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S8006865C_O;
typedef struct {
    u8 pad0[0x2C];
    s32 x, y, z;   /* 0x2C */
    u8 pad38[6];
    s16 air;
    u8 pad40[0x198];
    s16 roll, yaw, pitch;
    u8 pad1DE[0x4E6];
    s32 pose;
    u8 pad6C8[RIDER_TILT - 0x6C8];
    s16 tilt;
} S8006865C;
extern s32 Rider_PutOnGround();

/* Put the rider back to a state saved by Rider_SaveState2. -1 if done. */
s32 Rider_LoadState2(S8006865C *p, S8006865C_O *o) {
    if ((u16)o->d < 2) {
        return 0;
    }
    if (o->e != 0x80) {
        p->x += o->x;
        p->y += o->y;
        p->z += o->z;
        p->roll = o->a;
        p->yaw = o->b;
        p->pitch = 0;
        p->tilt = o->c;
        p->pose = o->d;
        p->air = o->e;
    } else {
        Rider_PutOnGround(p, o->c, o->x, 0, o->z);
        p->roll = o->a;
        p->yaw = o->b;
        p->pitch = 0;
        p->tilt = 0;
        p->pose = o->d;
        p->air = 0;
    }
    return -1;
}

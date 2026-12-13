typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S80069814_O;
typedef struct {
    u8 pad0[0x2C];
    s32 x, y, z;   /* 0x2C */
    u8 pad38[6];
    s16 air;
    u8 pad40[0x44];
    s32 ox, oy, oz; /* 0x84 */
    u8 pad90[0x148];
    s16 roll, yaw;
    u8 pad1DC[0x4E8];
    s32 pose;
    u8 pad6C8[0x5e8];
    s16 tilt;
} S80069814;

/* Short summary of the rider's state */
void Rider_SaveState(S80069814 *p, S80069814_O *o) {
    o->x = p->x - p->ox;
    o->y = p->y - p->oy;
    o->z = p->z - p->oz;
    o->a = p->roll;
    o->b = p->yaw;
    o->c = p->tilt;
    o->d = p->pose;
    o->e = p->air;
}

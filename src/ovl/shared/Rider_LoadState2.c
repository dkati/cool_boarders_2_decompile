/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S8006865C_O;
extern s32 Rider_PutOnGround();

/* Put the rider back to a state saved by Rider_SaveState2. -1 if done. */
s32 Rider_LoadState2(Rider *p, S8006865C_O *o) {
    if ((u16)o->d < 2) {
        return 0;
    }
    if (o->e != 0x80) {
        p->now.pos[0] += o->x;
        p->now.pos[1] += o->y;
        p->now.pos[2] += o->z;
        p->turn.vx = o->a;
        p->turn.vy = o->b;
        p->turn.vz = 0;
        p->tilt = o->c;
        p->figure.pose = o->d;
        p->now.air = o->e;
    } else {
        Rider_PutOnGround(p, o->c, o->x, 0, o->z);
        p->turn.vx = o->a;
        p->turn.vy = o->b;
        p->turn.vz = 0;
        p->tilt = 0;
        p->figure.pose = o->d;
        p->now.air = 0;
    }
    return -1;
}

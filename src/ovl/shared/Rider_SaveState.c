typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S80069814_O;

/* Short summary of the rider's state */
void Rider_SaveState(Rider *p, S80069814_O *o) {
    o->x = p->now.pos[0] - p->last.pos[0];
    o->y = p->now.pos[1] - p->last.pos[1];
    o->z = p->now.pos[2] - p->last.pos[2];
    o->a = p->turn.vx;
    o->b = p->turn.vy;
    o->c = p->tilt;
    o->d = p->figure.pose;
    o->e = p->now.air;
}

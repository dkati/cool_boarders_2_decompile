/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S800685E4_O;

/* Short summary of the rider's state */
void Rider_SaveState2(Rider *p, S800685E4_O *o) {
    o->x = p->now.pos[0] - p->last.pos[0];
    o->y = p->now.pos[1] - p->last.pos[1];
    o->z = p->now.pos[2] - p->last.pos[2];
    o->a = p->turn.vx;
    o->b = p->turn.vy;
    o->c = p->tilt;
    o->d = p->figure.pose;
    o->e = p->now.air;
}

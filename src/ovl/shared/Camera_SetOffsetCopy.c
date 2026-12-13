/* Same as Camera_SetOffset (a second copy in the original) */
void Camera_SetOffsetCopy(Rider *a, s32 *v) {
    Camera *b = a->camera;

    b->coord.coord.t[0] = v[0] - a->now.pos[0];
    b->coord.coord.t[1] = v[1] - a->now.pos[1] - a->camera->dist;
    {
        s32 z = v[2] - a->now.pos[2];
        b->coord.super = 0;
        b->coord.flag = 0;
        b->coord.coord.t[2] = z;
    }
}

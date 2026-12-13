
void Camera_LookDown(Rider *obj) {
    Camera *c = obj->camera;

    c->coord.coord = g_IdentityMatrix;
    RotMatrixX(0x400, &c->coord.coord);
    c->coord.coord.t[1] = -1000;
    c->coord.super = 0;
    c->coord.flag = 0;
    c->piece = obj->now.piece;
}

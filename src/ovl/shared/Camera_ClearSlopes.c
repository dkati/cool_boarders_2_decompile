
void Camera_ClearSlopes(Rider *obj) {
    Camera *p = obj->camera;
    s32 *b = p->slopesSide;
    s32 *a = p->slopesAhead;
    s32 i;

    for (i = 0; i < 16; i++) {
        *a = 0;
        *b = 0;
        b++;
        a++;
    }
}

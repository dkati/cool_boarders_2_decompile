
/* Add a point to a 4-entry ring buffer */
void Camera_AddPoint(Camera *a, s32 *v) {
    s32 i;

    i = a->newest + 1;
    i = (i < 4) ? i : 0;
    a->newest = i;
    a->points[i].pos[0] = v[0];
    a->points[i].pos[1] = v[1];
    a->points[i].pos[2] = v[2];
}


/* Point the camera from its own position at v, relative to obj */
void Camera_LookAt(Rider *obj, s32 *v) {
    Camera *c = obj->camera;

    c->from[0] = c->eye[0] - obj->now.pos[0];
    c->from[1] = c->eye[1] - obj->now.pos[1];
    c->from[2] = c->eye[2] - obj->now.pos[2];
    c->at[0] = v[0] - obj->now.pos[0];
    c->at[1] = v[1] - obj->now.pos[1] - 150;
    c->at[2] = v[2] - obj->now.pos[2];
}

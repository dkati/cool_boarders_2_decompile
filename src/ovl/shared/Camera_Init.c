extern s32 g_NearestWanted;
extern void Camera_SetView();

void Camera_Init(Rider *obj) {
    Camera *cam = obj->camera;

    g_NearestWanted = 0;
    GsInitCoordinate2(NULL, &cam->coord);
    Camera_SetView(obj, 0);
    GsSetRefView2(cam->from);
}

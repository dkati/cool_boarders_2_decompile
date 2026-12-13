typedef struct {
    u8 pad0[0x6D8];
    u8 *camera; /* camera block: GsRVIEW2 at 0xC, GsCOORDINATE2 at 0x34 */
} S80064094;
extern s32 sd_comb_800A5EF8;
extern void Camera_SetView();

void Camera_Init(S80064094 *obj) {
    u8 *cam = obj->camera;

    sd_comb_800A5EF8 = 0;
    GsInitCoordinate2(NULL, cam + 0x34);
    Camera_SetView(obj, 0);
    GsSetRefView2(cam + 0xC);
}

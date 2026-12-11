typedef struct {
    u8 pad0[0xC];
    s32 vpx, vpy, vpz; /* 0x0C: GsRVIEW2 view point */
    s32 vrx, vry, vrz; /* 0x18: reference point */
    u8 pad24[0x184];
    s32 x, y, z;       /* 0x1A8 */
} S80061AFC_C;
typedef struct {
    u8 pad0[0x2C];
    s32 x, y, z;
    u8 pad38[0x6A0];
    S80061AFC_C *cam;
} S80061AFC;

/* Point the camera from its own position at v, relative to obj */
void s_comb_80061AFC(S80061AFC *obj, s32 *v) {
    S80061AFC_C *c = obj->cam;

    c->vpx = c->x - obj->x;
    c->vpy = c->y - obj->y;
    c->vpz = c->z - obj->z;
    c->vrx = v[0] - obj->x;
    c->vry = v[1] - obj->y - 150;
    c->vrz = v[2] - obj->z;
}

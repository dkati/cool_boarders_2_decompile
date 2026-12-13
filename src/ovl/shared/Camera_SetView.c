/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern void GsSetProjection();
#ifdef OVL_VS
extern s32 g_SplitKind; /* 1: the screen is not split */
#define VIEW_FAR 0x190
#define VIEW_Z 0x249
#else
#define VIEW_FAR 0x15E
#define VIEW_Z 0x200
#endif

#ifdef NON_MATCHING
/* Set the rider's camera to view 0-6: 0 and 4 behind him, 1 from the front
   (or his eyes), 5 standing still where he was. Only the player's rider sets
   the projection. */
void Camera_SetView(Rider *r, u32 view) {
    Camera *c = r->camera;
    s32 player = r->who <= 0;

    if (view > 6) {
        return;
    }
    c->view = view;
    c->projection = view == 5 ? 0x258 : view == 6 ? 0xFA : 0x96;
    c->dist = view == 1 ? 0xFA : VIEW_FAR;
    c->height = view == 1 ? 0xFA : 0xC8;
    c->from[0] = 0;
    c->from[1] = 0;
    c->from[2] = view == 1 ? 0 : view == 6 ? VIEW_Z * 2 : VIEW_Z;
    c->at[0] = 0;
    c->at[1] = 0;
    c->at[2] = view == 1 ? -VIEW_Z : 0;
    c->roll = 0;
    c->super = TO32(&c->coord);
    if (view == 5) {
        c->from[0] = r->piecePos[0];
        c->from[1] = (r->piecePos[1] + r->now.pos[1]) >> 1;
        c->from[2] = r->piecePos[2];
        c->super = 0;
    }
    if (player) {
        GsSetProjection(c->projection);
    }
    if (view == 5 || view == 2) {
        c->turnX = 0;
        c->turnY = 0;
        c->turnZ = 0;
    }
#ifdef OVL_VS
    if (view != 1) {
        c->dist = g_SplitKind == 1 ? 0x190 : 0xFA;
        c->back = -c->dist;
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_SetView);
#endif
#undef VIEW_FAR
#undef VIEW_Z

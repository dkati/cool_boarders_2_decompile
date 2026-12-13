/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    s16 unk0;     /* the view */
    s16 pad2[4];
    u16 proj;     /* 0xA, projection distance */
    s32 from[3];  /* 0xC */
    s32 at[3];    /* 0x18 */
    s32 turn;     /* 0x24 */
    void *super;  /* 0x28, what the view is fixed to */
    s16 unk2C, unk2E, unk30, unk32;
    u8 base[0x50]; /* 0x34, a coordinate system */
    s16 dist;     /* 0x84 */
    s16 height;   /* 0x86 */
    u8 pad88[0x94];
    s32 back;     /* 0x11C */
} S80060940;
extern void GsSetProjection();
#ifdef OVL_VS
extern s32 D_800A3234; /* 1: the screen is not split */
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
void Camera_SetView(u8 *r, u32 view) {
    S80060940 *c = *(S80060940 **)(r + RIDER_CAMERA);
    s32 player = *(s8 *)(r + RIDER_WHO) <= 0;

    if (view > 6) {
        return;
    }
    c->unk0 = view;
    c->proj = view == 5 ? 0x258 : view == 6 ? 0xFA : 0x96;
    c->dist = view == 1 ? 0xFA : VIEW_FAR;
    c->height = view == 1 ? 0xFA : 0xC8;
    c->from[0] = 0;
    c->from[1] = 0;
    c->from[2] = view == 1 ? 0 : view == 6 ? VIEW_Z * 2 : VIEW_Z;
    c->at[0] = 0;
    c->at[1] = 0;
    c->at[2] = view == 1 ? -VIEW_Z : 0;
    c->turn = 0;
    c->super = c->base;
    if (view == 5) {
        c->from[0] = *(s32 *)(r + 4);
        c->from[1] = (*(s32 *)(r + 8) + *(s32 *)(r + 0x30)) >> 1;
        c->from[2] = *(s32 *)(r + 0xC);
        c->super = NULL;
    }
    if (player) {
        GsSetProjection(c->proj);
    }
    if (view == 5 || view == 2) {
        c->unk2C = 0;
        c->unk2E = 0;
        c->unk30 = 0;
    }
#ifdef OVL_VS
    if (view != 1) {
        c->dist = D_800A3234 == 1 ? 0x190 : 0xFA;
        c->back = -c->dist;
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Camera_SetView);
#endif
#undef VIEW_FAR
#undef VIEW_Z

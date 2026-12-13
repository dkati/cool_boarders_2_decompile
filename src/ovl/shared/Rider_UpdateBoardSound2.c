/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    u8 pad0[0x96];
    s16 lastAir;
    u8 pad98[0xB0];
    s32 unk148;
    u8 pad14C[0x8E];
    s16 yaw;
    u8 pad1DC[0x4FC];
    u16 *camera;
    u8 pad6DC[0x48];
    s32 edgeHeld;
    u8 pad728[6];
    s16 snow;
    u8 pad730[RIDER_VELOCITY - 0x730];
    s32 dx;
    s32 pad;
    s32 dz;
} S8005E700;
extern s32 BoardSound_Update();

#ifdef NON_MATCHING
/* The sound of the board: which way it slides against its speed (dx, dz), whether
   it is on the ground, and the snow it is on */
void Rider_UpdateBoardSound2(S8005E700 *p, s32 a1) {
    s16 b = p->snow;
    s32 c = p->edgeHeld;
    s32 on = -(p->lastAir == 0);
    s32 ang = ((ratan2(-p->dx, -p->dz) - p->yaw) << 20) >> 20;

    switch (g_Race->course) {
    case 3:
    case 5:
    case 9:
        if (p->unk148 == -1 && on == p->unk148) {
            b = 4;
        }
        break;
    }
    if ((u32)(*p->camera - 3) < 2) {
        on = 0;
    }
    BoardSound_Update(a1, (s16)ang, on, b, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_UpdateBoardSound2);
#endif

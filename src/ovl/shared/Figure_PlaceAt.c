typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    u8 pad20[0x28];
    s32 unk48; /* the coordinate system it hangs on (4-byte pointer) */
} S8006009C_C;
typedef struct {
    s32 x, y, z;
} Vec3;
typedef struct {
    Vec3 pos;
    s32 unkC;
    u8 pad10[0x4DC];
    s16 rootTurned;
    s16 pad4EE;
    S8006009C_C *root;
} S8006009C_A;
typedef struct {
    u8 pad0[0x70];
    Vec3 pos;  /* 0x70 */
    s32 unk7C;
    u8 pad80[0x1200];
    S8006009C_C *unk1280;
    u16 unk1284;
} S8006009C_B;

void Figure_PlaceAt(S8006009C_A *a, S8006009C_B *b, void *coord) {
    a->pos = b->pos;
    a->unkC = b->unk7C;
    a->rootTurned = b->unk1284;
    a->root = b->unk1280;
    a->root->unk1C = a->rootTurned;
    a->root->unk48 = TO32(coord);
}

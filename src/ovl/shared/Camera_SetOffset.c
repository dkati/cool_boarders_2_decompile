typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    u8 pad38[0x14];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 pad58[0x24];
    s32 unk7C;
    u8 pad80[4];
    s16 unk84;
} S80061A64_B;
typedef struct {
    u8 pad0[0x2C];
    s32 unk2C, unk30, unk34;
    u8 pad38[0x6A0];
    S80061A64_B *camera;
} S80061A64_A;

/* Set the offset of a.camera from a's position to point v */
void Camera_SetOffset(S80061A64_A *a, s32 *v) {
    S80061A64_B *b = a->camera;

    b->unk4C = v[0] - a->unk2C;
    b->unk50 = v[1] - a->unk30 - a->camera->unk84;
    {
        s32 z = v[2] - a->unk34;
        b->unk7C = 0;
        b->unk34 = 0;
        b->unk54 = z;
    }
}

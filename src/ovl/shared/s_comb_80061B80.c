typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    MATRIX m;      /* 0x38 */
    u8 pad58[0x24];
    s32 unk7C;
    u8 pad80[0x124];
    s32 unk1A4;
} S80061B80_C;
typedef struct {
    u8 pad0[0x3C];
    s16 unk3C;
    u8 pad3E[0x69A];
    S80061B80_C *cam;
} S80061B80;
extern MATRIX D_80058E20;

void s_comb_80061B80(S80061B80 *obj) {
    S80061B80_C *c = obj->cam;

    c->m = D_80058E20;
    RotMatrixX(0x400, &c->m);
    c->m.t[1] = -1000;
    c->unk7C = 0;
    c->unk34 = 0;
    c->unk1A4 = obj->unk3C;
}

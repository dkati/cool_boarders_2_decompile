/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S800685E4_O;
typedef struct {
    u8 pad0[0x2C];
    s32 x, y, z;   /* 0x2C */
    u8 pad38[6];
    s16 unk3E;
    u8 pad40[0x44];
    s32 ox, oy, oz; /* 0x84 */
    u8 pad90[0x148];
    s16 unk1D8, unk1DA;
    u8 pad1DC[0x4E8];
    s32 unk6C4;
    u8 pad6C8[RO(0xCB0) - 0x6C8];
    s16 unkCA8;
} S800685E4;

/* Short summary of the rider's state */
void s_bp_800685E4(S800685E4 *p, S800685E4_O *o) {
    o->x = p->x - p->ox;
    o->y = p->y - p->oy;
    o->z = p->z - p->oz;
    o->a = p->unk1D8;
    o->b = p->unk1DA;
    o->c = p->unkCA8;
    o->d = p->unk6C4;
    o->e = p->unk3E;
}

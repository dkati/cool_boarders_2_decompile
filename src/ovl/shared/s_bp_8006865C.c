/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    s16 x, y, z, a, b, c, d, e;
} S8006865C_O;
typedef struct {
    u8 pad0[0x2C];
    s32 x, y, z;   /* 0x2C */
    u8 pad38[6];
    s16 unk3E;
    u8 pad40[0x198];
    s16 unk1D8, unk1DA, unk1DC;
    u8 pad1DE[0x4E6];
    s32 unk6C4;
    u8 pad6C8[RO(0xCB0) - 0x6C8];
    s16 unkCA8;
} S8006865C;
extern s32 s_comb_80069ACC();

/* Put the rider back to a state saved by s_bp_800685E4. -1 if done. */
s32 s_bp_8006865C(S8006865C *p, S8006865C_O *o) {
    if ((u16)o->d < 2) {
        return 0;
    }
    if (o->e != 0x80) {
        p->x += o->x;
        p->y += o->y;
        p->z += o->z;
        p->unk1D8 = o->a;
        p->unk1DA = o->b;
        p->unk1DC = 0;
        p->unkCA8 = o->c;
        p->unk6C4 = o->d;
        p->unk3E = o->e;
    } else {
        s_comb_80069ACC(p, o->c, o->x, 0, o->z);
        p->unk1D8 = o->a;
        p->unk1DA = o->b;
        p->unk1DC = 0;
        p->unkCA8 = 0;
        p->unk6C4 = o->d;
        p->unk3E = 0;
    }
    return -1;
}

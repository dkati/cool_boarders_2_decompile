/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    u8 pad0[0x96];
    s16 unk96;
    u8 pad98[0xB0];
    s32 unk148;
    u8 pad14C[0x8E];
    s16 unk1DA;
    u8 pad1DC[0x4FC];
    u16 *unk6D8;
    u8 pad6DC[0x48];
    s32 unk724;
    u8 pad728[6];
    s16 unk72E;
    u8 pad730[RO(0x48E8) - 0x730];
    s32 dx;
    s32 pad;
    s32 dz;
} S8005E700;
extern s32 BoardSound_Update();

#ifdef NON_MATCHING
/* Show the direction arrow towards the target (dx, dz) */
void s_bp_8005E700(S8005E700 *p, s32 a1) {
    s16 b = p->unk72E;
    s32 c = p->unk724;
    s32 on = -(p->unk96 == 0);
    s32 ang = ((ratan2(-p->dx, -p->dz) - p->unk1DA) << 20) >> 20;

    switch (sd_comb_800A5D5C->unk14) {
    case 3:
    case 5:
    case 9:
        if (p->unk148 == -1 && on == p->unk148) {
            b = 4;
        }
        break;
    }
    if ((u32)(*p->unk6D8 - 3) < 2) {
        on = 0;
    }
    BoardSound_Update(a1, (s16)ang, on, b, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005E700);
#endif

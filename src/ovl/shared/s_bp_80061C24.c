/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    u8 pad0[RO(0xC38)];
    s32 *unkC30;
    u8 padC34[RO(0x48DC) - RO(0xC3C)];
    s32 unk48D4;
} S80061C24;
extern s32 sd_bp_80095A08;
extern s32 sd_bp_80095A0C;

void s_bp_80061C24(S80061C24 *p, s32 alt) {
    s32 v;

    if (alt != 0) {
        v = -sd_bp_80095A0C;
    } else {
        v = -sd_bp_80095A08;
    }
    v *= *p->unkC30 >> 6;
    p->unk48D4 += v / 64;
}

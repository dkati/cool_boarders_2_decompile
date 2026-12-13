/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    u8 pad0[RIDER_SKILLS];
    s32 *skills;
    u8 padC34[(RIDER_PUSH + 0x4) - RIDER_SIDE_HELD];
    s32 pushY;
} S80061C24;
extern s32 g_JumpPower2;
extern s32 g_JumpPowerTrick2;

void Rider_JumpUp2(S80061C24 *p, s32 alt) {
    s32 v;

    if (alt != 0) {
        v = -g_JumpPowerTrick2;
    } else {
        v = -g_JumpPower2;
    }
    v *= *p->skills >> 6;
    p->pushY += v / 64;
}

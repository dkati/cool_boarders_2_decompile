typedef struct {
    u8 pad0[0xc38];
    s32 *skills;
    u8 padC3C[0x3ca0];
    s32 pushY;
} S80062C94;
extern s32 g_JumpPower;
extern s32 g_JumpPowerTrick;

void Rider_JumpUp(S80062C94 *p, s32 alt) {
    s32 v;

    if (alt != 0) {
        v = -g_JumpPowerTrick;
    } else {
        v = -g_JumpPower;
    }
    v *= *p->skills >> 6;
    p->pushY += v / 64;
}

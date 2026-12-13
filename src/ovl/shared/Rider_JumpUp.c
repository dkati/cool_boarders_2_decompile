extern s32 g_JumpPower;
extern s32 g_JumpPowerTrick;

void Rider_JumpUp(Rider *p, s32 alt) {
    s32 v;

    if (alt != 0) {
        v = -g_JumpPowerTrick;
    } else {
        v = -g_JumpPower;
    }
    v *= *(s32 *)p->skills >> 6;
    p->push[1] += v / 64;
}

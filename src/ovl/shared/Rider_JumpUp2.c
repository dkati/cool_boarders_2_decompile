/* for: bp hp omt sbc1 sbc2 tm */
extern s32 g_JumpPower2;
extern s32 g_JumpPowerTrick2;

void Rider_JumpUp2(Rider *p, s32 alt) {
    s32 v;

    if (alt != 0) {
        v = -g_JumpPowerTrick2;
    } else {
        v = -g_JumpPower2;
    }
    v *= *(s32 *)p->skills >> 6;
    p->push[1] += v / 64;
}

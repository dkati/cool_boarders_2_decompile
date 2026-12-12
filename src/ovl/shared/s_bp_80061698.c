/* for: bp hp omt sbc1 sbc2 tm */
#define W(o) (*(s32 *)(r + (o)))
extern long SquareRoot12(long v);

#ifdef NON_MATCHING
/* Slow the rider down to its top speed: to half of it when `slow`, to a
   standstill in a fall (W(0x738): kinds 1 and 2 slide, 3 and 4 stop four
   times as hard with `keys`). Far above the top speed it goes step by
   step. `brake`: lose speed in any case. a4 and a5 are not used. */
void s_bp_80061698(u8 *r, s32 brake, s32 slow, s32 keys, s32 a4, s32 a5) {
    s32 top = W(0x6FC);
    s32 step = 0x62;
    s32 vx, vz, v, a, b;

    if (slow != 0) {
        top >>= 1;
    } else if (W(RO(0xC5C)) < 0 && brake == 0) {
        top = top * *(s16 *)(*(u8 **)(r + RO(0xC38)) + 0xE) / 100;
    }
    vx = W(RO(0x48E8)) >> 6;
    vz = W(RO(0x48F0)) >> 6;
    v = SquareRoot12(vx * vx + vz * vz);
    if (W(0x738) != 0) {
        switch (W(0x734)) {
        case 3:
        case 4:
            top = 0;
            step = W(RO(0x48FC)) * (keys != 0 ? 4 : 1) / 100;
            break;
        default:
            if (v < 0x3983) {
                break;
            }
        case 1:
        case 2:
            top = 0;
            step = W(RO(0x48FC)) / 100;
            break;
        }
    }
    if (v < top && brake == 0) {
        return;
    }
    if (v - top >= 0x5C1) {
        W(RO(0x48D8)) = 0;
        W(RO(0x48E0)) = 0;
        top = v - (slow != 0 ? step * 8 : step);
    } else if (brake != 0) {
        top = v - 0x170;
    }
    a = v >> 6;
    b = top >> 6;
    if (a > 0 && b > 0) {
        W(RO(0x48E8)) = W(RO(0x48E8)) * b / a;
        W(RO(0x48F0)) = W(RO(0x48F0)) * b / a;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80061698);
#endif
#undef W

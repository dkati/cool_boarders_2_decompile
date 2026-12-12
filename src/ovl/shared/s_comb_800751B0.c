/* for: comb free hp vs */
#ifdef OVL_HP
#define RI_SPEED s_bp_800612DC
#define RI_GROUND s_bp_8006B29C
#define RI_STEER s_bp_80061698
#define RI_FEET s_bp_8006391C
#define RI_FOLLOW s_bp_80060464
#else
#define RI_SPEED s_comb_800622D8
#define RI_GROUND s_comb_8006CB0C
#define RI_STEER s_comb_80062694
#define RI_FEET s_comb_80064984
#define RI_FOLLOW s_comb_80061440
#endif
extern u16 sd_comb_8009FF62;
extern long SquareRoot12();
extern long catan();
extern void RI_SPEED();
extern void RI_STEER();
extern void RI_GROUND();
extern void RI_FEET();
extern void RI_FOLLOW();
extern void s_comb_800756DC();
extern void s_comb_80065968();
extern void s_comb_80060940();
extern s32 s_comb_80069ACC();
extern void s_comb_8007A218();
extern void s_comb_8007ABC8();
extern void s_comb_80061A64();
extern void s_comb_80061AB0();
extern void s_comb_80061AFC();

#ifdef NON_MATCHING
/* One frame of a rider that fell: keep moving and turning, run the
   camera, count 0x48BC down (fading out over the last 30 frames), and at
   0 put the rider back at the respawn spot for its triangle */
void s_comb_800751B0(u8 *r, s32 pad) {
    s32 vx = *(s32 *)(r + RO(0x48E8)) >> 6;
    s32 vz = *(s32 *)(r + RO(0x48E8) + 8) >> 6;
    s8 hold = r[RO(0x491E)];
    u8 *cam = *(u8 **)(r + 0x6D8);
    s32 keys = *(s32 *)(r + 0x28) ^ *(s32 *)(r + 0x80);
    s32 *pos = (s32 *)(r + 0x2C);
    s32 *prev = (s32 *)(r + 0x84);
    s32 t, v, i, n, flag, ang;
    s16 *e;
    s16 *spots = (s16 *)sd_comb_800A4CB0; /* respawn spots: key, tri, slot, angle, x, z */
    u8 *rec;

    *(s32 *)(r + RO(0x48E8) + 0x10) = SquareRoot12(vx * vx + vz * vz);
    RI_SPEED(r);
    RI_STEER(r, *(s16 *)(r + 0x96), -1, keys & (sd_comb_8009FF62 << (pad * 16)), 0, 0);
    RI_GROUND(r);
    v = *(s16 *)(r + RO(0xC54)) + 7;
    *(s32 *)(r + 0x6C4) = v;
    s_comb_80065968(r + 0x1E4, v, 2, 0);
    switch (*(s16 *)(cam + 2)) {
    case 1:
        s_comb_80061AB0(r, r + RO(0x48C4));
        break;
    case 5:
        s_comb_80061AFC(r, r + RO(0x48C4));
        break;
    default:
        s_comb_80061A64(r, r + RO(0x48C4));
        break;
    }
    if (*(s32 **)(cam + 0x28) != NULL) { /* empty in view 5; the PS1 wrote to address 0 */
        **(s32 **)(cam + 0x28) = 0;
    }
    t = --*(s32 *)(r + RO(0x48BC));
    if (t < 30 && hold <= 0 && (s8)r[RO(0x491E)] <= 0) {
        v = ((40 - t) << 8) / 40;
        r[0x7AC] = v < 0x100 ? v : 0xFF;
    }
    if (*(s32 *)(r + RO(0x48BC)) == 0) {
        RI_FEET(r, *(s16 *)(r + RO(0xC54)));
        s_comb_80060940(r, 4);
        for (i = 0; spots[i * 6] >= 0; i++) {
            if (*(s32 *)(r + RO(0x48D4)) == spots[i * 6]) {
                break;
            }
        }
        e = spots + i * 6;
        if (e[0] >= 0) {
            n = e[1];
            if (n < 0) {
                n = (s16)*(s32 *)(r + RO(0x48D4));
            }
            s_comb_80069ACC(r, n, e[4], 0, e[5]);
            ang = e[3];
            if (*(s16 *)(r + RO(0xC54)) != 0) {
                ang += 0x800;
            }
            *(s16 *)(r + 0x1DA) = ang;
            *(s16 *)(r + 0x72C) = (s8)e[2];
        } else {
            s_comb_80069ACC(r, *(s32 *)(r + RO(0x48D4)), 0, 0, 0);
        }
        *(s32 *)(r + 0x6C8) = -1;
        *(s32 *)(r + 0x6C4) = *(s16 *)(r + RO(0xC54)) + 0x24;
        ang = *(s16 *)(r + 0x1DA);
        v = (catan(0x800) * 3600) >> 12;
        if (*(s16 *)(r + RO(0xC54)) != 0) {
            ang += 0x800;
        }
        s_comb_800607B4((void *)cam, v, ang, pos[0], pos[1], pos[2]);
        for (n = 0; n < 4; n++) {
            RI_FOLLOW(r, 0, 0);
        }
        *(s16 *)(r + 0x96) = 0;
        if (*(s32 *)(r + RO(0x850) + 0x3C) != 0) {
            s16 k = *(s16 *)(r + RO(0x850) + 0x3A);
            *(s32 *)(r + RO(0x850) + 0x3C) = 0;
            rec = *(u8 **)(r + RO(0x850));
            if (k < *(s16 *)(r + RO(0x850) + 0x38) && rec != NULL) {
                *(s32 *)(rec + k * 0x34 + 0x28) = *(s32 *)(r + RO(0x850) + 0x2C);
                *(s32 *)(rec + *(s16 *)(r + RO(0x850) + 0x3A) * 0x34 + 0x2C) = *(s32 *)(r + RO(0x850) + 0x30);
                (*(s16 *)(r + RO(0x850) + 0x3A))++;
            }
        }
        s_comb_800756DC(r, pad, i);
        s_comb_8007ABC8(*(void **)(r + RO(0x4914)));
    }
#if !defined(OVL_HP) && !defined(OVL_VS)
    if (*(s16 *)(r + 0x3E) == 0 || *(s16 *)(r + 0x3E) < 0) {
        flag = 1;
    } else {
        flag = *(s16 *)(r + 0x3E) >= 3;
    }
    s_comb_8007A218(*(void **)(r + RO(0x4914)), pos[0] - prev[0], pos[1] - prev[1], pos[2] - prev[2], flag);
#endif
    n = *(s32 *)(r + RO(0xCBC));
    if (n < 7500) {
        *(s32 *)(r + RO(0xCBC)) = n + 1;
        *(s16 *)(r + RO(0xE20) + n * 2) = *(s32 *)(r + 0x28);
    }
    for (i = 0; i < 2; i++) {
        s32 *d = (s32 *)(r + 0xD8 - i * 0x58);
        s32 *s = (s32 *)(r + 0x80 - i * 0x58);
        for (n = 0; n < 10; n++) {
            d[n] = s[n];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800751B0);
#endif
#undef RI_SPEED
#undef RI_GROUND
#undef RI_STEER
#undef RI_FEET
#undef RI_FOLLOW

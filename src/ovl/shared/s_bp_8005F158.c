/* for: bp hp omt sbc1 sbc2 tm */
extern s32 sd_comb_800A5AE8;
extern s16 s_comb_80065BA8();
extern void s_comb_80064094();
extern void s_comb_8006009C();
extern s16 s_comb_8007F134(s16 i, s16 j, s16 k, VECTOR *out, s16 flip);
extern void s_comb_8007ABC8();
extern s32 s_comb_80069ACC();
extern void s_comb_80064418();
extern void s_bp_8006391C();

#ifdef NON_MATCHING
/* (Re)start the rider from a start record: copy its settings, reset the
   camera and the model. from == -1 places the rider on the course line
   (position along triangle `tri`, moving downhill at the start speed),
   else at rest. reset == -1 also clears the ground queries and motion
   states and either drops the rider at the spot or, for a fixed start,
   puts it on its start line. */
void s_bp_8005F158(u8 *r, u8 *rec, s32 reset, s32 from) {
    s16 tri = *(s16 *)(rec + 0);
    void *cam = *(void **)(r + 0x6D8);
    u8 *ln = r + 0x6DC;
    s16 *t = (s16 *)(sd_comb_800A5AE8 + tri * 0x38);
    s32 ang = (*(s16 *)(r + RO(0xC54)) != 0) << 11;
    s32 spd = 0;
    VECTOR pos, vel;
    s32 i, n, k;
    u8 *m;

    *(u8 **)(r + RO(0x4920)) = rec;
    *(s32 *)(r + RO(0xC38)) = *(s32 *)(rec + 0x54);
    *(s16 *)(r + RO(0x491C)) = *(s16 *)(rec + 0x58);
    *(u8 *)(r + RO(0x491C) + 2) = rec[0x5A];
    *(u8 *)(r + RO(0x491C) + 3) = rec[0x5B];
    *(s32 *)(r + 0x720) = 0;
    *(s32 *)(r + 0x724) = 0;
    *(s16 *)(r + 0x72C) = 0;
    *(s32 *)(r + 0x6DC) = *(s32 *)(rec + 4);
    *(s16 *)(r + 0x72E) = s_comb_80065BA8(ln, 0, sd_comb_800A5AE8);
    s_comb_80064094((void *)r);
    s_comb_800607B4(cam, 0, 0, 0, 0, 0);
    *(s16 *)((u8 *)cam + 6) = 0;
    *(s16 *)((u8 *)cam + 8) = -1;
    *(s16 *)((u8 *)cam + 2) = 0;
    *(s16 *)((u8 *)cam + 4) = 0;
    *(s32 *)((u8 *)cam + 0x1A4) = tri;
    *(s32 *)((u8 *)cam + 0x1A8) = 0;
    *(s32 *)((u8 *)cam + 0x1AC) = 0;
    *(s32 *)((u8 *)cam + 0x1B0) = 0;
    s_comb_8006009C((void *)(r + 0x1E4), (void *)rec, (s32)(r + RO(0xC60)));
    *(s32 *)(r + 0x6C4) = 1;
    if (from == -1) {
        n = -1;
        for (i = 0; i < 3; i++) {
            if (n < t[6 + i]) {
                n = t[6 + i];
            }
        }
        ang = s_comb_8007F134(rec[3], tri, n, &pos, (s16)sd_comb_8009A4FC);
        pos.vy = 0;
        pos.vx -= ((s32 *)t)[0];
        pos.vz -= ((s32 *)t)[2];
        spd = *(s32 *)(ln + 0x20);
        k = -(spd >> 6);
        vel.vx = k * (rsin(ang) >> 6);
        vel.vy = 0;
        vel.vz = k * (rcos(ang) >> 6);
        vel.pad = 0;
        if (*(s16 *)(r + 0x3E) == 0) {
            vel.vy = *(s32 *)(r + RO(0x48E8) + 4);
        }
        if (*(s16 *)(r + RO(0xC54)) != 0) {
            ang = ((ang + 0x800) << 20) >> 20;
        }
    } else {
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        pos.pad = 0;
        vel = pos;
    }
    if (reset == -1) {
        s_comb_8007ABC8(*(void **)(r + RO(0x4914)));
        *(s32 *)(r + 0x138) = 0x800;
        *(s16 *)(r + 0x144) = -1;
        *(s32 *)(r + 0x130) = 0;
        *(s32 *)(r + 0x134) = 0;
        *(s32 *)(r + 0x13C) = 0;
        *(s16 *)(r + 0x146) = 2;
        *(s32 *)(r + 0x17C) = 0;
        *(s32 *)(r + 0x148) = 0;
        *(s32 *)(r + 0x184) = 0;
        *(s32 *)(r + 0x180) = 0;
        for (i = 0; i < 3; i++) {
            m = r + i * 0x58;
            *(s32 *)(m + 0x28) = 0;
            *(s32 *)(m + 0x2C) = 0;
            *(s32 *)(m + 0x30) = 0x800;
            *(s32 *)(m + 0x34) = 0;
            *(s16 *)(m + 0x3C) = -1;
            *(s16 *)(m + 0x3E) = 2;
            *(s32 *)(m + 0x74) = 0;
            *(s32 *)(m + 0x40) = 0;
            *(s32 *)(m + 0x7C) = 0;
            *(s32 *)(m + 0x78) = 0;
        }
        if (*(s16 *)(rec + 0x64) < 0) {
            s_comb_80069ACC(r, *(s16 *)(rec + 0), (s16)pos.vx, (s16)pos.vy, (s16)pos.vz);
            for (i = 0; i < 0x58 / 4; i++) {
                ((s32 *)(r + 0x80))[i] = ((s32 *)(r + 0x28))[i];
            }
        } else {
            /* the PS1 code passes a 4th argument, 0x800, that the callee ignores */
            s_comb_80064418((void *)r, sd_comb_800A5D5C->unk14,
                            (*(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x58) % 2) != 0 ? -1 : 1);
        }
    }
    s_bp_8006391C((void *)r, *(s16 *)(r + RO(0xC54)));
    *(s16 *)(r + 0x1DA) = ang;
    *(s32 *)(r + RO(0x48E8) + 0x10) = spd;
    *(VECTOR *)(r + RO(0x48E8)) = vel;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005F158);
#endif

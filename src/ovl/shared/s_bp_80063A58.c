extern u8 sd_bp_80097AB8[];
extern u32 sd_bp_8009E9D8[];
extern u8 sd_bp_8009E9E8[];
extern u16 sd_comb_8009FF6E, sd_comb_8009FF70, sd_comb_8009FF72, sd_comb_8009FF74; /* the d-pad keys */
extern s32 sd_comb_800A5D20;
extern s32 sd_comb_800A5D30;
extern s32 sd_comb_800A5EF8;
extern s16 s_comb_80065BA8();
extern s32 s_comb_80069ACC();
extern void s_comb_80060940();
extern void s_bp_8006391C();
typedef struct { u8 b[0x58]; } S80063A58_B;

#ifdef NON_MATCHING
/* Set up a rider (bp layout) at the start of a run: coordinate systems,
   the 3 body parts, the start angle and height for the course
   (side: 0 normal, -1 / other: the two neighbour slots), the camera rig
   `cam`, the trick and button tables, and every state field. back != 0
   starts the run riding fakie; b5 is kept at 0x4910. */
void s_bp_80063A58(u8 *r, u8 *cam, s32 back, s16 a3, s32 side, s32 b5) {
    s32 ang[16][3];
    s32 hgt[16][3];
    s32 i, k, a;
    u8 *p;

    GsInitCoordinate2(NULL, r + 0x188);
    GsInitCoordinate2(r + 0x188, r + 0xC58);
    *(s32 *)(r + 0xC74) = -0x78;
    *(s32 *)(r + 0x138) = 0x800;
    *(s16 *)(r + 0x144) = -1;
    *(s32 *)(r + 0xC58) = 0;
    *(s32 *)(r + 0x130) = 0;
    *(s32 *)(r + 0x134) = 0;
    *(s32 *)(r + 0x13C) = 0;
    *(s16 *)(r + 0x146) = 2;
    *(s32 *)(r + 0x17C) = 0;
    *(s32 *)(r + 0x148) = 0;
    *(s32 *)(r + 0x184) = 0;
    *(s32 *)(r + 0x180) = 0;
    for (i = 0, p = r; i < 3; i++, p += 0x58) {
        *(s32 *)(p + 0x28) = 0;
        *(s32 *)(p + 0x2C) = 0;
        *(s32 *)(p + 0x30) = 0x800;
        *(s32 *)(p + 0x34) = 0;
        *(s16 *)(p + 0x3C) = -1;
        *(s16 *)(p + 0x3E) = 2;
        *(s32 *)(p + 0x74) = 0;
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x7C) = 0;
        *(s32 *)(p + 0x78) = 0;
    }
    *(S80064418_T *)ang = sd_comb_80098374; /* start angle per course: [side] */
    *(S80064418_T *)hgt = sd_comb_80098434; /* start height */
    k = side != 0 ? (side != -1) * 2 : 1;
    a = ang[sd_comb_800A5D5C->unk14][k];
    if (sd_comb_8009A4FC == -1) {
        a = -a;
    }
    s_comb_80069ACC(r, 1, (s16)a, 0, (s16)hgt[sd_comb_800A5D5C->unk14][k]);
    *(S80063A58_B *)(r + 0x80) = *(S80063A58_B *)(r + 0x28);
    *(s32 *)(r + 0x1A0) = 0;
    *(s32 *)(r + 0x1A4) = 0;
    *(s32 *)(r + 0x1A8) = 0;
    *(s32 *)(r + 0x188) = 0;
    *(u8 **)(r + 0x6D8) = cam;
    sd_comb_800A5EF8 = 0;
    GsInitCoordinate2(NULL, cam + 0x34);
    s_comb_80060940(r, 0);
    GsSetRefView2(cam + 0xC);
    s_comb_800607B4((struct S800607B4 *)cam, 0, 0, 0, 0, 0);
    *(s16 *)(cam + 0x6) = 0;
    *(s16 *)(cam + 0x8) = -1;
    *(s16 *)(cam + 0x2) = *(s16 *)cam;
    *(s16 *)(cam + 0x4) = *(s16 *)cam;
    *(s32 *)(cam + 0x1A8) = 0;
    *(s32 *)(cam + 0x1AC) = 0;
    *(s32 *)(cam + 0x1B0) = 0;
    *(s32 *)(cam + 0x1A4) = *(s32 *)(r + 0x3C);
    *(s16 *)(r + 0x72C) = 0;
    *(s16 *)(r + 0x72E) = 0;
    *(s16 *)(r + 0x732) = sd_comb_800A5D30;
    *(s32 *)(r + 0x6DC) = 0;
    *(s32 *)(r + 0x720) = 0;
    *(s32 *)(r + 0x724) = 0;
    *(s16 *)(r + 0x730) = sd_comb_800A5D20;
    *(s16 *)(r + 0x72E) = s_comb_80065BA8(r + 0x6DC, *(s16 *)(r + 0x72C));
    *(u8 *)(r + 0x7AC) = 0;
    *(s16 *)(r + 0x7B6) = 0;
    *(s32 *)(r + 0x7B0) = -1;
    *(s16 *)(r + 0x7B8) = 0x400;
    *(s16 *)(r + 0x7B4) = -0x400;
    *(s16 *)(r + 0x7BA) = 0x400;
    *(s16 *)(r + 0x7BC) = 0x400;
    *(s16 *)(r + 0x7BE) = 0;
    *(s16 *)(r + 0x7C0) = 0;
    *(s16 *)(r + 0x7C2) = 0;
    *(s16 *)(r + 0x7C4) = 0;
    *(s16 *)(r + 0x7C6) = 0;
    *(s32 *)(r + 0x7C8) = -1;
    *(s32 *)(r + 0x7CC) = -1;
    *(s32 *)(r + 0x7D0) = 0;
    *(s32 *)(r + 0x7D4) = -1;
    *(s32 *)(r + 0x7D8) = -1;
    *(s32 *)(r + 0x7E0) = -1;
    *(s32 *)(r + 0x7E4) = -1;
    *(s32 *)(r + 0x7E8) = 0;
    *(s32 *)(r + 0x7EC) = -1;
    *(s32 *)(r + 0x7F0) = -1;
    *(s32 *)(r + 0x7F4) = -1;
    *(s32 *)(r + 0x7F8) = 0;
    *(s32 *)(r + 0x800) = -1;
    *(s32 *)(r + 0x80C) = -1;
    *(s32 *)(r + 0x7FC) = 0;
    *(s32 *)(r + 0x804) = 0;
    *(s32 *)(r + 0x808) = 0;
    *(s32 *)(r + 0x810) = 0;
    *(s32 *)(r + 0x814) = 0;
    *(s32 *)(r + 0x818) = 0;
    *(void **)(r + 0x81C) = sd_bp_8009E9D8;
    GsInitCoordinate2(NULL, sd_bp_8009E9E8);
    *(s16 *)(r + 0x838) = 0;
    for (i = 11; i >= 0; i--) {
        *(s16 *)(r + 0x820 + i * 2) = -1;
    }
    *(s16 *)(r + 0x844) = 0;
    for (i = 4; i >= 0; i--) {
        *(s16 *)(r + 0x83A + i * 2) = -1;
    }
    *(u8 *)(r + 0x850) = 0;
    *(u8 *)(r + 0x851) = 0;
    *(u8 *)(r + 0x84F) = 0;
    *(u8 *)(r + 0x852) = 0;
    *(u8 *)(r + 0x84E) = 0;
    *(u8 *)(r + 0x853) = 0;
    *(u8 *)(r + 0x854) = 0;
    *(s16 *)(r + 0x856) = 0;
    *(s16 *)(r + 0x858) = 0;
    *(s16 *)(r + 0x85A) = 0;
    *(s16 *)(r + 0x85C) = 0;
    *(s32 *)(r + 0x860) = 0;
    *(s32 *)(r + 0x864) = 0;
    *(s16 *)(r + 0x868) = -1;
    *(s16 *)(r + 0x86A) = -1;
    *(s16 *)(r + 0x86C) = 0;
    *(s16 *)(r + 0x86E) = 0;
    *(s16 *)(r + 0x87C) = 0;
    *(s16 *)(r + 0x870) = 0;
    *(s16 *)(r + 0x872) = -1;
    *(s32 *)(r + 0x874) = 0;
    *(s32 *)(r + 0x878) = 0;
    *(u8 *)(r + 0x84D) = 0;
    *(s16 *)(r + 0x880) = a3;
    *(s16 *)(r + 0x882) = 0;
    *(s32 *)(r + 0x884) = 0;
    for (i = 0, p = r; i < 13; i++, p += 0x48) {
        *(u8 *)(p + 0x888) = 0;
        *(u8 *)(p + 0x88A) = 0;
        *(s16 *)(p + 0x88C) = 0;
    }
    *(u8 *)(r + 0x889) = 0xF;
    *(u8 *)(r + 0x88B) = 1;
    *(u8 *)(r + 0x8D1) = 0xF;
    *(u8 *)(r + 0x8D3) = 2;
    *(u8 *)(r + 0x919) = 0xF;
    *(u8 *)(r + 0x91B) = 2;
    *(u8 *)(r + 0x961) = 0xF;
    *(u8 *)(r + 0x963) = 2;
    *(u8 *)(r + 0x9A9) = 0xF;
    *(u8 *)(r + 0x9AB) = 2;
    *(s16 *)(r + 0x88E) = 0x17;
    *(s16 *)(r + 0x8D6) = 0x18;
    *(s16 *)(r + 0x91E) = 0x19;
    *(s16 *)(r + 0x966) = 0x1A;
    *(s16 *)(r + 0x9AE) = 0x1C;
    *(s32 *)(r + 0x890) = sd_comb_8009FF72;
    *(s32 *)(r + 0x8D8) = sd_comb_8009FF72;
    *(s32 *)(r + 0x8DC) = sd_comb_8009FF74;
    *(s32 *)(r + 0x920) = sd_comb_8009FF58[0];
    *(s32 *)(r + 0x924) = sd_comb_8009FF6E;
    *(s32 *)(r + 0x968) = sd_comb_8009FF58[0];
    *(s32 *)(r + 0x96C) = sd_comb_8009FF70;
    *(s32 *)(r + 0x9B0) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0x9B4) = sd_comb_8009FF6E;
    *(u8 *)(r + 0x9F1) = 0xF;
    *(u8 *)(r + 0x9F3) = 2;
    *(u8 *)(r + 0xA39) = 0xF;
    *(u8 *)(r + 0xA3B) = 2;
    *(u8 *)(r + 0xA81) = 0xF;
    *(u8 *)(r + 0xA83) = 3;
    *(u8 *)(r + 0xAC9) = 0xF;
    *(u8 *)(r + 0xACB) = 3;
    *(s16 *)(r + 0x9F6) = 0x1D;
    *(s16 *)(r + 0xA3E) = 0x1B;
    *(s16 *)(r + 0xA86) = 0x1E;
    *(s16 *)(r + 0xACE) = 0x1F;
    *(u8 *)(r + 0xB11) = 0xF;
    *(u8 *)(r + 0xB13) = 3;
    *(s32 *)(r + 0x9F8) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0x9FC) = sd_comb_8009FF70;
    *(s32 *)(r + 0xA40) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0xA44) = sd_comb_8009FF74;
    *(s32 *)(r + 0xA88) = sd_comb_8009FF58[0];
    *(s32 *)(r + 0xA8C) = sd_comb_8009FF6E;
    *(s32 *)(r + 0xA90) = sd_comb_8009FF74;
    *(s32 *)(r + 0xAD0) = sd_comb_8009FF58[0];
    *(s32 *)(r + 0xAD4) = sd_comb_8009FF70;
    *(s32 *)(r + 0xAD8) = sd_comb_8009FF74;
    *(s16 *)(r + 0xB16) = 0x20;
    *(u8 *)(r + 0xB59) = 0xF;
    *(u8 *)(r + 0xB5B) = 3;
    *(u8 *)(r + 0xBA1) = 0xF;
    *(u8 *)(r + 0xBA3) = 3;
    *(u8 *)(r + 0xBE9) = 0xF;
    *(u8 *)(r + 0xBEB) = 3;
    *(s16 *)(r + 0xB5E) = 0x21;
    *(s16 *)(r + 0xBA6) = 0x22;
    *(s16 *)(r + 0xBEE) = 0x23;
    *(void **)(r + 0xC30) = sd_bp_80097AB8;
    *(s16 *)(r + 0xC34) = 0;
    *(s32 *)(r + 0xB18) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0xB1C) = sd_comb_8009FF6E;
    *(s32 *)(r + 0xB20) = sd_comb_8009FF72;
    *(s32 *)(r + 0xB60) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0xB64) = sd_comb_8009FF6E;
    *(s32 *)(r + 0xB68) = sd_comb_8009FF74;
    *(s32 *)(r + 0xBA8) = sd_comb_8009FF58[0];
    *(s32 *)(r + 0xBAC) = sd_comb_8009FF58[0];
    *(s32 *)(r + 0xBB0) = sd_comb_8009FF6E;
    *(s32 *)(r + 0xBF0) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0xBF4) = sd_comb_8009FF58[1];
    *(s32 *)(r + 0xBF8) = sd_comb_8009FF70;
    *(s16 *)(r + 0xC36) = 0;
    *(s16 *)(r + 0xC38) = -1;
    *(s16 *)(r + 0xC3A) = 0;
    *(s16 *)(r + 0xC3C) = 0;
    *(s16 *)(r + 0xC3E) = 0;
    *(s16 *)(r + 0xC40) = 0;
    *(s16 *)(r + 0xC42) = 0;
    *(s16 *)(r + 0xC44) = 0;
    *(s16 *)(r + 0xC46) = 0;
    *(s16 *)(r + 0xC48) = 0;
    *(s16 *)(r + 0xC4A) = -1;
    *(s32 *)(r + 0xC54) = 0;
    if (back != 0) {
        *(s16 *)(r + 0xC4C) = 0x2A;
    } else {
        *(s16 *)(r + 0xC4C) = 0;
    }
    *(s16 *)(r + 0x4914) = 1;
    *(s32 *)(r + 0x48B0) = 0;
    *(s32 *)(r + 0x48B4) = 0;
    *(s16 *)(r + 0x48B8) = 0;
    *(s32 *)(r + 0x48BC) = 0;
    *(s32 *)(r + 0x48C0) = 0;
    *(s32 *)(r + 0x48C4) = 0;
    *(s32 *)(r + 0x48CC) = 0;
    *(s16 *)(r + 0x4910) = b5;
    *(s16 *)(r + 0x4912) = 0;
    *(u8 **)(r + 0x848) = r + 0xCD0;
    *(u8 *)(r + 0x4916) = 0;
    *(u8 *)(r + 0x4917) = 0;
    *(s16 *)(r + 0xCAE) = 0;
    *(s16 *)(r + 0xCB0) = 0;
    *(s32 *)(r + 0x4918) = 0;
    *(s32 *)(r + 0xC50) = *(s16 *)(r + 0xC4C);
    s_bp_8006391C(r, back); /* the original also passes two unused values */

}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80063A58);
#endif

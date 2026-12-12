typedef struct { u16 v[16]; } S8006457C_A;
typedef struct { s32 v[2][10][8]; } S8006457C_B;
typedef struct { s16 v[2][10][8]; } S8006457C_C;
typedef struct { s16 v[10]; } S8006457C_D;
extern S8006457C_A sd_comb_800984F4; /* per course */
extern S8006457C_B sd_comb_80098514; /* base speed per set, course, rider kind */
extern S8006457C_C sd_comb_80098794; /* per set, course, rider kind */
extern S8006457C_D sd_comb_800988D4; /* speed percent per course */
extern u8 sd_comb_8009A410[];     /* 16 bytes per rider kind */
extern s32 sd_comb_8009A500;
extern void *func_8001F1A0(u32 size);
extern s16 s_comb_80065BA8();
extern void s_comb_80065278();

#ifdef NON_MATCHING
/* Fill a start record for a rider of kind `kind` (negative: the mirror
   kind ~kind, record flag -kind) on the current course: course tables,
   speed, start slot (kinds 5 and 6 have fixed slots 12 and 13), fixed
   start `fixed` (0: none) and the start position worked out in a
   0x4F4-byte scratch block from a5..a7 */
void s_comb_8006457C(u8 *rec, s32 a1, s32 kind, s32 slot, s32 fixed, s32 a5, s32 a6, s32 a7) {
    S8006457C_A ta = sd_comb_800984F4;
    S8006457C_B tb = sd_comb_80098514;
    S8006457C_C tc = sd_comb_80098794;
    S8006457C_D td = sd_comb_800988D4;
    s16 course = sd_comb_800A5D5C->unk14;
    u8 *ln = rec + 4;
    u8 *w = func_8001F1A0(0x4F4);
    s32 k = (s8)kind;
    s32 neg, v, spd;

    if (k >= 0) {
        neg = 0;
    } else {
        neg = -k;
        k = ~k;
    }
    v = tc.v[sd_comb_8009A500][course][k];
    spd = tb.v[sd_comb_8009A500][course][k];
    *(s16 *)(rec + 0) = 1;
    rec[2] = 0xFF;
    *(u8 **)(rec + 0x54) = sd_comb_8009A410 + k * 0x10;
    *(s16 *)(rec + 0x58) = neg + 1;
    *(s16 *)(rec + 0x66) = -1;
    rec[3] = k;
    rec[0x5A] = neg;
    rec[0x5B] = 0;
    if (k == 5) {
        slot = 0xC;
    }
    if (k == 6) {
        slot = 0xD;
    }
    *(s32 *)(ln + 0) = slot;
    *(s32 *)(ln + 0x44) = 0;
    *(s32 *)(ln + 0x48) = 0;
    s_comb_80065BA8(ln, 0, neg);
    *(s16 *)(rec + 0x5E) = v;
    *(u16 *)(rec + 0x5C) = ta.v[course];
    *(s32 *)(rec + 0x6C) = 0;
    *(s16 *)(rec + 0x62) = 0;
    *(s16 *)(rec + 0x60) = 0x1E;
    *(s32 *)(rec + 0x68) = spd * td.v[course] / 100;
    *(s16 *)(rec + 0x64) = fixed != 0 ? fixed : -1;
    *(s32 *)(w + 0x10) = a5;
    *(s32 *)(w + 0x14) = a6;
    *(s32 *)(w + 0x18) = a7;
    s_comb_80065278(w, 0, a1, -(k == 6));
    *(s32 *)(rec + 0x70) = *(s32 *)(w + 0);
    *(s32 *)(rec + 0x74) = *(s32 *)(w + 4);
    *(s32 *)(rec + 0x78) = *(s32 *)(w + 8);
    *(s32 *)(rec + 0x7C) = *(s32 *)(w + 0xC);
    *(u16 *)(rec + 0x1284) = *(u16 *)(w + 0x4EC);
    *(s32 *)(rec + 0x1280) = *(s32 *)(w + 0x4F0);
    func_8001F378(w);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006457C);
#endif

#define H(o) (*(s16 *)((u8 *)p + (o)))
extern s16 sd_omt_8009AC60;
extern s32 s_comb_8006AC14();
extern void s_comb_8006B528();
extern void s_free_8006CB5C();

#ifdef NON_MATCHING
/* Per-frame panel for the rider p (omt) */
void s_omt_8005E874(s32 ot, void *p, s32 a2, s32 a3) {
    s32 on = -(a2 != a3);
    s32 n = H(0x882) - 1;
    u8 *q = (u8 *)p + 0x7C8;
    u16 k;

    if (n < 0) {
        n = 0;
    }
    k = H(0x76C);
    if (**(s16 **)((u8 *)p + 0x6D8) == 1 || sd_comb_800A5D5C->unk18 == 6) {
        H(0x7BA) = s_comb_8006AC14(ot, H(0x7C0), H(0x7BA), 0, 0);
    } else {
        H(0x7BA) = 0xC8;
    }
    if (sd_omt_8009AC60 != 0) {
        s_comb_8006B528(ot, *(u8 **)((u8 *)p + 0x848) + n * 0x34, q + 0x44, on, 0x78);
    }
    if (a3 != 3) {
        s_free_8006CB5C(ot, (u8 *)p + 0xE08, H(0xCAE), *(u8 **)((u8 *)p + 0x848), H(0x882), 0, 0, -1, k);
    }
}
#undef H
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_8005E874);
#endif

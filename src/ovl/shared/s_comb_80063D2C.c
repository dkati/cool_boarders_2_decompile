/* for: bp comb free sbc1 sbc2 tm vs */
extern void *func_8001F1A0(u32 size);
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
#if OVL_RIDER == 0
#define PARTS_A sd_comb_800A4AA4
#define PARTS_B sd_comb_800A4AA8
#else
#define PARTS_A sd_bp_8009E9BC
#define PARTS_B sd_bp_8009E9C0
#endif
extern s32 PARTS_A, PARTS_B;
#if defined(OVL_FREE) || defined(OVL_VS)
extern u8 *sd_comb_800A4AB0;
extern u8 *sd_comb_800A4AB8;
extern u8 *sd_free_800A296C;
extern u8 *sd_free_800A2970;
#endif

#ifdef OVL_TM
/* TM has its 13 sets of parts in its own data */
s32 s_comb_80063D2C(void) {
    return -1;
}
#elif defined(NON_MATCHING)
/* Room for the moving course parts: 16 bytes for each of one kind, 80 for
   each of the other. Returns 0 if there is none left. FREE and VS also keep
   a copy of both rider models for the second player. */
s32 s_comb_80063D2C(void) {
    u32 n = *(u16 *)(PARTS_B + 4);

    sd_comb_800A5B04 = func_8001F1A0(*(s32 *)(PARTS_A + 8) * 0x10);
    if (sd_comb_800A5B04 == NULL) {
        return 0;
    }
    sd_comb_800A5D18 = func_8001F1A0(n * 0x50);
#if defined(OVL_FREE) || defined(OVL_VS)
    if (sd_comb_800A5D18 == NULL) {
        return 0;
    }
    sd_free_800A296C = func_8001F1A0(0xABE0);
    sd_free_800A2970 = func_8001F1A0(0xABE0);
    memcpy(sd_free_800A296C, sd_comb_800A4AB0, 0xABE0);
    memcpy(sd_free_800A2970, sd_comb_800A4AB8, 0xABE0);
    return -1;
#else
    return sd_comb_800A5D18 != NULL ? -1 : 0;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80063D2C);
#endif
#undef PARTS_A
#undef PARTS_B

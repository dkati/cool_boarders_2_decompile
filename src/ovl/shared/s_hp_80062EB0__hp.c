extern void *func_8001F1A0(u32 size);
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;

#ifdef NON_MATCHING
/* s_comb_80063D2C for this overlay: room for the moving course parts */
s32 s_hp_80062EB0(void) {
    u32 n = *(u16 *)(sd_bp_8009E9C0 + 4);

    sd_comb_800A5B04 = func_8001F1A0(*(s32 *)(sd_bp_8009E9BC + 8) * 0x10);
    if (sd_comb_800A5B04 == NULL) {
        return 0;
    }
    sd_comb_800A5D18 = func_8001F1A0(n * 0x50);
    return sd_comb_800A5D18 != NULL ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_80062EB0);
#endif

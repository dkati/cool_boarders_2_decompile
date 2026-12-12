extern void *func_8001F1A0(u32 size);
extern void *D_8009B874;
extern void *D_8009BA78;

#ifdef NON_MATCHING
/* s_comb_80063D2C for this overlay: room for the moving course parts */
s32 s_hp_80062EB0(void) {
    u32 n = *(u16 *)(sd_bp_8009E9C0 + 4);

    D_8009B874 = func_8001F1A0(*(s32 *)(sd_bp_8009E9BC + 8) * 0x10);
    if (D_8009B874 == NULL) {
        return 0;
    }
    D_8009BA78 = func_8001F1A0(n * 0x50);
    return D_8009BA78 != NULL ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_80062EB0);
#endif

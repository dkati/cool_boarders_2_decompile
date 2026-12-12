extern void *D_8009BD34;
extern void *D_8009BF38;
extern s32 func_8001F378(void *ptr);

#ifdef NON_MATCHING
/* Free the moving course parts (s_hp_80062EB0) */
void s_bp_80062D38(void) {
    func_8001F378(D_8009BD34);
    func_8001F378(D_8009BF38);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80062D38);
#endif

#ifdef NON_MATCHING
/* Negate unk6 and unk8 of every point in all 10 sets */
void s_comb_80074D58(void) {
    ShPoint *p;
    s32 i;

    for (i = 0; i < 10; i++) {
        for (p = sd_comb_8009A910[i].p; p->unk0 >= 0; p++) {
            p->unk6 = -p->unk6;
            p->unk8 = -p->unk8;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80074D58);
#endif

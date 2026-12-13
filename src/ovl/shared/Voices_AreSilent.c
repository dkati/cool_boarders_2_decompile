#ifdef NON_MATCHING
/* -1 = these voices are silent, 0 = one is playing */
s32 Voices_AreSilent(u32 voices) {
    s32 status = SpuGetKeyStatus(voices);

    return status == 0 || status == 3 ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Voices_AreSilent);
#endif

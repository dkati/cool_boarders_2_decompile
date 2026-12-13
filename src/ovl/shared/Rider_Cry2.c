/* for: omt sbc1 sbc2 tm */
#ifdef NON_MATCHING
extern s32 SoundQueue_AddPhrase();

/* The rider `who` cries out; in OMT riders 5 and 6 have two cries of their
   own, in TM none */
void Rider_Cry2(s32 id, s32 who) {
    if (id < 0) {
        return;
    }
#ifdef OVL_OMT
    if (who == 5 || who == 6) {
        id = id >= 0x25 && id < 0x2A ? 0x21 : 0x22;
    }
#elif defined(OVL_TM)
    if (who == 5 || who == 6) {
        id = -1;
    }
#endif
    SoundQueue_AddPhrase(0x10000, id);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Cry2);
#endif

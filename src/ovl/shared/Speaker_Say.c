/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#ifdef NON_MATCHING
extern s32 SoundQueue_AddPhrase();

/* The speaker says phrase `id` (-1 = nothing); nobody speaks in BP */
void Speaker_Say(s32 id) {
#ifndef OVL_BP
    if (id >= 0) {
        SoundQueue_AddPhrase(0x20000, id);
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Speaker_Say);
#endif

extern s32 g_HitSoundWait;

#ifdef NON_MATCHING
/* One step less to wait (TM has the rest of this function in Rider_CrossLines2) */
void Rider_CrossLines(void) {
    if (g_HitSoundWait != 0) {
        g_HitSoundWait--;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_CrossLines);
#endif

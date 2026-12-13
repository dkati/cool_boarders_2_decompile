/* for: bp free hp omt sbc1 sbc2 tm vs */
/* The buttons of player 2 when he sees the buttons shown (VS only) */
s32 RacePads_Swap(u32 pad) {
#ifdef OVL_VS
    return pad >> 16;
#else
    return 0;
#endif
}

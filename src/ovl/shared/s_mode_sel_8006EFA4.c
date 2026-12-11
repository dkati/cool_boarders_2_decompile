extern void s_mode_sel_8006F26C();

/* MDEC reset (mode 0 also resets the callbacks) */
void s_mode_sel_8006EFA4(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }
    s_mode_sel_8006F26C(mode);
}

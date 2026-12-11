extern void DMACallback();

void s_mode_sel_8006F224(void (*func)(void)) {
    DMACallback(0, func);
}

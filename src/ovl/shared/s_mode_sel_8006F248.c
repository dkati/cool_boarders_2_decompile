extern void DMACallback();

void s_mode_sel_8006F248(void (*func)(void)) {
    DMACallback(1, func);
}

extern void DMACallback();

void DecDCToutCallback(void (*func)(void)) {
    DMACallback(1, func);
}

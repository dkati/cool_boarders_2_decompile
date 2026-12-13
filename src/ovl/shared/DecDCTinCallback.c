extern void DMACallback();

void DecDCTinCallback(void (*func)(void)) {
    DMACallback(0, func);
}

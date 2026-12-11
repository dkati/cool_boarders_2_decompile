extern void *func_8001F1A0();
extern void s_mode_sel_8006EFA4();
extern void s_mode_sel_8006F248();
extern void s_mode_sel_80068708();
extern void StSetRing();
extern void StSetStream();

/* Start streaming a movie from pos: clear the screen, make the ring
   buffer, reset the MDEC and set its "decoded" callback */
u32 *s_mode_sel_8006864C(u8 *pos, void (*done)(void)) {
    RECT r;
    u32 *ring;

    r.w = 0x1E0;
    r.x = 0;
    r.y = 0;
    r.h = 0x200;
    ClearImage(&r, 0x20, 0x20, 0xFF);
    DrawSync(0);
    ring = func_8001F1A0(0x18000);
    s_mode_sel_8006EFA4(0);
    s_mode_sel_8006F248(done);
    StSetRing(ring, 0x30);
    StSetStream(1, 1, -1, 0, 0);
    s_mode_sel_80068708(pos);
    return ring;
}

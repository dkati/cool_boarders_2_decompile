extern void *Heap_Alloc();
extern void DecDCTReset();
extern void DecDCToutCallback();
extern void Movie_Seek();
extern void StSetRing();
extern void StSetStream();

/* Start streaming a movie from pos: clear the screen, make the ring
   buffer, reset the MDEC and set its "decoded" callback */
u32 *Movie_StartStream(u8 *pos, void (*done)(void)) {
    RECT r;
    u32 *ring;

    r.w = 0x1E0;
    r.x = 0;
    r.y = 0;
    r.h = 0x200;
    ClearImage(&r, 0x20, 0x20, 0xFF);
    DrawSync(0);
    ring = Heap_Alloc(0x18000);
    DecDCTReset(0);
    DecDCToutCallback(done);
    StSetRing(ring, 0x30);
    StSetStream(1, 1, -1, 0, 0);
    Movie_Seek(pos);
    return ring;
}

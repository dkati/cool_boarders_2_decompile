extern RECT sd_comb_800988E8, sd_comb_800988F0, sd_comb_800988F8, sd_comb_80098900;
extern void func_800139C4(u8 *buf);
extern void func_80013A20(u8 *buf);

/* Mirror the rider textures in VRAM left-right: rects 0 and 2 when a == -1,
   rects 1 and 3 when b == -1 (8-bit, then 4-bit pixels) */
void Rider_MirrorPictures(s32 a, s32 b) {
    RECT r[4];
    u8 buf[0x2000];

    r[0] = sd_comb_800988E8;
    r[1] = sd_comb_800988F0;
    r[2] = sd_comb_800988F8;
    r[3] = sd_comb_80098900;
    if (a == -1) {
        StoreImage(&r[0], (u_long *)buf);
        DrawSync(0);
        func_800139C4(buf);
        LoadImage(&r[0], (u_long *)buf);
        DrawSync(0);
        StoreImage(&r[2], (u_long *)buf);
        DrawSync(0);
        func_80013A20(buf);
        LoadImage(&r[2], (u_long *)buf);
        DrawSync(0);
    }
    if (b == -1) {
        StoreImage(&r[1], (u_long *)buf);
        DrawSync(0);
        func_800139C4(buf);
        LoadImage(&r[1], (u_long *)buf);
        DrawSync(0);
        StoreImage(&r[3], (u_long *)buf);
        DrawSync(0);
        func_80013A20(buf);
        LoadImage(&r[3], (u_long *)buf);
        DrawSync(0);
    }
}

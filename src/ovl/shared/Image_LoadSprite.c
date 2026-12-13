#ifdef NON_MATCHING
/* Load a TIM image (and its palette) into VRAM and set up sprite s and
   its draw mode for it */
void Image_LoadSprite(u32 *tim, SPRT *s, DR_MODE *dm, s32 abr) {
    RECT r;
    u32 *p = tim + 1;
    s32 mode = *p & 3;
    s32 k;

    SetSprt(s);
    s->r0 = 0x80;
    s->g0 = 0x80;
    s->b0 = 0x80;
    if ((*p >> 3) & 1) {
        p++;
        r.x = ((s16 *)p)[2];
        r.y = ((s16 *)p)[3];
        r.w = ((s16 *)p)[4];
        r.h = ((s16 *)p)[5];
        s->clut = GetClut(r.x, r.y);
        LoadImage(&r, p + 3);
        p += *p >> 2;
    } else {
        p++;
    }
    if (mode != 0) {
        k = 2;
        if (mode != 1) {
            k = 1;
        }
    } else {
        k = 4;
    }
    r.x = ((s16 *)p)[2];
    r.y = ((s16 *)p)[3];
    r.w = ((s16 *)p)[4];
    r.h = ((s16 *)p)[5];
    s->w = r.w * k;
    s->h = r.h;
    s->u0 = (r.x - (r.x & 0xFFC0)) * k;
    s->v0 = r.y;
    SetDrawMode(dm, 0, 0, GetTPage(mode, abr, r.x & 0xFFC0, r.y & 0xFF00), 0);
    LoadImage(&r, p + 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Image_LoadSprite);
#endif

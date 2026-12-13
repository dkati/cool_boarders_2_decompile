/* for: tm */
typedef struct {
    TexCell c[11];
} S8008EBB0_T;
extern TexCell g_EndMenuTitle3;
extern S8008EBB0_T g_EndMenuPictures;
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Sprite_DrawTurned();

#ifdef NON_MATCHING
/* TM: a title with picture sel behind it, on a dark band across the screen;
   the picture turns and shrinks into place from frame 0x2F with three fading
   copies after it. *step is -1 after 300 frames. */
u32 *EndMenu_Draw(u_long *ot, u32 *p, s32 sel, s32 *step) {
    TexCell title = g_EndMenuTitle3;
    S8008EBB0_T set = g_EndMenuPictures;
    TexCell *c;
    POLY_G4 *g;
    TILE *tile;
    u8 rgba[4];
    s32 t = *step;
    s32 ang = 0, fade = 0x80;
    s32 i, k, x, scale;

    if (t < 0) {
        return p;
    }
    if (t >= 0x12D) {
        *step = -1;
        return p;
    }
    c = &set.c[sel];
    x = -((s16)c->w + 0x60) / 2;
    for (i = 0; i < 4; i++) {
        k = t - i * 2 - 0x2F;
        if (k < 0) {
            continue;
        }
        scale = 0x100;
        if (k < 12) {
            scale += (12 - k) * 0x80;
            ang = (12 - k) * 0xF0;
        }
        rgba[0] = rgba[1] = rgba[2] = (4 - i) * 32;
        rgba[3] = i > 0;
        p = Sprite_DrawTurned(ot, p, c, x + (s16)c->w / 2 + 0x60, -0x2A, ang, scale, rgba);
    }
    if (t < 15) {
        x += (15 - t) * (15 - t);
        fade = t * 128 / 15;
    }
    p = Draw_Sprite(ot, p, x, -0x30, &title, 0x80);
    p = Draw_TexturePage(ot, p, title.tpage);

    g = (POLY_G4 *)p;
    setPolyG4(g);
    g->x0 = -0xA0;
    g->y0 = -0x40;
    g->x1 = 0xA0;
    g->y1 = -0x40;
    g->x2 = -0xA0;
    g->y2 = -0x38;
    g->x3 = 0xA0;
    g->y3 = -0x38;
    g->r0 = g->g0 = g->b0 = 0;
    g->r1 = g->g1 = g->b1 = 0;
    g->r2 = g->g2 = g->b2 = fade;
    g->r3 = g->g3 = g->b3 = fade;
    setSemiTrans(g, 1);
    addPrim(ot, g);
    g++;
    setPolyG4(g);
    g->x0 = -0xA0;
    g->y0 = -0x18;
    g->x1 = 0xA0;
    g->y1 = -0x18;
    g->x2 = -0xA0;
    g->y2 = -0x10;
    g->x3 = 0xA0;
    g->y3 = -0x10;
    g->r0 = g->g0 = g->b0 = fade;
    g->r1 = g->g1 = g->b1 = fade;
    g->r2 = g->g2 = g->b2 = 0;
    g->r3 = g->g3 = g->b3 = 0;
    setSemiTrans(g, 1);
    addPrim(ot, g);
    tile = (TILE *)(g + 1);
    setTile(tile);
    setXY0(tile, -0xA0, -0x38);
    setWH(tile, 0x140, 0x20);
    setRGB0(tile, fade, fade, fade);
    setSemiTrans(tile, 1);
    addPrim(ot, tile);
    p = Draw_TexturePage(ot, tile + 1, 0x40);
    if (*step >= 0) {
        (*step)++;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, EndMenu_Draw);
#endif

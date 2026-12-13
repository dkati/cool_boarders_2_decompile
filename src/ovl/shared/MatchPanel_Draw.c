extern u8 sd_comb_80099C50[0x28]; /* 4 pause items */
extern u8 sd_comb_80099C78[0x28]; /* 4 setting values */
extern u8 sd_comb_80099CA0[0x3C]; /* 6 frame pieces */
extern s32 sd_comb_80099CDC[12];  /* their x, y */
extern u8 sd_comb_80099D0C[0x28]; /* 2 x 2 header pieces (1P / 2P) */
extern s32 sd_comb_80099D34[4];   /* their x, y */
extern s32 D_80058004[];          /* the 2 x 4 score table (another one 0x24 before) */
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern POLY_FT4 *MatchPanel_DrawNumber(u_long *ot, POLY_FT4 *p, s32 x, s32 y, s32 scale, u8 *rgb, s32 val);
typedef struct { u8 b[0x28]; } S8008DECC_28;
typedef struct { u8 b[0x3C]; } S8008DECC_3C;
typedef struct { s32 v[12]; } S8008DECC_P6;
typedef struct { s32 v[4]; } S8008DECC_P2;
typedef struct { s32 v[8]; } S8008DECC_S;

#ifdef NON_MATCHING
/* Draw the panel of a match at (x + dx, y): the frame, the header (two == 0 /
   > 0 picks the version), the 4 items (or, in a setting, its 4 values)
   with the pulsing highlight on `sel`, then the 2 x 4 score table with
   its totals; the cell at cur = {column, row} and the higher total pulse.
   Ends with the table's lines. t is the frame counter. */
void *MatchPanel_Draw(u_long *ot, void *p, s32 dx, s32 dy, s32 x, s32 y, s32 sub, s32 sel,
                      s32 *cur, s32 two, s32 t) {
    u8 items[0x28];
    u8 values[0x28];
    u8 frame[0x3C];
    s32 fpos[12];
    u8 head[0x28];
    s32 hpos[4];
    s32 sc[2][4];
    u8 rgb[4];
    s32 v, pulse, i, j, yy, h;
    s32 tot0, tot1;
    u8 *e, *list;
    TILE *tl;

    *(S8008DECC_28 *)items = *(S8008DECC_28 *)sd_comb_80099C50;
    *(S8008DECC_28 *)values = *(S8008DECC_28 *)sd_comb_80099C78;
    *(S8008DECC_3C *)frame = *(S8008DECC_3C *)sd_comb_80099CA0;
    *(S8008DECC_P6 *)fpos = *(S8008DECC_P6 *)sd_comb_80099CDC;
    *(S8008DECC_28 *)head = *(S8008DECC_28 *)sd_comb_80099D0C;
    *(S8008DECC_P2 *)hpos = *(S8008DECC_P2 *)sd_comb_80099D34;
    v = t % 32 - 16;
    if (v < 0) {
        v = -v;
    }
    pulse = (v - 4) * 0xC0 + 0x1000;
    rgb[0] = 0x80;
    rgb[1] = -0x80 - v * 4;
    rgb[2] = -0x80 - v * 4;
    for (i = 0; i < 6; i++) {
        e = frame + i * 10;
        p = Draw_Sprite(ot, p, fpos[i * 2] + dx + x, fpos[i * 2 + 1] + y, e, 0x80);
        p = Draw_TexturePage(ot, p, *(u16 *)(e + 8));
    }
    for (i = 0; i < 2; i++) {
        e = head + (two > 0 ? i + 2 : i) * 10;
        p = Draw_Sprite(ot, p, hpos[i * 2] + dx + x, hpos[i * 2 + 1] + y, e, 0x80);
        p = Draw_TexturePage(ot, p, *(u16 *)(e + 8));
    }
    list = sub == 0 ? items : values;
    yy = 0x30;
    for (i = 0; i < 4; i++) {
        e = list + i * 10;
        p = Draw_TexturePage(ot, Draw_Sprite(ot, p, x + 0xF0, dy + yy + y, e, 0x80), *(u16 *)(e + 8));
        if (i == sel) {
            p = Records_DrawArrows((u32 *)ot, p, *(s16 *)(e + 2) / 2 + 0xF0, yy + *(s16 *)(e + 4) / 2 - 8,
                                *(s16 *)(e + 2) - ((t % 16) / 2 - 0x16));
        }
        yy += 0x10 + *(s16 *)(e + 4);
    }
    *(S8008DECC_S *)sc = *(S8008DECC_S *)(two != 0 ? D_80058004 : D_80058004 - 9);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            h = cur[0] == i && cur[1] == j;
            p = MatchPanel_DrawNumber(ot, p, dx + 0x74 + j * 0x38 + x, y + 0x60 + i * 0x1A, h ? pulse : 0x1000,
                                h ? rgb : NULL, sc[j][i]);
        }
    }
    tot0 = sc[0][0] + sc[0][1] + sc[0][2] + sc[0][3];
    tot1 = sc[1][0] + sc[1][1] + sc[1][2] + sc[1][3];
    p = MatchPanel_DrawNumber(ot, p, dx + x + 0x74, y + 0xC8, tot1 < tot0 ? pulse : 0x1000, tot1 < tot0 ? rgb : NULL, tot0);
    p = MatchPanel_DrawNumber(ot, p, dx + x + 0xAC, y + 0xC8, tot0 < tot1 ? pulse : 0x1000, tot0 < tot1 ? rgb : NULL, tot1);
    tl = p;
    for (i = 0; i < 5; i++, tl++) {
        setlen(tl, 3);
        setcode(tl, 0x60);
        tl->r0 = 0xF0;
        tl->g0 = 0xF0;
        tl->b0 = 0xF0;
        if (i < 4) {
            tl->x0 = dx + x + 0x94;
            tl->y0 = y + 0x5F + i * 0x1A;
            tl->w = 0xC;
            tl->h = 3;
        } else {
            tl->x0 = dx + x + 0x14;
            tl->y0 = y + 0xBB;
            tl->w = 0xB4;
            tl->h = 2;
        }
        addPrim(ot, tl);
    }
    return tl;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, MatchPanel_Draw);
#endif

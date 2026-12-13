/* for: mode_sel */
extern int strlen();

#ifdef NON_MATCHING
/* Write text in the 16 x 16 letters (from '0' on, 16 per line) at (x, y) from the top
   left of the screen; dark unless on */
void *Options_DrawBigText(DrawTable *ot, void *p, char *text, s16 x, s16 y, u16 on) {
    s32 buf = GsGetActiveBuff();
    s16 n = strlen(text);
    POLY_FT4 *q = p;
    s32 i, c, u, v;

    for (i = 0; i < n; i++) {
        c = (u8)text[i] - 0x30;
        if (c >= 0) {
            setlen(q, 9);
            setcode(q, 0x2C);
            q->tpage = GetTPage(0, 0, 0x200, 0);
            q->clut = GetClut(0x310, 0x1CF);
            q->r0 = q->g0 = q->b0 = on ? 0x7F : 0x26;
            u = c % 16 * 0x10;
            v = c / 16 * 0x10;
            MENU_PIC(q, u, v, u + 0xF, v + 0xF, x + i * 0x10 - 0xA0, y - 0x78, x + i * 0x10 - 0x90, y - 0x68);
            addPrim(&ot[buf].org[1], q);
            q++;
        }
    }
    return q;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Options_DrawBigText);
#endif

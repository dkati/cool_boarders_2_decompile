extern char sd_comb_80098B90[];
extern void Text_Draw();

#ifdef NON_MATCHING
/* How far he has turned in the air, sliding in from the right while *t counts */
void Hud_DrawTurns(ShWidget *w, s32 *t, s32 paused, s32 val, s32 a4) {
    char buf[0x18];
    s32 x;
    s32 full = 0;

    if (*t > 0) {
        x = 0xB0 - *t * 8;
        if (x < 0x60) {
            x = 0x60;
            full = -1;
        }
        sprintf(buf, sd_comb_80098B90, val);
        Font_SetColorMode(g_BigTextFont, 0, 0x60, 0x60, 0);
        Text_Draw(w->unk4 + 0xC, g_BigTextFont, buf, x, -0x20, 0);
        Font_SetColorMode(g_BigTextFont, 0, 0x80, 0x80, 0x80);
    } else {
        *t = 0;
    }
    if (paused == 0) {
        if (a4 == -1) {
            if (full == a4) {
                *t = 60;
            } else if (*t < 60) {
                (*t)++;
            }
        } else {
            *t = *t - 1;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawTurns);
#endif

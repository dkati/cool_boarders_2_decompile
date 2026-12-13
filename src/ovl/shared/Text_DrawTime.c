extern void Text_Draw();

#ifdef NON_MATCHING
/* A race time (ms) as M'SS"mmm */
void Text_DrawTime(ShWidget *w, s32 x, s32 y, s32 ms) {
    char s[9];
    s32 sec = (u32)ms / 1000 % 60;
    s32 frac = (u32)ms % 1000;

    s[0] = (u32)ms / 60000 % 10 + '0';
    s[1] = '\'';
    s[2] = sec / 10 + '0';
    s[3] = sec % 10 + '0';
    s[4] = '"';
    s[5] = frac / 100 + '0';
    s[6] = frac / 10 % 10 + '0';
    s[7] = frac % 10 + '0';
    s[8] = 0;
    Text_Draw((u32 *)(w->unk4 + 0xC), g_TextFont, (u8 *)s, x, y, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Text_DrawTime);
#endif

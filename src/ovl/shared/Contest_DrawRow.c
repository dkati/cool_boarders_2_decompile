extern u8 g_ContestNamePlates[0x50]; /* 8 rider name plates: u, v, w, h, clut, tpage */
extern u8 g_ContestPtsMark[0xC];
extern u8 g_ContestBoardKinds[0x1E];
extern char *g_ContestBoardNumbers[4]; /* board numbers "T-1".. */
extern u8 g_ContestRowColours[8];    /* two colours */
extern char g_ContestNoValue[];   /* "---" */
extern s16 g_ContestDigitWidth;
extern u8 g_ContestFont[];
extern u8 g_ContestDigits[];
extern u8 g_ContestPointColour[];
extern void *Draw_Sprite();
extern void *Draw_SpriteRgb();
extern void *Draw_TexturePage();
extern void *Draw_Text();
extern void *Number_Draw();
extern void *Number_DrawRight();
extern void *Contest_DrawTime(u_long *ot, void *p, s32 x, s32 y, s32 t);
typedef struct { u8 b[0x50]; } NamePlateBytes;
typedef struct { u8 b[0xC]; } PtsMarkBytes;
typedef struct { u8 b[0x1E]; } BoardKindBytes;
typedef struct { char *s[4]; } BoardNumberTexts;
typedef struct { u8 b[8]; } RowColourBytes;

#ifdef PORT
u8 *port_rival_plate(s32 who, void *own);
#endif

#ifdef NON_MATCHING
/* One row of the stage results: rank, rider name plate, board kind and
   number, then (unless `tw` > 0 shifts the total left) the 1st and 2nd
   try points ("---" when missing), the total and, with tw > 0, the time.
   e = {board (kind*4 + number), try1, try2, ..., time at 0x8E}. */
void *Contest_DrawRow(u_long *ot, void *p, s32 x, s32 y, s32 rank, s16 *e, s32 who, s32 tw) {
    u8 names[0x50];
    u8 pts[0xC];
    u8 kinds[0x1E];
    char *nums[4];
    u8 rgb[8];
    u8 *nm;
    s32 k;

    *(NamePlateBytes *)names = *(NamePlateBytes *)g_ContestNamePlates;
    *(PtsMarkBytes *)pts = *(PtsMarkBytes *)g_ContestPtsMark;
    *(BoardKindBytes *)kinds = *(BoardKindBytes *)g_ContestBoardKinds;
    *(BoardNumberTexts *)nums = *(BoardNumberTexts *)g_ContestBoardNumbers;
    *(RowColourBytes *)rgb = *(RowColourBytes *)g_ContestRowColours;
#ifdef PORT /* port/rivals.c: a rival has the place of the player's rider */
    nm = port_rival_plate(who, names);
#else
    nm = names + who * 10;
#endif
    p = Number_Draw(ot, p, g_ContestDigits, 0x733E, x + 0x1C, y, rank + 1, rgb + 4);
    p = Draw_Sprite(ot, p, x - (*(s16 *)(nm + 2) / 2 - 0x48), y, nm, 0x80);
    p = Draw_TexturePage(ot, p, *(u16 *)(nm + 8));
    k = (s16)(e[0] % 4);
    p = Draw_Text(ot, p, g_ContestFont, 0x733E, x + 0x70 + (k == 3 ? g_ContestDigitWidth / 2 : 0), y,
                      nums[k], g_ContestPointColour, 0);
    p = Draw_Sprite(ot, p, x + 0x64, y, kinds + (e[0] / 4) * 10, 0x80);
    p = Draw_TexturePage(ot, p, *(u16 *)(kinds + (e[0] / 4) * 10 + 8));
    if (tw == 0) {
        if (e[1] >= 0) {
            p = Number_DrawRight(ot, p, g_ContestDigits, 0x733E, x + 0x99, y, e[1], 4, NULL);
        } else {
            p = Draw_Text(ot, p, g_ContestFont, 0x733E, x + 0xA1, y, g_ContestNoValue, g_ContestPointColour, 0);
        }
        p = Draw_TexturePage(ot, Draw_SpriteRgb(ot, p, x + 0xB9, y, pts, rgb, 0), *(u16 *)(pts + 8));
        if (e[2] >= 0) {
            p = Number_DrawRight(ot, p, g_ContestDigits, 0x733E, x + 0xCC, y, e[2], 4, NULL);
        } else {
            p = Draw_Text(ot, p, g_ContestFont, 0x733E, x + 0xD4, y, g_ContestNoValue, g_ContestPointColour, 0);
        }
        p = Draw_TexturePage(ot, Draw_SpriteRgb(ot, p, x + 0xEC, y, pts, rgb, 0), *(u16 *)(pts + 8));
    }
    if (e[1] >= 0 && e[2] >= 0) {
        p = Number_DrawRight(ot, p, g_ContestDigits, 0x733E, x - (tw - 0xFF), y, e[1] + e[2], 4, NULL);
    } else {
        p = Draw_Text(ot, p, g_ContestFont, 0x733E, x - (tw - 0x107), y, g_ContestNoValue, g_ContestPointColour, 0);
    }
    p = Draw_TexturePage(ot, Draw_SpriteRgb(ot, p, x - (tw - 0x11F), y, pts, rgb, 0), *(u16 *)(pts + 8));
    if (tw > 0) {
        p = Contest_DrawTime(ot, p, x - (tw - 0x150), y, e[0x47]);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_DrawRow);
#endif

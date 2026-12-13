extern u8 sd_comb_80099964[0x50]; /* 8 rider name plates: u, v, w, h, clut, tpage */
extern u8 sd_comb_800999B4[0xC];  /* the "pts" mark */
extern u8 sd_comb_800999C0[0x1E]; /* 3 board kinds */
extern char *sd_comb_800999F0[4]; /* board numbers "T-1".. */
extern u8 sd_comb_80099A04[8];    /* two colours */
extern char sd_comb_80099A00[];   /* "---" */
extern s16 sd_comb_8009FF48;
extern u8 sd_comb_8009FF44[];
extern u8 sd_comb_8009FF4C[];
extern u8 sd_comb_8009FF54[];
extern void *Draw_Sprite();
extern void *Draw_SpriteRgb();
extern void *Draw_TexturePage();
extern void *Draw_Text();
extern void *Number_Draw();
extern void *Number_DrawRight();
extern void *Contest_DrawTime(u_long *ot, void *p, s32 x, s32 y, s32 t);
typedef struct { u8 b[0x50]; } S80088C78_N;
typedef struct { u8 b[0xC]; } S80088C78_P;
typedef struct { u8 b[0x1E]; } S80088C78_B;
typedef struct { char *s[4]; } S80088C78_T;
typedef struct { u8 b[8]; } S80088C78_C;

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

    *(S80088C78_N *)names = *(S80088C78_N *)sd_comb_80099964;
    *(S80088C78_P *)pts = *(S80088C78_P *)sd_comb_800999B4;
    *(S80088C78_B *)kinds = *(S80088C78_B *)sd_comb_800999C0;
    *(S80088C78_T *)nums = *(S80088C78_T *)sd_comb_800999F0;
    *(S80088C78_C *)rgb = *(S80088C78_C *)sd_comb_80099A04;
    nm = names + who * 10;
    p = Number_Draw(ot, p, sd_comb_8009FF4C, 0x733E, x + 0x1C, y, rank + 1, rgb + 4);
    p = Draw_Sprite(ot, p, x - (*(s16 *)(nm + 2) / 2 - 0x48), y, nm, 0x80);
    p = Draw_TexturePage(ot, p, *(u16 *)(nm + 8));
    k = (s16)(e[0] % 4);
    p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x + 0x70 + (k == 3 ? sd_comb_8009FF48 / 2 : 0), y,
                      nums[k], sd_comb_8009FF54, 0);
    p = Draw_Sprite(ot, p, x + 0x64, y, kinds + (e[0] / 4) * 10, 0x80);
    p = Draw_TexturePage(ot, p, *(u16 *)(kinds + (e[0] / 4) * 10 + 8));
    if (tw == 0) {
        if (e[1] >= 0) {
            p = Number_DrawRight(ot, p, sd_comb_8009FF4C, 0x733E, x + 0x99, y, e[1], 4, 0);
        } else {
            p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x + 0xA1, y, sd_comb_80099A00, sd_comb_8009FF54, 0);
        }
        p = Draw_TexturePage(ot, Draw_SpriteRgb(ot, p, x + 0xB9, y, pts, rgb, 0), *(u16 *)(pts + 8));
        if (e[2] >= 0) {
            p = Number_DrawRight(ot, p, sd_comb_8009FF4C, 0x733E, x + 0xCC, y, e[2], 4, 0);
        } else {
            p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x + 0xD4, y, sd_comb_80099A00, sd_comb_8009FF54, 0);
        }
        p = Draw_TexturePage(ot, Draw_SpriteRgb(ot, p, x + 0xEC, y, pts, rgb, 0), *(u16 *)(pts + 8));
    }
    if (e[1] >= 0 && e[2] >= 0) {
        p = Number_DrawRight(ot, p, sd_comb_8009FF4C, 0x733E, x - (tw - 0xFF), y, e[1] + e[2], 4, 0);
    } else {
        p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x - (tw - 0x107), y, sd_comb_80099A00, sd_comb_8009FF54, 0);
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

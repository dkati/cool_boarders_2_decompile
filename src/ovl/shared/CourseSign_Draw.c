typedef struct {
    s16 x, y, w, h;
    u16 tpage;
} SignPicture;
typedef struct {
    SignPicture c[2];
} SignPictures;
extern SignPictures g_CourseSignPictures;
extern SignPictures g_CourseSignPictures2;
extern void *Draw_Sprite();
extern void *Draw_TexturePage();

/* The sign at some places of the course: two pictures that drop in, wait and
   rise out while *t counts */
u32 *CourseSign_Draw(u8 *ot, u32 *p, s32 *t, s32 paused) {
    SignPictures a = g_CourseSignPictures;
    SignPictures b MAYBE_UNUSED = g_CourseSignPictures2;
    s32 k = *t;
    s32 x;
    s32 i;

    if (k >= 0) {
        x = -0x32;
        if (k < 10) {
            x = (10 - k) * (10 - k) * 2 - 0x32;
        } else if (k >= 0x1F) {
            if (k < 0x28) {
                x = -0x32 - (k - 0x1E) * (k - 0x1E) * 2;
            } else {
                *t = -1;
            }
        }
        if (k < 0x28) {
            for (i = 0; i < 2; i++) {
                p = Draw_TexturePage(ot, Draw_Sprite(ot, p, x + i * 0x34, -0x20 - a.c[i].w / 2, &a.c[i], 0x80),
                                  a.c[i].tpage);
            }
        }
        if (*t >= 0 && paused == 0) {
            (*t)++;
        }
    }
    return p;
}

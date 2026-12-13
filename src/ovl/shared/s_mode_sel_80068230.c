#ifdef PORT
typedef struct {
    u8 pos[4]; /* minute, second, sector (BCD) */
    u32 size;
} S80068230_F; /* an entry of g_FileTable */
/* port/movie.c: start reading the movie; decode picture n (1 = first): 24-bit colour, 480 * 240
   halfwords, or NULL at the end of the file */
extern void port_movie_start(S80068230_F *file);
extern u_long *port_movie_picture(s32 n);
extern void port_movie_end(void); /* stops its sound */
extern void func_80015EC8();


/* The volume of both sides */
static void _movie_volume(s32 volume) {
    u8 v[4];

    v[0] = v[2] = volume;
    v[1] = v[3] = 0;
    CdMix(v);
}

extern u32 func_8001B320();

/* Play a movie (30 pictures a second) up to picture `frames`; start, cross, circle or triangle
   end it. The original streams it from the CD and decodes it with the PS1's MDEC chip
   (the functions below). The sound fades over the last 16 pictures. */
void s_mode_sel_80068230(S80068230_F *file, s32 frames) {
    DISPENV disp;
    RECT r;
    u_long *picture;
    s32 n, start;
    s32 page = 0;

    SetDispMask(0);
    func_80015EC8(-1, -1, -1);
    r.x = 0;
    r.y = 0;
    r.w = 0x1E0;
    r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    port_movie_start(file);
    start = VSync(-1);
    for (n = 1; n < frames && (picture = port_movie_picture(n)) != 0; n++) {
        r.y = page;
        r.h = 0xF0;
        LoadImage(&r, picture);
        DrawSync(0);
        SetDefDispEnv(&disp, 0, page, 0x140, 0xF0);
        disp.screen.x = disp.screen.y = disp.screen.w = 0;
        disp.screen.h = 0xEF;
        disp.isrgb24 = 1;
        page = 0x100 - page;
        do {
            VSync(0);
        } while (VSync(-1) - start < n * 2);
        if (frames - n < 16) {
            _movie_volume(*(s16 *)&D_80057FB8 / 2 * (frames - n) / 16);
        }
        PutDispEnv(&disp);
        SetDispMask(1);
        if (func_8001B320(0, 0) & 0x870) {
            break;
        }
    }
    _movie_volume(0);
    port_movie_end();
    r.y = 0;
    r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_80068230);
#endif

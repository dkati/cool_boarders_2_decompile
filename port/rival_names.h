/* The rivals' names for the menu (part of rivals.c). Those of the game's riders are written with a brush, rising to
 * the right, and the letters run into each other. Most letters of JICCHI, NICK and KELLY are taken from those names
 * while the game runs; K, E, L and H are in none of them, and are written here in the same way. */
enum { NAME_W = 48, NAME_H = 32 };

/* Where the game's names are in the menu's picture at (0x140, 0) */
enum { JIN, CINDY, IRIN, GRAY, NAMES };
static const u8 name_at[NAMES][2] = {{0xB0, 0xA0}, {0x80, 0xA0}, {0x50, 0xC0}, {0xB0, 0xC0}};

/* A letter of another name: the part of it from (left, top) to (right, bottom), its new place and size */
typedef struct { int from, left, top, right, bottom; float x, y, size; } Taken;
static const Taken taken[3][6] = {
    {{JIN, 7, 9, 15, 29, 0, 13.5f, 0.85f}, {IRIN, 2, 15, 11, 30, 5, 13.5f, 0.84f}, {CINDY, 2, 19, 12, 30, 12.5f, 14, 0.80f},
     {CINDY, 2, 19, 12, 30, 20, 9.5f, 0.84f}, {IRIN, 24, 6, 33, 21, 38.3f, 0.6f, 0.82f}},
    {{JIN, 26, 2, 39, 18, 0, 13, 1}, {JIN, 14, 7, 23, 21, 14, 6, 1}, {JIN, 17, 22, 23, 27, 17, 21, 1}, {CINDY, 2, 19, 12, 30, 24, 9, 1}},
    {{GRAY, 36, 5, 40, 10, 37, 4, 1}, {GRAY, 41, 2, 46, 18, 42, 1, 1}}, /* the Y's arm and its stem, without the A */
};

/* The brush: where it goes and how thick it is there; a stroke ends at a thickness of 0 */
#define PEN_UP {0, 0, 0}
static const float written[3][48][3] = {
    {/* H */ {30.4f, 5.6f, 1}, {31, 10.4f, 1.5f}, {30.6f, 16.4f, 1.4f}, PEN_UP, {36, 2.6f, 1}, {36.2f, 7.6f, 1.4f}, {36.6f, 13, 1.2f}, PEN_UP,
     {31, 11.4f, 1}, {33.5f, 9.8f, 0.9f}, {36, 8, 1}, PEN_UP},
    {/* K */ {37.4f, 3, 1.2f}, {37.8f, 9, 1.7f}, {37.4f, 16, 1.6f}, PEN_UP, {46, 2, 1}, {42.5f, 5.4f, 1.1f}, {38.6f, 9.6f, 1.2f}, PEN_UP,
     {39, 9, 1.1f}, {42.6f, 11.6f, 1.4f}, {46, 14.4f, 1.1f}, PEN_UP},
    {/* K */ {4, 17, 1.2f}, {4.6f, 23, 1.8f}, {4.2f, 29.6f, 1.7f}, PEN_UP, {12, 14, 1}, {9, 18, 1.1f}, {5.4f, 23.2f, 1.2f}, PEN_UP,
     {5.6f, 22.4f, 1.1f}, {9, 25.2f, 1.4f}, {12.2f, 28, 1.1f}, PEN_UP,
     /* E */ {21, 12.6f, 1}, {17.4f, 13.8f, 1.1f}, {15.6f, 18, 1.5f}, {16, 23.4f, 1.6f}, {19, 23.8f, 1.2f}, {22.6f, 21.2f, 1}, PEN_UP,
     {16, 19, 1}, {20, 17.2f, 1}, PEN_UP,
     /* L */ {24, 9, 0.8f}, {24, 14, 1.4f}, {24, 19.8f, 1.5f}, {26.6f, 20.4f, 1}, {30.6f, 17.4f, 0.7f}, PEN_UP,
     /* L */ {31.6f, 6, 0.8f}, {31.4f, 10.6f, 1.3f}, {31.6f, 16, 1.5f}, {34.2f, 16.4f, 1}, {38.2f, 13.4f, 0.7f}, PEN_UP},
};

typedef struct { float light, there; } Ink; /* 0 to 31; 0 to 1: how much of the point is not clear */

/* What the brush leaves at (x, y): white, and one point around it black */
static Ink brushed(const float (*s)[3], float x, float y)
{
    float nearest_way = -99;
    while (s[0][2] > 0) {
        for (int first = 1; s[1][2] > 0; s++, first = 0) /* a curve through all the places */
            for (int i = 0; i <= 8; i++) {
                const float *a = first ? s[0] : s[-1], *b = s[0], *c = s[1], *d = s[2][2] > 0 ? s[2] : s[1];
                float t = (float)i / 8, at[3];
                for (int q = 0; q < 3; q++)
                    at[q] = b[q] + t / 2 * (c[q] - a[q] + t * (2 * a[q] - 5 * b[q] + 4 * c[q] - d[q] +
                                                                t * (3 * (b[q] - c[q]) + d[q] - a[q])));
                t = at[2] - root((x - at[0]) * (x - at[0]) + (y - at[1]) * (y - at[1]) + 0.0001f);
                nearest_way = t > nearest_way ? t : nearest_way;
            }
        s += 2; /* from the last place to the next stroke */
    }
    nearest_way -= 0.3f;
    return (Ink){31 * step(-0.5f, 0.5f, nearest_way), step(-1.5f, -0.5f, nearest_way)};
}

/* 48 x 32 points of 4 bits each, side by side from (x, y), in the menu's colours for names at (cx, cy) */
static void draw_names(int x, int y, int cx, int cy)
{
    u16 menu[16], words[NAME_H * NAME_W / 4];
    Ink game[NAMES][NAME_H][NAME_W] = {0};
    int clear = 0;
    gpu_store(cx, cy, 16, 1, menu);
    for (int i = 0; i < 16; i++)
        clear = menu[i] ? clear : i;
    for (int n = 0; n < NAMES; n++) {
        gpu_store(0x140 + name_at[n][0] / 4, name_at[n][1], NAME_W / 4, NAME_H, words);
        for (int i = 0; i < NAME_H * NAME_W; i++) {
            u16 c = menu[words[i / 4] >> i % 4 * 4 & 15];
            game[n][i / NAME_W][i % NAME_W] = (Ink){(float)(c & 31), c != 0};
        }
    }
    for (int n = 0; n < 3; n++) {
        memset(words, 0, sizeof words);
        for (int i = 0; i < NAME_H * NAME_W; i++) {
            int px = i % NAME_W, py = i / NAME_W, c = clear, least = 99;
            Ink ink = brushed(written[n], (float)px, (float)py);
            for (const Taken *l = taken[n]; l->size > 0; l++) {
                float fx = (float)l->left + ((float)px - l->x) / l->size, fy = (float)l->top + ((float)py - l->y) / l->size;
                Ink sum = {0, 0};
                for (int q = 0; q < 4; q++) { /* between four points */
                    int ix = (int)floorf(fx) + q % 2, iy = (int)floorf(fy) + q / 2;
                    float part = (1 - fabsf(fx - (float)ix)) * (1 - fabsf(fy - (float)iy));
                    if (ix >= l->left && ix <= l->right && iy >= l->top && iy <= l->bottom) {
                        sum.light += part * game[l->from][iy][ix].light;
                        sum.there += part * game[l->from][iy][ix].there;
                    }
                }
                if (l->size < 1) /* small letters, as sharp as the others */
                    sum.light = 31 * step(2, 23, sum.light);
                ink.light = sum.light > ink.light ? sum.light : ink.light;
                ink.there = sum.there > ink.there ? sum.there : ink.there;
            }
            for (int j = 0; j < 16 && ink.there >= 0.5f; j++) {
                int far = abs((menu[j] & 31) - (int)(ink.light + 0.5f));
                if (menu[j] && far < least)
                    least = far, c = j;
            }
            words[i / 4] |= (u16)(c << i % 4 * 4);
        }
        gpu_load(x + n * NAME_W / 4, y, NAME_W / 4, NAME_H, words);
    }
}

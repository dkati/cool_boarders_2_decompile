/* The three rivals of the competition that nobody could choose: Jicchi, Nick and Kelly (its riders 4, 5
 * and 6). To the game a player who takes one of them is an ordinary rider, with his or her movements
 * and voice (port_rival_base); this file has the rest, from the game's own files: the model and the
 * clothes of the competition, the abilities there, and for the menu a portrait made from the model and
 * the name from the results. */
#include "runtime.h"
#include "big_buffer.h"
#include <stdlib.h>
#include <string.h>

int cd_read_file(const char *name, u8 *out, u32 max);    /* cdrom.c: size, or -1 */
void gpu_load(int x, int y, int w, int h, const u16 *p); /* gpu.c */
void gpu_store(int x, int y, int w, int h, u16 *p);

enum {
    FIRST = 4, LAST = 6,
    BOARD_PART = 3,       /* of the 12 parts: the board with what is on it, and the boots */
    MODEL_SIZE = 0xABE0,  /* the game copies this much (Course_AllocParts) */
    SKIN_W = 32, SKIN_H = 256, /* a rider's clothes: 128 points of 4 bits, with two lines of colours */
    ENEMY1_SIZE = 0x1A014, ENEMY2_SIZE = 0x8014, PLAYER_SIZE = 0x40000, EFFECT_SIZE = 0x40000,
    MENU_SIZE = 0xA0000,
};

static int chosen[2];
static u8 *enemy1, *enemy2;  /* the pictures of riders 0 to 3, 6, 7 and of 4, 5 */
static u8 *player_files[2]; /* models: PLAYER0.DAT, PLAYER1.DAT */

/* ---- who is who ---------------------------------------------------------- */
s32 port_rival(s32 player) { return chosen[player]; } /* 0 = one of the game's own riders */
void port_rival_set(s32 player, s32 rival) { chosen[player] = rival >= FIRST && rival <= LAST ? rival : 0; }
s32 port_rival_base(s32 rival) { return rival - FIRST; } /* Yaggi, Jin, Cindy */

/* In the competition the player's rider and the rival change places: whom to show for rider who */
s32 port_rival_look(s32 who)
{
    int r = chosen[0];
    return !r ? who : who == port_rival_base(r) ? r : who == r ? port_rival_base(r) : who;
}

/* Their lines in the competition's table of abilities (g_RiderSkills2 of src/ovl/sbc2.c) */
u8 *port_rival_skills(s32 player)
{
    static u32 skills[3][4] = {
        {0x0A00, 0x0C00, 0x00170000, 0x006D0009},
        {0x0800, 0x0C00, 0x00110038, 0x006D000C},
        {0x1000, 0x1400, 0x001DFFD3, 0x00690009},
    };
    return chosen[player] ? (u8 *)skills[chosen[player] - FIRST] : NULL;
}

/* ---- the game's files ---------------------------------------------------- */
static u32 word(const u8 *p) { u32 v; memcpy(&v, p, 4); return v; }
static u16 half(const u8 *p) { u16 v; memcpy(&v, p, 2); return v; }

static int get(u8 **to, const char *name, u32 size)
{
    if (!*to && (*to = calloc(1, size)) && cd_read_file(name, *to, size) <= 0) {
        free(*to);
        *to = NULL;
    }
    return *to != NULL;
}

static int pictures(void)
{
    return get(&enemy1, "\\DATA\\CHR\\ENEMY1.FBD;1", ENEMY1_SIZE) && get(&enemy2, "\\DATA\\CHR\\ENEMY2.FBD;1", ENEMY2_SIZE);
}

/* The model of rider k, the one for riders in the distance. Each file has the player's own rider in
   another, so it must not be k's file */
static const u8 *model(int k)
{
    int n = k == 0;
    return get(&player_files[n], n ? "\\DATA\\CHR\\PLAYER1.DAT;1" : "\\DATA\\CHR\\PLAYER0.DAT;1", PLAYER_SIZE)
        ? player_files[n] + 4 * word(player_files[n] + 4 * (k + 1)) : NULL;
}

/* Where rider k's clothes are in the competition: place in the video memory, and the line of the colours */
static const u16 skin_x[8] = {0x200, 0x220, 0x240, 0x260, 0x180, 0x1A0, 0x1C0, 0x1E0};
static const u16 skin_colours[8] = {0x1ED, 0x1EF, 0x1F1, 0x1F3, 0x1F7, 0x1F9, 0x1FB, 0x1F5};

static u16 skin_word(int k, int x, int y) /* four points */
{
    int in2 = k == 4 || k == 5;
    const u8 *p = in2 ? enemy2 + 0x14 : enemy1 + 0x14 + 0x100 * 0x10 * 2;
    return half(p + 2 * (y * (in2 ? 0x40 : 0xC0) + skin_x[k] - (in2 ? 0x180 : 0x1C0) + x));
}
static const u8 *skin_palette(int k) { return enemy1 + 0x14 + (skin_colours[k] - 0x1ED) * 0x200; }

static void load_skin(int k, int cx, int cy, int x, int y)
{
    static u16 p[SKIN_W * SKIN_H];
    if (!pictures())
        return;
    for (int i = 0; i < SKIN_W * SKIN_H; i++)
        p[i] = skin_word(k, i % SKIN_W, i / SKIN_W);
    gpu_load(x, y, SKIN_W, SKIN_H, p);
    memcpy(p, skin_palette(k), 0x400);
    gpu_load(cx, cy, 256, 2, p);
}

/* ---- models -------------------------------------------------------------- */
/* A model (PMD): 0x42, 0, 0, number of parts; for each part how many groups and where they are. A group:
 * how many faces, their kind; each face has its GPU packet twice and then its corners. */
typedef struct { int size, corners, step; u8 code; } Face;
static const Face faces[8] = {
    {0x20, 3, 8, 0x24}, {0x28, 4, 8, 0x2C}, {0x28, 3, 12, 0x34}, {0x34, 4, 12, 0x3C},
    {0x14, 3, 4, 0x20}, {0x18, 4, 4, 0x28}, {0x1C, 3, 8, 0x30}, {0x24, 4, 8, 0x38},
};

typedef struct {
    u8 *out;
    u32 at;
} Writer;

static int is_boot(const u8 *packet, int step, int own) /* else the board; own: of a rival, whose board has 4 bits too */
{
    return own ? (half(packet + 14) & 0x3F) == 0x31 : !(half(packet + 14 + step) & 0x1E0);
}

/* To other places in the video memory: the clothes of rider k to column x, colours in line cy */
static void move_face(u8 *packet, const Face *f, int k, int x, int cy)
{
    u16 colours = (u16)(half(packet + 14) + ((cy - skin_colours[k]) << 6));
    u16 page = (u16)((half(packet + 14 + f->step) & ~0x1F) | x / 64);
    for (int i = 0; i < f->corners; i++) {
        u8 *uv = packet + 12 + i * f->step;
        int u = uv[0] - skin_x[k] % 64 * 4;
        uv[0] = (u8)((u < 0 ? 0 : u > 127 ? 127 : u) + x % 64 * 4);
    }
    memcpy(packet + 14, &colours, 2);
    memcpy(packet + 14 + f->step, &page, 2);
}

/* Part n of a model; only: 0 all, 1 the boots, 2 all but the boots. k: move it, a rider's. Returns how
   many groups, whose places go into list */
static int copy_part(Writer *w, u32 *list, const u8 *from, int n, int only, int k, int x, int cy)
{
    const u8 *t = from + 16;
    int made = 0;
    while (n--)
        t += 4 + 4 * word(t);
    for (u32 g = 0; g < word(t); g++) {
        const u8 *p = from + (word(t + 4 + 4 * g) & ~3u);
        u32 head = word(p), start = w->at;
        const Face *f = &faces[head >> 16 & 7];
        int size = 2 * f->size + (head >> 16 & 8 ? 4 : 8) * f->corners, kept = 0;
        w->at += 4;
        for (u32 i = 0; i < (head & 0xFFFF); i++, p += size) {
            u8 *to = w->out + w->at;
            if (only && is_boot(p + 4, f->step, k >= 0) != (only == 1))
                continue;
            if (w->at + (u32)size > MODEL_SIZE)
                break;
            memcpy(to, p + 4, (size_t)size);
            for (int j = 0; j < 2; j++) {
                if (k >= 0 && f->code & 4)
                    move_face(to + j * f->size, f, k, x, cy);
                to[j * f->size + 3] = (u8)(f->size / 4 - 1);
                to[j * f->size + 7] = (u8)(f->code | !(head >> 20 & 1)); /* as Model_SetUpPackets */
            }
            w->at += (u32)size;
            kept++;
        }
        if (kept) {
            head = (head & 0xFFFF0000u) | (u32)kept;
            memcpy(w->out + start, &head, 4);
            list[made++] = start;
        } else {
            w->at = start;
        }
    }
    return made;
}

/* The model of rider k with the clothes at column x and their colours in line cy. board: the model
   whose board it gets, with the picture of the player's board on it; NULL none */
static u8 *build(u8 *out, int k, const u8 *board, int x, int cy)
{
    const u8 *from = model(k);
    Writer w = {out, 0x200};
    u32 at = 16, head[4] = {0x42, 0x200, 0, 12};
    if (!from || !pictures())
        return NULL;
    memset(out, 0, MODEL_SIZE);
    memcpy(out, head, 16);
    for (int i = 0; i < 12; i++) {
        u32 list[17];
        int n = 0;
        if (i != BOARD_PART) {
            n = copy_part(&w, list + 1, from, i, 0, k, x, cy);
        } else {
            if (board)
                n = copy_part(&w, list + 1, board, i, 2, -1, 0, 0);
            n += copy_part(&w, list + 1 + n, from, i, 1, k, x, cy);
        }
        list[0] = (u32)n;
        memcpy(out + at, list, 4 + 4 * (size_t)n);
        at += 4 + 4 * (u32)n;
    }
    return out;
}

static u32 room[2][MODEL_SIZE / 4], room_base[MODEL_SIZE / 4], room_menu[MODEL_SIZE / 4];

/* For the race: the clothes over those loaded for the player, and the model in place of the loaded one */
u8 *port_rival_model(s32 player, u8 *loaded)
{
    static const u16 at[2][2] = {{0x240, 0x1ED}, {0x260, 0x1F4}};
    u8 *m = chosen[player] ? build((u8 *)room[player], chosen[player], loaded, at[player][0], at[player][1]) : NULL;
    if (!m)
        return loaded;
    load_skin(chosen[player], 0x300, at[player][1], at[player][0], 0);
    return m;
}

/* The race of the competition has all eight riders, models[1] to [8]: the player's and the rival change
   places. The clothes of all eight are there (ENEMY1.FBD, ENEMY2.FBD) */
void port_rival_racers(s32 *models)
{
    int r = chosen[0], me = port_rival_base(r);
    const u8 *other;
    if (!r || !(other = model(me)) || !build((u8 *)room[0], r, rt_ptr((u32)models[me + 1], 4), skin_x[r], skin_colours[r]))
        return;
    memcpy(room_base, other, MODEL_SIZE);
    models[me + 1] = (s32)(uptr)room[0];
    models[r + 1] = (s32)(uptr)room_base;
}

/* ---- the menu ------------------------------------------------------------ */
enum { PW = 64, PH = 80, FINE = 4, BW = PW * FINE, BH = PH * FINE };
typedef struct { float x, y, z, u, v, c[3]; } Corner;
static float *depth;      /* BW * BH points */
static float (*shade)[3];

static u16 skin_point(int k, u16 colours, int u, int v)
{
    u = u < 0 ? 0 : u > 127 ? 127 : u;
    v = v < 0 ? 0 : v > 255 ? 255 : v;
    int i = skin_word(k, u / 4, v) >> (u % 4 * 4) & 15;
    return half(skin_palette(k) + 2 * ((((colours >> 6) - skin_colours[k]) & 1) * 256 + (colours & 0x3F) * 16 - 0x300 + i));
}

static float least_of(float a, float b, float c) { a = a < b ? a : b; return a < c ? a : c; }
static float most_of(float a, float b, float c) { a = a > b ? a : b; return a > c ? a : c; }

static void draw_face(int k, u16 colours, const Corner *a, const Corner *b, const Corner *c)
{
    float area = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    float left = most_of(0, 0, least_of(a->x, b->x, c->x)), right = least_of(BW - 2, BW - 2, most_of(a->x, b->x, c->x));
    float top = most_of(0, 0, least_of(a->y, b->y, c->y)), bottom = least_of(BH - 2, BH - 2, most_of(a->y, b->y, c->y));
    if (area > -0.001f && area < 0.001f)
        return;
    for (int y = (int)top; y <= (int)bottom + 1; y++)
        for (int x = (int)left; x <= (int)right + 1; x++) {
            float fx = (float)x, fy = (float)y;
            float q = ((fx - a->x) * (c->y - a->y) - (c->x - a->x) * (fy - a->y)) / area;
            float r = ((b->x - a->x) * (fy - a->y) - (fx - a->x) * (b->y - a->y)) / area, p = 1 - q - r;
            float z = p * a->z + q * b->z + r * c->z;
            if (p < -0.001f || q < -0.001f || r < -0.001f || z >= depth[y * BW + x])
                continue;
            u16 t = skin_point(k, colours, (int)(p * a->u + q * b->u + r * c->u), (int)(p * a->v + q * b->v + r * c->v));
            if (!t)
                continue;
            depth[y * BW + x] = z;
            for (int i = 0; i < 3; i++) {
                float s = (float)(t >> (5 * i) & 31) * (p * a->c[i] + q * b->c[i] + r * c->c[i]) / 128;
                shade[y * BW + x][i] = s > 31 ? 31 : s;
            }
        }
}

/* Head, body and upper arms of rider k, turned a little, in shade where depth is below 1e8 */
static void draw_rider(int k)
{
    static const u8 parts[] = {4, 6, 8, 0};
    static const float way[2] = {0.42f, 0.91f}; /* 65 degrees */
    const u8 *m = model(k);

    if (!depth) {
        depth = big_buffer(BW * BH * sizeof *depth);
        shade = big_buffer(BW * BH * sizeof *shade);
    }
    for (int i = 0; i < BW * BH; i++)
        depth[i] = 1e9f;
    for (u32 n = 0; n < sizeof parts; n++) {
        const u8 *t = m + 16;
        for (int i = 0; i < parts[n]; i++)
            t += 4 + 4 * word(t);
        for (u32 g = 0; g < word(t); g++) {
            const u8 *p = m + (word(t + 4 + 4 * g) & ~3u) + 4;
            u32 head = word(p - 4);
            const Face *f = &faces[head >> 16 & 7];
            for (u32 i = 0; i < (head & 0xFFFF) && f->code & 4; i++, p += 2 * f->size + 8 * f->corners) {
                Corner c[4];
                for (int j = 0; j < f->corners; j++) {
                    const u8 *v = p + 2 * f->size + 8 * j, *uv = p + 12 + j * f->step;
                    const u8 *rgb = p + 4 + (f->step == 12 ? j * 12 : 0);
                    float x = (s16)half(v), y = (s16)half(v + 2), z = (s16)half(v + 4);
                    c[j].x = BW / 2 - (x * way[0] + z * way[1]) * 0.55f;
                    c[j].y = (y + 1010) * 0.55f;
                    c[j].z = x * way[1] - z * way[0];
                    c[j].u = (float)(uv[0] - skin_x[k] % 64 * 4);
                    c[j].v = uv[1];
                    for (int q = 0; q < 3; q++)
                        c[j].c[q] = rgb[q];
                }
                draw_face(k, half(p + 14), &c[0], &c[1], &c[2]);
                if (f->corners == 4)
                    draw_face(k, half(p + 14), &c[1], &c[2], &c[3]);
            }
        }
    }

}

/* 64 x 80 points of 256 colours */
static void make_portrait(int k, u8 *points, u16 *colours)
{
    static u16 p15[PW * PH];
    int used = 1;

    draw_rider(k);
    /* 4 x 4 points become one; a dark line around it, as the other portraits have */
    for (int i = 0; i < PW * PH; i++) {
        float sum[3] = {0, 0, 0};
        int n = 0;
        for (int j = 0; j < FINE * FINE; j++) {
            int at = (i / PW * FINE + j / FINE) * BW + i % PW * FINE + j % FINE;
            if (depth[at] < 1e8f) {
                n++;
                for (int q = 0; q < 3; q++)
                    sum[q] += shade[at][q];
            }
        }
        p15[i] = 0;
        if (n >= FINE * FINE / 2) {
            p15[i] = 0x8000;
            for (int q = 0; q < 3; q++)
                p15[i] |= (u16)((int)(sum[q] / (float)n + 0.5f) << 5 * q);
        }
    }
    colours[0] = 0;
    for (int i = 0; i < PW * PH; i++) {
        int x = i % PW, y = i / PW, best = 0, least = 1 << 30;
        u16 c = p15[i];
        if (!c) {
            points[i] = 0;
            continue;
        }
        if ((x && !p15[i - 1]) || (x < PW - 1 && !p15[i + 1]) || (y && !p15[i - PW]))
            c = 0x8000 | (c >> 2 & 0x1CE7);
        for (int j = 1; j < used; j++) {
            int d = 0;
            for (int q = 0; q < 15; q += 5) {
                int e = (c >> q & 31) - (colours[j] >> q & 31);
                d += e * e;
            }
            if (d < least) {
                least = d;
                best = j;
            }
        }
        /* near enough is taken sooner when the places run out */
        if (least > (used < 160 ? 0 : used < 220 ? 2 : 1 << 29) && used < 256) {
            best = used;
            colours[used++] = c;
        }
        points[i] = (u8)best;
    }
    while (used < 256)
        colours[used++] = 0;
}

/* The face for the tables of records: 16 x 16 points of 16 colours, all of them filled as the others' are */
static void make_face(int k, u16 *points, u16 *colours)
{
    enum { N = 16, STEP = 14, LEFT = (BW - N * STEP) / 2, TOP = 6 };
    float p[N * N][3], c[16][3];
    int which[N * N] = {0};
    float back = k == FIRST ? 31 : 1; /* white behind dark hair */

    draw_rider(k);
    for (int i = 0; i < N * N; i++) {
        float sum[3] = {0, 0, 0};
        for (int j = 0; j < STEP * STEP; j++) {
            int at = (TOP + i / N * STEP + j / STEP) * BW + LEFT + i % N * STEP + j % STEP;
            for (int q = 0; q < 3; q++)
                sum[q] += depth[at] < 1e8f ? shade[at][q] : back;
        }
        for (int q = 0; q < 3; q++) { /* so small, it needs more contrast */
            float s = (sum[q] / (STEP * STEP) - 12) * 1.5f + 15;
            p[i][q] = s < 0 ? 0 : s > 31 ? 31 : s;
        }
    }
    /* the colours: each new one is the point worst served so far, then all move to the middle of theirs */
    memcpy(c[0], p[0], sizeof c[0]);
    for (int n = 1; n < 16 + 8; n++) {
        int used = n < 16 ? n : 16, worst = 0;
        float most = -1, sum[16][4] = {{0}};
        for (int i = 0; i < N * N; i++) {
            float least = 1e9f;
            for (int j = 0; j < used; j++) {
                float d = 0;
                for (int q = 0; q < 3; q++)
                    d += (p[i][q] - c[j][q]) * (p[i][q] - c[j][q]);
                if (d < least) {
                    least = d;
                    which[i] = j;
                }
            }
            if (least > most) {
                most = least;
                worst = i;
            }
            for (int q = 0; q < 3; q++)
                sum[which[i]][q] += p[i][q];
            sum[which[i]][3] += 1;
        }
        if (n < 16)
            memcpy(c[n], p[worst], sizeof c[n]);
        else if (n < 16 + 7)
            for (int j = 0; j < 16; j++)
                for (int q = 0; q < 3 && sum[j][3] > 0; q++)
                    c[j][q] = sum[j][q] / sum[j][3];
    }
    for (int j = 0; j < 16; j++) {
        colours[j] = 0x8000; /* so that black is not clear */
        for (int q = 0; q < 3; q++)
            colours[j] |= (u16)((int)(c[j][q] + 0.5f) << 5 * q);
    }
    memset(points, 0, N * N / 2);
    for (int i = 0; i < N * N; i++)
        points[i / 4] |= (u16)(which[i] << i % 4 * 4);
}

/* A record knows its rider by number, the one a rival counts as; the rival is in its two unused bytes.
   mark: who made it, for the new record of the player */
void port_rival_mark(u8 *unused)
{
    unused[0] = chosen[0] ? 'R' : 0;
    unused[1] = (u8)chosen[0];
}

/* The rival who made a record, or 0. Puts the face into the video memory and tells where: uv and colours as
   Draw_Sprite16 wants them, and the page. menu: 1 the menu before a race, 2 the main menu, 0 after a race.
   All these places are empty in the pictures the game has there */
s32 port_rival_face(const u8 *unused, s32 menu, u8 *uv, u16 *page)
{
    static const struct { u16 x, y, cx, cy; } place[3][3] = {
        {{0x1FC, 0x160, 0x380, 0x1CD}, {0x1FC, 0x1B0, 0x3A0, 0x1CD}, {0x1BC, 0x160, 0x3B0, 0x1CD}},
        {{0x3C0, 0x160, 0x3D0, 0x1C2}, {0x3C4, 0x160, 0x3E0, 0x1C2}, {0x3C8, 0x160, 0x3F0, 0x1C2}},
        {{0x200, 0xF0, 0x3D0, 0x1D8}, {0x204, 0xF0, 0x3E0, 0x1D8}, {0x208, 0xF0, 0x3F0, 0x1D8}},
    };
    static u16 points[3][64], colours[3][16];
    static int made[3];
    int n = unused[1] - FIRST, x, y, cx, cy;
    u16 clut;
    if (unused[0] != 'R' || n < 0 || n > LAST - FIRST || !model(unused[1]) || !pictures())
        return 0;
    if (!made[n])
        make_face(unused[1], points[n], colours[n]);
    made[n] = 1;
    x = place[menu][n].x, y = place[menu][n].y, cx = place[menu][n].cx, cy = place[menu][n].cy;
    gpu_load(x, y, 4, 16, points[n]);
    gpu_load(cx, cy, 16, 1, colours[n]);
    uv[0] = (u8)(x % 64 * 4);
    uv[1] = (u8)y;
    clut = (u16)(cy << 6 | cx / 16);
    memcpy(uv + 2, &clut, 2);
    *page = (u16)(y / 256 << 4 | x / 64);
    return unused[1];
}

/* The portrait, in the place of the clothes of rider 1 (its words in src/ovl/main_sel.c) */
void port_rival_portrait(s32 rival)
{
    static u8 points[3][PW * PH];
    static u16 colours[3][256];
    static int made[3];
    int n = rival - FIRST;
    if (n < 0 || n > LAST - FIRST || !model(rival) || !pictures())
        return;
    if (!made[n])
        make_portrait(rival, points[n], colours[n]);
    made[n] = 1;
    gpu_load(0x240, 0, PW / 2, PH, (const u16 *)(const void *)points[n]);
    gpu_load(0x300, 0x1DE, 256, 1, colours[n]);
}

/* The menu's riders are models of another format (TMD), bigger, and with 13 parts: the boots are parts of
 * the legs. Each part of a rival is put where the same part of the rider he or she counts as is: that
 * rider has a model in both formats, whose sizes tell how to get from one to the other. */
enum { TMD_PARTS = 13, TMD_FACES = 800 };
typedef struct { float v[3][3]; u16 uv[3], colours, page; } Triangle;
typedef struct { float middle[3], half[3], lean[3]; } Shape; /* lean: sideways for each step down */

static const struct { u8 part; s8 side; } menu_parts[TMD_PARTS] = { /* of a PMD; side: only the boot there */
    {0, 0}, {4, 0}, {5, 0}, {6, 0}, {7, 0}, {8, 0}, {9, 0}, {10, 0}, {11, 0}, {BOARD_PART, 1}, {1, 0}, {2, 0}, {BOARD_PART, -1},
};

/* Corners of a PMD for part n of the menu, turned as the menu's riders are */
static int part_faces(const u8 *m, int n, Triangle *to, int room_for)
{
    const u8 *t = m + 16;
    int made = 0;
    for (int i = 0; i < menu_parts[n].part; i++)
        t += 4 + 4 * word(t);
    for (u32 g = 0; g < word(t); g++) {
        const u8 *p = m + (word(t + 4 + 4 * g) & ~3u) + 4;
        u32 head = word(p - 4);
        const Face *f = &faces[head >> 16 & 7];
        for (u32 i = 0; i < (head & 0xFFFF) && f->code & 4; i++, p += 2 * f->size + 8 * f->corners) {
            if (menu_parts[n].side && (!is_boot(p, f->step, 1) ||
                                       ((s16)half(p + 2 * f->size + 4) > 0) != (menu_parts[n].side > 0)))
                continue;
            for (int half_of = 0; half_of < f->corners - 2 && made < room_for; half_of++, made++) {
                Triangle *q = &to[made];
                q->colours = half(p + 14);
                q->page = half(p + 14 + f->step);
                for (int j = 0; j < 3; j++) {
                    const u8 *v = p + 2 * f->size + 8 * (j + half_of);
                    q->uv[j] = half(p + 12 + (j + half_of) * f->step);
                    q->v[j][0] = (s16)half(v + 4);
                    q->v[j][1] = (s16)half(v + 2);
                    q->v[j][2] = (float)-(s16)half(v);
                }
            }
        }
    }
    return made;
}

/* The size of count corners; legs and arms are not upright, so their lean comes first */
static Shape shape_of(const float (*v)[3], int count, int limb)
{
    Shape s = {{0, 0, 0}, {1, 1, 1}, {0, 0, 0}};
    float mean[3] = {0, 0, 0}, yy = 0, low[3] = {1e9f, 1e9f, 1e9f}, high[3] = {-1e9f, -1e9f, -1e9f};
    for (int i = 0; i < count; i++)
        for (int k = 0; k < 3; k++)
            mean[k] += v[i][k] / (float)count;
    for (int i = 0; limb && i < count; i++) {
        float y = v[i][1] - mean[1];
        yy += y * y;
        for (int k = 0; k < 3; k += 2)
            s.lean[k] += y * (v[i][k] - mean[k]);
    }
    for (int k = 0; k < 3; k += 2)
        s.lean[k] = yy > 0 ? s.lean[k] / yy : 0;
    for (int i = 0; i < count; i++)
        for (int k = 0; k < 3; k++) {
            float x = v[i][k] - s.lean[k] * v[i][1];
            low[k] = x < low[k] ? x : low[k];
            high[k] = x > high[k] ? x : high[k];
        }
    for (int k = 0; k < 3 && count; k++) {
        s.middle[k] = (low[k] + high[k]) / 2;
        s.half[k] = high[k] - low[k] > 2 ? (high[k] - low[k]) / 2 : 1;
    }
    return s;
}

static float root(float x) /* square root */
{
    float r = x > 1 ? x : 1;
    for (int i = 0; i < 40; i++)
        r = (r + x / r) / 2;
    return r;
}

/* A normal for each corner, over all faces there that do not turn away much */
static void round_normals(const Triangle *t, int count, s16 (*out)[4])
{
    static float flat[TMD_FACES][3];
    for (int i = 0; i < count; i++) {
        float a[3], b[3], n[3], size;
        for (int k = 0; k < 3; k++) {
            a[k] = t[i].v[1][k] - t[i].v[0][k];
            b[k] = t[i].v[2][k] - t[i].v[0][k];
        }
        for (int k = 0; k < 3; k++)
            n[k] = a[(k + 2) % 3] * b[(k + 1) % 3] - a[(k + 1) % 3] * b[(k + 2) % 3];
        size = root(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        for (int k = 0; k < 3; k++)
            flat[i][k] = n[k] / size;
    }
    for (int i = 0; i < 3 * count; i++) {
        const float *at = t[i / 3].v[i % 3], *own = flat[i / 3];
        float n[3] = {0, 0, 0}, size;
        for (int j = 0; j < 3 * count; j++) {
            const float *p = t[j / 3].v[j % 3], *f = flat[j / 3];
            if (p[0] == at[0] && p[1] == at[1] && p[2] == at[2] && f[0] * own[0] + f[1] * own[1] + f[2] * own[2] > 0.2f)
                for (int k = 0; k < 3; k++)
                    n[k] += f[k];
        }
        size = root(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        for (int k = 0; k < 3; k++)
            out[i][k] = (s16)(n[k] / size * 4096);
        out[i][3] = 0;
    }
}

/* The menu's rider, his or her clothes in the place of those of rider 0. base: the model of the rider he or
   she counts as, a TMD whose offsets are addresses already. NULL: a file is missing */
u8 *port_rival_show(s32 rival)
{
    /* the size is that of the base rider in the ordinary clothes: with the extra ones Cindy has other boots */
    static const u8 line_of[3] = {9, 18, 27}; /* words of the file: where the models of Yaggi, Jin, Cindy are */
    static u8 *menu_models;
    static u32 tmd[(12 + TMD_PARTS * 28 + TMD_FACES * (3 * 16 + 28)) / 4];
    static Triangle all[TMD_FACES], old[TMD_FACES];
    static float corners[TMD_FACES * 3][3];
    static s16 normals[TMD_FACES * 3][4];
    const u8 *mine, *low, *base;
    u8 *out = (u8 *)tmd;
    u32 at = 12 + TMD_PARTS * 28;
    int used = 0;
    if (rival < FIRST || rival > LAST || !(low = model(port_rival_base(rival))) ||
        !(mine = build((u8 *)room_menu, rival, NULL, 0x200, 0x1DC)) ||
        !get(&menu_models, "\\TITLE\\CHR.DAT;1", MENU_SIZE))
        return NULL;
    base = menu_models + 4 * word(menu_models + 4 * line_of[rival - FIRST]);
    if (word(base + 8) != TMD_PARTS)
        return NULL;
    memset(tmd, 0, sizeof tmd);
    tmd[0] = 0x41;
    tmd[1] = 1; /* with addresses */
    tmd[2] = TMD_PARTS;
    for (int i = 0; i < TMD_PARTS; i++) {
        const u8 *part = base + 12 + 28 * i, *v = base + 12 + word(part);
        int count = (int)word(part + 4), n = part_faces(mine, i, all, TMD_FACES - used);
        int limb = i >= 3 && i % 3 != 0 ? i != 9 && i != 12 : i == 3 || i == 6;
        u32 info[7] = {0};
        Shape to, from;
        count = count > TMD_FACES * 3 ? TMD_FACES * 3 : count;
        for (int j = 0; j < count; j++)
            for (int k = 0; k < 3; k++)
                corners[j][k] = (s16)half(v + 8 * j + 2 * k);
        to = shape_of((const float (*)[3])corners, count, limb);
        count = 3 * part_faces(low, i, old, TMD_FACES);
        for (int j = 0; j < count; j++)
            memcpy(corners[j], old[j / 3].v[j % 3], sizeof corners[j]);
        from = shape_of((const float (*)[3])corners, count, limb);
        for (int j = 0; j < 3 * n; j++) {
            float *p = all[j / 3].v[j % 3], y = (p[1] - from.middle[1]) / from.half[1] * to.half[1] + to.middle[1];
            for (int k = 0; k < 3; k += 2)
                p[k] = (p[k] - from.lean[k] * p[1] - from.middle[k]) / from.half[k] * to.half[k] + to.middle[k] + to.lean[k] * y;
            p[1] = y;
        }
        round_normals(all, n, normals);
        info[0] = (u32)(uptr)(out + at);
        info[1] = info[3] = 3 * (u32)n;
        info[2] = info[0] + 8 * info[1];
        info[4] = info[2] + 8 * info[1];
        info[5] = (u32)n;
        memcpy(out + 12 + 28 * i, info, sizeof info);
        for (int j = 0; j < 3 * n; j++, at += 8) {
            s16 p[4] = {0};
            for (int k = 0; k < 3; k++)
                p[k] = (s16)all[j / 3].v[j % 3][k];
            memcpy(out + at, p, 8);
        }
        memcpy(out + at, normals, 8 * info[1]);
        at += 8 * info[1];
        for (int j = 0; j < n; j++, at += 28) {
            u16 f[14] = {0x0609, 0x3400, all[j].uv[0], all[j].colours, all[j].uv[1], all[j].page, all[j].uv[2], 0};
            for (int k = 0; k < 3; k++)
                f[8 + 2 * k] = f[9 + 2 * k] = (u16)(3 * j + k);
            memcpy(out + at, f, 28);
        }
        used += n;
    }
    load_skin(rival, 0x300, 0x1DC, 0x200, 0);
    return out;
}

/* Their names for the menu, 48 x 32 points of 4 bits each, side by side from (x, y): those of the results,
   rising to the right like the menu's, in its colours at (cx, cy). 0: a file is missing */
s32 port_rival_names(s32 x, s32 y, s32 cx, s32 cy)
{
    static const u8 plate[3][3] = {{192, 24, 48}, {168, 160, 40}, {0, 176, 48}}; /* place and width */
    u8 *file = NULL;
    u16 menu[16], to[16] = {0};
    int clear = 0, dark = 0, low = 1000;
    if (!model(FIRST) || !model(0) || !pictures() || !get(&file, "\\DATA\\EFFECT\\EFCT_FR.FBD;1", EFFECT_SIZE))
        return 0;
    gpu_store(cx, cy, 16, 1, menu);
    for (int i = 0; i < 16; i++) {
        int sum = (menu[i] & 31) + (menu[i] >> 5 & 31) + (menu[i] >> 10 & 31);
        if (!menu[i])
            clear = i;
        else if (sum < low) {
            low = sum;
            dark = i;
        }
    }
    const u8 *palette = file + 0x14 + 2 * ((0x1D1 - 0x1CC) * 0x100 + 0x70), *points = file + 0x14 + 0x100 * 0xD * 2;
    for (int i = 0; i < 16; i++) {
        u16 c = half(palette + 2 * i);
        int least = 1 << 30;
        to[i] = (u16)clear;
        for (int j = 0; j < 16 && c; j++) {
            int d = 0;
            for (int q = 0; q < 15; q += 5) {
                int e = (c >> q & 31) - (menu[j] >> q & 31);
                d += e * e;
            }
            if (menu[j] && d < least) {
                least = d;
                to[i] = (u16)j;
            }
        }
    }
    for (int n = 0; n < 3; n++) {
        u8 name[32][48];
        u16 out[32 * 12] = {0};
        memset(name, clear, sizeof name);
        for (int v = 0; v < 12; v++)
            for (int u = 0; u < plate[n][2]; u++) {
                int a = u + (48 - plate[n][2]) / 2, tx = plate[n][0] + u, ty = 0x100 + plate[n][1] + v;
                int w = half(points + 2 * (ty * 0xC0 + 0x180 - 0x140 + tx / 4)) >> (tx % 4 * 4) & 15;
                name[v + 4 + (47 - a) / 4][a] = (u8)to[w];
            }
        for (int i = 0; i < 32 * 48; i++) {
            int r = i / 48, a = i % 48, c = name[r][a];
            if (c == clear && ((r && name[r - 1][a] != clear) || (r < 31 && name[r + 1][a] != clear) ||
                               (a && name[r][a - 1] != clear) || (a < 47 && name[r][a + 1] != clear)))
                c = dark;
            out[i / 4] |= (u16)(c << i % 4 * 4);
        }
        gpu_load(x + n * 12, y, 12, 32, out);
    }
    free(file);
    return 1;
}

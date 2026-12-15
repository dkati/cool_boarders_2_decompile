/* The three rivals of the competition that nobody could choose: Jicchi, Nick and Kelly (its riders 4, 5
 * and 6). To the game a player who takes one of them is an ordinary rider, with his or her movements
 * and voice (port_rival_base); this file has the rest, from the game's own files: the model and the
 * clothes of the competition, better abilities than there, and for the menu a portrait from the staff movie and
 * the name from the results. */
#include "runtime.h"
#include "big_buffer.h"
#include "clothes.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

int cd_read_file(const char *name, u8 *out, u32 max);    /* cdrom.c: size, or -1 */
const u8 *movie_still(const char *name, u32 n);          /* movie.c */
void gpu_load(int x, int y, int w, int h, const u16 *p); /* gpu.c */
void gpu_store(int x, int y, int w, int h, u16 *p);
void port_own_clothes_guest(s32 x, s32 y, s32 line); /* own_clothes.c */
void port_own_clothes_race(s32 player, s32 x, s32 cy); /* own_clothes.c */
void port_own_clothes_racer(void);
void port_own_clothes_rival(s32 rival, s32 jacket, s32 trousers, s32 x, s32 cy);

enum {
    FIRST = 4, LAST = 6,
    BOARD_PART = 3,       /* of the 12 parts: the board with what is on it, and the boots */
    MODEL_SIZE = 0xABE0,  /* the game copies this much (Course_AllocParts) */
    FINE_SIZE = 0x24000,  /* a model made round */
    SKIN_W = 32, SKIN_H = 256, /* a rider's clothes: 128 points of 4 bits, with two lines of colours */
    PLAYER_SIZE = 0x40000,
    MENU_SIZE = 0xA0000,
    BOSS = 7, GRAY_RIDER, SNOWMAN, GUESTS = 3, /* rival_guests.h: chosen like a rival, but only in the competition */
};

static int chosen[2];
static s32 menu_own[2]; /* what the menu shows, with the numbers of the player's own clothes */
static u8 worn[2][2], menu_worn[2]; /* jacket and trousers of each player's rival, and of the one the menu shows */
static int is_boss[2]; /* the player is Boss, not in the competition */
static u8 *enemy1, *enemy2;  /* the pictures of riders 0 to 3, 6, 7 and of 4, 5 */
static u8 *player_files[2]; /* models: PLAYER0.DAT, PLAYER1.DAT */
static u8 *menu_models;

/* For state.c: who the player and the second one are. Returns the size */
u32 rivals_state(u8 *to, int loaded)
{
    struct { int chosen[2], is_boss[2]; u8 worn[2][2]; } now;
    if (loaded) {
        memcpy(&now, to, sizeof now);
        memcpy(chosen, now.chosen, sizeof chosen);
        memcpy(is_boss, now.is_boss, sizeof is_boss);
        memcpy(worn, now.worn, sizeof worn);
    } else {
        memset(&now, 0, sizeof now);
        memcpy(now.chosen, chosen, sizeof chosen);
        memcpy(now.is_boss, is_boss, sizeof is_boss);
        memcpy(now.worn, worn, sizeof worn);
        memcpy(to, &now, sizeof now);
    }
    return sizeof now;
}

static int is_rival(int r) { return r >= FIRST && r <= LAST; }
static int is_guest(int r) { return r >= BOSS && r <= SNOWMAN; }
static u32 guest_skills[GUESTS][4];
static u8 *guest_model(int r, int x, int cy, int board, int board_cy);
static void draw_plates(void);
static void boss_wear(int jacket, int x, int cy);

/* ---- who is who ---------------------------------------------------------- */
s32 port_rival(s32 player) { return chosen[player]; } /* 0 = one of the game's own riders */
void port_rival_set(s32 player, s32 rival) { chosen[player] = is_rival(rival) || is_guest(rival) ? rival : 0; }
s32 port_rival_base(s32 rival) { return rival == BOSS ? 1 : is_guest(rival) ? 0 : rival - FIRST; } /* Yaggi, Jin, Cindy */

/* In the competition the player's rider and the rival change places: whom to show for rider who */
s32 port_rival_look(s32 who)
{
    int r = chosen[0];
    return !r || r > BOSS ? who : who == port_rival_base(r) ? r : who == r ? port_rival_base(r) : who;
}

/* Their abilities as the player's riders, like a line of g_RiderSkills (src/ovl/free.c): jump, turn, how far across the
 * board may land and how hard a bump is, how slow to the side and the top speed in percent. In the competition's own table, for the
 * computer, they are the weakest of all, and nobody would choose them; so here each is as good as Gray or Snowman, but not as
 * Boss. Jicchi does everything well, Nick is fast and steady, Kelly jumps and spins. The menu's gauges: main_sel.c */
u8 *port_rival_skills(s32 player)
{
    static u32 skills[3][4] = {
        {0x1000, 0x1000, 0x0011FFB0, 0x006F0006}, /* -80, 17, 6, 111 */
        {0x0C00, 0x0C00, 0x0005FFC8, 0x00710006}, /* -56, 5, 6, 113 */
        {0x1400, 0x1C00, 0x0017FF94, 0x00690006}, /* -108, 23, 6, 105 */
    };
    int r = chosen[player];
    return is_guest(r) ? (u8 *)guest_skills[r - BOSS] : r ? (u8 *)skills[r - FIRST] : NULL;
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
    return get(&enemy1, "\\DATA\\CHR\\ENEMY1.FBD;1", ENEMY1_SIZE) && get(&enemy2, "\\DATA\\CHR\\ENEMY2.FBD;1", ENEMY2_SIZE) && cloth_folds(enemy1, enemy2);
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

static const float pi = 3.14159265f;

#include "rival_clothes.h"

/* Rival k in jacket and trousers 0 to 3, as the pictures on the disc are. 0: a file is missing */
int port_rival_sheet(int k, int jacket, int trousers, u16 *p, u16 *colours)
{
    const u8 wear[2] = {(u8)jacket, (u8)trousers};
    if (!pictures())
        return 0;
    for (int i = 0; i < SKIN_W * SKIN_H; i++)
        p[i] = skin_word(k, i % SKIN_W, i / SKIN_W);
    memcpy(colours, skin_palette(k), 0x400);
    dress(k, wear, p, colours);
    return 1;
}

static void load_skin(int k, const u8 *wear, int cx, int cy, int x, int y)
{
    static u16 p[SKIN_W * SKIN_H], colours[0x200];
    if (!port_rival_sheet(k, wear[0], wear[1], p, colours))
        return;
    gpu_load(x, y, SKIN_W, SKIN_H, p);
    gpu_load(cx, cy, 256, 2, colours);
}

/* The clothes for the next race: 0 those of the competition, 1 to 3 rival_clothes.h. rider: the one of the setup.
   Returns whether the player has a rival */
s32 port_rival_wear(s32 player, s32 rider, s32 jacket, s32 trousers)
{
    is_boss[player] = !chosen[player] && rider == 4;
    worn[player][0] = (u8)(jacket >= 0 && jacket < CLOTHES ? jacket : 0);
    worn[player][1] = (u8)(trousers >= 0 && trousers < CLOTHES ? trousers : 0);
    return chosen[player] != 0;
}

static void menu_skin(int rival)
{
    load_skin(rival, menu_worn, 0x300, 0x1DC, 0x200, 0);
    port_own_clothes_rival(rival, menu_own[0], menu_own[1], 0x200, 0x1DC);
}

/* The same for the rider in the menu */
void port_rival_dress(s32 rival, s32 jacket, s32 trousers)
{
    menu_worn[0] = (u8)(jacket >= 0 && jacket < CLOTHES ? jacket : 0);
    menu_worn[1] = (u8)(trousers >= 0 && trousers < CLOTHES ? trousers : 0);
    menu_own[0] = jacket;
    menu_own[1] = trousers;
    if (rival >= FIRST && rival <= LAST)
        menu_skin(rival);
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
    u32 at, room_for;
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
            if (w->at + (u32)size > w->room_for)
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
    Writer w = {out, 0x200, MODEL_SIZE};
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

/* ---- round models ----------------------------------------------------------
 * The competition's models are for riders in the distance: few faces, with corners where the others are
 * round. Near by, every triangle becomes n * n smaller ones on a curved surface through its corners, at right
 * angles to the normals there ("PN triangles", Vlachos and others, 2001). */
typedef struct { float v[3][3], c[3][3]; u8 uv[3][2], joint[3], lid; u16 colours, page; } Triangle; /* c: light, 128 = 1;
   joint: the corner is where another part goes on; lid: the face closes such an end */
enum { COARSE = 260 }; /* the most triangles of a part before */

static float root(float x) /* square root */
{
    float r = x > 1 ? x : 1;
    for (int i = 0; i < 40; i++)
        r = (r + x / r) / 2;
    return r;
}

static float dot(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

static void unit(float *n)
{
    float size = root(dot(n, n));
    for (int k = 0; k < 3; k++)
        n[k] = dot(n, n) > 0 ? n[k] / size : 0;
}

/* The triangles of part n of a model with addresses inside; side: 0 all, else only the boot there */
static int triangles_of(const u8 *m, int n, int side, Triangle *to, int room_for)
{
    const u8 *t = m + 16;
    int made = 0;
    while (n--)
        t += 4 + 4 * word(t);
    for (u32 g = 0; g < word(t); g++) {
        const u8 *p = m + (word(t + 4 + 4 * g) & ~3u) + 4;
        u32 head = word(p - 4);
        const Face *f = &faces[head >> 16 & 7];
        for (u32 i = 0; i < (head & 0xFFFF) && f->code & 4; i++, p += 2 * f->size + 8 * f->corners) {
            if (side && (!is_boot(p, f->step, 1) || ((s16)half(p + 2 * f->size + 4) > 0) != (side > 0)))
                continue;
            for (int second = 0; second < f->corners - 2 && made < room_for; second++, made++) {
                static const u8 order[2][3] = {{0, 1, 2}, {2, 1, 3}}; /* both turn the same way */
                Triangle *q = &to[made];
                memset(q->joint, 0, sizeof q->joint);
                q->lid = 0;
                q->colours = half(p + 14);
                q->page = half(p + 14 + f->step);
                for (int j = 0; j < 3; j++) {
                    int c = order[second][j];
                    const u8 *v = p + 2 * f->size + 8 * c, *light = p + 4 + (f->step == 12 ? 12 * c : 0);
                    memcpy(q->uv[j], p + 12 + c * f->step, 2);
                    for (int k = 0; k < 3; k++) {
                        q->v[j][k] = (s16)half(v + 2 * k);
                        q->c[j][k] = light[k];
                    }
                }
            }
        }
    }
    return made;
}

/* How round part n of a model becomes: 0 flat, 1 quite; and how much of that lengthways. An arm is round, but
   straight from the shoulder to the elbow */
typedef struct { float bend, along; } Roundness;
static Roundness roundness(int part)
{
    return part == 0 ? (Roundness){0.7f, 1} : part == BOARD_PART ? (Roundness){0.4f, 1} : /* head, boots */
           part == 4 || part == 5 ? (Roundness){0.6f, 0.4f} : (Roundness){0.6f, 0.35f};  /* body, limbs */
}

/* n * n triangles for each one, as part `part` of a model wants it */
static int make_round(const Triangle *in, int count, int n, int part, Triangle *out)
{
    static float flat[COARSE][3], normal[COARSE * 3][3];
    Roundness round = roundness(part);
    int made = 0;
    count = count > COARSE ? COARSE : count;
    for (int i = 0; i < count; i++) {
        float a[3], b[3];
        for (int k = 0; k < 3; k++) {
            a[k] = in[i].v[1][k] - in[i].v[0][k];
            b[k] = in[i].v[2][k] - in[i].v[0][k];
        }
        for (int k = 0; k < 3; k++)
            flat[i][k] = a[(k + 1) % 3] * b[(k + 2) % 3] - a[(k + 2) % 3] * b[(k + 1) % 3];
        unit(flat[i]);
    }
    /* one normal for each place, whatever the face: so there are no gaps between the new ones. Each face
       counts as much as its corner there is wide */
    for (int i = 0; i < 3 * count; i++) {
        const float *at = in[i / 3].v[i % 3];
        float sum[3] = {0, 0, 0};
        for (int j = 0; j < 3 * count; j++) {
            const float *p = in[j / 3].v[j % 3], *q = in[j / 3].v[(j + 1) % 3], *r = in[j / 3].v[(j + 2) % 3];
            float a[3], b[3], wide;
            if (p[0] != at[0] || p[1] != at[1] || p[2] != at[2] || in[j / 3].lid || in[i / 3].lid)
                continue;
            for (int k = 0; k < 3; k++) {
                a[k] = q[k] - p[k];
                b[k] = r[k] - p[k];
            }
            unit(a);
            unit(b);
            wide = 1 - dot(a, b);
            for (int k = 0; k < 3; k++)
                sum[k] += flat[j / 3][k] * wide;
        }
        if (dot(sum, sum) < 0.01f) /* a thin sheet: no side is the right one */
            sum[0] = sum[1] = sum[2] = 0;
        unit(sum);
        sum[1] *= in[i / 3].joint[i % 3] ? 0 : round.along; /* both parts are curved the same way there */
        unit(sum);
        memcpy(normal[i], sum, sizeof sum);
    }
    for (int i = 0; i < count; i++) {
        const Triangle *t = &in[i];
        float edge[3][3][3], middle[3];
        for (int a = 0; a < 3; a++)
            for (int b = 0; b < 3; b++) { /* the point a third of the way from corner a to b */
                float way[3], rise;
                for (int k = 0; k < 3; k++)
                    way[k] = t->v[b][k] - t->v[a][k];
                rise = dot(way, normal[3 * i + a]) * round.bend;
                for (int k = 0; k < 3; k++)
                    edge[a][b][k] = t->v[a][k] + (way[k] - rise * normal[3 * i + a][k]) / 3;
            }
        for (int k = 0; k < 3; k++) {
            float e = (edge[0][1][k] + edge[1][0][k] + edge[1][2][k] + edge[2][1][k] + edge[2][0][k] + edge[0][2][k]) / 6;
            middle[k] = e + (e - (t->v[0][k] + t->v[1][k] + t->v[2][k]) / 3) / 2;
        }
        for (int row = 0; row < n; row++)
            for (int at = 0; at < 2 * row + 1; at++) {
                int x = at / 2, down = at % 2;
                /* corners as steps from corner 0: rows down, then to the right */
                int corner[3][2] = {{row, x}, {row + 1, x}, {row + 1, x + 1}};
                if (down) {
                    corner[1][0] = row + 1, corner[1][1] = x + 1;
                    corner[2][0] = row, corner[2][1] = x + 1;
                }
                Triangle *q = &out[made++];
                *q = *t;
                for (int j = 0; j < 3; j++) {
                    float w[3];
                    w[2] = (float)corner[j][1] / (float)n;
                    w[1] = (float)(corner[j][0] - corner[j][1]) / (float)n;
                    w[0] = (float)(n - corner[j][0]) / (float)n;
                    for (int k = 0; k < 3; k++) {
                        float sum = 6 * w[0] * w[1] * w[2] * middle[k];
                        for (int a = 0; a < 3; a++) {
                            sum += w[a] * w[a] * w[a] * t->v[a][k];
                            for (int b = 0; b < 3; b++)
                                sum += a == b ? 0 : 3 * w[a] * w[a] * w[b] * edge[a][b][k];
                        }
                        q->v[j][k] = sum;
                        q->c[j][k] = w[0] * t->c[0][k] + w[1] * t->c[1][k] + w[2] * t->c[2][k];
                    }
                    for (int k = 0; k < 2; k++)
                        q->uv[j][k] = (u8)(w[0] * t->uv[0][k] + w[1] * t->uv[1][k] + w[2] * t->uv[2][k] + 0.5f);
                }
            }
    }
    return made;
}

/* ---- where two parts meet ---------------------------------------------------
 * An arm, a leg and the body are tubes, and where one goes on as another both end in a ring of the same shape.
 * So that nothing shows there the rings become one, each a little inside the other tube. */
enum { TMD_PARTS = 13 };
static const struct { u8 part; s8 side; } menu_parts[TMD_PARTS] = { /* of a PMD; side: only the boot there */
    {0, 0}, {4, 0}, {5, 0}, {6, 0}, {7, 0}, {8, 0}, {9, 0}, {10, 0}, {11, 0}, {BOARD_PART, 1}, {1, 0}, {2, 0}, {BOARD_PART, -1},
};
typedef struct { Triangle *t; int count; } Part; /* as in menu_parts */
typedef struct { float v[12][3], middle[3], top[3], height; int count, pointed; } Ring; /* top: the point of a pointed end */

/* The menu's riders look another way than those of the races. way 1: to the menu's, -1: back */
static void turn(const Part *p, int way)
{
    for (int i = 0; i < 3 * p->count; i++) {
        float *v = p->t[i / 3].v[i % 3], x = v[0];
        v[0] = v[2] * (float)way;
        v[2] = -x * (float)way;
    }
}

static int same(const float *a, const float *b) { return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; }

static void into_ring(Ring *r, const float *v)
{
    for (int i = 0; i < r->count; i++)
        if (same(r->v[i], v))
            return;
    if (r->count < 12)
        memcpy(r->v[r->count++], v, sizeof r->v[0]);
}

/* The lower (way 1) or upper (way -1) end of a part */
static Ring ring_of(const Part *p, int way)
{
    Ring r = {0};
    float end = -1e9f, other = -1e9f, size = 0, x, z;
    for (int i = 0; i < 3 * p->count; i++) {
        const float *v = p->t[i / 3].v[i % 3];
        if (v[1] * (float)way > end)
            end = v[1] * (float)way, memcpy(r.top, v, sizeof r.top);
        other = -v[1] * (float)way > other ? -v[1] * (float)way : other;
    }
    r.height = end + other;
    for (int pass = 0; pass < 2 && !r.pointed; pass++) { /* round a point, or the last corners */
        r.count = 0;
        for (int i = 0; i < 3 * p->count; i++) {
            const Triangle *t = &p->t[i / 3];
            const float *v = t->v[i % 3];
            if (pass ? v[1] * (float)way > end - r.height / 10
                     : !same(v, r.top) && (same(t->v[0], r.top) || same(t->v[1], r.top) || same(t->v[2], r.top)))
                into_ring(&r, v);
        }
        memset(r.middle, 0, sizeof r.middle);
        for (int i = 0; i < r.count; i++)
            for (int k = 0; k < 3; k++)
                r.middle[k] += r.v[i][k] / (float)r.count;
        for (int i = 0; i < r.count; i++) {
            x = r.v[i][0] - r.middle[0], z = r.v[i][2] - r.middle[2];
            size += root(x * x + z * z) / (float)r.count;
        }
        x = r.top[0] - r.middle[0], z = r.top[2] - r.middle[2];
        r.pointed = !pass && root(x * x + z * z) < size / 2;
    }
    return r;
}

/* Corner i of the ring goes to `to` */
static void move_corner(const Part *p, const float *from, const float *to, int joint)
{
    for (int i = 0; i < 3 * p->count; i++) {
        Triangle *t = &p->t[i / 3];
        if (!same(t->v[i % 3], from) || t->joint[i % 3])
            continue;
        memcpy(t->v[i % 3], to, sizeof t->v[0]);
        t->joint[i % 3] = (u8)joint;
    }
}

/* The ring r of a part has its new places; the faces that close it. flat: no point either */
static void close_end(const Part *p, const Ring *r, const float (*to)[3], int flat)
{
    float middle[3] = {0, 0, 0};
    for (int i = 0; i < p->count; i++) {
        Triangle *t = &p->t[i];
        int in = 0;
        for (int j = 0; j < 3; j++)
            for (int c = 0; c <= r->count; c++)
                if (c < r->count ? same(t->v[j], r->v[c]) : r->pointed && same(t->v[j], r->top)) {
                    in++;
                    break;
                }
        t->lid |= in == 3;
    }
    for (int i = 0; i < r->count; i++) {
        for (int k = 0; k < 3; k++)
            middle[k] += to[i][k] / (float)r->count;
        move_corner(p, r->v[i], to[i], 1);
    }
    if (flat && r->pointed)
        move_corner(p, r->top, middle, 2);
}

/* The light at a corner of two parts, over all their faces there; taken first and given to both */
static void same_light(const Part *const *p, const float *const *from)
{
    float sum[3] = {0, 0, 0};
    int many = 0;
    for (int give = 0; give < 2; give++)
        for (int k = 0; k < 2; k++)
            for (int i = 0; i < 3 * p[k]->count; i++) {
                Triangle *t = &p[k]->t[i / 3];
                if (!same(t->v[i % 3], from[k]))
                    continue;
                many += !give;
                for (int c = 0; c < 3; c++)
                    if (give)
                        t->c[i % 3][c] = sum[c] / (float)many;
                    else
                        sum[c] += t->c[i % 3][c];
            }
}

/* The last points of a picture at the end of a part often belong to its neighbour in the file: leave them out */
static void trim_pictures(const Part *p)
{
    for (int i = 0; i < p->count; i++) {
        Triangle *t = &p->t[i];
        float way[2] = {0, 0}, in = 0, out = 0;
        int k;
        for (int j = 0; j < 3; j++)
            t->joint[j] ? in++ : out++;
        if (t->lid || in == 0 || out == 0)
            continue;
        for (int j = 0; j < 3; j++)
            for (k = 0; k < 2; k++)
                way[k] += t->joint[j] ? -t->uv[j][k] / in : t->uv[j][k] / out;
        k = way[1] * way[1] > way[0] * way[0];
        for (int j = 0; j < 3 && way[k] * way[k] > 64; j++)
            if (t->joint[j])
                t->uv[j][k] = (u8)(t->uv[j][k] + (way[k] > 0 ? 2 : -2));
    }
}

static void join_parts(const Part *parts, int flat)
{
    static const u8 pairs[5][2] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {10, 11}}; /* body, arms, legs */
    Ring hips = ring_of(&parts[2], 1), leg[2] = {ring_of(&parts[7], -1), ring_of(&parts[10], -1)};
    float low[3] = {1e9f, 1e9f, 1e9f}, high[3] = {-1e9f, -1e9f, -1e9f}, to[2][12][3];
    for (int i = 0; i < 5; i++) {
        const Part *p[2] = {&parts[pairs[i][0]], &parts[pairs[i][1]]};
        Ring r[2] = {ring_of(p[0], 1), ring_of(p[1], -1)};
        int other[12], taken = 0, n = r[0].count;
        for (int c = 0; c < n; c++) { /* the corner of the other ring that is nearest */
            float best = 1e18f;
            for (int d = 0; d < r[1].count; d++) {
                float x = r[0].v[c][0] - r[0].middle[0] - r[1].v[d][0] + r[1].middle[0];
                float z = r[0].v[c][2] - r[0].middle[2] - r[1].v[d][2] + r[1].middle[2];
                if (x * x + z * z < best)
                    best = x * x + z * z, other[c] = d;
            }
            taken |= 1 << other[c];
        }
        if (n < 3 || n != r[1].count || taken != (1 << n) - 1)
            continue;
        for (int c = 0; c < n; c++) {
            float inside = r[0].height * 0.03f;
            same_light(p, (const float *const[2]){r[0].v[c], r[1].v[other[c]]});
            for (int k = 0; k < 3; k++)
                to[0][c][k] = to[1][other[c]][k] = (r[0].v[c][k] + r[1].v[other[c]][k]) / 2;
            to[0][c][1] += inside;
            to[1][other[c]][1] -= inside;
        }
        for (int k = 0; k < 2; k++)
            close_end(p[k], &r[k], (const float (*)[3])to[k], flat);
        trim_pictures(p[0]);
        trim_pictures(p[1]);
    }
    /* the legs begin inside the hips, which are there as wide as both */
    for (int i = 0; i < 2; i++) {
        for (int c = 0; c < leg[i].count; c++)
            for (int k = 0; k < 3; k++) {
                float v = leg[i].v[c][k];
                low[k] = v < low[k] ? v : low[k];
                high[k] = v > high[k] ? v : high[k];
                to[i][c][k] = k == 1 ? v - leg[i].height * 0.04f : v + (leg[i].middle[k] - v) * 0.15f;
            }
        close_end(&parts[i ? 10 : 7], &leg[i], (const float (*)[3])to[i], flat);
    }
    for (int k = 0; k < 3; k += 2) {
        float a = 1e9f, b = -1e9f;
        for (int c = 0; c < hips.count; c++) {
            a = hips.v[c][k] < a ? hips.v[c][k] : a;
            b = hips.v[c][k] > b ? hips.v[c][k] : b;
        }
        for (int c = 0; c < hips.count; c++)
            to[0][c][k] = b > a ? low[k] + (hips.v[c][k] - a) / (b - a) * (high[k] - low[k]) : hips.v[c][k];
    }
    for (int c = 0; c < hips.count; c++) {
        to[0][c][1] = hips.v[c][1];
        move_corner(&parts[2], hips.v[c], to[0][c], 0);
    }
}

static s16 nearest(float x) { return (s16)(x < 0 ? x - 0.5f : x + 0.5f); }

/* ---- heads and bodies of their own ------------------------------------------
 * The competition's heads have no neck and a flat face. For the races; the menu has its own ones (rival_heads.h).
 * All in the places of the models, turned as in part_faces: the face looks to +z, y goes down. */
enum { NECK = 36 }; /* triangles */
typedef struct { float top, brow, chin, middle; } Head; /* y; y; y; z */
static const Head heads[3] = {
    {-945, -873, -697, -52},
    {-963, -866, -673, -35},
    {-957, -886, -675, -50},
};

/* 1 at 0, 0 from 1 on */
static float bump(float x) { return x * x < 1 ? (1 - x * x) * (1 - x * x) : 0; }

/* A nose, a chin and a jaw for the round head, and less height; returns the number with the neck */
static int shape_head(int rival, const Triangle *rough, int count, Triangle *t, int made)
{
    const Head *h = &heads[rival - FIRST];
    const Triangle *skin = rough;
    float best = 1e9f, y0 = h->chin - 50, y1 = h->chin + 60;
    u8 uv[2];
    for (int i = 0; i < 3 * made; i++) {
        float *v = t[i / 3].v[i % 3], at = (v[1] - h->brow) / (h->chin - h->brow), face = step(h->middle, h->middle + 60, v[2]);
        v[2] += face * 24 * bump(v[0] / 24) * step(0.34f, 0.66f, at) * (1 - step(0.66f, 0.78f, at));
        v[2] += face * 9 * bump(v[0] / 50) * step(0.75f, 0.95f, at);
        v[2] -= face * 5 * (bump((v[0] - 42) / 34) + bump((v[0] + 42) / 34)) * bump((at - 0.38f) / 0.2f);
        v[0] *= 1 - face * 0.2f * step(0.45f, 1.05f, at);
        v[1] = h->top + (v[1] - h->top) * 0.88f;
    }
    /* the neck has the colour of a cheek */
    for (int i = 0; i < count; i++) {
        const Triangle *q = &rough[i];
        float x = (q->v[0][0] + q->v[1][0] + q->v[2][0]) / 3 - 40, y = (q->v[0][1] + q->v[1][1] + q->v[2][1]) / 3 - h->chin + 40;
        float z = (q->v[0][2] + q->v[1][2] + q->v[2][2]) / 3 - 60;
        if (x * x + y * y + z * z < best)
            best = x * x + y * y + z * z, skin = q;
    }
    for (int k = 0; k < 2; k++)
        uv[k] = (u8)((skin->uv[0][k] + skin->uv[1][k] + skin->uv[2][k]) / 3);
    for (int i = 0; i < NECK; i++, made++) {
        static const s8 ring[7][2] = {{4, 0}, {2, 4}, {-2, 4}, {-4, 0}, {-2, -4}, {2, -4}, {4, 0}};
        static const u8 corner[2][3][2] = {{{0, 0}, {1, 1}, {1, 0}}, {{0, 0}, {0, 1}, {1, 1}}};
        Triangle *q = &t[made];
        *q = *skin;
        for (int j = 0; j < 3; j++) {
            const u8 *c = corner[i % 2][j];
            const s8 *at = ring[i / 2 % 6 + c[1]];
            q->v[j][0] = (float)at[0] * 11;
            q->v[j][1] = y0 + (y1 - y0) * (float)(i / 12 + c[0]) / 3;
            q->v[j][2] = h->middle - 16 + (float)at[1] * 9;
            memcpy(q->uv[j], uv, sizeof uv);
            for (int k = 0; k < 3; k++)
                q->c[j][k] = (skin->c[0][k] + skin->c[1][k] + skin->c[2][k]) / 3;
        }
    }
    return made;
}

#include "rival_heads.h"

/* Nick and, less so, Jicchi are broad beside the others: narrower, most at the waist */
static void slim(int rival, const Part *parts)
{
    static const float shape[3][4] = {{0.97f, 0.88f, 0.90f, 0.95f}, {0.92f, 0.80f, 0.68f, 0.92f}, {1, 1, 1, 1}};
    const float *to = shape[rival - FIRST]; /* shoulders, waist sideways and from the front to the back, limbs */
    for (int i = 1; i < TMD_PARTS; i++) {
        float middle[3] = {0, 0, 0};
        if (menu_parts[i].part == BOARD_PART)
            continue;
        for (int j = 0; j < 3 * parts[i].count; j++)
            for (int k = 0; k < 3; k++)
                middle[k] += parts[i].t[j / 3].v[j % 3][k] / (float)(3 * parts[i].count);
        if (i <= 2)
            middle[0] = 0, middle[2] = -50;
        for (int j = 0; j < 3 * parts[i].count; j++) {
            float *v = parts[i].t[j / 3].v[j % 3], down = step(-650, -200, v[1]);
            for (int k = 0; k < 3; k += 2)
                v[k] = middle[k] + (v[k] - middle[k]) * (i <= 2 ? to[0] + (to[1 + k / 2] - to[0]) * down : to[3]);
        }
    }
}

/* The same model, with room for FINE_SIZE, round. board: as for build */
static void build_round(u8 *out, int rival, const u8 *rough, const u8 *board)
{
    enum { N = 2, HEAD = N + N / 2, SIZE = 2 * 0x28 + 3 * 8 };
    static Triangle *in, *made;
    Part parts[TMD_PARTS];
    Writer w = {out, 0x200, FINE_SIZE};
    u32 at = 16;
    if (!in) {
        in = big_buffer(TMD_PARTS * COARSE * sizeof *in);
        made = big_buffer((COARSE * HEAD * HEAD + NECK) * sizeof *made);
    }
    memset(out, 0, FINE_SIZE);
    memcpy(out, rough, 16);
    for (int i = 0; i < TMD_PARTS; i++) {
        int boots = menu_parts[i].part == BOARD_PART; /* both are one part here */
        parts[i].t = in + i * COARSE;
        parts[i].count = triangles_of(rough, menu_parts[i].part, boots ? 0 : menu_parts[i].side, parts[i].t, COARSE);
        turn(&parts[i], 1);
    }
    slim(rival, parts);
    join_parts(parts, 0);
    for (int i = 0; i < 12; i++) {
        u32 list[17], head;
        const Part *p = parts;
        int n = i == BOARD_PART && board ? copy_part(&w, list + 1, board, i, 2, -1, 0, 0) : 0;
        int count;
        for (int j = 0; j < TMD_PARTS; j++)
            p = menu_parts[j].part == i ? &parts[j] : p;
        count = menu_parts[p - parts].part == i ? make_round(p->t, p->count, i ? N : HEAD, i, made) : 0;
        if (!i)
            count = shape_head(rival, p->t, p->count, made, count);
        turn(&(Part){made, count}, -1);
        if (w.at + 4 + (u32)count * SIZE > FINE_SIZE) /* never so far: rivaltest.c */
            count = (int)((FINE_SIZE - w.at - 4) / SIZE);
        list[++n] = w.at;
        list[0] = (u32)n;
        head = 0x120000 | (u32)count; /* triangles with a picture and light at each corner */
        memcpy(out + w.at, &head, 4);
        w.at += 4;
        for (int t = 0; t < count; t++, w.at += SIZE) {
            u8 *to = out + w.at;
            const Triangle *q = &made[t];
            for (int j = 0; j < 3; j++) {
                s16 v[4] = {nearest(q->v[j][0]), nearest(q->v[j][1]), nearest(q->v[j][2]), 0};
                for (int k = 0; k < 3; k++)
                    to[4 + 12 * j + k] = (u8)(q->c[j][k] + 0.5f);
                memcpy(to + 12 + 12 * j, q->uv[j], 2);
                memcpy(to + 2 * 0x28 + 8 * j, v, 8);
            }
            memcpy(to + 14, &q->colours, 2);
            memcpy(to + 26, &q->page, 2);
            to[3] = 0x28 / 4 - 1;
            to[7] = 0x34;
            memcpy(to + 0x28, to, 0x28);
        }
        memcpy(out + at, list, 4 + 4 * (size_t)n);
        at += 4 + 4 * (u32)n;
    }
}

static u32 room[2][FINE_SIZE / 4], room_copy[2][FINE_SIZE / 4], room_base[MODEL_SIZE / 4], room_rough[MODEL_SIZE / 4];

static const u16 at[2][2] = {{0x240, 0x1ED}, {0x260, 0x1F4}}; /* the players' clothes and colours */

static u8 *player_model(s32 player, u8 *loaded)
{
    if (is_guest(chosen[player])) {
        u8 *guest = guest_model(chosen[player], at[player][0], at[player][1], 0x200, player ? 0x1F6 : 0x1EF);
        draw_plates();
        return guest ? guest : loaded;
    }
    if (is_boss[player])
        boss_wear(worn[player][0], at[player][0], at[player][1]);
    u8 *m = chosen[player] ? build((u8 *)room_rough, chosen[player], NULL, at[player][0], at[player][1]) : NULL;
    if (!m)
        return loaded;
    build_round((u8 *)room[player], chosen[player], m, loaded);
    memcpy(room_copy[player], room[player], FINE_SIZE);
    load_skin(chosen[player], worn[player], 0x300, at[player][1], at[player][0], 0);
    return (u8 *)room[player];
}

/* For the race: the clothes over those loaded for the player, and the model in place of the loaded one */
u8 *port_rival_model(s32 player, u8 *loaded)
{
    u8 *m = player_model(player, loaded);
    port_own_clothes_race(player, at[player][0], at[player][1]);
    return m;
}

/* The same for the other half of a split screen, in place of the game's copy of it, which has less room */
u8 *port_rival_copy(s32 player, u8 *copy)
{
    return is_rival(chosen[player]) && pictures() && model(chosen[player]) ? (u8 *)room_copy[player] : copy;
}

/* The race of the competition has all eight riders, models[1] to [8]: the player's and the rival change
   places. The clothes of all eight are there (ENEMY1.FBD, ENEMY2.FBD). Returns whose place the player's clothes
   have, -1 that of the rider */
static int racers(s32 *models)
{
    int r = chosen[0], me = port_rival_base(r);
    const u8 *other;
    if (is_guest(r)) {
        int place = r == BOSS ? BOSS : me; /* whose clothes' place */
        u8 *guest = guest_model(r, skin_x[place], skin_colours[place], 0x140, 0x1FD);
        draw_plates();
        if (!guest)
            return place;
        if (r == BOSS && (other = model(me))) {
            memcpy(room_base, other, MODEL_SIZE);
            models[BOSS + 1] = (s32)(uptr)room_base;
        }
        models[me + 1] = (s32)(uptr)guest;
        return place;
    }
    if (!r || !(other = model(me)) || !build((u8 *)room_rough, r, NULL, skin_x[r], skin_colours[r]))
        return -1;
    build_round((u8 *)room[0], r, (u8 *)room_rough, rt_ptr((u32)models[me + 1], 4));
    memcpy(room_base, other, MODEL_SIZE);
    models[me + 1] = (s32)(uptr)room[0];
    models[r + 1] = (s32)(uptr)room_base;
    load_skin(r, worn[0], 0x300, skin_colours[r], skin_x[r], 0);
    return r;
}

void port_own_clothes_competition(void); /* own_clothes.c */

void port_rival_racers(s32 *models)
{
    port_own_clothes_competition();
    int place = racers(models);
    if (place < 0)
        port_own_clothes_racer();
    else
        port_own_clothes_race(0, skin_x[place], skin_colours[place]);
}

/* ---- the menu ------------------------------------------------------------ */
enum { PW = 64, PH = 80, FINE = 4, BW = PW * FINE, BH = PH * FINE };
enum { FACE_SIZE = 16 * 14, FACE_LEFT = (BW - FACE_SIZE) / 2, FACE_TOP = 6 }; /* make_face */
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
static void draw_model(int k)
{
    static const u8 parts[] = {4, 6, 8, 0};
    static const float way[2] = {0.42f, 0.91f}; /* 65 degrees */
    const u8 *m = model(k);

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

#include "rival_pictures.h"

static int draw_rider(int k, int face) /* 1: from the drawing */
{
    if (!depth) {
        depth = big_buffer(BW * BH * sizeof *depth);
        shade = big_buffer(BW * BH * sizeof *shade);
    }
    if (drawing(k, face))
        return 1;
    draw_model(k); /* a disc image without its movies */
    return 0;
}

/* 64 x 80 points of 256 colours */
static void make_portrait(int k, u8 *points, u16 *colours)
{
    static u16 p15[PW * PH];
    int used = 1;

    draw_rider(k, 0);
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
        int x = i % PW, y = i / PW;
        u16 c = p15[i];
        if (!c) {
            points[i] = 0;
            continue;
        }
        if ((x && !p15[i - 1]) || (x < PW - 1 && !p15[i + 1]) || (y && !p15[i - PW]))
            c = 0x8000 | (c >> 2 & 0x1CE7);
        points[i] = colour_number(c, colours, &used);
    }
    while (used < 256)
        colours[used++] = 0;
}

/* The face for the tables of records: 16 x 16 points of 16 colours, all of them filled as the others' are */
static void make_face(int k, u16 *points, u16 *colours)
{
    enum { N = 16, STEP = FACE_SIZE / N, LEFT = FACE_LEFT, TOP = FACE_TOP };
    float p[N * N][3], c[16][3];
    int which[N * N] = {0};
    float back = k == FIRST ? 31 : 1; /* white behind dark hair */

    int drawn = draw_rider(k, 1);
    for (int i = 0; i < N * N; i++) {
        float sum[3] = {0, 0, 0};
        for (int j = 0; j < STEP * STEP; j++) {
            int at = (TOP + i / N * STEP + j / STEP) * BW + LEFT + i % N * STEP + j % STEP;
            for (int q = 0; q < 3; q++)
                sum[q] += depth[at] < 1e8f ? shade[at][q] : back;
        }
        for (int q = 0; q < 3; q++) { /* so small, it needs more contrast */
            float s = (sum[q] / (STEP * STEP) - 12) * (drawn ? 1.15f : 1.5f) + (drawn ? 12 : 15);
            p[i][q] = s < 0 ? 0 : s > 31 ? 31 : s;
        }
    }
    few_colours((const float (*)[3])p, N * N, which, c);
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
    unused[0] = is_rival(chosen[0]) ? 'R' : 0;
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
enum { ROUND = 3, TMD_FACES = 3900 }; /* see make_round */
typedef struct { float middle[3], half[3], lean[3]; } Shape; /* lean: sideways for each step down */

/* Triangles for part n of the menu, turned as the menu's riders are */
static int part_faces(const u8 *m, int n, Triangle *to, int room_for)
{
    int made = triangles_of(m, menu_parts[n].part, menu_parts[n].side, to, room_for);
    turn(&(Part){to, made}, 1);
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

/* A normal for each corner, over all faces there that do not turn away much */
static void round_normals(const Triangle *t, int count, s16 (*out)[4])
{
    static float (*flat)[3];
    if (!flat)
        flat = big_buffer(TMD_FACES * sizeof *flat);
    for (int i = 0; i < count; i++) {
        float a[3], b[3], n[3];
        for (int k = 0; k < 3; k++) {
            a[k] = t[i].v[1][k] - t[i].v[0][k];
            b[k] = t[i].v[2][k] - t[i].v[0][k];
        }
        for (int k = 0; k < 3; k++)
            n[k] = a[(k + 2) % 3] * b[(k + 1) % 3] - a[(k + 1) % 3] * b[(k + 2) % 3];
        unit(n);
        memcpy(flat[i], n, sizeof n);
    }
    for (int i = 0; i < 3 * count; i++) {
        const float *at = t[i / 3].v[i % 3], *own = flat[i / 3];
        float n[3] = {0, 0, 0};
        for (int j = 0; j < 3 * count; j++) {
            const float *p = t[j / 3].v[j % 3], *f = flat[j / 3];
            float x = p[0] - at[0], y = p[1] - at[1], z = p[2] - at[2];
            if (x * x + y * y + z * z < 0.25f && dot(f, own) > 0.2f)
                for (int k = 0; k < 3; k++)
                    n[k] += f[k];
        }
        unit(n);
        for (int k = 0; k < 3; k++)
            out[i][k] = (s16)(n[k] * 4096);
        out[i][3] = 0;
    }
}

/* The menu's rider, his or her clothes in the place of those of rider 0. base: the model of the rider he or
   she counts as, a TMD whose offsets are addresses already. NULL: a file is missing */
u8 *port_rival_show(s32 rival)
{
    /* the size is that of the base rider in the ordinary clothes: with the extra ones Cindy has other boots */
    static const u8 line_of[3] = {9, 18, 27}; /* words of the file: where the models of Yaggi, Jin, Cindy are */
    static u32 tmd[(12 + TMD_PARTS * 28 + TMD_FACES * (3 * 16 + 28)) / 4];
    static Triangle *all, *old;
    static float (*corners)[3];
    static s16 (*normals)[4];
    const u8 *mine, *low, *base;
    u8 *out = (u8 *)tmd;
    u32 at = 12 + TMD_PARTS * 28;
    int used = 0;
    float wide[2] = {1, 1}; /* the hips are as much wider as the body, which goes on there */
    Part parts[TMD_PARTS];
    if (rival < FIRST || rival > LAST || !(low = model(port_rival_base(rival))) ||
        !(mine = build((u8 *)room_rough, rival, NULL, 0x200, 0x1DC)) ||
        !get(&menu_models, "\\TITLE\\CHR.DAT;1", MENU_SIZE))
        return NULL;
    base = menu_models + 4 * word(menu_models + 4 * line_of[rival - FIRST]);
    if (word(base + 8) != TMD_PARTS)
        return NULL;
    if (!all) {
        all = big_buffer(TMD_FACES * sizeof *all);
        old = big_buffer((TMD_PARTS + 1) * COARSE * sizeof *old);
        corners = big_buffer(TMD_FACES * 3 * sizeof *corners);
        normals = big_buffer(TMD_FACES * 3 * sizeof *normals);
    }
    memset(tmd, 0, sizeof tmd);
    tmd[0] = 0x41;
    tmd[1] = 1; /* with addresses */
    tmd[2] = TMD_PARTS;
    for (int i = 0; i < TMD_PARTS; i++) {
        parts[i].t = old + (i + 1) * COARSE;
        parts[i].count = part_faces(mine, i, parts[i].t, COARSE);
    }
    slim(rival, parts);
    for (int i = 1; i < TMD_PARTS; i++) {
        const u8 *part = base + 12 + 28 * i, *v = base + 12 + word(part);
        int count = (int)word(part + 4), n;
        int limb = i >= 3 && i % 3 != 0 ? i != 9 && i != 12 : i == 3 || i == 6;
        Shape to, from;
        count = count > TMD_FACES * 3 ? TMD_FACES * 3 : count;
        for (int j = 0; j < count; j++)
            for (int k = 0; k < 3; k++)
                corners[j][k] = (s16)half(v + 8 * j + 2 * k);
        to = shape_of((const float (*)[3])corners, count, limb);
        count = 3 * part_faces(low, i, old, COARSE);
        for (int j = 0; j < count; j++)
            memcpy(corners[j], old[j / 3].v[j % 3], sizeof corners[j]);
        from = shape_of((const float (*)[3])corners, count, limb);
        for (int k = 0; k < 2; k++) {
            if (i == 2)
                to.half[2 * k] = from.half[2 * k] * wide[k];
            else if (i == 1)
                wide[k] = to.half[2 * k] / from.half[2 * k];
        }
        n = parts[i].count;
        for (int j = 0; j < 3 * n; j++) {
            float *p = parts[i].t[j / 3].v[j % 3], y = (p[1] - from.middle[1]) / from.half[1] * to.half[1] + to.middle[1];
            for (int k = 0; k < 3; k += 2)
                p[k] = (p[k] - from.lean[k] * p[1] - from.middle[k]) / from.half[k] * to.half[k] + to.middle[k] + to.lean[k] * y;
            p[1] = y;
        }
    }
    join_parts(parts, 1);
    for (int i = 0; i < TMD_PARTS; i++) {
        u32 info[7] = {0};
        int n = parts[i].count;
        n = used + n * ROUND * ROUND > TMD_FACES ? 0 :
            i ? make_round(parts[i].t, n, ROUND, menu_parts[i].part, all) :
            menu_head(rival, base, menu_models, all);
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
                p[k] = nearest(all[j / 3].v[j % 3][k]);
            memcpy(out + at, p, 8);
        }
        memcpy(out + at, normals, 8 * info[1]);
        at += 8 * info[1];
        for (int j = 0; j < n; j++, at += 28) {
            u16 f[14] = {0x0609, 0x3400, half(all[j].uv[0]), all[j].colours, half(all[j].uv[1]), all[j].page, half(all[j].uv[2]), 0};
            for (int k = 0; k < 3; k++)
                f[8 + 2 * k] = f[9 + 2 * k] = (u16)(3 * j + k);
            memcpy(out + at, f, 28);
        }
        used += n;
    }
    menu_skin(rival);
    return out;
}

/* The menu's two buffers of packets. The game's have 0x6D60 bytes, which is not enough for a round rider */
void *port_menu_packets(s32 n)
{
    static u32 packets[2][0x18000 / 4];
    return packets[n];
}

#include "rival_names.h"

/* Their names for the menu (rival_names.h). 0: a file of theirs is missing, so they cannot be chosen */
s32 port_rival_names(s32 x, s32 y, s32 cx, s32 cy)
{
    if (!model(FIRST) || !model(0) || !pictures())
        return 0;
    draw_names(x, y, cx, cy);
    return 1;
}

#include "rival_guests.h"

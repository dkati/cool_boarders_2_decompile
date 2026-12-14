/* Jackets and trousers: how they are painted, and the files of one's own. Used by the game (own_clothes.c, rivals.c)
 * and by the workshop (editor/) */
#include "clothes.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

const ClothPart cloth_at[CLOTH_PARTS] = {
    {0, 0, 48, 48, 0, BODY, 0}, {48, 0, 48, 48, 1, BODY, 1},
    {64, 48, 16, 64, 8, SLEEVES, 0}, {80, 48, 16, 64, 9, SLEEVES, 1}, {96, 48, 16, 64, 10, SLEEVES, 0}, {112, 48, 16, 64, 11, SLEEVES, 1},
    {0, 160, 48, 32, 20, HIPS, 0}, {48, 160, 48, 32, 21, HIPS, 1},
    {96, 128, 16, 64, 18, LEGS, 0}, {112, 128, 16, 64, 19, LEGS, 1},
};

static const float pi = 3.14159265f;

float step(float from, float to, float x)
{
    x = (x - from) / (to - from);
    x = x < 0 ? 0 : x > 1 ? 1 : x;
    return x * x * (3 - 2 * x);
}

float wave(float x, float period)
{
    x = x / period - floorf(x / period);
    return fabsf(2 * x - 1);
}

float spots(float x, float y, float size, float wide, int seed)
{
    int n = (int)(size / wide + 0.5f), x0, y0;
    float v[4];
    x = x / size * (float)n, y = y / wide + 8;
    x0 = (int)floorf(x), y0 = (int)floorf(y);
    for (int i = 0; i < 4; i++) {
        uint32_t h = (uint32_t)((x0 + i % 2 + n) % n) * 374761393u + (uint32_t)(y0 + i / 2) * 668265263u + (uint32_t)seed * 2246822519u;
        h = (h ^ h >> 13) * 1274126177u;
        v[i] = (float)((h ^ h >> 16) & 1023) / 1023;
    }
    x = step(0, 1, x - (float)x0), y = step(0, 1, y - (float)y0);
    return (v[0] + (v[1] - v[0]) * x) * (1 - y) + (v[2] + (v[3] - v[2]) * x) * y;
}

int star(float x, float y, float size)
{
    x = fabsf(x), y = fabsf(y);
    return x + y < size && (x < size * 0.3f || y < size * 0.3f || x * y < size * 0.35f) && x * y < size * 0.22f;
}

int snowflake(float x, float y, float size)
{
    float far = powf(x * x + y * y, 0.5f);
    for (int i = 0; i < 3 && far < size; i++) {
        float a = pi / 3 * (float)i, along = fabsf(x * cosf(a) + y * sinf(a)), across = fabsf(y * cosf(a) - x * sinf(a));
        if (across < size * 0.09f || (along > size * 0.45f && fabsf(along - size * 0.5f - across) < size * 0.09f && across < size * 0.34f))
            return 1;
    }
    return 0;
}

void few_colours(const float (*p)[3], int count, int *which, float (*c)[3])
{
    memcpy(c[0], p[0], sizeof c[0]);
    for (int n = 1; n < 16 + 8; n++) {
        int used = n < 16 ? n : 16, worst = 0;
        float most = -1, sum[16][4] = {{0}};
        for (int i = 0; i < count; i++) {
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
}

/* ---- the folds ---------------------------------------------------------------------------- */
enum { NICK_X = 0x20, NICK_LINE = 12 }; /* his column in ENEMY2.FBD, and his colours in ENEMY1.FBD */
enum { FOLDS = 48 * 64 }; /* room for those of a part. (What is large is not a variable: the game has little room for them) */
static float *folds;
static int made;

static int half(const uint8_t *p) { return p[0] | p[1] << 8; }

/* A point of his picture, 0 to 31 */
static void nick_light(const uint8_t *const *file, int part, int x, int y, float *c)
{
    x += cloth_at[part].x;
    int i = half(file[1] + 0x14 + 2 * ((cloth_at[part].y + y) * 0x40 + NICK_X + x / 4)) >> x % 4 * 4 & 15;
    int p = half(file[0] + 0x14 + NICK_LINE * 0x200 + 2 * (cloth_at[part].colours * 16 + i));
    for (int q = 0; q < 3; q++)
        c[q] = (float)(p >> 5 * q & 31);
}

/* How light his cloth is there, 1 on the whole */
static float fold(const uint8_t *const *file, int part, int x, int y)
{
    int first = 0, last = cloth_at[part].h;
    float c[3], sum = 0, here;
    if (part == 1) /* there is something on his back */
        part = 0, x = 47 - x;
    if (part == 0 && x > 20 && x < 28) /* the zip */
        x = x < 24 ? 20 : 28;
    if (part == 0)
        y = y < 4 ? 4 : y;
    if (cloth_at[part].kind == HIPS)
        y < NICK_HEM ? (last = NICK_HEM) : (first = NICK_HEM + 2);
    if (cloth_at[part].kind == HIPS && y >= NICK_HEM && y < NICK_HEM + 2)
        y = NICK_HEM + 2;
    for (int i = first; i < last; i++)
        for (int j = 0; j < cloth_at[part].w; j++) {
            nick_light(file, part, j, i, c);
            sum += (c[0] + c[1] + c[2]) / (float)((last - first) * cloth_at[part].w);
        }
    nick_light(file, part, x, y, c);
    here = (c[0] + c[1] + c[2]) / sum;
    return 1 + (here < 0.6f ? -0.4f : here > 1.3f ? 0.3f : here - 1) * 0.8f;
}

int cloth_folds(const uint8_t *enemy1, const uint8_t *enemy2)
{
    const uint8_t *const file[2] = {enemy1, enemy2};
    if (!folds && !(folds = malloc(CLOTH_PARTS * FOLDS * sizeof *folds)))
        return 0;
    for (int part = 0; enemy1 && enemy2 && !made && part < CLOTH_PARTS; part++)
        for (int i = 0; i < cloth_at[part].w * cloth_at[part].h; i++)
            folds[part * FOLDS + i] = fold(file, part, i % cloth_at[part].w, i / cloth_at[part].w);
    made |= enemy1 && enemy2;
    return made;
}

float cloth_fold(int part, int x, int y) { return folds[part * FOLDS + y * cloth_at[part].w + x]; }

/* ---- one's own: the files -------------------------------------------------------------------- */
static const char *const rider_names[OWN_RIDERS] = {"yaggi", "jin", "cindy", "irin", "boss", "gray", "snowman", "jicchi", "nick", "kelly"};
static const char *const pattern_names[PATTERNS] = {"plain", "hoops", "stripes", "diagonal", "checks", "chess", "zigzag",
                                                    "dots", "stars", "snowflakes", "camouflage", "flames", "fade"};
static const char *const size_names[SIZES] = {"small", "normal", "large"};
static const char *const colour_names[KINDS][OWN_COLOURS] = {{"colour1", "colour2", "colour3", "sleeves", "edges", "zip"},
                                                             {"colour1", "colour2", "colour3", "stripe", "belt", "knees"}};
const uint8_t pattern_colours[PATTERNS] = {1, 2, 2, 2, 3, 2, 2, 2, 2, 2, 3, 3, 2};

/* Where the trousers begin on the hips: the jackets of the four have different lengths. Cindy's ends above them,
   Irin's covers them. Snowman has neither hips nor limbs: his is the row of his round body */
static const uint8_t hems[OWN_RIDERS] = {9, 27, 0, 32, 7, 9, 35, 22, NICK_HEM, 21};
static const uint8_t yaggis[ORIGINALS] = {9, 7, 9};              /* his own jackets */
static const uint8_t sleeve_end[OWN_RIDERS] = {64, 52, 52, 64, 64, 64, 64, 64, 64, 64}; /* then the gloves */
static const uint8_t leg_end[OWN_RIDERS] = {64, 64, 52, 64, 64, 52, 64, 64, 64, 64};    /* then the boots */


/* Where the clothes are: nine riders have the same places, Snowman only his body, all around */
enum { BALL = LEGS + 1, BALL_TOP = 12 /* its row where the head ends */ };
static const ClothPart ball = {64, 0, 64, 64, 1, BALL, 0};
static int parts_of(int rider) { return rider == R_SNOW ? 1 : CLOTH_PARTS; }
static const ClothPart *part_at(int rider, int part) { return rider == R_SNOW ? &ball : &cloth_at[part]; }

int clothes_originals(int rider, int kind)
{
    return rider < R_BOSS ? ORIGINALS : rider >= R_JICCHI ? 4 : rider == R_BOSS && kind == JACKET ? 2 : 1;
}

int clothes_has_part(int rider, int kind, int n)
{
    if (rider == R_SNOW)
        return n != (kind == JACKET ? 3 : 5); /* no sleeves, no knees */
    return kind == JACKET || n != 4 || (rider != R_JIN && rider != R_IRIN);
}

int clothes_has_logo(int rider, int kind, int place) { return place != LOGO_SLEEVES || (kind == JACKET && rider != R_SNOW); }

Logo clothes_new_logo(const Clothes *c, int place, const ClothPicture *m)
{
    static const uint8_t sizes[KINDS][LOGOS] = {{22, 28, 18, 16}, {20, 16, 18, 16}};
    return (Logo){m, 0, 0, c->rider == R_SNOW && place != LOGO_ALL ? 20 : sizes[c->kind][place], cloth_picture_ground(m)};
}

const wchar_t *clothes_ext(int kind) { return kind == JACKET ? L".jacket" : L".pants"; }

void clothes_new(Clothes *c, int kind, int rider)
{
    static const int colours[KINDS][OWN_COLOURS] = {{0xF4F4F4, 0x2868C8, 0x202830, 0x2868C8, 0x202830, 0x606468},
                                                    {0xF4F4F4, 0x2868C8, 0x202830, 0x2868C8, 0x202830, 0x606468}};
    *c = (Clothes){.kind = kind, .rider = rider, .size = NORMAL};
    memcpy(c->colour, colours[kind], sizeof c->colour);
}

static int one_of(const char *const *names, int count, const char *s)
{
    for (int i = 0; i < count; i++)
        if (!strcmp(names[i], s))
            return i;
    return -1;
}

int clothes_read(Clothes *c, const wchar_t *path, int kind)
{
    ClothPictureRead picture = {.place = -1};
    char line[200], name[32], value[32];
    int rider = -1;
    FILE *f = _wfopen(path, L"r");
    if (!f)
        return 0;
    clothes_new(c, kind, 0);
    while (fgets(line, sizeof line, f)) {
        if (line[0] == '+')
            cloth_picture_line(&picture, line + 1, c->logo);
        if (line[0] == '+' || cloth_picture_begin(&picture, line))
            continue;
        int off = line[0] == '#';
        if (sscanf(line + off, " %31[a-z0-9] = %31[a-zA-Z0-9]", name, value) != 2)
            continue;
        int n = one_of(colour_names[kind], OWN_COLOURS, name);
        unsigned rgb;
        if (off && n < 3) /* only a part that is off has its colour kept in such a line */
            continue;
        if (!strcmp(name, "rider"))
            rider = one_of(rider_names, OWN_RIDERS, value);
        else if (!strcmp(name, "pattern") && (n = one_of(pattern_names, PATTERNS, value)) >= 0)
            c->pattern = n;
        else if (!strcmp(name, "size") && (n = one_of(size_names, SIZES, value)) >= 0)
            c->size = n;
        else if (n >= 0 && strlen(value) == 6 && sscanf(value, "%6x", &rgb) == 1) {
            c->colour[n] = (int)rgb;
            if (n >= 3 && !off)
                c->has |= 1 << (n - 3);
        }
    }
    fclose(f);
    cloth_picture_end(&picture);
    c->rider = rider < 0 ? 0 : rider;
    return rider >= 0;
}

int clothes_write(const Clothes *c, const wchar_t *path)
{
    FILE *f = _wfopen(path, L"w");
    if (!f)
        return 0;
    fprintf(f, "# Cool Boarders 2: a %s. Made with cb2workshop.exe\nrider = %s\npattern = %s\nsize = %s\n",
            c->kind == JACKET ? "jacket" : "pair of pants", rider_names[c->rider], pattern_names[c->pattern], size_names[c->size]);
    for (int i = 0; i < OWN_COLOURS; i++) /* one that is off stays in the file for later */
        fprintf(f, "%s%s = %06X\n", i >= 3 && !(c->has >> (i - 3) & 1) ? "# " : "", colour_names[c->kind][i], (unsigned)c->colour[i] & 0xFFFFFF);
    for (int i = 0; i < LOGOS; i++)
        if (c->logo[i].picture)
            cloth_picture_write(f, i, &c->logo[i]);
    int bad = ferror(f);
    return !fclose(f) && !bad;
}

const char *clothes_folder(int rider) { return rider < R_CINDY ? "FBD" : rider < R_BOSS ? "FBD2" : "FBD3"; }

void clothes_sheet(char *name, int rider, int jacket, int trousers)
{
    static const char *const files[4] = {"FRM1", "FRM2", "FRFM1", "FRFM2"}, *const others[3] = {"BOSS", "GRAY", "SNOW"};
    /* the game's menu has some in another order than their files */
    static const uint8_t jackets[4][ORIGINALS] = {{1, 0, 2}, {0, 1, 2}, {0, 1, 2}, {2, 1, 0}};
    static const uint8_t pants[4][ORIGINALS] = {{1, 0, 2}, {0, 1, 2}, {0, 1, 2}, {0, 1, 2}};
    if (rider >= R_BOSS)
        snprintf(name, 20, "%s%d.FBD;1", others[(rider - R_BOSS) % 3], rider == R_BOSS && jacket == 1);
    else
        snprintf(name, 20, "%s_%d%d.FBD;1", files[rider & 3], jackets[rider & 3][jacket % ORIGINALS], pants[rider & 3][trousers % ORIGINALS]);
}

/* ---- one's own: painting ----------------------------------------------------------------------- */
static void paint(float *c, int rgb) { c[0] = (float)(rgb >> 16 & 255), c[1] = (float)(rgb >> 8 & 255), c[2] = (float)(rgb & 255); }

/* A grid whose rows change places: how far (round, y) is from the middle of its square */
static void in_grid(float round, float y, float wide, float high, float *gx, float *gy)
{
    *gx = fmodf(round + (fmodf(y, 2 * high) < high ? 0 : wide / 2), wide) - wide / 2;
    *gy = fmodf(y, high) - high / 2;
}

/* low: the row where the cloth ends, for the flames; all sizes fit round the body and the sleeves */
static void pattern(const Clothes *d, const Cloth *p, float low, float *c)
{
    static const float by[SIZES] = {0.5f, 1, 2};
    float s = by[d->size], r = p->round, y = p->y, gx, gy;
    int second = 0;
    paint(c, d->colour[0]);
    switch (d->pattern) {
    case HOOPS: second = fmodf(y, 16 * s) >= 8 * s; break;
    case STRIPES: second = fmodf(r + 4 * s, 16 * s) < 8 * s; break;
    case DIAGONAL: second = fmodf(r + y, 16 * s) < 8 * s; break;
    case CHESS: second = (fmodf(r, 16 * s) < 8 * s) != (fmodf(y, 16 * s) < 8 * s); break;
    case ZIGZAG: second = fmodf(y + 8 * s * wave(r, 16 * s), 16 * s) < 8 * s; break;
    case CHECKS: {
        int a = fmodf(r + 4 * s, 16 * s) < 8 * s, b = fmodf(y, 16 * s) < 8 * s;
        if (a || b)
            paint(c, d->colour[a && b ? 2 : 1]);
        break;
    }
    case DOTS:
        in_grid(r, y, 8 * s, 8 * s, &gx, &gy);
        second = gx * gx + gy * gy < 5.5f * s * s;
        break;
    case STARS:
        in_grid(r, y, 16 * s, 12 * s, &gx, &gy);
        second = star(gx, gy, 5 * s);
        break;
    case FLAKES:
        in_grid(r, y, 16 * s, 16 * s, &gx, &gy);
        second = snowflake(gx, gy, 7 * s);
        break;
    case CAMOUFLAGE: {
        float a = spots(r, y, p->size, 8 * s, 1) * 0.65f + spots(r, y, p->size, 4 * s, 2) * 0.35f;
        float b = spots(r, y, p->size, 8 * s, 3) * 0.65f + spots(r, y, p->size, 4 * s, 4) * 0.35f;
        if (a > 0.58f || b > 0.56f)
            paint(c, d->colour[a > 0.58f ? 2 : 1]);
        break;
    }
    case FLAMES: {
        float high = (int)floorf(r / 8) % 2 ? 24 : 16, near = wave(r + 4 + 1.5f * wave(y, 14), 8);
        float up = (low - y) / (6 + high * near * near) / (s < 1 ? 0.7f : s > 1 ? 1.8f : 1);
        if (up <= 1)
            paint(c, d->colour[up > 0.48f ? 1 : 2]);
        break;
    }
    case FADE: {
        float to[3], down = step(low * (0.35f - 0.2f * s), low * (0.75f + 0.1f * s), y);
        paint(to, d->colour[1]);
        for (int q = 0; q < 3; q++)
            c[q] += (to[q] - c[q]) * down;
        break;
    }
    }
    if (second)
        paint(c, d->colour[1]);
}

/* The picture that is all over */
static void all_over(const Clothes *d, const Cloth *p, float *c)
{
    float middle = p->kind == BALL ? p->size / 2 : p->size / 4; /* of the front */
    cloth_logo_all(&d->logo[LOGO_ALL], p->round - middle, p->y - 20, p->size, p->per, c);
}

/* Those in one place. middle: its row */
static void on_body(const Clothes *d, const Cloth *p, float middle, float *c)
{
    int back = p->kind == BALL ? fabsf(p->x) > 16 : p->back;
    float x = p->kind == BALL && back ? p->x - (p->x < 0 ? -32.0f : 32.0f) : p->x;
    x *= p->kind == BALL ? 1.4f : back ? 1 : 0.8f; /* a point is not as wide as it is high everywhere */
    cloth_logo(&d->logo[back ? LOGO_BACK : LOGO_FRONT], x, p->y - middle, p->per, c);
}

static void own_jacket(const Clothes *d, const Cloth *p, int rider, float *c)
{
    int body = p->kind != SLEEVES;
    float end = !body ? sleeve_end[rider] : p->kind == BALL ? hems[rider] : hems[rider] ? HIPS_AT + hems[rider] : 48;
    pattern(d, p, end, c);
    all_over(d, p, c);
    if (!body && d->has & 1)
        paint(c, d->colour[3]);
    if (d->has & 2 && (p->y > end - 4 || (body && p->y < (p->kind == BALL ? BALL_TOP + 4 : 4))))
        paint(c, d->colour[4]);
    if (d->has & 4 && body && !p->back && fabsf(p->x) < 1.1f)
        paint(c, d->colour[5]);
    if (body)
        on_body(d, p, p->kind == BALL ? 24 : 20, c);
    else if (!p->back) /* the outer side */
        cloth_logo(&d->logo[LOGO_SLEEVES], p->x * 1.25f, p->y - 14, p->per, c);
    if (body && p->y > end - 1.2f) /* the shadow below it */
        c[0] *= 0.55f, c[1] *= 0.55f, c[2] *= 0.55f;
}

static void own_trousers(const Clothes *d, const Cloth *p, int rider, float *c)
{
    int legs = p->kind == LEGS;
    pattern(d, p, p->kind == BALL ? 56 : (float)(9 + leg_end[rider]), c);
    all_over(d, p, c);
    if (d->has & 1 && p->out < 4)
        paint(c, d->colour[3]);
    if (d->has & 4 && legs && !p->back && p->y > 31 && p->y < 47)
        paint(c, d->colour[5]);
    if (d->has & 2 && !legs && p->y < (float)hems[rider] + 3 && clothes_has_part(rider, PANTS, 4))
        paint(c, d->colour[4]);
    if (p->kind == BALL)
        on_body(d, p, 47, c);
    else if (legs)
        cloth_logo(&d->logo[LOGO_FRONT], p->back ? p->out : -p->out, p->y - 27, p->per, c);
    else if (p->back)
        cloth_logo(&d->logo[LOGO_BACK], p->x, p->y - (float)(hems[rider] + 32) / 2, p->per, c);
}

/* The cloth at fx, fy of a part: 0 = there is none of one's own. edge: the row of the hips where the trousers begin.
   from: the row that has its folds, as Nick's jacket ends elsewhere */
static int cloth_point(int rider, const ClothPart *at, int edge, const Clothes *jacket, const Clothes *trousers, float fx, float fy, float per, float *from, float *c)
{
    int w = at->w, kind = at->kind, y = (int)fy, lower = kind == LEGS || (kind >= HIPS && y >= edge);
    const Clothes *d = lower ? trousers : jacket;
    if (!d || (kind == SLEEVES && y >= sleeve_end[rider]) || (kind == LEGS && y >= leg_end[rider]))
        return 0;
    Cloth q = {fx - (float)w / 2, fy, 0, fx + (float)(at->back ? w : 0), (float)(kind == BALL ? w : 2 * w), kind, at->back, per};
    q.out = kind == BALL ? fabsf(fabsf(q.x) - 16) : kind != LEGS ? (float)w / 2 - fabsf(q.x) : at->back ? fx : (float)w - fx;
    q.y += !lower && kind == HIPS ? HIPS_AT : kind == LEGS ? 9 : 0; /* the legs begin 9 rows below the hips */
    lower ? own_trousers(d, &q, rider, c) : own_jacket(d, &q, rider, c);
    *from = kind != HIPS ? fy : lower ? NICK_HEM + (fy - (float)edge) * (float)(32 - NICK_HEM) / (float)(32 - edge) : fy * NICK_HEM / (float)edge;
    return 1 + lower;
}

static int hem_of(int rider, int worn, const Clothes *jacket) { return !jacket && rider == R_YAGGI ? yaggis[worn % ORIGINALS] : hems[rider]; }

void clothes_dress(int rider, int worn, const Clothes *jacket, const Clothes *trousers, uint16_t *points, uint16_t *colours)
{
    static float (*p)[3];
    static int *which;
    int edge = hem_of(rider, worn, jacket);
    if (!made || (!p && !(p = malloc(64 * 64 * sizeof *p))) || (!which && !(which = malloc(64 * 64 * sizeof *which))))
        return;
    for (int part = 0; part < parts_of(rider); part++) {
        const ClothPart *at = part_at(rider, part);
        int w = at->w, h = at->h, kind = at->kind, painted = 0;
        uint16_t *own = colours + at->colours * 16;
        float c[16][3];
        for (int i = 0; i < w * h; i++) {
            int x = i % w, y = i / w, there = 1;
            float from = 0, one[3], sum[3] = {0};
            for (int j = 0; j < 9 && there; j++) { /* soft edges */
                there = cloth_point(rider, at, edge, jacket, trousers, (float)x + ((float)(j % 3) + 0.5f) / 3, (float)y + ((float)(j / 3) + 0.5f) / 3, 3, &from, one);
                for (int k = 0; k < 3 && there; k++)
                    sum[k] += one[k] / 9;
                if (j == 0) /* (of the whole row) */
                    cloth_point(rider, at, edge, jacket, trousers, (float)x, (float)y, 3, &from, one);
            }
            if (!there) {
                int old = own[points[(at->y + y) * WEAR_W + (at->x + x) / 4] >> x % 4 * 4 & 15];
                for (int q = 0; q < 3; q++)
                    p[i][q] = (float)(old >> 5 * q & 31);
                continue;
            }
            painted = 1;
            for (int q = 0; q < 3; q++) {
                float v = sum[q] * (kind == BALL ? 1 : cloth_fold(part, x, (int)(from + 0.001f))) * 31 / 255;
                p[i][q] = v > 31 ? 31 : v;
            }
        }
        if (!painted)
            continue;
        few_colours((const float (*)[3])p, w * h, which, c);
        for (int j = 0; j < 16; j++) {
            int one = 0;
            for (int q = 0; q < 3; q++)
                one |= (int)(c[j][q] + 0.5f) << 5 * q;
            own[j] = (uint16_t)(one ? one : 0x0421); /* 0 is clear */
        }
        for (int i = 0; i < w * h; i++) {
            int x = at->x + i % w;
            uint16_t *to = &points[(at->y + i / w) * WEAR_W + x / 4];
            *to = (uint16_t)((*to & ~(15 << x % 4 * 4)) | which[i] << x % 4 * 4);
        }
    }
}

/* The folds between the points; from row first to last */
static float soft_fold(int part, float x, float y, int first, int last)
{
    int w = cloth_at[part].w, x0 = (int)floorf(x -= 0.5f), y0 = (int)floorf(y -= 0.5f);
    float v[2][2];
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) {
            int px = x0 + j, py = y0 + i;
            v[i][j] = cloth_fold(part, px < 0 ? 0 : px >= w ? w - 1 : px, py < first ? first : py > last ? last : py);
        }
    x -= (float)x0, y -= (float)y0;
    return (v[0][0] * (1 - x) + v[0][1] * x) * (1 - y) + (v[1][0] * (1 - x) + v[1][1] * x) * y;
}

static int menu_y(int rider, const ClothPart *at);

void clothes_sharp(int rider, int worn, const Clothes *jacket, const Clothes *trousers, int menu, int per, uint8_t *out)
{
    int wide = CLOTHES_W * per, edge = hem_of(rider, worn, jacket);
    memset(out, 0, (size_t)(wide * WEAR_H * per) * 4);
    for (int part = 0; made && part < parts_of(rider); part++) {
        const ClothPart *at = part_at(rider, part);
        int down = menu ? menu_y(rider, at) : at->y;
        for (int y = 0; y < at->h * per; y++) {
            uint8_t *to = out + ((down * per + y) * wide + at->x * per) * 4;
            for (int x = 0; x < at->w * per; x++, to += 4) {
                float c[3], from, fx = ((float)x + 0.5f) / (float)per, fy = ((float)y + 0.5f) / (float)per;
                int there = cloth_point(rider, at, edge, jacket, trousers, fx, fy, (float)per, &from, c), hips = at->kind == HIPS;
                if (!there)
                    break; /* nor in the rest of the row */
                float light = at->kind == BALL ? 1 : soft_fold(part, fx, from, hips && there > 1 ? NICK_HEM : 0, hips && there < 2 ? NICK_HEM - 1 : at->h - 1);
                for (int q = 0; q < 3; q++)
                    to[q] = (uint8_t)fminf(c[q] * light + 0.5f, 255);
                to[3] = 255;
            }
        }
    }
}

/* ---- the menu's picture ------------------------------------------------------------------------- */
enum { MENU_W = 128, MENU_H = 256, HALF = 144 };

static int distance(int a, int b)
{
    int d = 0;
    for (int q = 0; q < 15; q += 5)
        d += ((a >> q & 31) - (b >> q & 31)) * ((a >> q & 31) - (b >> q & 31));
    return d;
}

/* Find a place among 256 for each colour: the first 256 keep theirs where they are used, then come new ones. Colours no
   further apart than alike share one. 0: there is no room for all */
static int fit(const uint16_t *all, const uint8_t *used, int count, int alike, uint8_t *slot, uint16_t *out)
{
    uint16_t now[256];
    uint8_t taken[256] = {0};
    for (int i = 0, next = 0; i < count; i++) {
        int to = -1;
        slot[i] = (uint8_t)i;
        if (i < 256 && !used[i])
            continue;
        for (int k = 0; k < 256 && to < 0; k++) /* 0 is not there at all, the highest bit is for glass */
            if (taken[k] && (all[i] == now[k] || (all[i] && now[k] && !((all[i] ^ now[k]) & 0x8000))) && distance(all[i], now[k]) <= alike)
                to = k;
        if (to < 0) {
            while (i >= 256 && next < 256 && taken[next])
                next++;
            to = i < 256 ? i : next;
            if (to == 256)
                return 0;
            taken[to] = 1;
            now[to] = all[i];
        }
        slot[i] = (uint8_t)to;
    }
    for (int k = 0; k < 256; k++)
        if (taken[k])
            out[k] = now[k];
    return 1;
}

static int menu_y(int rider, const ClothPart *at) { return at->y + (at->kind == LEGS && rider != R_GRAY ? 64 : 0); } /* else all is at the same places */

void clothes_to_menu(int rider, const uint16_t *points, const uint16_t *colours, int jacket, int trousers, uint8_t *menu, uint16_t *menu_colours)
{
    uint8_t there[MENU_H][MENU_W] = {{0}}, used[2][256] = {{0}};
    int first4 = rider < R_BOSS;
    for (int part = 0; part < parts_of(rider); part++) {
        const ClothPart *at = part_at(rider, part);
        if (at->kind == HIPS || at->kind == BALL ? jacket || trousers : at->kind == LEGS ? trousers : jacket)
            for (int i = 0; i < at->w * at->h; i++)
                there[menu_y(rider, at) + i / at->w][at->x + i % at->w] = (uint8_t)(part + 1);
    }
    for (int y = 0; y < MENU_H; y++) /* below the hips are those for the other jackets, which nobody sees now */
        for (int x = 0; x < MENU_W; x++)
            if (!there[y][x] && (!first4 || y < 192 || x >= 96))
                used[first4 && y >= HALF][menu[y * MENU_W + x]] = 1;
    for (int low = 0; low <= first4; low++) {
        uint8_t slot[256 + CLOTH_PARTS * 16];
        uint16_t all[256 + CLOTH_PARTS * 16];
        int count = 256, at_part[CLOTH_PARTS];
        memcpy(all, menu_colours + 256 * low, 512);
        for (int part = 0; part < parts_of(rider); part++) {
            const ClothPart *at = part_at(rider, part);
            int y = menu_y(rider, at);
            at_part[part] = there[y][at->x] == part + 1 && (first4 && y >= HALF) == low ? count : 0;
            if (at_part[part]) {
                memcpy(all + count, colours + at->colours * 16, 32);
                count += 16;
            }
        }
        if (count == 256)
            continue;
        for (int alike = -1; !fit(all, used[low], count, alike, slot, menu_colours + 256 * low); alike++)
            ;
        for (int y = first4 && low ? HALF : 0; y < (first4 && !low ? HALF : MENU_H); y++)
            for (int x = 0; x < MENU_W; x++)
                if (!there[y][x])
                    menu[y * MENU_W + x] = slot[menu[y * MENU_W + x]];
        for (int part = 0; part < parts_of(rider); part++) {
            const ClothPart *at = part_at(rider, part);
            for (int i = 0; at_part[part] && i < at->w * at->h; i++) {
                int x = at->x + i % at->w, y = i / at->w;
                menu[(menu_y(rider, at) + y) * MENU_W + x] = slot[at_part[part] + (points[(at->y + y) * WEAR_W + x / 4] >> x % 4 * 4 & 15)];
            }
        }
    }
}

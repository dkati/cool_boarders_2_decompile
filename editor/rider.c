/* A rider who does the tricks, for the guide: the game's own model, clothes, board and movements from the player's disc.
 *
 * The model (PMD) has 12 parts: for each, groups of faces with their GPU packets, as port/libgs.c draws them. The
 * movements (TOD_MAN0.DAT) are 100 of Sony's TOD: for each picture of 1/30 s the parts that turn or move, as
 * src/ovl/shared/Anim_DoKey.c carries them out. The numbers of the movements are those of Rider_Move.c */
#include "editor.h"
#include "../port/clothes.h"
#include "../port/new_grabs.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MODEL = 37624, CLOTHES = 17428, BOARDS_FILE = 227980, MOVES = 376620, SNOW_MOVES = 82452 };
enum { LANDS = 2, CROUCHES = 4, JUMPS = 5, IN_AIR = 6, SPINS_LEFT = 0x10, SPINS_RIGHT, FLIPS, FLIPS_BACK, TURNS_LEFT, TURNS_RIGHT,
       RIDES = 0x24, SNOW_RIDES = 1, ON_RAIL_BACK = 0x56, ON_RAIL };
enum { JOINTS = 32, ROOT = 17, ROOT_HEIGHT = 198, FIRST_PART = 5, PARTS_OF_MODEL = 12 };
enum { MEMORY_W = 1024, MEMORY_H = 512 };

static const uint8_t *model, *moves;
static int snowman; /* his body is put together in another way, by movements of his own */
static const uint8_t *sharp; /* own clothes over the picture at 0x240, 0 (clothes_sharp), so many times as fine */
static int sharp_per;
static uint16_t *memory; /* the PS1's video memory, where the model looks for its pictures */

static int get2(const uint8_t *p) { return (int16_t)(p[0] | p[1] << 8); }
static uint32_t get4(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

/* ---- the files -------------------------------------------------------------------- */
static void to_memory(int x, int y, int w, int h, const uint8_t *from)
{
    for (int i = 0; i < w * h; i++)
        memory[(y + i / w) * MEMORY_W + x + i % w] = (uint16_t)get2(from + i * 2);
}

/* A picture of BOARD.DAT, with its colours; where they go is as in src/ovl/shared/Course_Load.c */
static void board_picture(const uint8_t *file, int n, int cy, int y)
{
    const uint8_t *t = file + get4(file + 4 * n) * 4 + 8;
    to_memory(0x300, cy, get2(t + 8), get2(t + 10), t + 12);
    t += get4(t);
    to_memory(0x200, y, get2(t + 8), get2(t + 10), t + 12);
}

int rider_load(void)
{
    static uint8_t *files[4];
    if (memory)
        return 1;
    files[0] = game_file(0, "DATA/CHR/FR/1P", "FRM1.PMD;1", MODEL);
    files[1] = game_file(0, "DATA/CHR", "TOD_MAN0.DAT;1", MOVES);
    files[2] = game_file(0, "DATA/CHR/FR/FBD", "FRM1_00.FBD;1", CLOTHES);
    files[3] = game_file(0, "DATA/CHR", "BOARD.DAT;1", BOARDS_FILE);
    if (files[0] && files[1] && files[2] && files[3] && (memory = calloc(MEMORY_W * MEMORY_H, sizeof *memory))) {
        to_memory(0x300, 0x1ED, 256, 2, files[2] + 20);
        to_memory(0x240, 0, 32, 256, files[2] + 20 + 1024);
        board_picture(files[3], 4, 0x1EF, 0);
        board_picture(files[3], 1, 0x1F0, 0x80);
        model = files[0];
        moves = files[1];
    } else {
        free(files[0]);
        free(files[1]);
    }
    free(files[2]);
    free(files[3]);
    return memory != NULL;
}

/* ---- the movements ------------------------------------------------------------------ */
typedef struct { double m[3][3], t[3]; } Matrix;
typedef struct {
    int there, on; /* on: the joint that it hangs on, 0 = none */
    int turn[3], size[3], place[3];
} Joint;
static Joint joints[JOINTS];

static const uint8_t *game_move(int n) { return moves + get4(moves + 4 * n) * 4; }
static const uint8_t *move_at(int n) /* after the game's, the new grabs (port/new_grabs.c), made once for each set */
{
    static struct { const uint8_t *set; uint8_t *made; } done[2][2 * NEW_MOVES];
    int i = n - NEW_GRAB_MOVE, fakie = i >= NEW_GRAB_FAKIE, k = i - (fakie ? NEW_GRAB_FAKIE : 0), slot = k + fakie * NEW_MOVES;
    if (i < 0 || k < 0 || k >= NEW_MOVES)
        return game_move(n);
    for (int s = 0; s < 2; s++)
        if (done[s][slot].set == moves && done[s][slot].made)
            return done[s][slot].made;
    int s = done[0][slot].set && done[0][slot].set != moves;
    free(done[s][slot].made);
    done[s][slot].set = moves;
    done[s][slot].made = new_grab_make(game_move(new_grab_base(k, fakie)), 0, n, malloc);
    return done[s][slot].made ? done[s][slot].made : game_move(new_grab_base(k, fakie));
}
static int length(int n) { return (int)get4(move_at(n) + 4); }

static void key(const uint8_t *q, int first)
{
    uint32_t w = get4(q);
    int id = w & 0xFFFF, kind = w >> 16 & 15, flags = w >> 20 & 15, more = flags & 1;
    Joint *j = &joints[id < JOINTS ? id : 0];
    q += 4;
    if (id <= 0 || id >= JOINTS)
        return;
    if (kind == 8 && !flags && !j->there)
        *j = (Joint){.there = 1, .size = {4096, 4096, 4096}};
    if (kind == 3 && first) /* the body is only put together by the first movement */
        j->on = get4(q) < JOINTS ? (int)get4(q) : 0;
    if (kind != 1)
        return;
    if (flags & 2)
        for (int i = 0; i < 3; i++, q += 4)
            j->turn[i] = (more ? j->turn[i] : 0) + (int)get4(q) / 360;
    if (flags & 4) {
        for (int i = 0; i < 3; i++)
            j->size[i] = more ? j->size[i] * get2(q + i * 2) >> 12 : get2(q + i * 2);
        q += 8;
    }
    if (flags & 8)
        for (int i = 0; i < 3; i++, q += 4)
            j->place[i] = (more ? j->place[i] : 0) + (int)get4(q);
}

static void play(int n, int count, int first) /* its first pictures */
{
    const uint8_t *m = move_at(n);
    for (int i = 0; i < count && i < length(n); i++) {
        const uint8_t *q = m + get4(m + 8 + 4 * i);
        int keys = get2(q + 2);
        for (q += 8; keys-- > 0; q += (get4(q) >> 24) * 4)
            key(q, first);
    }
    if (!snowman)
        joints[ROOT].place[1] = ROOT_HEIGHT; /* as Figure_Play: the movements do not raise the rider */
}

static Matrix turned(const int *turn) /* as the PS1's RotMatrix */
{
    double a[3], s[3], c[3];
    for (int i = 0; i < 3; i++) {
        a[i] = turn[i] * 3.14159265358979 / 2048;
        s[i] = sin(a[i]);
        c[i] = cos(a[i]);
    }
    return (Matrix){{{c[1] * c[2], -c[1] * s[2], s[1]},
                     {c[0] * s[2] + s[0] * s[1] * c[2], c[0] * c[2] - s[0] * s[1] * s[2], -s[0] * c[1]},
                     {s[0] * s[2] - c[0] * s[1] * c[2], s[0] * c[2] + c[0] * s[1] * s[2], c[0] * c[1]}}, {0, 0, 0}};
}

static Matrix times(const Matrix *a, const Matrix *b) /* first b, then a */
{
    Matrix r;
    for (int i = 0; i < 3; i++) {
        r.t[i] = a->t[i];
        for (int k = 0; k < 3; k++) {
            r.m[i][k] = a->m[i][0] * b->m[0][k] + a->m[i][1] * b->m[1][k] + a->m[i][2] * b->m[2][k];
            r.t[i] += a->m[i][k] * b->t[k];
        }
    }
    return r;
}

static Matrix place_of(int id)
{
    Matrix r = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}};
    for (int n = 0; id && n < JOINTS; id = joints[id].on, n++) {
        Matrix m = turned(joints[id].turn);
        for (int i = 0; i < 3; i++) {
            m.t[i] = joints[id].place[i];
            for (int k = 0; k < 3; k++)
                m.m[i][k] *= joints[id].size[k] / 4096.0;
        }
        r = times(&m, &r);
    }
    return r;
}

/* ---- drawing -------------------------------------------------------------------------- */
typedef struct { double x, y, z, u, v, c[3]; } Corner;
typedef struct { uint32_t *out; float *depth; int w, h; } Screen;
typedef struct { double zoom, horizon, above; } Camera; /* above: the rider's board */
enum { BEHIND = 512, HIGHEST = 350, LOWEST = 200 }; /* where the camera of a race is: Camera_SetView, Camera_FollowFar */

static void triangle(const Screen *s, const Corner *a, const Corner *b, const Corner *c, int colours, int page, int textured)
{
    double area = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    int x0 = (int)floor(fmin(a->x, fmin(b->x, c->x))), x1 = (int)ceil(fmax(a->x, fmax(b->x, c->x)));
    int y0 = (int)floor(fmin(a->y, fmin(b->y, c->y))), y1 = (int)ceil(fmax(a->y, fmax(b->y, c->y)));
    if (area <= 0)
        return; /* it looks away */
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < s->h; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < s->w; x++) {
            double px = x + 0.5, py = y + 0.5;
            double i = ((c->x - b->x) * (py - b->y) - (c->y - b->y) * (px - b->x)) / area;
            double j = ((a->x - c->x) * (py - c->y) - (a->y - c->y) * (px - c->x)) / area, k = 1 - i - j;
            double z = i * a->z + j * b->z + k * c->z;
            if (i < 0 || j < 0 || k < 0 || z >= s->depth[y * s->w + x])
                continue;
            double light[3];
            for (int n = 0; n < 3; n++)
                light[n] = i * a->c[n] + j * b->c[n] + k * c->c[n];
            if (textured) {
                int u = (int)(i * a->u + j * b->u + k * c->u) & 255, v = (int)(i * a->v + j * b->v + k * c->v) & 255;
                int deep = page >> 7 & 3, shift = deep ? u % 2 * 8 : u % 4 * 4;
                int at = ((page >> 4 & 1) * 256 + v) * MEMORY_W + (((page & 15) * 64 + (deep ? u / 2 : u / 4)) & (MEMORY_W - 1));
                int n = memory[at] >> shift & (deep ? 255 : 15);
                int q = memory[(colours >> 6 & 511) * MEMORY_W + (((colours & 63) * 16 + n) & (MEMORY_W - 1))];
                if (!q)
                    continue;
                double paint[3] = {red(q), green(q), blue(q)};
                if (sharp && !deep && (page & 31) == 0x240 / 64 && u < CLOTHES_W) {
                    double over_u = (i * a->u + j * b->u + k * c->u) - u, over_v = (i * a->v + j * b->v + k * c->v) - v;
                    const uint8_t *p = sharp + ((v * sharp_per + (int)(over_v * sharp_per)) * CLOTHES_W * sharp_per + u * sharp_per + (int)(over_u * sharp_per)) * 4;
                    for (int n = 0; n < 3 && p[3]; n++)
                        paint[n] = p[n];
                }
                for (int n = 0; n < 3; n++)
                    light[n] *= paint[n] / 128.0;
            }
            s->depth[y * s->w + x] = (float)z;
            s->out[y * s->w + x] = (uint32_t)fmin(light[0], 255) << 16 | (uint32_t)fmin(light[1], 255) << 8 | (uint32_t)fmin(light[2], 255);
        }
}

static void draw_model(const Screen *s, const Matrix *view, const Camera *camera)
{
    static const uint8_t bytes[8] = {32, 40, 40, 52, 20, 24, 28, 36}, step[8] = {8, 8, 12, 12, 4, 4, 8, 8};
    const uint8_t *list = model + 16;
    for (int part = 0; part < PARTS_OF_MODEL && part < (int)get4(model + 12); part++) {
        Matrix m = place_of(FIRST_PART + part);
        m = times(view, &m);
        int groups = (int)get4(list);
        for (int g = 1; g <= groups; g++) {
            const uint8_t *f = model + (get4(list + 4 * g) & ~3u);
            int kind = get2(f + 2) & 7, corners = kind & 1 ? 4 : 3, gouraud = kind & 2, count = get2(f);
            for (f += 4; count-- > 0; f += 2 * bytes[kind] + 8 * corners) { /* each face has its packet twice */
                Corner c[4];
                for (int i = 0; i < corners; i++) {
                    const uint8_t *v = f + 2 * bytes[kind] + 8 * i, *colour = f + 4 + (gouraud ? step[kind] * i : 0);
                    double p[3];
                    for (int k = 0; k < 3; k++)
                        p[k] = m.m[k][0] * get2(v) + m.m[k][1] * get2(v + 2) + m.m[k][2] * get2(v + 4) + m.t[k];
                    double far = fmax(p[2] + BEHIND, 50), size = camera->zoom / far;
                    c[i] = (Corner){s->w / 2.0 + p[0] * size, camera->horizon + (p[1] + camera->above) * size, -1 / far,
                                    f[12 + step[kind] * i], f[13 + step[kind] * i], {colour[0], colour[1], colour[2]}};
                }
                int colours = get2(f + 14) & 0xFFFF, page = get2(f + 14 + step[kind]) & 0xFFFF;
                triangle(s, &c[0], &c[1], &c[2], colours, page, kind < 4);
                if (corners == 4)
                    triangle(s, &c[1], &c[3], &c[2], colours, page, kind < 4);
            }
        }
        list += 4 + 4 * groups;
    }
}

/* The snow and the rider's shadow on it, and the sky. above: of the camera above the snow; way: how far they have come */
static void draw_place(const Screen *s, const Camera *c, double above, double high, double way, double yaw)
{
    double sn = sin(yaw * 3.14159265358979 / 2048), cs = cos(yaw * 3.14159265358979 / 2048);
    for (int y = 0; y < s->h; y++)
        for (int x = 0; x < s->w; x++) {
            double down = y + 0.5 - c->horizon, k = 1 + down / s->h;
            int r = 70 + (int)(100 * k), g = 120 + (int)(80 * k), b = 190 + (int)(45 * k);
            if (down > 0) {
                double away = above * c->zoom / down, side = (x + 0.5 - s->w / 2.0) * away / c->zoom, on = away + way;
                double wave = sin(side / 61 + 2 * sin(on / 170)) * sin(on / 47 + 1.5 * sin(side / 83)); /* to see that they move */
                double z = away - BEHIND, dx = (side * cs - z * sn) / 75, dz = (side * sn + z * cs) / 170, under = 1 - dx * dx - dz * dz;
                double dark = 5 * wave * fmin(1, 500 / away) + (under > 0 ? fmin(under * 2, 1) * 60 * fmax(0.4, 1 - high * 0.5) : 0);
                r = 224 - (int)dark;
                g = 233 - (int)dark;
                b = 244 - (int)(dark * 0.7);
            }
            s->out[y * s->w + x] = (uint32_t)(r << 16 | g << 8 | b);
            s->depth[y * s->w + x] = 1e9f;
        }
}

/* A rail, from one distance to another; below: the camera's height above its top */
static void draw_rail(const Screen *s, const Camera *c, double below, double high, double from, double to)
{
    enum { PIECE = 110, HALF = 13, NEAR = 60 };
    int n = 0;
    for (double z = from; z < to; z += PIECE, n++) { /* in pieces of two colours, to see it go by */
        double z0 = fmax(z, NEAR), z1 = fmin(z + PIECE, to), light = n & 1 ? 0.72 : 1;
        if (z1 <= NEAR)
            continue;
        for (int side = 0; side < 3; side++) { /* left, right, top */
            double x0 = side == 1 ? HALF : -HALF, x1 = side == 0 ? -HALF : HALF, shade = light * (side == 2 ? 1 : 0.6);
            Corner q[4];
            for (int i = 0; i < 4; i++) {
                double far = i & 1 ? z1 : z0, size = c->zoom / far, x = i & 2 ? x1 : x0, y = below + (side < 2 && i & 2 ? high : 0);
                q[i] = (Corner){s->w / 2.0 + x * size, c->horizon + y * size, -1 / far, 0, 0, {236 * shade, 168 * shade, 44 * shade}};
            }
            for (int i = 0; i < 2; i++) { /* both ways round, as one of them looks away */
                triangle(s, &q[0], &q[1 + i], &q[2 - i], 0, 0, 0);
                triangle(s, &q[3], &q[1 + i], &q[2 - i], 0, 0, 0);
            }
        }
    }
}

/* ---- the tricks ------------------------------------------------------------------------ */
/* What is seen in one picture. yaw, flip: of the whole rider, 4096 = once round */
typedef struct { double up, high, yaw, flip, rail_from, rail_to; int rail; } Moment;

enum { MIDDLE = 142 }; /* the rider turns over round a point so high */
enum { RIDE = 24, SPEED = 16, JUMP_HIGH = 110, FLIP_HIGH = 190 };

/* The movements of one who rides fakie are 42 further on */
static void pose(int n, int count, int fakie) { play(n + (fakie ? 0x2A : 0), count, 0); }

static int grab_time(const Trick *k, int hold)
{
    return length(JUMPS) + 2 * length(k->grab) + hold + (k->second ? length(k->second) + hold : 0);
}

/* In the air, picture t: to the grab and back to where it began */
static void pose_grab(const Trick *k, int t, int hold, int fakie)
{
    int jump = length(JUMPS), first = length(k->grab), last = k->second ? k->second : k->grab, n = length(last);
    if (t < jump) {
        pose(JUMPS, t + 1, fakie);
        return;
    }
    t -= jump;
    pose(IN_AIR, 1, fakie);
    if (k->second) {
        pose(k->grab, t < first ? t + 1 : first, fakie);
        if ((t -= first + hold) < 0)
            return;
    }
    if (t < 2 * n + hold)
        pose(last, t < n ? t + 1 : t < n + hold ? n : 2 * n + hold - t, fakie);
    else
        pose(IN_AIR, t - 2 * n - hold + 1, fakie);
}

static void pose_spin(const Trick *k, int t, int air, int fakie)
{
    int p = k->flip ? (k->flip > 0 ? FLIPS : FLIPS_BACK) : k->spin > 0 ? SPINS_RIGHT : SPINS_LEFT, n = length(p), end = air - n - 5;
    if (t < end)
        pose(p, t < n ? t + 1 : n, fakie);
    else if (t < end + n)
        pose(p, end + n - t, fakie);
    else
        pose(IN_AIR, t - end - n + 1, fakie);
}

/* A jump onto a rail, L1, along it with the board across, and down again with R1: Rider_Grind and _rider_off_rail */
static void rail_slide(int n, Moment *m)
{
    enum { HOP = 14, TURN = 8, SLIDE = 48, WAVE = 8, RAIL_HIGH = 70 };
    int on = RIDE + length(CROUCHES) + HOP, slide = on + TURN, off = slide + SLIDE, down = off + length(TURNS_RIGHT) - TURN;
    int all = down + length(LANDS);
    n %= all;
    m->rail = RAIL_HIGH;
    m->rail_from = BEHIND + (on - n) * SPEED - 70;
    m->rail_to = BEHIND + (off - n) * SPEED + 60;
    if (n < RIDE) {
        play(RIDES, n + 1, 0);
    } else if (n < on - HOP) {
        play(CROUCHES, n - RIDE + 1, 0);
    } else if (n < on) {
        double k = (n - (on - HOP) + 1.0) / HOP;
        m->high = RAIL_HIGH * k + 260 * k * (1 - k);
        play(n - (on - HOP) < length(JUMPS) ? JUMPS : IN_AIR, n - (on - HOP) + 1, 0);
    } else if (n < slide) {
        m->high = RAIL_HIGH;
        play(TURNS_LEFT, n - on + 1, 0);
    } else if (n < off) { /* leaning one way, then the other */
        int t = (n - slide) % (2 * WAVE);
        m->high = RAIL_HIGH;
        m->yaw = -1024;
        play((n - slide) / (2 * WAVE) & 1 ? ON_RAIL_BACK : ON_RAIL, t < WAVE ? t + 1 : 2 * WAVE - t, 0);
    } else if (n < down) {
        double k = (n - off + 1.0) / (down - off);
        m->high = RAIL_HIGH * (1 - k * k);
        m->yaw = 2048;
        play(TURNS_RIGHT + 0x2A, n - off + TURN + 1, 0);
    } else {
        play(LANDS, n - down + 1, 0);
    }
}

/* Riding, crouching, a jump with the trick, and the landing; or turning round on the snow. After half a turn the rider
   rides fakie, and does it all again from there */
static void jump(const Trick *k, int n, Moment *m)
{
    enum { HOLD = 26, HOLD_TWO = 17, FALL = 6 };
    int crouch = length(CROUCHES), land = length(LANDS), hold = k->second ? HOLD_TWO : HOLD, spins = k->spin || k->flip;
    int round = k->kind == TRICK_ROUND, turns = length(TURNS_LEFT), half = abs(k->spin);
    int air = k->grab ? grab_time(k, hold) + FALL : spins ? 36 + (half > 2 ? half - 2 : 0) * 6 : length(JUMPS) + 22;
    int all = round ? RIDE + turns : RIDE + crouch + air + land;
    int fakie = (round || half & 1) && n / all & 1;
    n %= all;
    m->yaw = fakie ? 2048 : 0;
    int t = n - RIDE - crouch; /* since the jump */
    if (n < RIDE) {
        pose(RIDES, n + 1, fakie);
    } else if (round) {
        pose(TURNS_LEFT, n - RIDE + 1, fakie);
    } else if (t < 0) {
        pose(CROUCHES, n - RIDE + 1, fakie);
    } else if (t >= air) {
        int other = half & 1;
        pose(LANDS, t - air + 1, fakie ^ other);
        m->yaw += other * 2048;
    } else {
        double part = (t + 1.0) / (air + 1);
        m->up = 4 * part * (1 - part);
        m->high = m->up * (k->flip ? FLIP_HIGH : JUMP_HIGH);
        m->yaw += part * 2048 * (k->kind == TRICK_BACKSIDE && fakie ? -k->spin : k->spin);
        m->flip = part * 4096 * k->flip;
        if (k->grab)
            pose_grab(k, t, hold, fakie);
        else if (spins)
            pose_spin(k, t, air, fakie);
        else
            pose(t < length(JUMPS) ? JUMPS : IN_AIR, t < length(JUMPS) ? t + 1 : t - length(JUMPS) + 1, fakie);
    }
}

/* A trick on the snow: riding, the press and holding it (turning round once for the butter), and back to riding.
   Then the same again in fakie */
static void on_snow(const Trick *k, int n, Moment *m)
{
    enum { HOLD = 40, TURN = 30 };
    int press = length(k->grab), hold = k->spin ? TURN : HOLD, all = RIDE + press + hold + press;
    int fakie = n / all & 1, t = (n %= all) - RIDE;
    m->yaw = fakie ? 2048 : 0;
    if (t < 0)
        pose(RIDES, n + 1, fakie);
    else if (t < press + hold) {
        pose(k->grab, t < press ? t + 1 : press, fakie);
        if (k->spin && t >= press)
            m->yaw += (t - press + 1) * 4096.0 / TURN * (k->spin < 0 ? -1 : 1);
    } else
        pose(k->grab, press - (t - press - hold), fakie);
}

/* ---- the half pipe ---------------------------------------------------------------------- */
/* Seen from its end it is a floor and two quarters of a circle: x to the right, y down, z the way it goes. Our own,
   with sizes that let one fall back as fast as one went up. The walls and the turns are as the game counts them in
   Trick_CountPoints2: the way down the pipe is to the right on the left wall, and the left wall is backside */
enum { FLOOR = 350, ROUND = 500, ALONG = 30 }; /* half of the floor; the walls; how far down the pipe in a picture */
#define QUARTER 1.5707963267949
#define PULL 1.2
#define LIP_SPEED 26.0 /* up the wall at its top */

typedef struct { double x, y, nx, ny, speed, way; } OnPipe; /* a place, the way out of the snow, the speed up the wall */

static OnPipe pipe_at(double s) /* s: along the snow from the middle, > 0 to the right */
{
    double a = fmax(fabs(s) - FLOOR, 0) / ROUND, side = s < 0 ? -1 : 1;
    double high = ROUND * (1 - cos(a));
    return (OnPipe){side * (fmin(fabs(s), FLOOR) + ROUND * sin(a)), -high, -side * sin(a), -cos(a),
                    sqrt(LIP_SPEED * LIP_SPEED + 2 * PULL * (ROUND - high)), s};
}

/* From the middle to the top of a wall: the place after t pictures; the number of them */
static int pipe_climb(int t, double *s)
{
    const double top = FLOOR + ROUND * QUARTER;
    double at = 0;
    int n = 0;
    for (; at < top; n++) {
        if (n == t)
            *s = at;
        at += pipe_at(at).speed;
    }
    if (t >= n)
        *s = top;
    return n;
}

typedef struct { double right[3], down[3], ahead[3], at[3]; } Eye;

/* The snow of the pipe, for each point where the line from the eye meets it */
static void draw_pipe(const Screen *s, const Eye *e, double zoom, double way, const OnPipe *under, double heading, double high)
{
    const double top = FLOOR + ROUND * QUARTER;
    for (int y = 0; y < s->h; y++)
        for (int x = 0; x < s->w; x++) {
            double px = (x + 0.5 - s->w / 2.0) / zoom, py = (y + 0.5 - s->h / 2.0) / zoom, d[3], far = 1e9, at = 0, light = 1;
            for (int i = 0; i < 3; i++)
                d[i] = e->ahead[i] + e->right[i] * px + e->down[i] * py;
            if (d[1] > 1e-6) { /* the floor, and the snow at the top on both sides */
                double t = -e->at[1] / d[1], u = e->at[0] + t * d[0];
                if (t > 0 && fabs(u) <= FLOOR)
                    far = t, at = u;
                t = (-ROUND - e->at[1]) / d[1];
                u = e->at[0] + t * d[0];
                if (t > 0 && t < far && fabs(u) >= FLOOR + ROUND)
                    far = t, at = (u < 0 ? -1 : 1) * (top + fabs(u) - FLOOR - ROUND);
            }
            for (int side = -1; side <= 1; side += 2) { /* the walls, from inside */
                double ox = e->at[0] - side * FLOOR, oy = e->at[1] + ROUND, a = d[0] * d[0] + d[1] * d[1], b = ox * d[0] + oy * d[1];
                double root = b * b - a * (ox * ox + oy * oy - (double)ROUND * ROUND), t = root > 0 && a > 1e-9 ? (-b + sqrt(root)) / a : -1;
                double u = (ox + t * d[0]) * side, v = oy + t * d[1];
                if (t > 0 && t < far && u >= 0 && v >= 0) {
                    double angle = atan2(u, v);
                    far = t;
                    at = side * (FLOOR + ROUND * angle);
                    light = 1 - (side < 0 ? 0.2 : 0.1) * angle / QUARTER;
                }
            }
            double k = (double)y / s->h;
            int r = 100 + (int)(80 * k), g = 150 + (int)(60 * k), b = 215 + (int)(25 * k);
            if (far < 1e8) {
                double on = e->at[2] + far * d[2], wave = sin(at / 61 + 2 * sin((on + way) / 170)) * sin((on + way) / 47 + 1.5 * sin(at / 83));
                double sn = sin(heading), cs = cos(heading), side = at - under->way;
                double dx = (side * cs - on * sn) / 75, dz = (side * sn + on * cs) / 170, dark = 1 - dx * dx - dz * dz;
                dark = 6 * wave * fmin(1, 500 / far) + (dark > 0 ? fmin(dark * 2, 1) * 60 * fmax(0.3, 1 - high / 200) : 0);
                double mist = fmin(far / 9000, 1) * 0.6; /* far away it becomes like the sky */
                r = (int)((226 * light - dark) * (1 - mist) + 170 * mist);
                g = (int)((234 * light - dark) * (1 - mist) + 200 * mist);
                b = (int)((246 * fmin(light + 0.04, 1) - dark * 0.7) * (1 - mist) + 235 * mist);
                if (fabs(at) > top - 6 && fabs(at) < top + 16) /* the edge is painted */
                    r = 60, g = 110, b = 200;
            }
            s->out[y * s->w + x] = (uint32_t)(r << 16 | g << 8 | b);
            s->depth[y * s->w + x] = far < 1e8 ? (float)(-1 / far) : 1e9f;
        }
}

static void across(double *out, const double *a, const double *b) /* the way that is square to both */
{
    for (int i = 0; i < 3; i++)
        out[i] = a[(i + 1) % 3] * b[(i + 2) % 3] - a[(i + 2) % 3] * b[(i + 1) % 3];
}

/* Up one wall, the trick, down, up the other wall, there the trick as well or only a small jump, and back */
static Matrix pipe_ride(const Screen *s, const Trick *k, int n, double zoom)
{
    enum { AIR = 44, AIR_LONG = 50, AIR_SMALL = 24 };
    double at = 0, heading, yaw = 0, flip = 0, high = 0, lean = 0;
    int climb = pipe_climb(0, &at), both = k->kind == TRICK_PIPE, side = k->kind == TRICK_PIPE_LEFT ? -1 : 1, whole = n;
    int air[2] = {k->flip || k->spin ? AIR_LONG : AIR, 0}, crouch = length(CROUCHES), land = length(LANDS);
    air[1] = both ? air[0] : AIR_SMALL;
    n %= 4 * climb + air[0] + air[1];
    int other = n >= 2 * climb + air[0];
    if (other) {
        n -= 2 * climb + air[0];
        side = -side;
    }
    Trick now = {TRICK_JUMP, other && k->second ? k->second : k->grab, 0, k->spin, k->flip};
    int t = n - climb, flight = air[other];
    if (t < 0) { /* up */
        pipe_climb(n, &at);
        heading = atan2(pipe_at(at).speed * side, ALONG);
        if (t < -crouch)
            play(RIDES, n % length(RIDES) + 1, 0);
        else
            play(CROUCHES, t + crouch + 1, 0);
    } else if (t >= flight) { /* down */
        pipe_climb(climb - 1 - (t - flight), &at);
        heading = atan2(-pipe_at(at).speed * side, ALONG);
        if (t - flight < land)
            play(LANDS, t - flight + 1, 0);
        else
            play(RIDES, (t - flight) % length(RIDES) + 1, 0);
    } else {
        double part = (t + 1.0) / (flight + 1), turn = 2 * atan2(LIP_SPEED, ALONG); /* what lets the board point down again */
        pipe_climb(climb, &at);
        heading = atan2(LIP_SPEED * side, ALONG);
        lean = 4 * part * (1 - part);
        high = lean * PULL * flight * flight / 8;
        if (other && !both) {
            play(t < length(JUMPS) ? JUMPS : IN_AIR, t < length(JUMPS) ? t + 1 : t - length(JUMPS) + 1, 0);
        } else {
            turn += k->spin * 2 * QUARTER;
            flip = part * 4096 * k->flip;
            now.spin = turn * -side > 0 ? 1 : -1;
            if (now.grab)
                pose_grab(&now, t, flight - grab_time(&now, 0) - 4, 0);
            else
                pose_spin(&now, t, flight, 0);
        }
        yaw = -side * turn * part;
    }
    at *= side;
    OnPipe p = pipe_at(at);

    /* how the rider stands: up, ahead and right */
    double tilt = lean * 0.5, up[3] = {p.nx * cos(tilt), p.ny * cos(tilt) - sin(tilt), 0}, ahead[3], right[3];
    double climbing[3] = {-up[1], up[0], 0}; /* along the snow, to the right */
    for (int i = 0; i < 3; i++)
        ahead[i] = climbing[i] * sin(heading) + (i == 2) * cos(heading);
    across(right, ahead, up);
    double place[3] = {p.x + p.nx * 60 * lean, p.y - high, 0};

    /* the eye is behind, more in the middle of the pipe, and looks at the rider */
    Eye e = {{0}, {0}, {0}, {place[0] * 0.55, place[1] * 0.6 - 330, -600}};
    double far = 0;
    for (int i = 0; i < 3; i++) {
        e.ahead[i] = place[i] + up[i] * 130 - e.at[i];
        far += e.ahead[i] * e.ahead[i];
    }
    for (int i = 0; i < 3; i++)
        e.ahead[i] /= sqrt(far);
    double flat = sqrt(e.ahead[0] * e.ahead[0] + e.ahead[2] * e.ahead[2]);
    e.right[0] = e.ahead[2] / flat;
    e.right[2] = -e.ahead[0] / flat;
    across(e.down, e.ahead, e.right);
    draw_pipe(s, &e, zoom, (double)whole * ALONG, &p, heading, high);

    const double *axis[3] = {right, up, ahead}, *seen[3] = {e.right, e.down, e.ahead};
    Matrix world = {0}, turning = turned((int[3]){0, (int)(yaw * 1024 / QUARTER), 0}), over = turned((int[3]){(int)flip, 0, 0});
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int a = 0; a < 3; a++) /* the model has left, down and back */
                world.m[i][a] -= seen[i][j] * axis[a][j];
            world.t[i] += seen[i][j] * (place[j] - e.at[j]);
        }
    }
    turning.t[1] = MIDDLE;
    for (int i = 0; i < 3; i++) /* what is turned is first moved to the middle of the rider */
        over.t[i] = i == 1 ? -MIDDLE + 8 : 0;
    Matrix view = times(&over, &turning);
    view = times(&world, &view);
    view.t[2] -= BEHIND;
    return view;
}

enum { TWICE = 2 };
/* Four points become one, so that the edges are smooth */
static void smaller(uint32_t *out, int w, int h, Screen *s)
{
    for (int i = 0; i < w * h; i++) {
        const uint32_t *q = &s->out[i / w * TWICE * s->w + i % w * TWICE];
        out[i] = 0;
        for (int k = 0; k < 24; k += 8)
            out[i] |= ((q[0] >> k & 255) + (q[1] >> k & 255) + (q[s->w] >> k & 255) + (q[s->w + 1] >> k & 255)) / 4 << k;
    }
    free(s->out);
    free(s->depth);
}

/* Picture n of the trick, 30 for each second, again and again. Seen as in a race, from behind */
void rider_draw(uint32_t *out, int w, int h, const Trick *trick, int n)
{
    enum { SOLES = -8 };
    Screen s = {malloc(sizeof(uint32_t) * (size_t)(w * h * TWICE * TWICE)), malloc(sizeof(float) * (size_t)(w * h * TWICE * TWICE)),
                w * TWICE, h * TWICE};
    Moment m = {0};
    if (!s.out || !s.depth || !memory) {
        free(s.out);
        free(s.depth);
        return;
    }
    memset(joints, 0, sizeof joints);
    play(1, length(1), 1);
    if (trick->kind >= TRICK_PIPE) {
        double zoom = fmin(s.w * 1.15, s.h * 0.88);
        Matrix view = pipe_ride(&s, trick, n, zoom);
        draw_model(&s, &view, &(Camera){zoom, s.h / 2.0, 0});
        smaller(out, w, h, &s);
        return;
    }
    if (trick->kind == TRICK_RAIL)
        rail_slide(n, &m);
    else if (trick->kind == TRICK_SNOW)
        on_snow(trick, n, &m);
    else
        jump(trick, n, &m);
    /* as Rider_SetMatrices; the rider goes to -z */
    Matrix low = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, MIDDLE, 0}}, back = low, yaw = turned((int[3]){0, (int)m.yaw, 0});
    Matrix flip = turned((int[3]){(int)m.flip, 0, 0}), behind = turned((int[3]){0, 2048, 0});
    back.t[1] = -MIDDLE;
    Matrix view = times(&yaw, &low);
    view = times(&flip, &view);
    view = times(&back, &view);
    view = times(&behind, &view);
    Camera c = {fmin(s.w, s.h * 0.77), s.h * 0.215, HIGHEST - (HIGHEST - LOWEST) * m.up};
    draw_place(&s, &c, c.above + m.high, m.high / JUMP_HIGH, (double)n * SPEED, m.yaw);
    if (m.rail)
        draw_rail(&s, &c, c.above + m.high - m.rail, m.rail, m.rail_from, m.rail_to);
    c.above -= SOLES;
    draw_model(&s, &view, &c);
    smaller(out, w, h, &s);
}

/* ---- a rider in clothes of one's own ----------------------------------------------------------- */
int rider_clothes(int rider, int jacket, int trousers, uint16_t *points, uint16_t *colours)
{
    char name[20];
    clothes_sheet(name, rider, jacket, trousers);
    char folder[30];
    snprintf(folder, sizeof folder, "DATA/CHR/FR/%s", clothes_folder(rider));
    int rival = rider >= R_JICCHI, there = rival && rival_clothes(rider - R_JICCHI, jacket, trousers, points, colours);
    uint8_t *f = rival ? NULL : game_file(0, folder, name, WEAR_SIZE);
    for (int i = 0; f && i < WEAR_COLOURS; i++)
        colours[i] = (uint16_t)get2(f + WEAR_HEAD + 2 * i);
    for (int i = 0; f && i < WEAR_W * WEAR_H; i++)
        points[i] = (uint16_t)get2(f + WEAR_HEAD + 2 * (WEAR_COLOURS + i));
    free(f);
    uint8_t *a = game_file(0, "DATA/CHR", "ENEMY1.FBD;1", ENEMY1_SIZE), *b = game_file(0, "DATA/CHR", "ENEMY2.FBD;1", ENEMY2_SIZE);
    int folds = cloth_folds(a, b);
    free(a);
    free(b);
    return (f || there) && folds;
}

/* Standing on the board, turned so far (4096 = once round), before a plain colour. 0 = no disc */
int rider_dressed(uint32_t *out, int w, int h, int rider, const uint16_t *points, const uint16_t *colours, const uint8_t *fine, int per, int turn, uint32_t behind)
{
    static const struct { const char *name; unsigned size; } files[R_JICCHI] = {
        {"FRM1.PMD;1", MODEL}, {"FRM2.PMD;1", 38168}, {"FRFM1.PMD;1", 39984}, {"FRFM2.PMD;1", 41664},
        {"BOSS.PMD;1", 38168}, {"GRAY.PMD;1", 33648}, {"SNOW.PMD;1", 32228}};
    static const uint8_t *bodies[OWN_RIDERS], *snow_moves;
    enum { PLACE = 0x1ED * MEMORY_W + 0x300, WIDE = 0x240 };
    static uint16_t before[WEAR_COLOURS / 2][2], old_points[WEAR_W * WEAR_H];
    if (!rider_load())
        return 0;
    if (!bodies[rider])
        bodies[rider] = rider >= R_JICCHI ? rival_body(rider - R_JICCHI, model) : game_file(0, "DATA/CHR/FR/1P", files[rider].name, files[rider].size);
    if (rider == R_SNOW && !snow_moves)
        snow_moves = game_file(0, "DATA/CHR", "TOD_SM.DAT;1", SNOW_MOVES);
    if (!bodies[rider] || (rider == R_SNOW && !snow_moves))
        return 0;
    Screen s = {malloc(sizeof(uint32_t) * (size_t)(w * h * TWICE * TWICE)), malloc(sizeof(float) * (size_t)(w * h * TWICE * TWICE)),
                w * TWICE, h * TWICE};
    if (!s.out || !s.depth) {
        free(s.out);
        free(s.depth);
        return 0;
    }
    for (int i = 0; i < s.w * s.h; i++) {
        s.out[i] = behind;
        s.depth[i] = 1e9f;
    }
    const uint8_t *own = model, *own_moves = moves; /* the guide's rider comes back after this */
    for (int i = 0; i < WEAR_COLOURS; i++) {
        uint16_t *q = &memory[PLACE + i / 256 * MEMORY_W + i % 256];
        before[i / 2][i % 2] = *q;
        *q = colours[i];
    }
    for (int i = 0; i < WEAR_W * WEAR_H; i++) {
        uint16_t *q = &memory[i / WEAR_W * MEMORY_W + WIDE + i % WEAR_W];
        old_points[i] = *q;
        *q = points[i];
    }
    model = bodies[rider];
    snowman = rider == R_SNOW;
    if (snowman)
        moves = snow_moves;
    memset(joints, 0, sizeof joints);
    play(1, length(1), 1);
    play(snowman ? SNOW_RIDES : RIDES, 1, 0);
    Matrix view = turned((int[3]){0, turn, 0}), tilt = turned((int[3]){90, 0, 0});
    view = times(&tilt, &view);
    view.t[2] = 250;
    Camera c = {fmin(s.h * 2.0, s.w * 2.6), s.h * 0.52, 150};
    sharp = fine;
    sharp_per = per;
    draw_model(&s, &view, &c);
    sharp = NULL;
    model = own;
    moves = own_moves;
    snowman = 0;
    for (int i = 0; i < WEAR_COLOURS; i++)
        memory[PLACE + i / 256 * MEMORY_W + i % 256] = before[i / 2][i % 2];
    for (int i = 0; i < WEAR_W * WEAR_H; i++)
        memory[i / WEAR_W * MEMORY_W + WIDE + i % WEAR_W] = old_points[i];
    smaller(out, w, h, &s);
    return 1;
}

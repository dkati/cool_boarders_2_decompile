/* Drawing on a board, the change to 255 colours, and putting a picture on it */
#include "editor.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

uint8_t outlines[STYLES][BOARD_POINTS];

static int point_at(int side, int x, int y) { return (side * SIDE_H + y) * BOARD_W + x; }
static int inside(int x, int y) { return x >= 0 && x < BOARD_W && y >= 0 && y < SIDE_H; }

static void set(Picture *p, int side, int x, int y, int colour)
{
    if (inside(x, y))
        p->p[point_at(side, x, y)] = (uint16_t)colour;
}

void outlines_make(void)
{
    static const double nose[STYLES] = {17, 17, 17}, tail[STYLES] = {17, 17, 5}, waist[STYLES] = {2.4, 2.4, 2.4};
    for (int s = 0; s < STYLES; s++)
        for (int i = 0; i < BOARD_POINTS; i++) {
            double x = i % BOARD_W + 0.5, y = fabs(i / BOARD_W % SIDE_H + 0.5 - SIDE_H / 2.0);
            int front = x < BOARD_W / 2.0;
            double end = front ? x : BOARD_W - x, half = SIDE_H / 2.0, tip = front ? nose[s] : tail[s];
            if (end < tip)
                half *= sqrt(1 - pow(1 - end / tip, 2.2));
            else
                half -= waist[s] * sin((end - tip) / (BOARD_W / 2.0 - tip) * 1.5708);
            outlines[s][i] = y < half;
        }
}

/* ---- drawing ------------------------------------------------------------------- */
void picture_clear(Picture *p, int colour)
{
    for (int i = 0; i < BOARD_POINTS; i++)
        p->p[i] = (uint16_t)colour;
}

void draw_dot(Picture *p, int side, int x, int y, int size, int colour)
{
    double r = size / 2.0, middle = (size - 1) / 2.0;
    for (int j = 0; j < size; j++)
        for (int i = 0; i < size; i++)
            if (size < 3 || hypot(i - middle, j - middle) <= r)
                set(p, side, x + i - (size - 1) / 2, y + j - (size - 1) / 2, colour);
}

void draw_line(Picture *p, int side, int x0, int y0, int x1, int y1, int size, int colour)
{
    int dx = abs(x1 - x0), dy = abs(y1 - y0), n = dx > dy ? dx : dy;
    for (int i = 0; i <= n; i++)
        draw_dot(p, side, n ? (int)lround(x0 + (double)(x1 - x0) * i / n) : x0,
                 n ? (int)lround(y0 + (double)(y1 - y0) * i / n) : y0, size, colour);
}

static void in_order(int *a, int *b)
{
    if (*a > *b) {
        int t = *a;
        *a = *b;
        *b = t;
    }
}

void draw_box(Picture *p, int side, int x0, int y0, int x1, int y1, int size, int colour, int filled)
{
    in_order(&x0, &x1);
    in_order(&y0, &y1);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (filled || x < x0 + size || x > x1 - size || y < y0 + size || y > y1 - size)
                set(p, side, x, y, colour);
}

void draw_ellipse(Picture *p, int side, int x0, int y0, int x1, int y1, int size, int colour, int filled)
{
    in_order(&x0, &x1);
    in_order(&y0, &y1);
    double a = (x1 - x0 + 1) / 2.0, b = (y1 - y0 + 1) / 2.0, cx = x0 + a, cy = y0 + b;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            double u = x + 0.5 - cx, v = y + 0.5 - cy;
            int in = u * u / (a * a) + v * v / (b * b) <= 1, hole = 0;
            if (!filled && a > size && b > size)
                hole = u * u / ((a - size) * (a - size)) + v * v / ((b - size) * (b - size)) <= 1;
            if (in && !hole)
                set(p, side, x, y, colour);
        }
}

void draw_fill(Picture *p, int side, int x, int y, int colour)
{
    const uint8_t *board = outlines[p->style];
    int todo[BOARD_POINTS / 2], n = 0;
    if (!inside(x, y))
        return;
    int old = p->p[point_at(side, x, y)], first = board[point_at(side, x, y)];
    if (old == colour)
        return;
    todo[n++] = y * BOARD_W + x;
    set(p, side, x, y, colour);
    while (n) { /* a point is put here only once: it has the new colour then */
        static const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
        int at = todo[--n];
        for (int k = 0; k < 4; k++) {
            int i = at % BOARD_W + dx[k], j = at / BOARD_W + dy[k];
            if (inside(i, j) && p->p[point_at(side, i, j)] == old && board[point_at(side, i, j)] == first) {
                set(p, side, i, j, colour);
                todo[n++] = j * BOARD_W + i;
            }
        }
    }
}

void flip_side(Picture *p, int side, int upright)
{
    const Picture was = *p;
    for (int y = 0; y < SIDE_H; y++)
        for (int x = 0; x < BOARD_W; x++)
            p->p[point_at(side, x, y)] =
                was.p[upright ? point_at(side, x, SIDE_H - 1 - y) : point_at(side, BOARD_W - 1 - x, y)];
}

void copy_side(Picture *p, int from)
{
    memcpy(&p->p[point_at(!from, 0, 0)], &p->p[point_at(from, 0, 0)], sizeof p->p / 2);
}

void swap_sides(Picture *p)
{
    const Picture was = *p;
    memcpy(&p->p[0], &was.p[BOARD_POINTS / 2], sizeof p->p / 2);
    memcpy(&p->p[BOARD_POINTS / 2], &was.p[0], sizeof p->p / 2);
}

int count_colours(const Picture *p)
{
    uint8_t seen[32768 / 8] = {0};
    int n = 0;
    for (int i = 0; i < BOARD_POINTS; i++) {
        int c = p->p[i] & 0x7FFF;
        if (outlines[p->style][i] && !(seen[c / 8] >> c % 8 & 1)) {
            seen[c / 8] |= (uint8_t)(1 << c % 8);
            n++;
        }
    }
    return n;
}

/* ---- fewer colours ------------------------------------------------------------- */
typedef struct { uint8_t c[3]; } Rgb;
static int sort_by;
static int by_part(const void *a, const void *b)
{
    return ((const Rgb *)a)->c[sort_by] - ((const Rgb *)b)->c[sort_by];
}

static int nearest(const double (*pal)[3], int n, const double *c)
{
    int best = 0;
    double least = 1e30;
    for (int i = 0; i < n; i++) {
        double r = pal[i][0] - c[0], g = pal[i][1] - c[1], b = pal[i][2] - c[2];
        double d = r * r * 0.3 + g * g * 0.59 + b * b * 0.11;
        if (d < least) {
            least = d;
            best = i;
        }
    }
    return best;
}

/* The max colours (the PS1's) that suit these points best. Returns how many */
static int choose_colours(const Rgb *points, int count, int max, uint16_t *out)
{
    typedef struct { int from, n; } Range;
    uint8_t seen[32768 / 8] = {0};
    Range box[256] = {{0, count}};
    double pal[256][3];
    int n = 0;

    for (int i = 0; i < count && n <= max; i++) { /* few enough as they are? */
        int c = colour_of(points[i].c[0], points[i].c[1], points[i].c[2]);
        if (seen[c / 8] >> c % 8 & 1)
            continue;
        seen[c / 8] |= (uint8_t)(1 << c % 8);
        if (n < max)
            out[n] = (uint16_t)c;
        n++;
    }
    if (n <= max)
        return n;

    /* cut the group of colours that is spread most in two, until there are max groups */
    Rgb *p = malloc(sizeof *p * (size_t)count);
    if (!p)
        return max;
    memcpy(p, points, sizeof *p * (size_t)count);
    for (n = 1; n < max; n++) {
        int best = -1, part = 0;
        double most = 0;
        for (int i = 0; i < n; i++)
            for (int k = 0; k < 3; k++) {
                int low = 255, high = 0;
                for (int j = 0; j < box[i].n; j++) {
                    int v = p[box[i].from + j].c[k];
                    low = v < low ? v : low;
                    high = v > high ? v : high;
                }
                double spread = (high - low) * (k == 1 ? 1.3 : k == 0 ? 1.0 : 0.7) * sqrt(box[i].n);
                if (high > low && spread > most) {
                    most = spread;
                    best = i;
                    part = k;
                }
            }
        if (best < 0)
            break;
        Rgb *q = p + box[best].from;
        int size = box[best].n, cut = size / 2;
        sort_by = part;
        qsort(q, (size_t)size, sizeof *q, by_part);
        while (cut < size && q[cut].c[part] == q[cut - 1].c[part])
            cut++;
        if (cut == size)
            for (cut = size / 2; q[cut].c[part] == q[cut - 1].c[part];)
                cut--;
        box[n].from = box[best].from + cut;
        box[n].n = size - cut;
        box[best].n = cut;
    }
    for (int i = 0; i < n; i++)
        for (int k = 0; k < 3; k++) {
            double sum = 0;
            for (int j = 0; j < box[i].n; j++)
                sum += p[box[i].from + j].c[k];
            pal[i][k] = sum / box[i].n;
        }
    for (int round = 0; round < 3; round++) { /* and each to the middle of the points nearest to it */
        double sum[256][4] = {{0}};
        for (int i = 0; i < count; i++) {
            double c[3] = {p[i].c[0], p[i].c[1], p[i].c[2]};
            int k = nearest((const double(*)[3])pal, n, c);
            for (int j = 0; j < 3; j++)
                sum[k][j] += c[j];
            sum[k][3]++;
        }
        for (int i = 0; i < n; i++)
            for (int j = 0; j < 3 && sum[i][3] > 0; j++)
                pal[i][j] = sum[i][j] / sum[i][3];
    }
    free(p);
    for (int i = 0; i < n; i++)
        out[i] = colour_of((int)(pal[i][0] + 0.5), (int)(pal[i][1] + 0.5), (int)(pal[i][2] + 0.5));
    return n;
}

static void parts(const uint16_t *colours, int n, double (*pal)[3])
{
    for (int i = 0; i < n; i++) {
        pal[i][0] = red(colours[i]);
        pal[i][1] = green(colours[i]);
        pal[i][2] = blue(colours[i]);
    }
}

void picture_to_board(const Picture *p, Board *b)
{
    Rgb points[BOARD_POINTS];
    double pal[256][3];
    int count = 0, n, i, k;
    for (i = 0; i < BOARD_POINTS; i++)
        if (outlines[p->style][i])
            points[count++] = (Rgb){{(uint8_t)red(p->p[i]), (uint8_t)green(p->p[i]), (uint8_t)blue(p->p[i])}};
    memset(b, 0, sizeof *b);
    b->style = p->style;
    b->type = p->type;
    n = choose_colours(points, count, BOARD_NONE, b->colours);
    parts(b->colours, n, pal);
    for (i = 0; i < BOARD_POINTS; i++) {
        if (!outlines[p->style][i]) {
            b->points[i] = BOARD_NONE;
            continue;
        }
        for (k = 0; k < n && b->colours[k] != (p->p[i] & 0x7FFF); k++) {
        }
        if (k == n)
            k = nearest((const double(*)[3])pal, n, (double[3]){red(p->p[i]), green(p->p[i]), blue(p->p[i])});
        b->points[i] = (uint8_t)k;
    }
    for (i = 0; i < BOARD_NONE; i++)
        b->colours[i] |= 0x8000; /* so that black is not see-through */
}

void picture_from_board(const Board *b, Picture *p)
{
    p->style = b->style;
    p->type = b->type;
    for (int i = 0; i < BOARD_POINTS; i++)
        p->p[i] = b->points[i] == BOARD_NONE ? WHITE : b->colours[b->points[i]] & 0x7FFF;
}

/* ---- a picture on the board ---------------------------------------------------- */
void image_free(Image *m)
{
    free(m->bgra);
    *m = (Image){0};
}

int image_turn(Image *m)
{
    uint8_t *q = malloc((size_t)m->w * (size_t)m->h * 4);
    if (!q)
        return 0;
    for (int y = 0; y < m->h; y++)
        for (int x = 0; x < m->w; x++)
            memcpy(q + ((size_t)x * (size_t)m->h + (size_t)(m->h - 1 - y)) * 4,
                   m->bgra + ((size_t)y * (size_t)m->w + (size_t)x) * 4, 4);
    free(m->bgra);
    *m = (Image){q, m->h, m->w};
    return 1;
}

void place_fit(Place *a, const Image *m, int how)
{
    double h = a->where == ACROSS ? BOARD_H : SIDE_H, sx = (double)BOARD_W / m->w, sy = h / m->h;
    double s = how == WHOLE ? fmin(sx, sy) : fmax(sx, sy);
    a->x = BOARD_W / 2.0;
    a->y = h / 2;
    a->w = how == STRETCH ? BOARD_W : m->w * s;
    a->h = how == STRETCH ? h : m->h * s;
}

/* What is in a rectangle of the image: the mean of at most 8 x 8 of its points. out: red, green,
   blue, how solid, 0 to 1 */
static void sample(const Image *m, double x, double y, double w, double h, double *out)
{
    int nx = w <= 1 ? 1 : w >= 8 ? 8 : (int)ceil(w), ny = h <= 1 ? 1 : h >= 8 ? 8 : (int)ceil(h);
    double sum[4] = {0};
    for (int j = 0; j < ny; j++)
        for (int i = 0; i < nx; i++) {
            double u = floor(x + w * (i + 0.5) / nx), v = floor(y + h * (j + 0.5) / ny);
            if (u < 0 || v < 0 || u >= m->w || v >= m->h)
                continue;
            const uint8_t *q = m->bgra + ((size_t)v * (size_t)m->w + (size_t)u) * 4;
            for (int k = 0; k < 3; k++)
                sum[k] += q[2 - k] * q[3] / 255.0;
            sum[3] += q[3] / 255.0;
        }
    for (int k = 0; k < 3; k++)
        out[k] = sum[3] > 0 ? sum[k] / sum[3] : 0;
    out[3] = sum[3] / (nx * ny);
}

void image_put(Picture *p, const Image *m, const Place *a)
{
    enum { KEEP = 200 }; /* colours for the image; the others are left for drawing */
    static Rgb points[BOARD_POINTS];
    static double want[BOARD_POINTS][3];
    static uint8_t on[BOARD_POINTS];
    uint16_t colours[256];
    double pal[256][3];
    int count = 0;
    double sx = m->w / a->w, sy = m->h / a->h;

    for (int i = 0; i < BOARD_POINTS; i++) {
        int x = i % BOARD_W, y = i / BOARD_W, side = y / SIDE_H;
        double c[4];
        on[i] = 0;
        if (side == (a->where == ON_TOP) && a->where <= ON_BOTTOM)
            continue;
        if (a->where != ACROSS)
            y %= SIDE_H;
        sample(m, (x - a->x + a->w / 2) * sx, (y - a->y + a->h / 2) * sy, sx, sy, c);
        if (c[3] < 0.02)
            continue;
        on[i] = 1;
        want[i][0] = c[0] * c[3] + red(p->p[i]) * (1 - c[3]);
        want[i][1] = c[1] * c[3] + green(p->p[i]) * (1 - c[3]);
        want[i][2] = c[2] * c[3] + blue(p->p[i]) * (1 - c[3]);
        if (outlines[p->style][i])
            points[count++] = (Rgb){{(uint8_t)(want[i][0] + 0.5), (uint8_t)(want[i][1] + 0.5), (uint8_t)(want[i][2] + 0.5)}};
    }
    if (!count)
        return;
    int n = choose_colours(points, count, KEEP, colours);
    parts(colours, n, pal);
    for (int i = 0; i < BOARD_POINTS; i++) {
        if (!on[i])
            continue;
        int k = nearest((const double(*)[3])pal, n, want[i]);
        p->p[i] = colours[k];
        for (int j = 0; a->dither && j < 3; j++) { /* give what is missing to the points not done yet */
            static const struct { int x, y; double part; } to[4] = {{1, 0, 7}, {-1, 1, 3}, {0, 1, 5}, {1, 1, 1}};
            double miss = want[i][j] - pal[k][j];
            for (int t = 0; t < 4; t++) {
                int x = i % BOARD_W + to[t].x, y = i / BOARD_W % SIDE_H + to[t].y;
                int q = i + to[t].y * BOARD_W + to[t].x;
                if (inside(x, y) && on[q])
                    want[q][j] = fmax(0, fmin(255, want[q][j] + miss * to[t].part / 16));
            }
        }
    }
}

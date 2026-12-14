/* The board in 3D, as the game has it: a flat board with both ends bent up, its top and its bottom. Seen from near
 * and a little from the side, with the light from above: without that the eye cannot tell one side from the other */
#include "editor.h"
#include <math.h>
#include <stdlib.h>

enum { CUTS = 7 };
/* along the board: place, height and column of the picture */
static const double along[CUTS] = {-922, -765, -306, 5, 336, 761, 922};
static const double height[CUTS] = {68, 2, 2, 2, 2, 2, 66};
static const double column[CUTS] = {0, 11, 42, 64, 86.5, 115.5, 128};
enum { HALF = 202, THICK = 16, LAYERS = 5, AWAY = 2100 }; /* AWAY: from the eye to the middle */
static const double aside = 0.4;

typedef struct { double x, y, near, u, v; } Corner; /* near: 1 / how far; u and v times that */
typedef struct { double x, y, z; } Point;

static double cross(const Corner *a, const Corner *b, double x, double y)
{
    return (b->x - a->x) * (y - a->y) - (b->y - a->y) * (x - a->x);
}

/* edge: not the picture but the side of the board */
static void triangle(const Picture *p, uint32_t *out, float *nearest, int w, int h, const Corner *a, const Corner *b,
                     const Corner *c, double light, int edge)
{
    double area = cross(a, b, c->x, c->y);
    int x0 = (int)floor(fmin(a->x, fmin(b->x, c->x))), x1 = (int)ceil(fmax(a->x, fmax(b->x, c->x)));
    int y0 = (int)floor(fmin(a->y, fmin(b->y, c->y))), y1 = (int)ceil(fmax(a->y, fmax(b->y, c->y)));
    if (fabs(area) < 1e-6)
        return;
    x0 = x0 < 0 ? 0 : x0;
    y0 = y0 < 0 ? 0 : y0;
    for (int y = y0; y < y1 && y < h; y++)
        for (int x = x0; x < x1 && x < w; x++) {
            double i = cross(b, c, x + 0.5, y + 0.5) / area, j = cross(c, a, x + 0.5, y + 0.5) / area, k = 1 - i - j;
            if (i < 0 || j < 0 || k < 0)
                continue;
            double near = i * a->near + j * b->near + k * c->near;
            if ((float)near <= nearest[y * w + x])
                continue;
            int u = (int)((i * a->u + j * b->u + k * c->u) / near), v = (int)((i * a->v + j * b->v + k * c->v) / near);
            int at = (v > BOARD_H - 1 ? BOARD_H - 1 : v) * BOARD_W + (u > BOARD_W - 1 ? BOARD_W - 1 : u);
            if (!outlines[p->style][at])
                continue;
            nearest[y * w + x] = (float)near;
            int q = edge ? colour_of(200, 200, 205) : p->p[at];
            out[y * w + x] = (uint32_t)(blue(q) * light) | (uint32_t)(green(q) * light) << 8 | (uint32_t)(red(q) * light) << 16;
        }
}

/* x to the right, y down, z away from the viewer */
static Point turned(double x, double y, double z, double turn, double tilt)
{
    double b = y * cos(turn) - z * sin(turn), d = y * sin(turn) + z * cos(turn);
    double e = x * cos(tilt) - b * sin(tilt), f = x * sin(tilt) + b * cos(tilt);
    return (Point){e * cos(aside) + d * sin(aside), f, d * cos(aside) - e * sin(aside)};
}

static double lit(Point n) /* from above, behind the viewer */
{
    double l = (-0.25 * n.x - 0.6 * n.y - 0.75 * n.z) / 0.993;
    return 0.42 + 0.58 * (l > 0 ? l : 0);
}

int preview_draw(const Picture *p, uint32_t *out, int w, int h, double turn, double tilt, uint32_t behind)
{
    float *nearest = malloc(sizeof *nearest * (size_t)w * (size_t)h);
    double size = fmin(w / 2120.0, h / 800.0);
    int seen = turned(0, 0, -1, turn, tilt).z < 0 ? 0 : 1;
    if (!nearest)
        return seen;
    for (int i = 0; i < w * h; i++) {
        out[i] = behind;
        nearest[i] = 0;
    }
    for (int layer = 0; layer < LAYERS; layer++) /* the first is the top, the last the bottom, between them the edge */
        for (int n = 0; n + 1 < CUTS; n++) {
            Corner c[4];
            int side = layer == LAYERS - 1, edge = layer && !side;
            for (int i = 0; i < 4; i++) {
                int cut = n + i % 2, low = i / 2; /* low: the side's lower edge in the picture */
                /* the top looks at the viewer before the board is turned */
                Point q = turned(along[cut], (low ? HALF : -HALF) * (side ? -1 : 1),
                                 (double)THICK * layer / (LAYERS - 1) - THICK / 2.0 - height[cut], turn, tilt);
                double near = 1 / (AWAY + q.z);
                c[i] = (Corner){w / 2.0 + (q.x * AWAY * near - 130) * size, h / 2.0 + q.y * AWAY * near * size, near,
                                column[cut] * near, (side * SIDE_H + (low ? SIDE_H - 0.01 : 0)) * near};
            }
            if (!edge && cross(&c[0], &c[1], c[2].x, c[2].y) <= 0)
                continue; /* it looks away */
            double wide = along[n + 1] - along[n], up = height[n + 1] - height[n], length = sqrt(wide * wide + up * up);
            double way = side ? -1 : 1;
            double light = edge ? 0.7 : lit(turned(-up / length * way, 0, -wide / length * way, turn, tilt));
            triangle(p, out, nearest, w, h, &c[0], &c[1], &c[2], light, edge);
            triangle(p, out, nearest, w, h, &c[1], &c[3], &c[2], light, edge);
        }
    free(nearest);
    return seen;
}

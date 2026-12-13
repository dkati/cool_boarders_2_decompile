/* The board in 3D, as the game has it: a flat board with both ends bent up, its top and its bottom */
#include "editor.h"
#include <math.h>
#include <stdlib.h>

enum { CUTS = 7 };
/* along the board: place, height and column of the picture */
static const double along[CUTS] = {-922, -765, -306, 5, 336, 761, 922};
static const double height[CUTS] = {68, 2, 2, 2, 2, 2, 66};
static const double column[CUTS] = {0, 11, 42, 64, 86.5, 115.5, 128};
enum { HALF = 202 };

typedef struct { double x, y, z, u, v; } Corner;

static double cross(const Corner *a, const Corner *b, double x, double y)
{
    return (b->x - a->x) * (y - a->y) - (b->y - a->y) * (x - a->x);
}

static void triangle(const Picture *p, uint32_t *out, float *depth, int w, int h, const Corner *a, const Corner *b,
                     const Corner *c, double light)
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
            float z = (float)(i * a->z + j * b->z + k * c->z);
            int u = (int)(i * a->u + j * b->u + k * c->u), v = (int)(i * a->v + j * b->v + k * c->v);
            int at = (v > BOARD_H - 1 ? BOARD_H - 1 : v) * BOARD_W + (u > BOARD_W - 1 ? BOARD_W - 1 : u);
            if (z >= depth[y * w + x] || !outlines[p->style][at])
                continue;
            depth[y * w + x] = z;
            int q = p->p[at];
            out[y * w + x] = (uint32_t)(blue(q) * light) | (uint32_t)(green(q) * light) << 8 | (uint32_t)(red(q) * light) << 16;
        }
}

void preview_draw(const Picture *p, uint32_t *out, int w, int h, double turn, double tilt, uint32_t behind)
{
    float *depth = malloc(sizeof *depth * (size_t)w * (size_t)h);
    double size = fmin(w / 2000.0, h / 800.0);
    if (!depth)
        return;
    for (int i = 0; i < w * h; i++) {
        out[i] = behind;
        depth[i] = 1e9f;
    }
    for (int side = 0; side < 2; side++)
        for (int n = 0; n + 1 < CUTS; n++) {
            Corner c[4];
            for (int i = 0; i < 4; i++) {
                int cut = n + i % 2, low = i / 2; /* low: the side's lower edge in the picture */
                /* x along the board, y across, z away from the viewer: the top looks at him */
                double x = along[cut], y = (low ? HALF : -HALF) * (side ? -1 : 1), z = -height[cut] + side * 4;
                double b = y * cos(turn) - z * sin(turn), d = y * sin(turn) + z * cos(turn);
                double e = x * cos(tilt) - b * sin(tilt), f = x * sin(tilt) + b * cos(tilt);
                c[i] = (Corner){w / 2.0 + e * size, h / 2.0 + f * size, d, column[cut],
                                side * SIDE_H + (low ? SIDE_H - 0.01 : 0)};
            }
            if (cross(&c[0], &c[1], c[2].x, c[2].y) <= 0)
                continue; /* it looks away */
            double a = height[n + 1] != height[n] ? 0.85 : 1, light = a * (0.55 + 0.45 * fabs(cos(turn)));
            triangle(p, out, depth, w, h, &c[0], &c[1], &c[2], light);
            triangle(p, out, depth, w, h, &c[1], &c[3], &c[2], light);
        }
    free(depth);
}

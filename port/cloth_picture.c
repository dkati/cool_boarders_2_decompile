/* The player's own pictures on clothes (clothes.h): in the clothes' file, so that there is only one to share, as a line
 *   picture PLACE WIDE HIGH X Y SIZE CUT
 * and lines that begin with + and have the points: blue, green, red, how solid, as base64 */
#include "clothes.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const char *const places[LOGOS] = {"front", "back", "sleeves", "all"};
static const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
enum { IN_LINE = 120 }; /* bytes */

static int far_from(const uint8_t *a, const uint8_t *b)
{
    return abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2]);
}

/* How solid each point is when the ground, of the colour of the first corner, is taken away from the edges on */
static void cut_out(ClothPicture *m)
{
    enum { SAME = 60, SOFT = 180 };
    int w = m->w, h = m->h, count = 0, *todo = malloc((size_t)(w * h) * sizeof *todo);
    uint8_t *seen = calloc((size_t)(w * h), 1);
    for (int i = 0; i < w * h; i++)
        m->cut[i] = m->bgra[i * 4 + 3];
    for (int i = 0; todo && seen && i < w * h; i++)
        if ((i % w == 0 || i % w == w - 1 || i / w == 0 || i / w == h - 1) && far_from(m->bgra + i * 4, m->bgra) < SAME) {
            seen[i] = 1;
            m->cut[i] = 0;
            todo[count++] = i;
        }
    while (count > 0) {
        int i = todo[--count], x = i % w, y = i / w;
        for (int k = 0; k < 4; k++) {
            int to_x = x + (k == 0) - (k == 1), to_y = y + (k == 2) - (k == 3), j = to_y * w + to_x;
            if (to_x < 0 || to_x >= w || to_y < 0 || to_y >= h || seen[j])
                continue;
            int d = far_from(m->bgra + j * 4, m->bgra);
            seen[j] = 1;
            if (d < SAME) {
                m->cut[j] = 0;
                todo[count++] = j;
            } else if (d < SOFT) { /* its soft edge */
                m->cut[j] = (uint8_t)(m->cut[j] * (d - SAME) / (SOFT - SAME));
            }
        }
    }
    free(todo);
    free(seen);
}

/* At half the size, where each point has the colour of what is solid in it */
static ClothPicture *halved(const ClothPicture *m)
{
    int w = m->w / 2, h = m->h / 2;
    ClothPicture *to = w < 4 || h < 4 ? NULL : malloc(sizeof *to + (size_t)(w * h) * 5);
    if (!to)
        return NULL;
    *to = (ClothPicture){w, h, (uint8_t *)(to + 1), (uint8_t *)(to + 1) + w * h * 4, NULL, NULL};
    for (int i = 0; i < w * h; i++) {
        int sum[3] = {0}, all = 0, solid = 0, cut = 0;
        for (int k = 0; k < 4; k++) {
            int from = (i / w * 2 + k / 2) * m->w + i % w * 2 + k % 2, much = m->bgra[from * 4 + 3] * (m->cut[from] + 8) + 1;
            for (int q = 0; q < 3; q++)
                sum[q] += m->bgra[from * 4 + q] * much;
            all += much;
            solid += m->bgra[from * 4 + 3];
            cut += m->cut[from];
        }
        for (int q = 0; q < 3; q++)
            to->bgra[i * 4 + q] = (uint8_t)(sum[q] / all);
        to->bgra[i * 4 + 3] = (uint8_t)(solid / 4);
        to->cut[i] = (uint8_t)(cut / 4);
    }
    to->half = halved(to);
    return to;
}

const ClothPicture *cloth_picture(const uint8_t *bgra, int w, int h)
{
    static ClothPicture *all; /* each is kept once and for good: the same clothes are read again and again */
    if (w < 1 || h < 1 || w > LOGO_MOST || h > LOGO_MOST)
        return NULL;
    for (ClothPicture *m = all; m; m = m->next)
        if (m->w == w && m->h == h && !memcmp(m->bgra, bgra, (size_t)(w * h) * 4))
            return m;
    ClothPicture *m = malloc(sizeof *m + (size_t)(w * h) * 5);
    if (!m)
        return NULL;
    *m = (ClothPicture){w, h, (uint8_t *)(m + 1), (uint8_t *)(m + 1) + w * h * 4, all, NULL};
    memcpy(m->bgra, bgra, (size_t)(w * h) * 4);
    cut_out(m);
    m->half = halved(m);
    return all = m;
}

int cloth_picture_ground(const ClothPicture *m)
{
    int same = 0, around = 0;
    for (int i = 0; i < m->w * m->h; i++)
        if (i % m->w == 0 || i % m->w == m->w - 1 || i / m->w == 0 || i / m->w == m->h - 1) {
            if (m->bgra[i * 4 + 3] < 250)
                return 0; /* it has none already */
            around++;
            same += far_from(m->bgra + i * 4, m->bgra) < 40;
        }
    return same > around * 9 / 10;
}

/* ---- in the file ---- */
int cloth_picture_begin(ClothPictureRead *r, const char *line)
{
    char place[12];
    int w, h, x, y, size, cut;
    if (sscanf(line, "picture %11s %d %d %d %d %d %d", place, &w, &h, &x, &y, &size, &cut) != 7)
        return 0;
    r->place = -1;
    for (int i = 0; i < LOGOS; i++)
        if (!strcmp(place, places[i]))
            r->place = i;
    if (w < 1 || h < 1 || w > LOGO_MOST || h > LOGO_MOST)
        r->place = -1;
    if (!r->bgra && !(r->bgra = malloc(LOGO_MOST * LOGO_MOST * 4)))
        r->place = -1;
    r->w = w, r->h = h, r->n = 0;
    r->logo = (Logo){NULL, x < -99 ? -99 : x > 99 ? 99 : x, y < -99 ? -99 : y > 99 ? 99 : y,
                     size < LOGO_SMALLEST ? LOGO_SMALLEST : size > LOGO_LARGEST ? LOGO_LARGEST : size, cut != 0};
    return 1;
}

void cloth_picture_line(ClothPictureRead *r, const char *line, Logo *logos)
{
    int all = r->w * r->h * 4;
    uint32_t bits = 0;
    if (r->place < 0)
        return;
    static uint8_t value[256]; /* of a letter, from 1 */
    for (int i = 0; i < 64; i++)
        value[(uint8_t)letters[i]] = (uint8_t)(i + 1);
    for (int n = 0; value[(uint8_t)*line] && r->n < all; line++) {
        bits = bits << 6 | (uint32_t)(value[(uint8_t)*line] - 1);
        if (++n % 4)
            continue;
        for (int i = 16; i >= 0 && r->n < all; i -= 8)
            r->bgra[r->n++] = (uint8_t)(bits >> i);
    }
    if (r->n == all) {
        r->logo.picture = cloth_picture(r->bgra, r->w, r->h);
        if (r->logo.picture)
            logos[r->place] = r->logo;
        r->place = -1;
    }
}

void cloth_picture_end(ClothPictureRead *r)
{
    free(r->bgra);
    r->bgra = NULL;
}

void cloth_picture_write(FILE *f, int place, const Logo *l)
{
    const ClothPicture *m = l->picture;
    int all = m->w * m->h * 4;
    fprintf(f, "picture %s %d %d %d %d %d %d\n", places[place], m->w, m->h, l->x, l->y, l->size, l->cut);
    for (int i = 0; i < all; i += 3) {
        uint32_t bits = 0;
        for (int k = 0; k < 3; k++)
            bits = bits << 8 | (i + k < all ? m->bgra[i + k] : 0u);
        if (i % IN_LINE == 0)
            fputs(i ? "\n+" : "+", f);
        for (int k = 18; k >= 0; k -= 6)
            fputc(letters[bits >> k & 63], f);
    }
    fputc('\n', f);
}

/* ---- on the cloth ---- */
static void sample(const Logo *l, float u, float v, float points, float *c) /* 0 to 1 in the picture; points: so many for its width */
{
    const ClothPicture *m = l->picture;
    while (m->half && (float)m->w > points * 1.5f)
        m = m->half;
    float x = u * (float)m->w - 0.5f, y = v * (float)m->h - 0.5f, sum[4] = {0};
    int x0 = (int)floorf(x), y0 = (int)floorf(y);
    for (int i = 0; i < 4; i++) {
        int px = x0 + i % 2, py = y0 + i / 2;
        float part = (i % 2 ? x - (float)x0 : 1 - x + (float)x0) * (i / 2 ? y - (float)y0 : 1 - y + (float)y0);
        px = px < 0 ? 0 : px >= m->w ? m->w - 1 : px;
        py = py < 0 ? 0 : py >= m->h ? m->h - 1 : py;
        const uint8_t *p = m->bgra + (py * m->w + px) * 4;
        float solid = part * (float)(l->cut ? m->cut[py * m->w + px] : p[3]) / 255;
        for (int q = 0; q < 3; q++)
            sum[q] += solid * (float)p[2 - q];
        sum[3] += solid;
    }
    for (int q = 0; q < 3; q++)
        c[q] = c[q] * (1 - sum[3]) + sum[q];
}

void cloth_logo(const Logo *l, float x, float y, float per, float *c)
{
    if (!l->picture)
        return;
    const ClothPicture *m = l->picture;
    float wide = (float)l->size * (m->w >= m->h ? 1 : (float)m->w / (float)m->h), high = wide * (float)m->h / (float)m->w;
    float u = (x - (float)l->x) / wide + 0.5f, v = (y - (float)l->y) / high + 0.5f;
    if (u >= 0 && u < 1 && v >= 0 && v < 1)
        sample(l, u, v, wide * per, c);
}

void cloth_logo_all(const Logo *l, float x, float y, float around, float per, float *c)
{
    if (!l->picture)
        return;
    const ClothPicture *m = l->picture;
    float times = floorf(around / ((float)l->size * (m->w >= m->h ? 1 : (float)m->w / (float)m->h)) + 0.5f);
    float wide = around / (times < 1 ? 1 : times), high = wide * (float)m->h / (float)m->w; /* fits all around */
    float u = (x - (float)l->x) / wide + 0.5f, v = (y - (float)l->y) / high + 0.5f;
    sample(l, u - floorf(u), v - floorf(v), wide * per, c);
}

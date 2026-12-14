/* The rivals' clothes (part of rivals.c): beside those of the competition three jackets and three pairs of trousers
 * for each, to wear in any pair. They are painted here while the game runs, over the folds of Nick's clothes.
 *
 * The picture of every rival has the same places, 128 points wide, each with 16 colours of its own: the front and
 * the back of the body, the two halves of each sleeve (outer, inner), of the hips (front, back) and of the legs. A
 * row of the body is as high as a row of a sleeve beside it, and the hips go on where the body ends. */
enum { CLOTHES = 4, NICK = FIRST + 1, HIPS_AT = 45 /* rows below the shoulder */, SLEEVE = 64 };
enum { BODY, SLEEVES, HIPS, LEGS };
static const struct { u8 x, y, w, h, colours, kind, back; } cloth_at[10] = {
    {0, 0, 48, 48, 0, BODY, 0}, {48, 0, 48, 48, 1, BODY, 1}, /* back: of a sleeve the inner half */
    {64, 48, 16, 64, 8, SLEEVES, 0}, {80, 48, 16, 64, 9, SLEEVES, 1}, {96, 48, 16, 64, 10, SLEEVES, 0}, {112, 48, 16, 64, 11, SLEEVES, 1},
    {0, 160, 48, 32, 20, HIPS, 0}, {48, 160, 48, 32, 21, HIPS, 1},
    {96, 128, 16, 64, 18, LEGS, 0}, {112, 128, 16, 64, 19, LEGS, 1},
};
static const u8 hem[3] = {22, 15, 21}; /* the row of the hips where the trousers begin */

/* A point of the clothes. Jacket: x from the middle (of the body -24 to 24, of a sleeve -8 to 8), y down from the
   shoulder. Trousers: y down from the hem, on the legs goes on from the hips; out: points from the outer seam.
   round: points round the body, sleeve or leg, size: how many there are */
typedef struct { float x, y, out, round, size; int kind, back; } Cloth;

static void paint(float *c, int rgb) { c[0] = (float)(rgb >> 16), c[1] = (float)(rgb >> 8 & 255), c[2] = (float)(rgb & 255); }

static float wave(float x, float period) /* 1 at 0, 0 half a period further */
{
    x = x / period - floorf(x / period);
    return fabsf(2 * x - 1);
}

/* Soft spots, the same again after `size` points */
static float spots(float x, float y, float size, float wide, int seed)
{
    int n = (int)(size / wide + 0.5f), x0, y0;
    float v[4];
    x = x / size * (float)n, y = y / wide + 8;
    x0 = (int)floorf(x), y0 = (int)floorf(y);
    for (int i = 0; i < 4; i++) {
        u32 h = (u32)((x0 + i % 2 + n) % n) * 374761393u + (u32)(y0 + i / 2) * 668265263u + (u32)seed * 2246822519u;
        h = (h ^ h >> 13) * 1274126177u;
        v[i] = (float)((h ^ h >> 16) & 1023) / 1023;
    }
    x = step(0, 1, x - (float)x0), y = step(0, 1, y - (float)y0);
    return (v[0] + (v[1] - v[0]) * x) * (1 - y) + (v[2] + (v[3] - v[2]) * x) * y;
}

static void camouflage(const Cloth *p, float *c)
{
    float a = spots(p->round, p->y, p->size, 8, 1) * 0.65f + spots(p->round, p->y, p->size, 4, 2) * 0.35f;
    float b = spots(p->round, p->y, p->size, 8, 3) * 0.65f + spots(p->round, p->y, p->size, 4, 4) * 0.35f;
    paint(c, a > 0.60f ? 0x2C2E34 : b > 0.56f ? 0xC4C8CC : a < 0.40f ? 0x5A5F68 : 0x8E949C);
}

/* Flames from row `low` upwards, black above */
static void flames(const Cloth *p, float low, float *c)
{
    float tongue = floorf(p->round / 8), high = (int)tongue % 2 ? 24 : 16;
    float near = wave(p->round + 4 + 1.5f * wave(p->y, 14), 8), up = (low - p->y) / (6 + high * near * near);
    paint(c, up > 1 ? 0x24242A : up > 0.80f ? 0xC82A12 : up > 0.48f ? 0xF2761A : 0xFFD23C);
}

static int star(float x, float y, float size) /* four long points */
{
    x = fabsf(x), y = fabsf(y);
    return x + y < size && (x < size * 0.3f || y < size * 0.3f || x * y < size * 0.35f) && x * y < size * 0.22f;
}

static int snowflake(float x, float y, float size)
{
    float far = powf(x * x + y * y, 0.5f);
    for (int i = 0; i < 3 && far < size; i++) {
        float a = pi / 3 * (float)i, along = fabsf(x * cosf(a) + y * sinf(a)), across = fabsf(y * cosf(a) - x * sinf(a));
        if (across < size * 0.09f || (along > size * 0.45f && fabsf(along - size * 0.5f - across) < size * 0.09f && across < size * 0.34f))
            return 1;
    }
    return 0;
}

static int sunset(float y) /* four stripes of 4 points from y = 0 */
{
    return y < 4 ? 0xDC4A34 : y < 8 ? 0xF2963A : y < 12 ? 0xF8D25C : 0x2E9AA4;
}

static void jacket(int n, const Cloth *p, float *c)
{
    float x = fabsf(p->x), y = p->y, end = p->kind == SLEEVES ? 62 : (float)(HIPS_AT + hem[n / 3]);
    int body = p->kind != SLEEVES, zip = body && !p->back && x < 1.1f;
    switch (n) {
    case 0: /* Jicchi: flames */
        flames(p, end, c);
        if (body && y < 5)
            paint(c, 0xC82A12);
        zip ? paint(c, 0xB8BCC4) : (void)0;
        break;
    case 1: /* red, with the two stripes of a racing car */
        paint(c, 0xCE2028);
        if (body ? x > 4 && x < 10 : !p->back && x < 3)
            paint(c, 0xF4F2EC);
        if (y > end - 5 || (body && y < 4))
            paint(c, 0x26262C);
        zip ? paint(c, 0x26262C) : (void)0;
        break;
    case 2: /* grey spots under orange shoulders */
        camouflage(p, c);
        if (y < 13)
            paint(c, y < 11.5f ? 0xF07818 : 0x26262C);
        if (zip || y > end - 3)
            paint(c, 0xF07818);
        break;
    case 3: { /* Nick: a lumberjack's */
        int a = fmodf(p->round + 4, 16) < 8, b = fmodf(y, 16) < 8;
        paint(c, a && b ? 0x1E1A1C : a || b ? 0x7A1C1E : 0xD0302A);
        if (body && y < 5)
            paint(c, 0xE8DCC0);
        zip ? paint(c, 0x1E1A1C) : (void)0;
        break;
    }
    case 4: { /* green, with mountains round the chest */
        float peak = 14 + 12 * (1 - wave(p->round, 16)), small = 18 + 10 * (1 - wave(p->round + 6, 16));
        paint(c, 0x2C5E40);
        if (y >= 11 && y < 29) {
            paint(c, 0xF4DFA8);
            if (p->back && body && p->x * p->x + (y - 17) * (y - 17) < 20)
                paint(c, 0xEE7A2C);
            if (y > small)
                paint(c, 0x7FA58C);
            if (y > peak)
                paint(c, y < peak + 4 && y < 19 ? 0xFFFFFF : 0x1E4632);
            if (y < 12.2f || y > 27.8f)
                paint(c, 0xEE7A2C);
        }
        if (y > end - 4)
            paint(c, 0x1E4632);
        zip ? paint(c, 0xEE7A2C) : (void)0;
        break;
    }
    case 5: /* leather and lamb's wool */
        paint(c, 0x8A5230);
        if (body && ((y > 24 && y < 25.2f) || (p->back && x < 0.7f)))
            paint(c, 0x54301C);
        if (y > end - 8 || (body && (y < 8 || (!p->back && x < 3.2f)))) {
            paint(c, 0xF0E2C4);
            if (spots(p->round, y, p->size, 2, 7) > 0.62f)
                paint(c, 0xD2BE98);
        }
        break;
    case 6: /* Kelly: pink and white, a snowflake on the back */
        paint(c, 0xEC4E94);
        if (!body && y > 26)
            paint(c, y < 28 ? 0x8C2A62 : 0xF6F2F6);
        if (body && y > end - 14)
            paint(c, y < end - 12 ? 0x8C2A62 : 0xF6F2F6);
        if (body && p->back && snowflake(p->x, y - 25, 14))
            paint(c, 0xFFFFFF);
        if (body && y < 4)
            paint(c, 0xF6F2F6);
        zip ? paint(c, 0x8C2A62) : (void)0;
        break;
    case 7: /* white with stripes in the colours of a sunset */
        paint(c, 0xF2EEE4);
        if (y >= 18 && y < 34)
            paint(c, sunset(y - 18));
        if (y > end - 3 || (body && y < 4))
            paint(c, 0x2E9AA4);
        zip ? paint(c, 0x9A9CA4) : (void)0;
        break;
    default: { /* from violet to turquoise, stars */
        float down = step(8, 56, y), gx = fmodf(p->round + (fmodf(y, 24) < 12 ? 0 : 8), 16) - 8, gy = fmodf(y, 12) - 6;
        c[0] = 124 - 80 * down, c[1] = 52 + 140 * down, c[2] = 190 + 14 * down;
        if (star(gx, gy, 3.4f))
            paint(c, 0xFFFFFF);
        if (body && y < 4)
            paint(c, 0x4A2080);
        zip ? paint(c, 0xF0E8FF) : (void)0;
    }
    }
    if (body && y > end - 1.2f) /* the shadow below it */
        c[0] *= 0.55f, c[1] *= 0.55f, c[2] *= 0.55f;
}

static void trousers(int n, const Cloth *p, float *c)
{
    float y = p->y, low = 73 - (float)hem[n / 3]; /* the boots */
    int legs = p->kind == LEGS;
    switch (n) {
    case 0: /* Jicchi: flames */
        paint(c, 0x24242A);
        if (legs)
            flames(p, low, c);
        break;
    case 1: /* white, a red stripe outside */
        paint(c, 0xE8E6E0);
        if (p->out < 5)
            paint(c, p->out < 3.6f ? 0xCE2028 : 0x26262C);
        break;
    case 2: /* grey spots */
        camouflage(p, c);
        if (p->out < 1.3f)
            paint(c, 0xF07818);
        break;
    case 3: { /* Nick: jeans, worn at the front */
        float worn = legs && !p->back ? step(7, 1, fabsf(p->x)) * step(0, 14, y) * step(50, 26, y) : 0;
        c[0] = 52 + 62 * worn, c[1] = 80 + 64 * worn, c[2] = 130 + 56 * worn;
        if (p->out < 1.2f || (legs && y > low - 2))
            paint(c, 0xC09A58);
        break;
    }
    case 4: /* black, with the red squares on the knees */
        paint(c, 0x303238);
        if (legs && !p->back && y > 22 && y < 38) {
            int a = fmodf(p->round, 8) < 4, b = fmodf(y - 22, 8) < 4;
            paint(c, a && b ? 0x1E1A1C : a || b ? 0x7A1C1E : 0xD0302A);
        }
        if (p->out < 1.3f)
            paint(c, 0xD0302A);
        break;
    case 5: { /* olive, with pockets at the sides */
        int in = legs && p->out < 7 && y > 14 && y < 30;
        paint(c, 0x7C7E4C);
        if (in)
            paint(c, p->out > 6 || y > 29 || y < 15 || (y > 19 && y < 20.2f) ? 0x3E4026 : 0x8E9058);
        if (in && y > 16 && y < 18 && p->out < 1.5f)
            paint(c, 0xD8C890);
        break;
    }
    case 6: /* Kelly: white, two pink stripes */
        paint(c, 0xF4F0F4);
        if (p->out < 2.5f || (p->out > 4 && p->out < 5.4f))
            paint(c, 0xEC4E94);
        break;
    case 7: /* dark, the sunset outside */
        paint(c, 0x2C3040);
        if (p->out < 6.4f)
            paint(c, sunset(p->out * 2.5f));
        break;
    default: { /* from turquoise to violet, so that they go on from the jacket */
        float down = step(6, 50, y);
        c[0] = 44 + 70 * down, c[1] = 168 - 118 * down, c[2] = 186 - 8 * down;
    }
    }
    if (!legs && y < 2.2f) /* a belt */
        c[0] *= 0.5f, c[1] *= 0.5f, c[2] *= 0.5f;
}

/* 16 colours for count points: each new one is the point worst served so far, then all move to the middle of theirs */
static void few_colours(const float (*p)[3], int count, int *which, float (*c)[3])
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

/* A point of rider k's picture, 0 to 31 */
static void skin_light(int k, int part, int x, int y, float *c)
{
    int i = skin_word(k, (cloth_at[part].x + x) / 4, cloth_at[part].y + y) >> (cloth_at[part].x + x) % 4 * 4 & 15;
    u16 p = half(skin_palette(k) + 2 * (cloth_at[part].colours * 16 + i));
    for (int q = 0; q < 3; q++)
        c[q] = (float)(p >> 5 * q & 31);
}

/* How light Nick's cloth is there, 1 on the whole: the folds */
static float fold(int part, int x, int y)
{
    int nick = hem[NICK - FIRST], first = 0, last = cloth_at[part].h;
    float c[3], sum = 0, here;
    if (part == 1) /* there is something on his back */
        part = 0, x = 47 - x;
    if (part == 0 && x > 20 && x < 28) /* the zip */
        x = x < 24 ? 20 : 28;
    if (part == 0)
        y = y < 4 ? 4 : y;
    if (cloth_at[part].kind == HIPS)
        y < nick ? (last = nick) : (first = nick + 2);
    if (cloth_at[part].kind == HIPS && y >= nick && y < nick + 2)
        y = nick + 2;
    for (int i = first; i < last; i++)
        for (int j = 0; j < cloth_at[part].w; j++) {
            skin_light(NICK, part, j, i, c);
            sum += (c[0] + c[1] + c[2]) / (float)((last - first) * cloth_at[part].w);
        }
    skin_light(NICK, part, x, y, c);
    here = (c[0] + c[1] + c[2]) / sum;
    return 1 + (here < 0.6f ? -0.4f : here > 1.3f ? 0.3f : here - 1) * 0.8f;
}

/* Put jacket and trousers (0: their own) on rival k, whose picture and colours are points and colours */
static void dress(int k, const u8 *wear, u16 *points, u16 *colours)
{
    static float p[48 * 48][3];
    static int which[48 * 48];
    static float folds[10][48 * 64];
    static int made;
    int edge = hem[k - FIRST], n = (k - FIRST) * 3;
    for (int part = 0; part < 10; part++) {
        int w = cloth_at[part].w, h = cloth_at[part].h, kind = cloth_at[part].kind, back = cloth_at[part].back;
        float c[16][3];
        if (!made)
            for (int i = 0; i < w * h; i++)
                folds[part][i] = fold(part, i % w, i / w);
        if (!(kind == HIPS ? wear[0] || wear[1] : wear[kind == LEGS]))
            continue;
        for (int i = 0; i < w * h; i++) {
            int x = i % w, y = i / w, lower = kind == LEGS || (kind == HIPS && y >= edge), from = y;
            if (!wear[lower]) {
                skin_light(k, part, x, y, p[i]);
                continue;
            }
            memset(p[i], 0, sizeof p[i]);
            for (int j = 0; j < 9; j++) { /* soft edges */
                float fx = (float)x + ((float)(j % 3) + 0.5f) / 3, fy = (float)y + ((float)(j / 3) + 0.5f) / 3, one[3];
                Cloth at = {fx - (float)w / 2, fy, 0, fx + (float)(back ? w : 0), (float)(2 * w), kind, back};
                at.out = kind != LEGS ? (float)w / 2 - fabsf(at.x) : back ? fx : (float)w - fx;
                if (lower)
                    at.y += kind == LEGS ? (float)(9 - edge) : (float)-edge; /* the legs begin 9 rows below the hips' start */
                else if (kind == HIPS)
                    at.y += HIPS_AT;
                (lower ? trousers : jacket)(n + wear[lower] - 1, &at, one);
                for (int q = 0; q < 3; q++)
                    p[i][q] += one[q] / 9;
            }
            if (kind == HIPS) /* Nick's jacket ends elsewhere */
                from = lower ? hem[NICK - FIRST] + (y - edge) * (32 - hem[NICK - FIRST]) / (32 - edge) : y * hem[NICK - FIRST] / edge;
            for (int q = 0; q < 3; q++) {
                float v = p[i][q] * folds[part][from * w + x] * 31 / 255;
                p[i][q] = v > 31 ? 31 : v;
            }
        }
        few_colours((const float (*)[3])p, w * h, which, c);
        for (int j = 0; j < 16; j++) {
            u16 one = 0;
            for (int q = 0; q < 3; q++)
                one |= (u16)((int)(c[j][q] + 0.5f) << 5 * q);
            colours[cloth_at[part].colours * 16 + j] = one ? one : 0x0421; /* 0 is clear */
        }
        for (int i = 0; i < w * h; i++) {
            int x = cloth_at[part].x + i % w;
            u16 *to = &points[(cloth_at[part].y + i / w) * SKIN_W + x / 4];
            *to = (u16)((*to & ~(15 << x % 4 * 4)) | which[i] << x % 4 * 4);
        }
    }
    made = 1;
}

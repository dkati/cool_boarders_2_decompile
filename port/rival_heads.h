/* The rivals' heads for the menu (part of rivals.c). Those of the competition have faces of a few points, for riders
 * in the distance. These are made from the heads of the riders they count as, with what is their own: Jicchi has
 * Yaggi's face with short black hair and dark glasses, Nick Jin's with a hat, Kelly Cindy's with blonde hair to the
 * shoulders and a white cap. All of it is made while the game runs, from the player's own disc. Places as in the
 * menu: the face looks to +z, y goes down. */
enum {
    LOOK_W = 64, LOOK_H = 256,                     /* the picture, 256 colours, beside the clothes */
    FACE_AT = 0, SIDE_AT = 64, BACK_AT = 128, CAP_AT = 192, NECK_AT = 224, /* y in it */
    LOOK_X = 0x220, LOOK_COLOURS = 0x1DF,           /* in the video memory */
    MENU_PICTURE = 1, MENU_STEP = 9                /* words of the file: the first rider's picture, to the next one's */
};
static const float pi = 3.14159265f;

static float mix(float a, float b, float x) { return a + (b - a) * x; }

/* The nearest of the colours so far, or a new one while there is room */
static u8 colour_number(u16 c, u16 *colours, int *used)
{
    int best = 0, least = 1 << 30;
    for (int j = 1; j < *used; j++) {
        int d = 0;
        for (int q = 0; q < 15; q += 5) {
            int e = (c >> q & 31) - (colours[j] >> q & 31);
            d += e * e;
        }
        if (d < least)
            least = d, best = j;
    }
    /* near enough is taken sooner when the places run out */
    if (least > (*used < 160 ? 0 : *used < 220 ? 2 : 1 << 29) && *used < 256) {
        best = *used;
        colours[(*used)++] = c;
    }
    return (u8)best;
}

static void kelly_colour(int x, int y, float *c)
{
    static const float dark[3] = {158, 108, 48}, light[3] = {255, 226, 146};
    float bright = (c[0] + c[1] + c[2]) / 3, hair;
    if (x >= 96 && y < 48) { /* the collar is red, the neck is not */
        if (c[0] > 1.5f * c[1])
            for (int k = 0; k < 3; k++)
                c[k] = bright * (k == 0 ? 0.85f : k == 1 ? 1.2f : 1.65f);
        return;
    }
    if (x < 32 && y < 80 ? y >= 48 + 15 || c[2] > c[0] : 0)
        return;
    hair = 1 - step(120, 175, bright);
    if (c[0] - c[2] > 75) /* a shadow on the skin */
        hair = 0;
    for (int k = 0; k < 3; k++)
        c[k] = mix(c[k], mix(dark[k], light[k], step(35, 150, bright)), hair);
}

static void tint(float *c, float red, float green, float blue) { c[0] *= red, c[1] *= green, c[2] *= blue; }

/* A point of the first rider's picture in the colours of rival k */
static void head_colour(int k, const u8 *tim, int x, int y, float *c)
{
    const u16 *colours = (const u16 *)(const void *)(tim + 20);
    u16 p = colours[tim[20 + 512 + 12 + y * 128 + x]];
    for (int i = 0; i < 3; i++)
        c[i] = (float)(p >> 5 * i & 31) * 255 / 31;
    if (k == LAST) {
        kelly_colour(x, y, c);
    } else if (k == FIRST) { /* Yaggi's hair and beard are olive */
        float bright = (c[0] + c[1] + c[2]) / 3, olive = c[2] < 0.75f * c[0] ? step(0.865f, 0.94f, c[1] / (c[0] + 1)) : 0;
        float yellow = step(0.5f, 0.3f, c[2] / (c[0] + 1));
        float skin[3] = {232, 196, 162};
        olive = y < 48 ? 0 : yellow > olive ? yellow : olive;
        tint(c, 0.84f, 0.71f, 0.58f);
        tint(skin, 0.84f, 0.71f, 0.58f);
        for (int i = 0; i < 3; i++)
            c[i] = mix(c[i], x < 32 && y < 80 ? skin[i] : 12 + 62 * step(50, 170, bright) + 4 * (float)(i == 2), olive);
    } else {
        tint(c, 0.97f, 0.90f, 0.82f);
    }
}

static void kelly_cap(int x, int y, float *c) /* x: from the front to the back; y: 0 the top, 31 the edge */
{
    static const float white[3] = {244, 244, 250}, seam[3] = {205, 208, 222}, blue[3] = {70, 122, 190},
                       gold[3] = {236, 186, 40}, black[3] = {30, 28, 40};
    const float *from = x % 21 == 0 ? seam : white;
    int badge = x + abs(y - 17);
    if (y >= 26)
        from = y == 26 ? black : blue;
    else if (x > 56 && y > 17)
        from = black; /* it can be made wider there */
    else if (badge < 10)
        from = badge < 8 ? gold : black;
    memcpy(c, from, 3 * sizeof *c);
}

static void nick_hat(int x, int y, float *c) /* y: 0 to 15 above the band, 22 to 31 the brim from the inside out */
{
    static const float cloth[3] = {206, 172, 132}, band[3] = {104, 72, 56}, brim[3] = {216, 178, 144};
    memcpy(c, y < 16 ? cloth : y < 22 ? band : brim, 3 * sizeof *c);
    if (y < 16 ? x % 8 < 2 : y >= 22 && (y - 22) % 3 == 1)
        tint(c, 0.88f, 0.87f, 0.85f);
}

/* Two dark glasses with a thin frame over Yaggi's */
static void jicchi_glasses(int x, int y, float *c)
{
    for (int side = 0; side < 2; side++) {
        float dx = ((float)x - (side ? 47.5f : 15.5f)) / 14, dy = ((float)y - 25) / (y < 25 ? 8.5f : 11), far = dx * dx + dy * dy;
        if (far < 1) {
            float shine = step(0.5f, -0.9f, dy + dx * 0.4f);
            c[0] = 16 + 60 * shine, c[1] = 18 + 72 * shine, c[2] = 30 + 96 * shine;
        } else if (far < 1.28f) {
            c[0] = c[1] = 168, c[2] = 176;
        }
    }
    if (x > 28 && x < 35 && y >= 20 && y < 23)
        c[0] = c[1] = 168, c[2] = 176;
}

static const u8 *head_tim(const u8 *menu, int rider) { return menu + 4 * word(menu + 4 * (MENU_PICTURE + MENU_STEP * rider)); }

/* Nick's moustache, over Jin's face */
static void nick_moustache(int x, int y, float *c)
{
    static const float dark[3] = {44, 30, 26};
    float dx = fabsf((float)x - 31.5f), dy = (float)y - 46 - dx * dx * 0.03f, hair;
    hair = dx < 13 ? step(2.6f, 0.2f, fabsf(dy)) * step(13, 8, dx) : 0;
    for (int i = 0; i < 3; i++)
        c[i] = mix(c[i], dark[i], 0.72f * hair);
}

static void head_picture(int rival, const u8 *menu)
{
    static u8 all_points[3][LOOK_W * LOOK_H];
    static u16 all_colours[3][256];
    static int all_used[3];
    u8 *points = all_points[rival - FIRST];
    u16 *colours = all_colours[rival - FIRST];
    int used = all_used[rival - FIRST];
    if (!used) {
        used = 1;
        for (int i = 0; i < LOOK_W * LOOK_H; i++) {
            /* each square of the picture twice as wide and high, smoothly */
            static const struct { u8 x, y, w, h; } from[4] = {{0, 48, 32, 32}, {32, 48, 32, 32}, {0, 80, 32, 32}, {96, 32, 32, 16}};
            int x = i % LOOK_W, y = i / LOOK_W, n = y >= NECK_AT ? 3 : y / 64;
            const u8 *tim = head_tim(menu, rival == FIRST && n == 2 ? 1 : port_rival_base(rival));
            float c[3] = {0, 0, 0};
            u16 p = 0x8000;
            if (y >= CAP_AT && y < NECK_AT) {
                (rival == LAST ? kelly_cap : nick_hat)(x, y - CAP_AT, c);
            } else {
                float sx = ((float)x - 0.5f) / 2, sy = ((float)(y - (n == 3 ? NECK_AT : 64 * n)) - 0.5f) / 2;
                int x0 = sx < 0 ? -1 : (int)sx, y0 = sy < 0 ? -1 : (int)sy;
                for (int j = 0; j < 4; j++) {
                    int px = x0 + j % 2, py = y0 + j / 2;
                    float one[3], part = (j % 2 ? sx - (float)x0 : 1 - sx + (float)x0) * (j / 2 ? sy - (float)y0 : 1 - sy + (float)y0);
                    px = px < 0 ? 0 : px >= from[n].w ? from[n].w - 1 : px;
                    py = py < 0 ? 0 : py >= from[n].h ? from[n].h - 1 : py;
                    head_colour(rival, tim, from[n].x + px, from[n].y + py, one);
                    if (rival == FIRST && n == 2) /* Yaggi's hair is curly: Jin's, in black */
                        one[0] = one[1] = 14 + 0.42f * (one[0] + one[1] + one[2]) / 3, one[2] = one[0] + 6;
                    for (int k = 0; k < 3; k++)
                        c[k] += one[k] * part;
                }
                if (rival == FIRST + 1 && y < SIDE_AT)
                    nick_moustache(x, y, c);
                if (rival == FIRST && y < SIDE_AT) {
                    static const float skin[3] = {209, 152, 106};
                    float plain = y > 10 && y < 32 ? 1 : step(49, 53, (float)y); /* glasses and beard */
                    for (int k = 0; k < 3; k++)
                        c[k] = mix(c[k], skin[k], plain);
                    jicchi_glasses(x, y, c);
                }
            }
            for (int k = 0; k < 3; k++)
                p |= (u16)((int)(c[k] >= 255 ? 31 : c[k] * 31 / 255 + 0.5f) << 5 * k);
            points[i] = colour_number(p, colours, &used);
        }
        all_used[rival - FIRST] = used;
    }
    gpu_load(LOOK_X, 0, LOOK_W / 2, LOOK_H, (const u16 *)(const void *)points);
    gpu_load(0x300, LOOK_COLOURS, 256, 1, colours);
}

typedef struct { float v[3], u, t; } Spot; /* t: y in the picture */

static int head_face(Triangle *to, const Spot *a, const Spot *b, const Spot *c, const float *out)
{
    const Spot *all[3] = {a, b, c};
    float p[3], q[3], way = 0;
    for (int k = 0; k < 3; k++) {
        p[k] = b->v[k] - a->v[k];
        q[k] = c->v[k] - a->v[k];
    }
    for (int k = 0; k < 3; k++)
        way -= (p[(k + 1) % 3] * q[(k + 2) % 3] - p[(k + 2) % 3] * q[(k + 1) % 3]) * out[k];
    if (way < 0)
        all[1] = c, all[2] = b;
    memset(to, 0, sizeof *to);
    for (int j = 0; j < 3; j++) {
        int size = all[j]->t < CAP_AT ? 64 : 32, u = (int)all[j]->u, t = (int)all[j]->t, in = t % size;
        memcpy(to->v[j], all[j]->v, sizeof to->v[j]);
        /* not the points at the edges: smoothed, they would take in what is beside them */
        u = u < 1 ? 1 : u > LOOK_W - 2 ? LOOK_W - 2 : u;
        t += in < 1 ? 1 : in > size - 2 ? -1 : 0;
        to->uv[j][0] = (u8)(LOOK_W + u); /* the page begins at the clothes */
        to->uv[j][1] = (u8)t;
    }
    to->colours = LOOK_COLOURS << 6 | 0x300 / 16;
    to->page = 0x80 | 0x200 / 64;
    return 1;
}

/* The faces between rows of spots, seen from outside (side 1) or inside (-1) of a line down through the head */
static int head_sheet(Triangle *to, const Spot *s, int rows, int columns, float side, float up)
{
    int made = 0;
    for (int i = 0; i < (rows - 1) * columns; i++) {
        const Spot *a = s + i, *b = a + 1, *c = a + columns, *d = c + 1;
        float out[3] = {a->v[0] * side, up * side, (a->v[2] + 5) * side};
        if (i % columns == columns - 1)
            continue;
        if (up != 0)
            out[0] = out[2] = 0;
        made += head_face(to + made, a, b, c, out);
        made += head_face(to + made, b, d, c, out);
    }
    return made;
}

/* Cloth or hair round the head. The places are angles from the front, and how far up */
static int kelly_hair_and_cap(Triangle *to)
{
    int made = 0;
    Spot s[7 * 21];
    /* the cap: from its edge, lower at the back, to the top */
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < 21; j++) {
            static const float rise[6] = {0, 0.28f, 0.54f, 0.77f, 0.93f, 1};
            float angle = 2 * pi * (float)j / 20, edge = -128 - 26 * cosf(angle), out = powf(1.0001f - powf(rise[i], 2.3f), 0.5f);
            Spot *p = &s[i * 21 + j];
            p->v[0] = sinf(angle) * 184 * out;
            p->v[1] = mix(edge, -318, rise[i]);
            p->v[2] = -5 + cosf(angle) * 240 * out;
            p->u = 63 * (float)(j > 10 ? 20 - j : j) / 10;
            p->t = CAP_AT + 31 * (1 - rise[i]);
        }
    made += head_sheet(to + made, s, 6, 21, 1, 0);
    /* its peak */
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 11; j++) {
            float way = (float)(j - 5) / 5, angle = way * 1.02f, far = (float)i / 3;
            Spot *p = &s[i * 11 + j];
            p->v[0] = sinf(angle) * mix(179, 184, far);
            p->v[1] = -133 - 26 * cosf(angle) + 26 * far + 40 * far * way * way;
            p->v[2] = -5 + cosf(angle) * 234 + 150 * far * root(1 - way * way * 0.98f) * (far > 0);
            p->u = 34;
            p->t = CAP_AT + 29;
        }
    made += head_sheet(to + made, s, 4, 11, 1, -1);
    for (int i = 0; i < 4 * 11; i++)
        s[i].v[1] += 7;
    made += head_sheet(to + made, s, 4, 11, -1, -1);
    /* the hair, from ear to ear round the back; both sides of it can be seen */
    for (int side = 0; side < 2; side++) {
        for (int i = 0; i < 7; i++)
            for (int j = 0; j < 21; j++) {
                static const float wide[7] = {176, 182, 187, 190, 186, 176, 152}, deep[7] = {232, 238, 238, 230, 216, 204, 186};
                float at = (float)(j - 10) / 10, angle = pi + at * 1.95f, down = (float)i / 6;
                float end = 330 - 110 * at * at * at * at - (j % 2 ? 0 : 26);
                Spot *p = &s[i * 21 + j];
                p->v[0] = sinf(angle) * (wide[i] - 12 * (float)side);
                p->v[1] = mix(-120, end, down);
                p->v[2] = -5 + cosf(angle) * (deep[i] - 12 * (float)side);
                p->u = 63 * (float)(j > 10 ? 20 - j : j) / 10;
                p->t = BACK_AT + 2 + 60 * down;
            }
        made += head_sheet(to + made, s, 7, 21, side ? -1 : 1, 0);
    }
    return made;
}

static int nick_hat_faces(Triangle *to)
{
    /* height and width of the rows: the brim from below, its edge, up to the band, the top */
    static const float height[8] = {-112, -72, -76, -118, -160, -232, -290, -308}, wide[8] = {1, 1.42f, 1.42f, 1.02f, 1, 0.95f, 0.72f, 0};
    static const u8 t[8] = {24, 30, 30, 22, 16, 8, 3, 1};
    int made = 0;
    Spot s[8 * 25];
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 25; j++) {
            float angle = 2 * pi * (float)j / 24;
            Spot *p = &s[i * 25 + j];
            p->v[0] = sinf(angle) * 198 * wide[i];
            p->v[1] = height[i] - (wide[i] > 1.1f ? 10 * cosf(2 * angle) + 10 * cosf(angle) : 8 * cosf(angle));
            p->v[2] = -14 + cosf(angle) * 224 * wide[i];
            p->u = 63 * (float)(j > 12 ? 24 - j : j) / 12;
            p->t = (float)(CAP_AT + t[i]);
        }
    made += head_sheet(to, s, 2, 25, -1, -1); /* from below */
    made += head_sheet(to + made, s + 2 * 25, 2, 25, 1, -1);
    return made + head_sheet(to + made, s + 3 * 25, 5, 25, 1, 0);
}

/* y where the hair begins; side: the angle from the front */
static float hair_edge(float side) { return -132 + 128 * step(0.75f, 1.35f, side) + 124 * step(1.4f, 2.0f, side); }

static int jicchi_hair(Triangle *to)
{
    int made;
    Spot s[7 * 25];
    /* the forehead was under a hat */
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 11; j++) {
            static const float size[4] = {0.88f, 0.97f, 0.95f, 0.84f};
            float angle = (float)(j - 5) / 5 * 1.55f, low = -5 - 30 * cosf(angle), high = hair_edge(fabsf(angle) - 0.25f) - 24;
            Spot *p = &s[i * 11 + j];
            p->v[0] = sinf(angle) * 170 * size[i];
            p->v[1] = high < low ? mix(low, high, (float)i / 3) : low;
            p->v[2] = -5 + cosf(angle) * 224 * size[i];
            p->u = 32;
            p->t = FACE_AT + 4;
        }
    made = head_sheet(to, s, 4, 11, 1, 0);
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 25; j++) {
            static const float rise[7] = {0, 0.25f, 0.5f, 0.71f, 0.87f, 0.97f, 1};
            float angle = 2 * pi * (float)j / 24, side = angle > pi ? 2 * pi - angle : angle;
            float edge = hair_edge(side) + (j % 2 && side < 1 ? 14 : 0);
            float out = powf(1.0001f - powf(rise[i], 3), 0.5f);
            Spot *p = &s[i * 25 + j];
            p->v[0] = sinf(angle) * 183 * out;
            p->v[1] = mix(edge, -280, rise[i]) - 10 * sinf(angle) * rise[i]; /* parted on one side */
            p->v[2] = -5 + cosf(angle) * (side < pi / 2 ? 232 : 206 + 14 * rise[i]) * out;
            p->u = 63 * (float)(j > 12 ? 24 - j : j) / 12;
            p->t = BACK_AT + 62 - 60 * rise[i];
        }
    return made + head_sheet(to + made, s, 7, 25, 1, 0);
}

/* base: the model of the rider he or she counts as, for the menu; returns the number of faces */
static int menu_head(int rival, const u8 *base, const u8 *menu, Triangle *to)
{
    /* from y = edge upwards the head is narrow enough for what is over it; above y = cover, and tilt further up in
       front, nothing of it can be seen */
    static const struct { float wide, deep, edge, cover, tilt; } hats[3] = {
        {176, 224, -60, -1000, 0}, {174, 194, -80, -122, 0}, {172, 226, -95, -136, 26},
    }, *hat;
    const u8 *part = base + 12, *v = part + word(part), *f = part + word(part + 16);
    int made = 0;
    hat = &hats[rival - FIRST];
    head_picture(rival, menu);
    /* the first rider's head without what is covered, loose hair and glasses on it */
    for (u32 i = 0; i < word(part + 20); i++, f += 4 + 4 * f[1]) {
        Spot c[3];
        int cap = 0, covered = 0;
        Triangle *t = &to[made];
        if (f[3] != 0x34)
            continue;
        for (int j = 0; j < 3; j++) {
            const u8 *uv = f + 4 + 4 * j, *p = v + 8 * half(f + 4 + 14 + 4 * j);
            for (int k = 0; k < 3; k++)
                c[j].v[k] = (s16)half(p + 2 * k);
            /* the hair under the cap: not through it */
            float x = c[j].v[0] / hat->wide, z = (c[j].v[2] + 5) / hat->deep, far = root((x * x + z * z) * 1e6f) / 1e3f;
            covered += c[j].v[1] < hat->cover - hat->tilt * (c[j].v[2] + 5) / hat->deep;
            if (c[j].v[1] < hat->edge && far > 1) {
                far *= c[j].v[1] < hat->edge - 50 ? 1.15f : 1; /* well inside: what is near shows through */
                c[j].v[0] /= far;
                c[j].v[2] = (c[j].v[2] + 5) / far - 5;
            }
            cap += uv[1] >= 80 && (uv[0] >= 32 || uv[1] >= 112);
            cap += 3 * (uv[0] >= 64 && (uv[1] < 32 || uv[1] >= 48));
            if (rival == FIRST + 1 && uv[0] >= 96 && uv[1] >= 32 && uv[1] < 48) { /* and a thick neck */
                c[j].v[0] *= 1.35f;
            }
            if (rival == FIRST + 1 && uv[0] < 64 && uv[1] < 80 && c[j].v[2] > -60) /* he has full cheeks */
                c[j].v[0] *= 1 + 0.10f * step(-120, 0, c[j].v[1]) + 0.48f * step(10, 125, c[j].v[1]) * step(-60, 40, c[j].v[2]);
            if (rival == FIRST + 1 && c[j].v[1] > 90 && ((uv[0] < 32 && uv[1] >= 80) || (uv[0] >= 48 && uv[0] < 64))) {
                c[j].v[1] = 90 + (c[j].v[1] - 90) * 0.55f; /* short hair */
                c[j].v[0] *= 0.88f;
            }
            if (rival == FIRST && uv[0] < 32 && uv[1] < 80 && c[j].v[1] > 190 && c[j].v[2] > 120) /* there was a beard */
                c[j].v[1] = 190 + (c[j].v[1] - 190) * 0.6f;
            c[j].u = (float)(uv[0] >= 96 ? uv[0] - 96 : uv[0] % 32) * 2 + (uv[0] % 32 == 31);
            c[j].t = (float)(uv[0] >= 96 ? NECK_AT + (uv[1] - 32) * 2 : uv[1] >= 80 ? BACK_AT + (uv[1] - 80) * 2 :
                             (uv[0] >= 32 ? SIDE_AT : FACE_AT) + (uv[1] - 48) * 2) + (uv[1] % 16 == 15);
        }
        if (cap >= 3 || covered == 3)
            continue;
        head_face(t, &c[0], &c[1], &c[2], (const float[3]){0, 0, 0});
        made++;
    }
    return made + (rival == FIRST ? jicchi_hair : rival == LAST ? kelly_hair_and_cap : nick_hat_faces)(to + made);
}

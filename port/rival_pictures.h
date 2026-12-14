/* The rivals' portraits (part of rivals.c). The menu's portraits are cut out of drawings, and the disc has
 * drawings of all the riders: they go by in the movie with the names of the staff, with Jicchi, Nick and Kelly
 * among them. Their pictures are taken from there while the game runs, in the moments with no words over them.
 * Places are those in the movie's picture, 320 x 240. */
typedef struct {
    u32 number;                 /* which picture of the movie */
    float left, top, wide;      /* what the portrait shows */
    float face[3];              /* what the small face in the records shows: left, top, size */
    float light, colour;        /* above 1: brighter, more colourful */
    u16 edge[48][2];            /* the outline of the rider, up to a 0 */
} Drawing;

static const Drawing drawings[3] = {
    /* Jicchi, by a window */
    {3920, 191, 34, 78, {206, 35, 48}, 1.05f, 0.62f,
     {{212, 50}, {215, 43}, {222, 38}, {232, 37}, {241, 39}, {248, 45}, {250, 50}, {247, 54}, {246, 60}, {247, 66},
      {246, 75}, {243, 78}, {240, 79}, {239, 85}, {244, 90}, {249, 99}, {254, 104}, {257, 110}, {261, 117},
      {264, 123}, {262, 127}, {250, 130}, {228, 131}, {208, 129}, {198, 125}, {193, 117}, {193, 96}, {197, 89}, {208, 85}, {214, 80}, {212, 70}, {211, 60}}},
    /* Nick, in the dark */
    {3670, 198, 35, 94, {222, 38, 66}, 1.75f, 1.35f,
     {{222, 62}, {225, 50}, {231, 43}, {240, 38}, {252, 37}, {262, 39}, {274, 42}, {283, 50}, {288, 61}, {289, 74},
      {286, 80}, {281, 82}, {279, 93}, {284, 98}, {290, 104}, {292, 120}, {291, 135}, {286, 144}, {272, 150},
      {250, 152}, {225, 152}, {210, 150}, {202, 144}, {200, 134}, {199, 115}, {202, 101}, {208, 92}, {217, 91},
      {218, 78}}},
    /* Kelly, before a wall */
    {3720, 197, 34, 96, {207, 33, 70}, 1.2f, 1.15f,
     {{213, 58}, {217, 49}, {222, 43}, {232, 38}, {243, 35}, {254, 38}, {263, 45}, {270, 57}, {272, 70}, {274, 77},
      {280, 78}, {286, 80}, {284, 86}, {288, 91}, {292, 99}, {292, 110}, {286, 122}, {278, 136}, {270, 147},
      {258, 152}, {242, 153}, {224, 151}, {211, 146}, {205, 136}, {200, 125}, {198, 112}, {199, 102}, {204, 94},
      {210, 90}, {203, 87}, {202, 80}, {210, 81}, {218, 79}, {214, 69}}},
};

static int inside(const Drawing *d, float x, float y)
{
    int in = 0, count = 0;
    while (d->edge[count][0])
        count++;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        float ax = d->edge[i][0], ay = d->edge[i][1], bx = d->edge[j][0], by = d->edge[j][1];
        if ((ay > y) != (by > y) && x < ax + (bx - ax) * (y - ay) / (by - ay))
            in = !in;
    }
    return in;
}

/* Rider k as in the movie, where depth is below 1e8; face: so that make_face finds the face. 0 = no movie */
static int drawing(int k, int face)
{
    const Drawing *d = &drawings[k - FIRST];
    const u8 *movie = movie_still("\\MOVIE\\STAFFA.STR;1", d->number);
    float scale = face ? d->face[2] / FACE_SIZE : d->wide / BW;
    float left = face ? d->face[0] - FACE_LEFT * scale : d->left, top = face ? d->face[1] - FACE_TOP * scale : d->top;
    if (!movie)
        return 0;
    for (int i = 0; i < BW * BH; i++) {
        float x = left + scale * (float)(i % BW), y = top + scale * (float)(i / BW);
        int ix = (int)x, iy = (int)y;
        depth[i] = 1e9f;
        if (ix < 0 || iy < 0 || ix > 318 || iy > 238 || !inside(d, x, y))
            continue;
        depth[i] = 0;
        float c[3], grey = 0;
        for (int q = 0; q < 3; q++) {
            const u8 *p = movie + (iy * 320 + ix) * 3 + q;
            float fx = x - (float)ix, fy = y - (float)iy;
            c[q] = ((p[0] * (1 - fx) + p[3] * fx) * (1 - fy) + (p[960] * (1 - fx) + p[963] * fx) * fy) / 255;
            c[q] = powf(c[q], 1 / d->light);
            c[q] = mix(c[q], c[q] * c[q] * (3 - 2 * c[q]), 0.5f); /* the dark darker, the light lighter */
            grey += c[q] / 3;
        }
        for (int q = 0; q < 3; q++) {
            float v = mix(grey, c[q], d->colour);
            shade[i][q] = v < 0 ? 0 : v > 1 ? 31 : 31 * v;
        }
    }
    return 1;
}

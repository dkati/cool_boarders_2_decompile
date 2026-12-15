/* Grabs that the PS1 game does not have: see new_grabs.h.
 *
 * A movement (Sony's TOD) is a list of frames, one each 1/30 s. The first frame puts every joint in its place and
 * turn; each one after it turns joints a little further (src/ovl/shared/Anim_DoKey.c). A grab plays its frames
 * forwards to take hold, and backwards to let go. The new grabs are the game's grabs with keys of their own added to
 * the frames: so that at the last frame some joints are turned as the design below wants. The turns of the design
 * are those of the joints at that last frame; 4096 = once round. They were found with the hands put on the board
 * and the rest of the body in the way that the trick is known for. */
#include "new_grabs.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

enum { TURN = 2, MORE = 1, PLACE = 8, MOVE_KIND = 1, MOST_FRAMES = 64, JOINTS = 32 };
#define PI2 6.283185307179586

typedef struct {
    uint8_t joint;
    int16_t turn[3];
} Turn;

typedef struct {
    int base;     /* the game's movement */
    Turn turns[16];
    int16_t move[3]; /* the board's joint moved, as far at the last frame */
} Design;

static const struct {
    const char *name;
    int points;
    const wchar_t *keys;
    Design normal, fakie;
} grabs[NEW_GRABS] = {
#include "new_grabs_poses.h"
};

/* The tricks on the snow. A press tips the board up onto its front or back, as far as `tip` (4096 = once round), round
 * the place where that end stands on the snow, and turns the body back by `body` so that he leans over that end. Their
 * points are for each second he holds it; the butter's for once */
enum { PRESS_FRAMES = 8, BOARD_JOINT = 8, FEET_JOINT = 20, RIDE = 0x24, PRESS_Y = 975, PRESS_Z = 760, BOARD_SIZE = 0x2B8 }; /* the board's joint is that small */
static const struct {
    const char *name;
    int points;
    const wchar_t *keys;
    int tip, body, front;
} snow[NEW_TRICKS - NEW_PRESS] = {
    {"Nose Press", 30, L"Circle + Up", 190, -80, 1},
    {"Tail Press", 30, L"Circle + Down", -210, 90, 0},
    {"Butter 360", 75, L"Circle + Left/Right", 120, -40, 1},
};

/* the arms, out for the balance: their turns at the last frame, normal and fakie (made by build/snow_ik.py) */
enum { ARMS = 4 };
static const Turn snow_arms[NEW_TRICKS - NEW_PRESS][2][ARMS] = {
#include "new_snow_poses.h"
};

static const struct {
    const char *name;
    int degrees, points, frames, more; /* more: the frames of each turn added */
    const wchar_t *keys;
} airs[NEW_AIRS] = {
    {"Rodeo", 540, 450, 12, 8, L"X + Circle + Down"},
    {"Cork", 720, 400, 12, 6, L"X + Circle + Left/Right"},
};
#define AIR_OF(v) ((v) & 3)
#define MORE_OF(v) ((v) >> 2 & 3)
#define GRABS_OF(v) ((v) >> 4 & 3)

const char *new_air_name(int v)
{
    static char name[32];
    int k = AIR_OF(v);

    if (k < 1 || k > NEW_AIRS)
        return "";
    snprintf(name, sizeof name, "%s %d", airs[k - 1].name, airs[k - 1].degrees + 360 * MORE_OF(v));
    return name;
}

int new_air_points(int v)
{
    int k = AIR_OF(v);

    if (k < 1 || k > NEW_AIRS)
        return 0;
    return (airs[k - 1].points + NEW_AIR_TURN_POINTS * MORE_OF(v)) * (2 + GRABS_OF(v)) / 2;
}

const wchar_t *new_air_keys(int k) { return k >= 1 && k <= NEW_AIRS ? airs[k - 1].keys : L""; }
int new_air_frames(int k, int more) { return k >= 1 && k <= NEW_AIRS ? airs[k - 1].frames + airs[k - 1].more * more : 1; }

const char *new_grab_name(int k)
{
    return k >= 0 && k < NEW_GRABS ? grabs[k].name : k >= NEW_PRESS && k < NEW_TRICKS ? snow[k - NEW_PRESS].name : "";
}
int new_grab_points(int k)
{
    return k >= 0 && k < NEW_GRABS ? grabs[k].points : k >= NEW_PRESS && k < NEW_TRICKS ? snow[k - NEW_PRESS].points : 0;
}
const wchar_t *new_grab_keys(int k)
{
    return k >= 0 && k < NEW_GRABS ? grabs[k].keys : k >= NEW_PRESS && k < NEW_TRICKS ? snow[k - NEW_PRESS].keys : L"";
}
int new_grab_base(int k, int fakie)
{
    if (k >= NEW_PRESS)
        return fakie ? RIDE + NEW_GRAB_FAKIE : RIDE; /* riding straight: the first frame of leaning */
    return fakie ? grabs[k].fakie.base + NEW_GRAB_FAKIE : grabs[k].normal.base;
}

static uint32_t get4(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static void put4(uint8_t *p, uint32_t v)
{
    for (int i = 0; i < 4; i++)
        p[i] = (uint8_t)(v >> i * 8);
}

static const uint8_t *frame_at(const uint8_t *m, int moved, int i)
{
    uint32_t at = get4(m + 8 + 4 * i);
    return moved ? (const uint8_t *)(uintptr_t)at : m + at;
}

/* The turn of each joint after the frames up to `last`, as Anim_DoKey adds them up */
static void turns_at(const uint8_t *m, int moved, int last, int turn[JOINTS][3], int *human)
{
    memset(turn, 0, sizeof(int) * JOINTS * 3);
    for (int i = 0; i <= last; i++) {
        const uint8_t *q = frame_at(m, moved, i);
        int keys = q[2] | q[3] << 8;
        for (q += 8; keys-- > 0; q += (get4(q) >> 24) * 4) {
            uint32_t w = get4(q);
            int id = w & 0xFFFF, kind = w >> 16 & 15, flags = w >> 20 & 15;
            if (id >= 19 && id < JOINTS)
                *human = 1;
            if (kind != MOVE_KIND || !(flags & TURN) || id >= JOINTS)
                continue;
            for (int k = 0; k < 3; k++)
                turn[id][k] = (flags & MORE ? turn[id][k] : 0) + (int32_t)get4(q + 4 + 4 * k) / 360;
        }
    }
}

/* A press: the first frame of riding, then frames that tip the board round the end on the snow. The board's joint
 * turns round its own place, high above the board, so it is moved as well: so that that end stays where it was.
 * The arms go out, frame by frame, to the turns of snow_arms */
static uint8_t *press_make(const uint8_t *base, int moved, int k, int fakie, void *(*alloc)(size_t))
{
    const uint8_t *q = frame_at(base, moved, 0);
    int words = q[0] | q[1] << 8, human = 0, turn[JOINTS][3];
    turns_at(base, moved, 0, turn, &human);
    enum { WORDS = 2 + 7 + 4 + 4 * ARMS };
    size_t size = 8 + 4 * PRESS_FRAMES + words * 4u + (PRESS_FRAMES - 1) * WORDS * 4u;
    uint8_t *out = alloc(size), *p = out + 8 + 4 * PRESS_FRAMES;
    if (!out)
        return NULL;
    memcpy(out, base, 4);
    out[1] = 2;
    put4(out + 4, PRESS_FRAMES);
    put4(out + 8, (uint32_t)(p - out));
    memcpy(p, q, words * 4u);
    put4(p + 4, 0);
    p += words * 4;
    /* in fakie he rides the other way: his front is the board's back */
    int tip = human ? snow[k - NEW_PRESS].tip : 0, body = human ? snow[k - NEW_PRESS].body : 0;
    int front = snow[k - NEW_PRESS].front != fakie, z = front ? -PRESS_Z : PRESS_Z;
    if (fakie) {
        tip = -tip;
        body = -body;
    }
    double was_y, was_z;
    for (int i = 1; i < PRESS_FRAMES; i++) {
        int a0 = tip * (i - 1) / (PRESS_FRAMES - 1), a1 = tip * i / (PRESS_FRAMES - 1);
        int b0 = body * (i - 1) / (PRESS_FRAMES - 1), b1 = body * i / (PRESS_FRAMES - 1);
        /* where the end would go when turned a1 round x, against where it is (turned a0): move back by that much */
        double c = cos(a1 * PI2 / 4096), s = sin(a1 * PI2 / 4096);
        double y = c * PRESS_Y - s * z, zz = s * PRESS_Y + c * z;
        double c0 = cos(a0 * PI2 / 4096), s0 = sin(a0 * PI2 / 4096);
        was_y = c0 * PRESS_Y - s0 * z;
        was_z = s0 * PRESS_Y + c0 * z;
        put4(out + 8 + 4 * i, (uint32_t)(p - out));
        put4(p, WORDS | (2u + ARMS) << 16);
        put4(p + 4, (uint32_t)i);
        put4(p + 8, BOARD_JOINT | MOVE_KIND << 16 | (MORE | TURN | PLACE) << 20 | 7u << 24);
        put4(p + 12, (uint32_t)((a1 - a0) * 360));
        put4(p + 16, 0);
        put4(p + 20, 0);
        put4(p + 24, 0);
        put4(p + 28, (uint32_t)(int32_t)lround((was_y - y) * BOARD_SIZE / 4096));
        put4(p + 32, (uint32_t)(int32_t)lround((was_z - zz) * BOARD_SIZE / 4096));
        put4(p + 36, FEET_JOINT | MOVE_KIND << 16 | (MORE | TURN) << 20 | 4u << 24);
        put4(p + 40, (uint32_t)((b1 - b0) * 360));
        put4(p + 44, 0);
        put4(p + 48, 0);
        for (int a = 0; a < ARMS; a++) {
            const Turn *arm = &snow_arms[k - NEW_PRESS][fakie][a];
            uint8_t *q4 = p + 52 + a * 16;
            put4(q4, arm->joint | MOVE_KIND << 16 | (MORE | TURN) << 20 | 4u << 24);
            for (int x = 0; x < 3; x++) {
                int add = human ? arm->turn[x] - turn[arm->joint][x] : 0;
                put4(q4 + 4 + 4 * x, (uint32_t)((add * i / (PRESS_FRAMES - 1) - add * (i - 1) / (PRESS_FRAMES - 1)) * 360));
            }
        }
        p += WORDS * 4;
    }
    return out;
}

uint8_t *new_grab_make(const uint8_t *base, int moved, int n, void *(*alloc)(size_t))
{
    int fakie = n >= NEW_GRAB_MOVE + NEW_GRAB_FAKIE, k = n - NEW_GRAB_MOVE - (fakie ? NEW_GRAB_FAKIE : 0);
    if (k >= NEW_PRESS && k < NEW_MOVES)
        return press_make(base, moved, k, fakie, alloc);
    int frames = (int)get4(base + 4), human = 0, turn[JOINTS][3], add[JOINTS][3] = {{0}}, any[JOINTS] = {0}, used = 0, moves = 0;
    if (k < 0 || k >= NEW_GRABS || frames < 1 || frames > MOST_FRAMES)
        return NULL;
    const Design *d = fakie ? &grabs[k].fakie : &grabs[k].normal;
    turns_at(base, moved, frames - 1, turn, &human);
    for (int i = 0; human && i < 16 && d->turns[i].joint; i++) {
        int j = d->turns[i].joint;
        for (int a = 0; a < 3; a++)
            add[j][a] = d->turns[i].turn[a] - turn[j][a];
        any[j] = 1;
        used++;
    }
    moves = human && (d->move[0] || d->move[1] || d->move[2]);
    /* each frame after the first: its own keys, then ours */
    size_t size = 8 + 4 * (size_t)frames;
    for (int i = 0; i < frames; i++) {
        const uint8_t *q = frame_at(base, moved, i);
        size += (q[0] | q[1] << 8) * 4u + (i ? used * 16u + moves * 16u : 0);
    }
    uint8_t *out = alloc(size), *p = out + 8 + 4 * frames;
    if (!out)
        return NULL;
    memcpy(out, base, 8);
    out[1] = 2; /* the places are from the start, not yet in the memory (Anim_Relocate) */
    for (int i = 0; i < frames; i++) {
        const uint8_t *q = frame_at(base, moved, i);
        int words = q[0] | q[1] << 8, keys = q[2] | q[3] << 8;
        put4(out + 8 + 4 * i, (uint32_t)(p - out));
        memcpy(p, q, words * 4u);
        if (i && (used || moves)) {
            uint8_t *w = p + words * 4;
            for (int j = 0; j < JOINTS; j++) {
                if (!any[j])
                    continue;
                put4(w, (uint32_t)j | MOVE_KIND << 16 | (TURN | MORE) << 20 | 4u << 24);
                for (int a = 0; a < 3; a++) { /* spread evenly over the frames */
                    int step = add[j][a] * i / (frames - 1) - add[j][a] * (i - 1) / (frames - 1);
                    put4(w + 4 + 4 * a, (uint32_t)(step * 360));
                }
                w += 16;
            }
            if (moves) { /* the board's place, spread evenly too */
                put4(w, 8u | MOVE_KIND << 16 | (PLACE | MORE) << 20 | 4u << 24);
                for (int a = 0; a < 3; a++)
                    put4(w + 4 + 4 * a, (uint32_t)(d->move[a] * i / (frames - 1) - d->move[a] * (i - 1) / (frames - 1)));
                w += 16;
            }
            int all = used + moves;
            p[0] = (uint8_t)(words + all * 4);
            p[1] = (uint8_t)((words + all * 4) >> 8);
            keys += all;
            p[2] = (uint8_t)keys;
            p[3] = (uint8_t)(keys >> 8);
            p = w;
        } else
            p += words * 4;
    }
    return out;
}

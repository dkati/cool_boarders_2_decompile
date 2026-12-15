/* Grabs that the PS1 game does not have: see new_grabs.h.
 *
 * A movement (Sony's TOD) is a list of frames, one each 1/30 s. The first frame puts every joint in its place and
 * turn; each one after it turns joints a little further (src/ovl/shared/Anim_DoKey.c). A grab plays its frames
 * forwards to take hold, and backwards to let go. The new grabs are the game's grabs with keys of their own added to
 * the frames: so that at the last frame some joints are turned as the design below wants. The turns of the design
 * are those of the joints at that last frame; 4096 = once round. They were found with the hands put on the board
 * and the rest of the body in the way that the trick is known for. */
#include "new_grabs.h"
#include <string.h>

enum { TURN = 2, MORE = 1, MOVE_KIND = 1, MOST_FRAMES = 64, JOINTS = 32 };

typedef struct {
    uint8_t joint;
    int16_t turn[3];
} Turn;

typedef struct {
    int base;     /* the game's movement */
    Turn turns[16];
} Design;

static const struct {
    const char *name;
    int points;
    const wchar_t *keys;
    Design normal, fakie;
} grabs[NEW_GRABS] = {
#include "new_grabs_poses.h"
};

const char *new_grab_name(int k) { return k >= 0 && k < NEW_GRABS ? grabs[k].name : ""; }
int new_grab_points(int k) { return k >= 0 && k < NEW_GRABS ? grabs[k].points : 0; }
const wchar_t *new_grab_keys(int k) { return k >= 0 && k < NEW_GRABS ? grabs[k].keys : L""; }
int new_grab_base(int k, int fakie) { return fakie ? grabs[k].fakie.base + NEW_GRAB_FAKIE : grabs[k].normal.base; }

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

uint8_t *new_grab_make(const uint8_t *base, int moved, int n, void *(*alloc)(size_t))
{
    int fakie = n >= NEW_GRAB_MOVE + NEW_GRAB_FAKIE, k = n - NEW_GRAB_MOVE - (fakie ? NEW_GRAB_FAKIE : 0);
    int frames = (int)get4(base + 4), human = 0, turn[JOINTS][3], add[JOINTS][3] = {{0}}, any[JOINTS] = {0}, used = 0;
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
    /* each frame after the first: its own keys, then ours */
    size_t size = 8 + 4 * (size_t)frames;
    for (int i = 0; i < frames; i++) {
        const uint8_t *q = frame_at(base, moved, i);
        size += (q[0] | q[1] << 8) * 4u + (i ? used * 16u : 0);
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
        if (i && used) {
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
            p[0] = (uint8_t)(words + used * 4);
            p[1] = (uint8_t)((words + used * 4) >> 8);
            keys += used;
            p[2] = (uint8_t)keys;
            p[3] = (uint8_t)(keys >> 8);
            p = w;
        } else
            p += words * 4;
    }
    return out;
}

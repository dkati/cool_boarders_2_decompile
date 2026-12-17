/* Smooth moves: when a rider's movement changes at once (riding on, then Square to carve, a landing, a fall), the game
 * puts the body in the new pose in one frame. Here each part of the body goes from where it was shown to the new pose
 * over a fifth of a second, only for drawing: src/ovl/shared/Rider_Draw.c and Rider_Draw2.c give us each part's matrix
 * (its turn, size and place against the part it hangs on) before they draw, and we put the game's own back after.
 * What the game works with stays as it is, so riding, records and save states do not change. A change is a new
 * movement (Figure.pose), or a part that turns further in one frame than a movement does, or a part that turns much
 * further in one frame than in the one before (a jump inside a movement, as when getting up after a fall). */
#include "runtime.h"
#include <math.h>
#include <string.h>

extern int opt_smooth_moves, opt_half_turn; /* settings.c */
extern s32 port_redraw;                       /* between.c: the picture between two moments of the game */
unsigned port_frames(void); /* platform.c: 60 a second, in the game's time */

typedef struct { /* the PS1 library's MATRIX: 4096 = 1 */
    s16 m[3][3];
    s32 t[3];
} MATRIX;

enum { RIDERS_KEPT = 4, PARTS = 48, BLEND = 12 /* frames of 1/60 s */ };
#define JUMP 0.866 /* the cos of half the turn of a part in one frame that counts as a change: 60 degrees */
#define SUDDEN 25.0 /* degrees: a turn this large in one frame, more than three times that of the frame before, is a change */

typedef struct {
    double q[4], s[3], t[3]; /* turn, size of each column, place */
} Pose;
typedef struct {
    const void *who;
    int parts, pose, blending;
    unsigned frame, start;
    int had[PARTS];
    double turned[PARTS]; /* degrees, in the game's last frame */
    Pose game[PARTS], shown[PARTS], from[PARTS];
} Kept;
static Kept kept[RIDERS_KEPT];
static MATRIX saved[PARTS], *saved_at[PARTS];
static int saved_n;

static void to_pose(const MATRIX *m, Pose *p)
{
    double r[3][3];
    for (int j = 0; j < 3; j++) {
        double l = sqrt((double)m->m[0][j] * m->m[0][j] + (double)m->m[1][j] * m->m[1][j] + (double)m->m[2][j] * m->m[2][j]);
        p->s[j] = l;
        for (int i = 0; i < 3; i++)
            r[i][j] = l > 0 ? m->m[i][j] / l : i == j;
    }
    for (int i = 0; i < 3; i++)
        p->t[i] = m->t[i];
    double tr = r[0][0] + r[1][1] + r[2][2], *q = p->q;
    if (tr > 0) {
        double s = sqrt(tr + 1) * 2;
        q[0] = s / 4, q[1] = (r[2][1] - r[1][2]) / s, q[2] = (r[0][2] - r[2][0]) / s, q[3] = (r[1][0] - r[0][1]) / s;
    } else if (r[0][0] > r[1][1] && r[0][0] > r[2][2]) {
        double s = sqrt(1 + r[0][0] - r[1][1] - r[2][2]) * 2;
        q[0] = (r[2][1] - r[1][2]) / s, q[1] = s / 4, q[2] = (r[0][1] + r[1][0]) / s, q[3] = (r[0][2] + r[2][0]) / s;
    } else if (r[1][1] > r[2][2]) {
        double s = sqrt(1 + r[1][1] - r[0][0] - r[2][2]) * 2;
        q[0] = (r[0][2] - r[2][0]) / s, q[1] = (r[0][1] + r[1][0]) / s, q[2] = s / 4, q[3] = (r[1][2] + r[2][1]) / s;
    } else {
        double s = sqrt(1 + r[2][2] - r[0][0] - r[1][1]) * 2;
        q[0] = (r[1][0] - r[0][1]) / s, q[1] = (r[0][2] + r[2][0]) / s, q[2] = (r[1][2] + r[2][1]) / s, q[3] = s / 4;
    }
}

static void to_matrix(const Pose *p, MATRIX *m)
{
    double w = p->q[0], x = p->q[1], y = p->q[2], z = p->q[3];
    double r[3][3] = {{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)},
                      {2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)},
                      {2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            double v = r[i][j] * p->s[j];
            m->m[i][j] = (s16)lround(v < -32768 ? -32768 : v > 32767 ? 32767 : v);
        }
        m->t[i] = (s32)lround(p->t[i]);
    }
}

static double dot(const double *a, const double *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]; }

static void mix(const Pose *a, const Pose *b, double k, Pose *out)
{
    double d = dot(a->q, b->q), sign = d < 0 ? -1 : 1, wa, wb;
    d *= sign;
    if (d > 0.9995) {
        wa = 1 - k, wb = k;
    } else {
        double th = acos(d), s = sin(th);
        wa = sin((1 - k) * th) / s, wb = sin(k * th) / s;
    }
    double l = 0;
    for (int i = 0; i < 4; i++)
        out->q[i] = wa * a->q[i] + wb * sign * b->q[i], l += out->q[i] * out->q[i];
    l = sqrt(l);
    for (int i = 0; i < 4; i++)
        out->q[i] /= l > 0 ? l : 1;
    for (int i = 0; i < 3; i++) {
        out->s[i] = a->s[i] + (b->s[i] - a->s[i]) * k;
        out->t[i] = a->t[i] + (b->t[i] - a->t[i]) * k;
    }
}

static Kept *find(const void *who, int n)
{
    Kept *k = NULL;
    for (int i = 0; i < RIDERS_KEPT && !k; i++)
        if (kept[i].who == who)
            k = &kept[i];
    if (!k) { /* a new one, in the place seen longest ago */
        k = &kept[0];
        for (int i = 1; i < RIDERS_KEPT; i++)
            if (!kept[i].who || (k->who && port_frames() - kept[i].frame > port_frames() - k->frame))
                k = &kept[i];
        k->who = NULL;
    }
    if (k->who != who || k->parts != n) {
        memset(k, 0, sizeof *k);
        k->who = who;
        k->parts = n;
        k->pose = -1;
        k->frame = port_frames() - 1000;
    }
    return k;
}

/* For src/ovl/shared/Race_DrawFrame.c: out = a mixed with b, k of 4096 of the way to b */
void port_mix_matrix(void *out, const void *a, const void *b, s32 k)
{
    Pose pa, pb, p;
    to_pose(a, &pa);
    to_pose(b, &pb);
    if (fabs(dot(pa.q, pb.q)) < 0.7) { /* turned round more than a quarter at once (the board turned round): no way between */
        *(MATRIX *)out = *(const MATRIX *)b;
        return;
    }
    mix(&pa, &pb, k / 4096.0, &p);
    to_matrix(&p, out);
}

/* The half turn: R1 or L1 turns the board round. The game plays a movement in which the body twists round, and when it
   is over turns the rider round by half at once: it looks like a whole turn. Here, only for drawing, the rider keeps the
   pose he rode in and turns half round smoothly in the frames of that movement; then the game turns him round */
static struct {
    const void *who;
    int n, had[PARTS];
    MATRIX m[PARTS];
    int rail; /* the turn began on a rail: the game turns him round at its start, so it is the game's own */
    int last; /* the turning of the frame before: 1 or 2 a half turn, 3 or 4 one taken back by the other button */
} ride[RIDERS_KEPT];
static int ride_next;

/* Before port_moves_draw: turning 1 = L1, 2 = R1, 3 and 4 = the other button took that back (the movement goes back to
   its start, and he is not turned round), 0 = not, -1 = on a rail; pose is the movement, step of steps how far it is;
   root the rider's matrix, which is put back after the drawing */
void port_half_turn(const void *who, s32 turning, s32 pose, s32 step, s32 steps, s32 n, MATRIX **part, MATRIX *root)
{
    int k = 0, turn_pose = (pose == 0x14 || pose == 0x15 || pose == 0x3E || pose == 0x3F) && steps > 0;
    if (!opt_half_turn || n <= 0 || n > PARTS)
        return;
    while (k < RIDERS_KEPT && ride[k].who != who)
        k++;
    if (k == RIDERS_KEPT) {
        k = ride_next;
        ride_next = (ride_next + 1) % RIDERS_KEPT;
        ride[k].who = who;
        ride[k].n = 0;
        ride[k].rail = ride[k].last = 0;
    }
    if (turning < 0) {
        if (!port_redraw)
            ride[k].rail = 1, ride[k].last = 0;
        return;
    }
    if (!turn_pose || turning > 4 || (turning == 0 && ride[k].last == 0)) { /* the pose he rides in, for when he turns */
        if (!port_redraw && turning == 0 && !turn_pose) {
            for (int i = 0; i < n; i++)
                if ((ride[k].had[i] = part[i] != NULL) != 0)
                    ride[k].m[i] = *part[i];
            ride[k].n = n;
            ride[k].rail = ride[k].last = 0;
        }
        return;
    }
    if (ride[k].rail || ride[k].n != n)
        return;
    int way = turning ? turning : ride[k].last;
    if (!port_redraw && turning)
        ride[k].last = turning;
    for (int i = 0; i < n; i++)
        if (part[i] && ride[k].had[i]) {
            saved[saved_n] = *part[i];
            saved_at[saved_n++] = part[i];
            *part[i] = ride[k].m[i];
        }
    double t = (step - (port_redraw ? 0.5 : 0)) / steps;
    t = t > 1 ? 1 : t < 0 ? 0 : t;
    if (turning == 0) /* the game ended the turn: a half turn's matrix turns round the next frame, one taken back not */
        t = way <= 2 ? 1 : 0;
    t = t * t * (3 - 2 * t);
    double a = t * M_PI * (way == 1 || way == 3 ? 1 : -1), c = cos(a), s = sin(a);
    for (int i = 0; i < 3; i++) { /* root = root x the turn round its up */
        double x = root->m[i][0], z = root->m[i][2];
        root->m[i][0] = (s16)lround(x * c - z * s);
        root->m[i][2] = (s16)lround(x * s + z * c);
    }
    ((s32 *)root)[-1] = 0; /* its Coord2's flag */
}

/* The turn on a rail: R1 or L1 on a rail turns the board between along it and across it, or off it. The game points the
   rider the new way at once, plays the twisting movement, and at its end points him once more: he jumps, the board
   swings out and back, he jumps again. Here, only for drawing, the rider keeps the pose he slid in while the game turns
   him, and whenever the way he faces jumps near a rail he turns there smoothly, round the way the button turns him.
   After port_half_turn, which it leaves the snow to */
enum { RAIL_TURN = 10 /* frames of 1/60 s for a jump of the way he faces (more than 0x280 in a frame) */, RAIL_NEAR = 30 /* frames after a rail */ };
static struct {
    const void *who;
    int n, had[PARTS], held, valid, blending, way;
    unsigned at, start, rail_at;
    double shown, from, game; /* the way he was drawn facing, and the game's, in its units: 4096 a whole turn */
    MATRIX m[PARTS];
} rail_ride[RIDERS_KEPT];
static int rail_next;

static double yaw_of(const MATRIX *m) { return atan2(m->m[0][2], m->m[2][2]) * 2048 / M_PI; }

static double wrapped(double a) /* to -2048..2048 */
{
    a = fmod(a, 4096);
    return a > 2048 ? a - 4096 : a <= -2048 ? a + 4096 : a;
}

/* rail and turning are the rider's (3 = on a rail, 1 and 2 = turning off it); n parts, root as for port_half_turn */
void port_rail_turn(const void *who, s32 rail, s32 turning, s32 n, MATRIX **part, MATRIX *root)
{
    int k = 0;
    if (!opt_half_turn || n <= 0 || n > PARTS)
        return;
    while (k < RIDERS_KEPT && rail_ride[k].who != who)
        k++;
    if (k == RIDERS_KEPT) {
        k = rail_next;
        rail_next = (rail_next + 1) % RIDERS_KEPT;
        memset(&rail_ride[k], 0, sizeof rail_ride[k]);
        rail_ride[k].who = who;
    }
    unsigned now = port_frames() - (port_redraw ? 1 : 0); /* the picture between is shown a refresh before this one */
    double game = yaw_of(root);
    int near = rail != 0 || (rail_ride[k].valid && now - rail_ride[k].rail_at < RAIL_NEAR);
    if (!port_redraw) {
        if (rail_ride[k].valid && now - rail_ride[k].at > 6) /* not drawn for a while: start afresh */
            rail_ride[k].valid = rail_ride[k].blending = 0;
        if (rail == 3 && turning == 0) { /* sliding: the pose to keep while the game turns him */
            for (int i = 0; i < n; i++)
                if ((rail_ride[k].had[i] = part[i] != NULL) != 0)
                    rail_ride[k].m[i] = *part[i];
            rail_ride[k].n = n;
            rail_ride[k].held = 1;
        } else if (rail == 0) {
            rail_ride[k].held = 0;
        }
        if (turning != 0)
            rail_ride[k].way = turning;
        if (rail != 0)
            rail_ride[k].rail_at = now;
        if (rail_ride[k].valid && near && fabs(wrapped(game - rail_ride[k].game)) > 0x280) { /* the game's jumped */
            rail_ride[k].from = rail_ride[k].shown; /* from where he was drawn, also in the middle of a turn */
            rail_ride[k].start = rail_ride[k].at;
            rail_ride[k].blending = 1;
        }
    }
    double drawn = game;
    if (rail_ride[k].blending) {
        double t = (double)(int)(now - rail_ride[k].start) / RAIL_TURN, d = wrapped(game - rail_ride[k].from);
        int way = rail_ride[k].way, sign = way == 1 || way == 3 ? 1 : -1;
        if (fabs(d) > 0x600 && (d > 0) != (sign > 0)) /* turned round: the way the button turns him */
            d += sign * 4096;
        if (t >= 1) {
            if (!port_redraw)
                rail_ride[k].blending = 0;
            t = 1;
        }
        t = t < 0 ? 0 : t;
        t = t * t * (3 - 2 * t);
        drawn = rail_ride[k].from + d * t;
    }
    if (!port_redraw) {
        rail_ride[k].shown = wrapped(drawn);
        rail_ride[k].game = game;
        rail_ride[k].at = now;
        rail_ride[k].valid = 1;
    }
    if (!near && !rail_ride[k].blending)
        return;
    if ((rail == 1 || rail == 2) && rail_ride[k].held && rail_ride[k].n == n) { /* not the twisting movement */
        for (int i = 0; i < n; i++)
            if (part[i] && rail_ride[k].had[i]) {
                saved[saved_n] = *part[i];
                saved_at[saved_n++] = part[i];
                *part[i] = rail_ride[k].m[i];
            }
    }
    double a = wrapped(drawn - game) * M_PI / 2048, c = cos(a), s = sin(a);
    if (fabs(a) < 1e-6)
        return;
    for (int j = 0; j < 3; j++) { /* root = the turn round the world's up x root, as the game's RotMatrixY */
        double x = root->m[0][j], z = root->m[2][j];
        root->m[0][j] = (s16)lround(x * c + z * s);
        root->m[2][j] = (s16)lround(-x * s + z * c);
    }
    ((s32 *)root)[-1] = 0; /* its Coord2's flag */
}

/* Before a rider is drawn: who is the rider, pose its movement, part[i] the matrix of each of its n parts (NULL: none).
   The matrices are the drawn ones until port_moves_done */
void port_moves_draw(const void *who, s32 pose, s32 n, MATRIX **part)
{
    if (!opt_smooth_moves || n <= 0 || n > PARTS)
        return;
    Kept *k = find(who, n);
    unsigned frame = port_frames();
    if (frame != k->frame) { /* the game moved on: drawn twice in one frame (two players) it is the same */
        int fresh = frame - k->frame > BLEND, change = !fresh && pose != k->pose;
        for (int i = 0; i < n; i++) {
            if (!part[i]) {
                k->had[i] = 0;
                continue;
            }
            Pose p;
            to_pose(part[i], &p);
            double d = k->had[i] && !fresh ? fabs(dot(p.q, k->game[i].q)) : 1;
            double turned = 2 * acos(d > 1 ? 1 : d) * 180 / M_PI;
            if (d < JUMP || (turned > SUDDEN && turned > 3 * k->turned[i]))
                change = 1;
            k->turned[i] = turned;
            if (!k->had[i] || fresh)
                k->shown[i] = p;
            k->game[i] = p;
            k->had[i] = 1;
        }
        if (change) { /* from what was shown, also in the middle of a blend */
            memcpy(k->from, k->shown, sizeof k->from);
            k->start = frame;
            k->blending = 1;
        }
        double t = k->blending ? (double)(frame - k->start) / BLEND : 1;
        if (t >= 1)
            k->blending = 0, t = 1;
        t = t * t * (3 - 2 * t); /* slow out of the old pose and into the new */
        for (int i = 0; i < n; i++)
            if (k->had[i]) {
                if (k->blending)
                    mix(&k->from[i], &k->game[i], t, &k->shown[i]);
                else
                    k->shown[i] = k->game[i];
            }
        k->pose = pose;
        k->frame = frame;
    }
    if (!k->blending)
        return;
    for (int i = 0; i < n; i++)
        if (part[i] && k->had[i]) {
            saved[saved_n] = *part[i];
            saved_at[saved_n++] = part[i];
            to_matrix(&k->shown[i], part[i]);
        }
}

/* After it is drawn: the game's own matrices back */
void port_moves_done(void)
{
    while (saved_n > 0) {
        saved_n--;
        *saved_at[saved_n] = saved[saved_n];
        ((s32 *)saved_at[saved_n])[-1] = 0; /* its Coord2's flag: what was worked out from it, again */
    }
}

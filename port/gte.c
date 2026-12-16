/* GTE (geometry transformation engine): the PS1's 3D maths coprocessor (COP2).
 *
 * It holds a rotation matrix, a translation, light matrices and colours, and
 * runs fixed-point commands: transform and project points (RTPS/RTPT), backface
 * test (NCLIP), average depth for the ordering table (AVSZ3/4), lighting (NCS,
 * NCCS, NCDS, ...), colour interpolation (DPCS, INTPL, ...) and general
 * matrix-vector maths (MVMVA, SQR, OP, GPF, GPL). Results saturate like the
 * real chip and set the FLAG register; the perspective division uses the same
 * reciprocal table as the hardware, so projected positions match exactly.
 *
 * Register numbers follow the hardware (data 0-31 = cop2r0-31, control 0-31 =
 * cop2r32-63). */
#include "runtime.h"
#include <stdio.h>
#include <stdlib.h>

static u32 d[32]; /* data registers */
static u32 k[32]; /* control registers */

/* ---- register helpers ------------------------------------------------------ */
#define LO16(x) ((s32)(s16)((x) & 0xFFFF))
#define HI16(x) ((s32)(s16)((x) >> 16))

/* vectors V0..V2 */
static s32 VX(int n) { return LO16(d[n * 2]); }
static s32 VY(int n) { return HI16(d[n * 2]); }
static s32 VZ(int n) { return LO16(d[n * 2 + 1]); }

#define IR0 LO16(d[8])
#define IR1 LO16(d[9])
#define IR2 LO16(d[10])
#define IR3 LO16(d[11])
#define SX(n) LO16(d[12 + (n)])
#define SY(n) HI16(d[12 + (n)])
#define SZ(n) ((s32)(d[16 + (n)] & 0xFFFF))
#define RGBC_R (d[6] & 0xFF)
#define RGBC_G ((d[6] >> 8) & 0xFF)
#define RGBC_B ((d[6] >> 16) & 0xFF)

/* matrices: 0 rotation (ctrl 0-4), 1 light (8-12), 2 light colour (16-20) */
static s32 M(int m, int row, int col)
{
    int i = row * 3 + col; /* 0..8, packed two per word */
    u32 w = k[m * 8 + i / 2];
    return (i & 1) ? HI16(w) : LO16(w);
}

#define TRX ((s32)k[5])
#define TRY ((s32)k[6])
#define TRZ ((s32)k[7])
#define RBK ((s32)k[13])
#define GBK ((s32)k[14])
#define BBK ((s32)k[15])
#define RFC ((s32)k[21])
#define GFC ((s32)k[22])
#define BFC ((s32)k[23])
#define OFX ((s32)k[24])
#define OFY ((s32)k[25])
#define H ((u32)(k[26] & 0xFFFF))
#define DQA LO16(k[27])
#define DQB ((s32)k[28])
#define ZSF3 LO16(k[29])
#define ZSF4 LO16(k[30])
#define FLAG k[31]

static int sf; /* shift: 12 or 0 */
static int lm; /* saturate IR to 0 instead of -0x8000 */

static void set_ir(int n, s32 v) { d[8 + n] = (u32)(v & 0xFFFF) | (v < 0 ? 0xFFFF0000u : 0); }
static void set_mac(int n, s32 v) { d[24 + n] = (u32)v; }
static s32 MAC(int n) { return (s32)d[24 + n]; }

/* ---- saturation and flags -------------------------------------------------- */
/* MAC1-3: check the 44-bit range, then shift */
static s64 mac_check(int n, s64 v)
{
    if (v > 0x7FFFFFFFFFFll)
        FLAG |= 1u << (31 - n); /* bits 30, 29, 28 */
    else if (v < -0x80000000000ll)
        FLAG |= 1u << (28 - n); /* bits 27, 26, 25 */
    /* keep 44 bits, sign-extended, like the hardware accumulator */
    return (v << 20) >> 20;
}

static s32 mac_set(int n, s64 v)
{
    v = mac_check(n, v);
    s32 r = (s32)(v >> sf);
    set_mac(n, r);
    return r;
}

static s32 ir_sat(int n, s32 v, int lmode)
{
    s32 lo = lmode ? 0 : -0x8000;
    if (v < lo) {
        FLAG |= 1u << (25 - n); /* bits 24, 23, 22 */
        return lo;
    }
    if (v > 0x7FFF) {
        FLAG |= 1u << (25 - n);
        return 0x7FFF;
    }
    return v;
}

static void mac_to_ir(int lmode)
{
    for (int n = 1; n <= 3; n++)
        set_ir(n, ir_sat(n, MAC(n), lmode));
}

static s64 mac0_check(s64 v)
{
    if (v > 0x7FFFFFFFll)
        FLAG |= 1u << 16;
    else if (v < -0x80000000ll)
        FLAG |= 1u << 15;
    return v;
}

static s32 sat_sxy(s32 v, int bit)
{
    if (v < -0x400) {
        FLAG |= 1u << bit;
        return -0x400;
    }
    if (v > 0x3FF) {
        FLAG |= 1u << bit;
        return 0x3FF;
    }
    return v;
}

static u32 sat_z(s64 v)
{
    if (v < 0) {
        FLAG |= 1u << 18;
        return 0;
    }
    if (v > 0xFFFF) {
        FLAG |= 1u << 18;
        return 0xFFFF;
    }
    return (u32)v;
}

static u32 sat_col(s32 v, int bit)
{
    if (v < 0) {
        FLAG |= 1u << bit;
        return 0;
    }
    if (v > 0xFF) {
        FLAG |= 1u << bit;
        return 0xFF;
    }
    return (u32)v;
}

/* colour FIFO: push [MAC1/16, MAC2/16, MAC3/16, CODE] */
static void push_color(void)
{
    u32 r = sat_col(MAC(1) >> 4, 21), g = sat_col(MAC(2) >> 4, 20), b = sat_col(MAC(3) >> 4, 19);
    d[20] = d[21];
    d[21] = d[22];
    d[22] = r | g << 8 | b << 16 | (d[6] & 0xFF000000u);
}

static void push_z(u32 z)
{
    d[16] = d[17];
    d[17] = d[18];
    d[18] = d[19];
    d[19] = z;
}

static void push_sxy(s32 x, s32 y)
{
    d[12] = d[13];
    d[13] = d[14];
    d[14] = (u32)(x & 0xFFFF) | (u32)y << 16;
}

/* ---- perspective division (the hardware's reciprocal method) ---------------- */
static u8 unr[257];

static void init_unr(void)
{
    for (int i = 0; i < 257; i++) {
        int v = (0x40000 / (i + 0x100) + 1) / 2 - 0x101;
        unr[i] = (u8)(v < 0 ? 0 : v);
    }
}

static u32 gte_divide(u32 h, u32 sz3)
{
    if (h >= sz3 * 2) {
        FLAG |= 1u << 17;
        return 0x1FFFF;
    }
    int z = __builtin_clz(sz3 | 1) - 16; /* sz3 is 16-bit and > h/2 >= 0 */
    if (z < 0)
        z = 0;
    u64 n = (u64)h << z;
    u32 dd = sz3 << z;
    u32 u = unr[(dd - 0x7FC0) >> 7] + 0x101;
    dd = (0x2000080 - dd * u) >> 8;
    dd = (0x0000080 + dd * u) >> 8;
    u64 q = (n * dd + 0x8000) >> 16;
    return q > 0x1FFFF ? 0x1FFFF : (u32)q;
}

/* ---- exact positions on the screen --------------------------------------------
   The GTE rounds a projected point down to a whole dot of the PS1's screen, and so shapes shake as they move. Each
   projection's exact position is kept here, found by its rounded one; the GPU's polygons hold the rounded one (the game
   copies it there), and video.c draws at the exact position. Its distance is kept too, so that textures are laid on in
   perspective and do not bend. Every point in front of the camera is kept, also when the PS1 cuts it off at the edge of
   its numbers: else a big polygon reaching past the screen would jump between the two ways of drawing.
   Different points can round to the same dot (a near and a far one, or many cut off at the same edge), and one point is
   often projected again for each polygon it is a corner of. So each point of a frame has a place of its own, with the
   numbers of its last projections, and a polygon takes for its corners the points that were projected closest
   together: one polygon's corners are projected one after the other. */
enum { EXACT = 1 << 17, EXACT_TRIES = 32, EXACT_CHOICES = 8, EXACT_SEQS = 8 };
typedef struct {
    u32 key;   /* the rounded x, y as in a polygon: 11 bits each */
    u32 frame; /* when it was made; 0 = never */
    float x, y;
    float dist;          /* distance (SZ), more than 0 */
    u32 seqs;            /* how many projections of it there were */
    u32 seq[EXACT_SEQS]; /* the last ones' numbers: the how-manieth projection */
    u32 between;         /* made for the picture between two moments of a race (between.c) */
} Exact;
extern s32 port_redraw; /* between.c: 1 while that picture is made and drawn: its points are not the moment's */
static Exact *exacts;
static u32 exact_frame = 1, exact_seq;

static u32 exact_key(u32 xy) { return (xy & 0x7FF) | (xy >> 16 & 0x7FF) << 16; }

static void keep_exact(u32 xy, double x, double y, double dist)
{
    if (!exacts && !(exacts = calloc(EXACT, sizeof *exacts)))
        return;
    u32 key = exact_key(xy), at = key * 2654435761u >> 15;
    float fx = (float)x, fy = (float)y, fd = (float)dist;
    Exact *free_place = NULL;
    exact_seq++;
    for (int i = 0; i < EXACT_TRIES; i++) {
        Exact *e = &exacts[(at + (u32)i) & (EXACT - 1)];
        if (e->frame == exact_frame && e->key == key && e->x == fx && e->y == fy && e->dist == fd &&
            e->between == (u32)port_redraw) {
            e->seq[e->seqs++ % EXACT_SEQS] = exact_seq; /* the same point again */
            return;
        }
        if (!free_place && e->frame + 1 < exact_frame) /* free, or of the frame before last */
            free_place = e;
    }
    if (free_place) {
        *free_place = (Exact){key, exact_frame, fx, fy, fd, 1, {exact_seq}, (u32)port_redraw};
    }
}

typedef struct {
    u32 seq;
    int corner;
    const Exact *e;
} ExactChoice;

static int by_seq(const void *a, const void *b)
{
    u32 x = ((const ExactChoice *)a)->seq, y = ((const ExactChoice *)b)->seq;
    return x < y ? -1 : x > y;
}

int gte_exact_polygon(int n, const u32 *xy, float *x, float *y, float *dist)
{
    static ExactChoice all[4 * EXACT_CHOICES * EXACT_SEQS];
    int count = 0;
    if (!exacts || n < 1 || n > 4)
        return 0;
    for (int k = 0; k < n; k++) {
        u32 key = exact_key(xy[k]), at = key * 2654435761u >> 15;
        int found = 0;
        for (int i = 0; i < EXACT_TRIES && found < EXACT_CHOICES; i++) {
            const Exact *e = &exacts[(at + (u32)i) & (EXACT - 1)];
            if (e->frame && e->key == key && e->frame + 1 >= exact_frame && e->between == (u32)port_redraw) {
                u32 seqs = e->seqs < EXACT_SEQS ? e->seqs : EXACT_SEQS;
                for (u32 j = 0; j < seqs; j++)
                    all[count++] = (ExactChoice){e->seq[j], k, e};
                found++;
            }
        }
        if (!found)
            return 0;
    }
    /* the shortest run of projection numbers that holds every corner */
    qsort(all, (size_t)count, sizeof *all, by_seq);
    int have[4] = {0}, inside = 0, from = 0, best_from = -1, best_to = 0;
    u32 best = 0xFFFFFFFFu;
    for (int to = 0; to < count; to++) {
        if (have[all[to].corner]++ == 0)
            inside++;
        while (inside == n) {
            if (all[to].seq - all[from].seq < best)
                best = all[to].seq - all[from].seq, best_from = from, best_to = to;
            if (--have[all[from].corner] == 0)
                inside--;
            from++;
        }
    }
    if (best_from < 0)
        return 0;
    for (int i = best_to; i >= best_from; i--) { /* in that run: each corner's last */
        int k = all[i].corner;
        x[k] = all[i].e->x, y[k] = all[i].e->y, dist[k] = all[i].e->dist;
    }
    return 1;
}

void gte_exact_frame(void) { exact_frame++; } /* those of the frame before last are forgotten */

/* ---- commands ---------------------------------------------------------------- */
/* transform vector n by the rotation matrix, project it */
static void rtp(int n, int last)
{
    s64 x = VX(n), y = VY(n), z = VZ(n);
    s32 m1 = mac_set(1, ((s64)TRX << 12) + M(0, 0, 0) * x + M(0, 0, 1) * y + M(0, 0, 2) * z);
    s32 m2 = mac_set(2, ((s64)TRY << 12) + M(0, 1, 0) * x + M(0, 1, 1) * y + M(0, 1, 2) * z);
    s64 raw3 = mac_check(3, ((s64)TRZ << 12) + M(0, 2, 0) * x + M(0, 2, 1) * y + M(0, 2, 2) * z);
    s64 raw1 = ((s64)TRX << 12) + M(0, 0, 0) * x + M(0, 0, 1) * y + M(0, 0, 2) * z;
    s64 raw2 = ((s64)TRY << 12) + M(0, 1, 0) * x + M(0, 1, 1) * y + M(0, 1, 2) * z;
    s32 m3 = (s32)(raw3 >> sf);
    set_mac(3, m3);
    set_ir(1, ir_sat(1, m1, lm));
    set_ir(2, ir_sat(2, m2, lm));
    /* IR3: the flag is tested on the value shifted by 12 regardless of sf (a
       hardware quirk), the stored value saturates normally */
    {
        s32 lo = lm ? 0 : -0x8000;
        s32 t = (s32)(raw3 >> 12);
        if (t < -0x8000 || t > 0x7FFF)
            FLAG |= 1u << 22;
        set_ir(3, m3 < lo ? lo : m3 > 0x7FFF ? 0x7FFF : m3);
    }
    push_z(sat_z(raw3 >> 12));
    u32 q = gte_divide(H, SZ(3));
    s64 sx = mac0_check((s64)q * IR1 + OFX);
    s64 sy = mac0_check((s64)q * IR2 + OFY);
    push_sxy(sat_sxy((s32)(sx >> 16), 14), sat_sxy((s32)(sy >> 16), 13));
    if (raw3 > (s64)16 << 12) { /* in front of the camera */
        /* as the GTE, but without rounding or cutting off: H / depth * the sum + OFX, in dots */
        double per = (double)H * 4096.0 / (double)raw3 * (sf ? 1.0 / 4096.0 : 1.0);
        double ex = per * (double)raw1 + OFX / 65536.0, ey = per * (double)raw2 + OFY / 65536.0;
        keep_exact(d[14], ex, ey, (double)raw3 / 4096.0);
    }
    if (last) {
        s64 dq = mac0_check((s64)q * DQA + DQB);
        set_mac(0, (s32)dq);
        s32 ir0 = (s32)(dq >> 12);
        if (ir0 < 0) {
            FLAG |= 1u << 12;
            ir0 = 0;
        } else if (ir0 > 0x1000) {
            FLAG |= 1u << 12;
            ir0 = 0x1000;
        }
        set_ir(0, ir0);
    } else {
        set_mac(0, (s32)sy);
    }
}

/* MAC = matrix * vector (+ translation), IR = saturated MAC */
static void mat_vec(int m, s32 vx, s32 vy, s32 vz, s64 tx, s64 ty, s64 tz)
{
    mac_set(1, (tx << 12) + (s64)M(m, 0, 0) * vx + (s64)M(m, 0, 1) * vy + (s64)M(m, 0, 2) * vz);
    mac_set(2, (ty << 12) + (s64)M(m, 1, 0) * vx + (s64)M(m, 1, 1) * vy + (s64)M(m, 1, 2) * vz);
    mac_set(3, (tz << 12) + (s64)M(m, 2, 0) * vx + (s64)M(m, 2, 1) * vy + (s64)M(m, 2, 2) * vz);
    mac_to_ir(lm);
}

/* depth cue: move unshifted [m1,m2,m3] towards the far colour by IR0,
   then shift, push the colour and set IR */
static void interpolate(s64 m1, s64 m2, s64 m3)
{
    s32 i1 = ir_sat(1, (s32)(mac_check(1, ((s64)RFC << 12) - m1) >> sf), 0);
    s32 i2 = ir_sat(2, (s32)(mac_check(2, ((s64)GFC << 12) - m2) >> sf), 0);
    s32 i3 = ir_sat(3, (s32)(mac_check(3, ((s64)BFC << 12) - m3) >> sf), 0);
    mac_set(1, (s64)i1 * IR0 + m1);
    mac_set(2, (s64)i2 * IR0 + m2);
    mac_set(3, (s64)i3 * IR0 + m3);
    mac_to_ir(lm);
    push_color();
}

/* light: IR = L * V, then IR = BK + LC * IR */
static void light(int n)
{
    mat_vec(1, VX(n), VY(n), VZ(n), 0, 0, 0);
    mat_vec(2, IR1, IR2, IR3, RBK, GBK, BBK);
}

/* colour: unshifted MAC = RGBC * IR << 4 */
static void color_mul(s64 *m1, s64 *m2, s64 *m3)
{
    *m1 = ((s64)RGBC_R * IR1) << 4;
    *m2 = ((s64)RGBC_G * IR2) << 4;
    *m3 = ((s64)RGBC_B * IR3) << 4;
}

static void ncs(int n)
{
    light(n);
    push_color();
}

static void ncc(int n)
{
    s64 m1, m2, m3;
    if (n >= 0)
        light(n);
    else
        mat_vec(2, IR1, IR2, IR3, RBK, GBK, BBK); /* CC */
    color_mul(&m1, &m2, &m3);
    mac_set(1, m1);
    mac_set(2, m2);
    mac_set(3, m3);
    mac_to_ir(lm);
    push_color();
}

static void ncd(int n)
{
    s64 m1, m2, m3;
    if (n >= 0)
        light(n);
    else
        mat_vec(2, IR1, IR2, IR3, RBK, GBK, BBK); /* CDP */
    color_mul(&m1, &m2, &m3);
    interpolate(m1, m2, m3);
}

static void dpc(u32 rgb)
{
    interpolate((s64)(rgb & 0xFF) << 16, (s64)((rgb >> 8) & 0xFF) << 16,
                (s64)((rgb >> 16) & 0xFF) << 16);
}

void gte_command(CPU *c, u32 op)
{
    (void)c;
    static int ready;
    if (!ready) {
        init_unr();
        ready = 1;
    }
    sf = (op >> 19) & 1 ? 12 : 0;
    lm = (op >> 10) & 1;
    FLAG = 0;
    switch (op & 0x3F) {
    case 0x01: /* RTPS */
        rtp(0, 1);
        break;
    case 0x30: /* RTPT */
        rtp(0, 0);
        rtp(1, 0);
        rtp(2, 1);
        break;
    case 0x06: { /* NCLIP */
        s64 v = (s64)SX(0) * SY(1) + (s64)SX(1) * SY(2) + (s64)SX(2) * SY(0) -
                (s64)SX(0) * SY(2) - (s64)SX(1) * SY(0) - (s64)SX(2) * SY(1);
        set_mac(0, (s32)mac0_check(v));
        break;
    }
    case 0x2D: { /* AVSZ3 */
        s64 v = mac0_check((s64)ZSF3 * (SZ(1) + SZ(2) + SZ(3)));
        set_mac(0, (s32)v);
        d[7] = sat_z(v >> 12);
        break;
    }
    case 0x2E: { /* AVSZ4 */
        s64 v = mac0_check((s64)ZSF4 * (SZ(0) + SZ(1) + SZ(2) + SZ(3)));
        set_mac(0, (s32)v);
        d[7] = sat_z(v >> 12);
        break;
    }
    case 0x12: { /* MVMVA */
        int mx = (op >> 17) & 3, v = (op >> 15) & 3, cv = (op >> 13) & 3;
        s32 vx, vy, vz;
        if (v == 3) {
            vx = IR1;
            vy = IR2;
            vz = IR3;
        } else {
            vx = VX(v);
            vy = VY(v);
            vz = VZ(v);
        }
        s64 tx = 0, ty = 0, tz = 0;
        if (cv == 0) {
            tx = TRX;
            ty = TRY;
            tz = TRZ;
        } else if (cv == 1) {
            tx = RBK;
            ty = GBK;
            tz = BBK;
        } else if (cv == 2) {
            tx = RFC;
            ty = GFC;
            tz = BFC;
        }
        if (mx == 3) { /* garbage matrix on hardware; rarely used */
            static int warned;
            if (!warned++)
                fprintf(stderr, "gte: MVMVA with matrix 3\n");
            mx = 0;
        }
        mat_vec(mx, vx, vy, vz, tx, ty, tz);
        break;
    }
    case 0x0C: /* OP: outer product of the rotation diagonal and IR */
        mac_set(1, (s64)M(0, 1, 1) * IR3 - (s64)M(0, 2, 2) * IR2);
        mac_set(2, (s64)M(0, 2, 2) * IR1 - (s64)M(0, 0, 0) * IR3);
        mac_set(3, (s64)M(0, 0, 0) * IR2 - (s64)M(0, 1, 1) * IR1);
        mac_to_ir(lm);
        break;
    case 0x28: /* SQR */
        mac_set(1, (s64)IR1 * IR1);
        mac_set(2, (s64)IR2 * IR2);
        mac_set(3, (s64)IR3 * IR3);
        mac_to_ir(lm);
        break;
    case 0x1E: /* NCS */
        ncs(0);
        break;
    case 0x20: /* NCT */
        ncs(0);
        ncs(1);
        ncs(2);
        break;
    case 0x1B: /* NCCS */
        ncc(0);
        break;
    case 0x3F: /* NCCT */
        ncc(0);
        ncc(1);
        ncc(2);
        break;
    case 0x1C: /* CC */
        ncc(-1);
        break;
    case 0x13: /* NCDS */
        ncd(0);
        break;
    case 0x16: /* NCDT */
        ncd(0);
        ncd(1);
        ncd(2);
        break;
    case 0x14: /* CDP */
        ncd(-1);
        break;
    case 0x10: /* DPCS */
        dpc(d[6]);
        break;
    case 0x2A: /* DPCT: three times on the oldest FIFO colour */
        dpc(d[20]);
        dpc(d[20]);
        dpc(d[20]);
        break;
    case 0x11: /* INTPL */
        interpolate((s64)IR1 << 12, (s64)IR2 << 12, (s64)IR3 << 12);
        break;
    case 0x29: { /* DCPL */
        s64 m1, m2, m3;
        color_mul(&m1, &m2, &m3);
        interpolate(m1, m2, m3);
        break;
    }
    case 0x3D: /* GPF */
        mac_set(1, (s64)IR1 * IR0);
        mac_set(2, (s64)IR2 * IR0);
        mac_set(3, (s64)IR3 * IR0);
        mac_to_ir(lm);
        push_color();
        break;
    case 0x3E: /* GPL */
        mac_set(1, ((s64)MAC(1) << sf) + (s64)IR1 * IR0);
        mac_set(2, ((s64)MAC(2) << sf) + (s64)IR2 * IR0);
        mac_set(3, ((s64)MAC(3) << sf) + (s64)IR3 * IR0);
        mac_to_ir(lm);
        push_color();
        break;
    default: {
        static int warned;
        if (!warned++)
            fprintf(stderr, "gte: unknown command %07X\n", op);
        break;
    }
    }
    if (FLAG & 0x7F87E000u)
        FLAG |= 0x80000000u;
}

/* ---- register access (mfc2/mtc2/lwc2/swc2, cfc2/ctc2) ---------------------- */
static u32 orgb(void)
{
    s32 c[3] = {IR1 >> 7, IR2 >> 7, IR3 >> 7};
    u32 v = 0;
    for (int i = 0; i < 3; i++) {
        s32 x = c[i] < 0 ? 0 : c[i] > 0x1F ? 0x1F : c[i];
        v |= (u32)x << (5 * i);
    }
    return v;
}

u32 gte_read_data(CPU *c, int reg)
{
    (void)c;
    switch (reg) {
    case 1: case 3: case 5: case 8: case 9: case 10: case 11:
        return (u32)LO16(d[reg]);
    case 7: case 16: case 17: case 18: case 19:
        return d[reg] & 0xFFFF;
    case 15:
        return d[14];
    case 28: case 29:
        return orgb();
    default:
        return d[reg];
    }
}

void gte_write_data(CPU *c, int reg, u32 v)
{
    (void)c;
    switch (reg) {
    case 15: /* SXYP: push */
        d[12] = d[13];
        d[13] = d[14];
        d[14] = v;
        break;
    case 28: /* IRGB: expand to IR1-3 */
        d[28] = v & 0x7FFF;
        set_ir(1, (v & 0x1F) << 7);
        set_ir(2, ((v >> 5) & 0x1F) << 7);
        set_ir(3, ((v >> 10) & 0x1F) << 7);
        break;
    case 29: /* ORGB: read only */
        break;
    case 30: { /* LZCS: count leading sign bits into LZCR */
        d[30] = v;
        u32 x = (v & 0x80000000u) ? ~v : v;
        d[31] = x ? (u32)__builtin_clz(x) : 32;
        break;
    }
    case 31: /* LZCR: read only */
        break;
    default:
        d[reg] = v;
        break;
    }
}

u32 gte_read_ctrl(CPU *c, int reg)
{
    (void)c;
    switch (reg) {
    case 4: case 12: case 20: case 26: case 27: case 29: case 30:
        return (u32)LO16(k[reg]);
    default:
        return k[reg];
    }
}

void gte_write_ctrl(CPU *c, int reg, u32 v)
{
    (void)c;
    if (reg == 31) {
        k[31] = v & 0x7FFFF000u;
        if (k[31] & 0x7F87E000u)
            k[31] |= 0x80000000u;
        return;
    }
    k[reg] = v;
}

/* ---- for the hand-decompiled C (include/gte.h) ------------------------------ */
void _gte_ld(int reg, u32 v) { gte_write_data(NULL, reg, v); }
u32 _gte_st(int reg) { return gte_read_data(NULL, reg); }
s32 _gte_flag(void) { return (s32)gte_read_ctrl(NULL, 31); }
void _gte_ldc(int reg, u32 v) { gte_write_ctrl(NULL, reg, v); }
void _gte_cmd(u32 op) { gte_command(NULL, op); }

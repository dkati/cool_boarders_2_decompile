extern s32 sd_comb_800A4D84[8]; /* last place of each rider */
extern s32 sd_comb_800A4DA4[8];
extern s16 sd_comb_800A4DC4[8]; /* last side the rider was blocked on */
extern s16 sd_comb_800A4DD4[8]; /* whether the rider gives way */
typedef struct {
    s16 v[8];
} S8007EAC8;
extern S8007EAC8 sd_comb_800993C4; /* how often each rider gives way, % */
extern s16 s_comb_8007F280(s32 x0, s32 y0, s32 x1, s32 y1);

#ifdef NON_MATCHING
/* The buttons computer rider `who` presses at (x, z), heading for the
   track cross section `node`: left 0x8000, right 0x2000, up 0x1000, down
   0x4000, brake 0x80, jump 0x40 (near a jumping spot). ang = where it
   looks, speed out of top, side < 0 / > 0 = someone in the way there, air
   = not on the ground. On a mirrored track the lines' x is negative. */
s32 s_comb_8007EAC8(s32 who, s16 node, s32 x, s32 z, s32 a4, s16 ang, s32 speed, s32 top, u16 air, s32 a9,
                    s32 side, s16 mirror) {
    ShTrack *t = &sd_comb_800A4D80[node];
    ShTrack *next;
    s32 sign = mirror != 0 ? -1 : 1;
    s32 keys = 0;
    s32 dx, dz, d, e, dir;
    s16 moved, a, b;

    moved = s_comb_8007F280(sd_comb_800A4D84[who], sd_comb_800A4DA4[who], x, z);
    sd_comb_800A4D84[who] = x;
    sd_comb_800A4DA4[who] = z;
    if (air != 0) {
        return 0;
    }
    if (sd_comb_800A4DC4[who] != side) {
        sd_comb_800A4DC4[who] = side;
        sd_comb_800A4DD4[who] = rand() % 100 < sd_comb_800993C4.v[who];
    } else if (sd_comb_800A4DD4[who] != 0) {
        if (side < 0) {
            return 0x2000;
        }
        if (side > 0) {
            return 0x8000;
        }
    }
    if (t->dx[who] != 0 || t->dz[who] != 0) {
        dx = x - sign * (t->x[who] + t->dx[who]);
        dz = z - (t->z[who] + t->dz[who]);
        d = dx * dx + dz * dz;
        if (d < 12000000) {
            return d < 800000 ? 0 : 0x40;
        }
    }
    if (t->flags[who] & 1) {
        keys = 0x1000;
    } else if (t->flags[who] & 2) {
        keys = 0x4000;
    }
    d = ang - moved;
    if (d < 0) {
        d = -d;
    }
    if (d > 0x300) {
        keys |= 0x80;
    }
    /* turn to this line and the next one */
    a = s_comb_8007F280(x, z, sign * t->x[who], t->z[who]);
    next = &sd_comb_800A4D80[t->next[who]];
    b = s_comb_8007F280(x, z, sign * next->x[who], next->z[who]);
    d = a - ang;
    if (d < 0) {
        d = -d;
    }
    d = (s16)d;
    e = b - ang;
    if (e < 0) {
        e = -e;
    }
    if (d <= 0x600) {
        e = (d + e) / 2;
    }
    e = (s16)e;
    if (b > 0) {
        if (ang > 0) {
            dir = ang < b ? 0x2000 : 0x8000;
        } else {
            dir = e > 0x800 ? 0x8000 : 0x2000;
        }
    } else {
        if (ang < 0) {
            dir = ang < b ? 0x2000 : 0x8000;
        } else {
            dir = e > 0x800 ? 0x2000 : 0x8000;
        }
    }
    if (e > 0x30) {
        if (e > 0xC0) {
            keys &= ~0x4000;
        }
        if (e > 0x300) {
            keys |= 0x80;
        }
        keys |= dir;
    }
    if (t->speed[who] != 100 && top / 100 * t->speed[who] < speed) {
        keys |= 0x80;
    }
    if (!(keys & 0xA000)) {
        keys &= ~0x80; /* braking needs a turn */
    }
    return keys;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007EAC8);
#endif

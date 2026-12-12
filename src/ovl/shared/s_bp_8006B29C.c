/* for: bp hp omt sbc1 sbc2 tm */
#if OVL_RIDER == 1
#define WALK_HITS s_bp_8006F5A8
#else
#define WALK_HITS s_comb_80070E10
#endif
#ifdef OVL_HP
#define WALK_REC s_comb_80071348
#else
#define WALK_REC s_bp_8006FB10
#endif
extern u16 sd_comb_8009FF6E, sd_comb_8009FF72;
extern s32 sd_comb_800A5AE8;
extern s32 s_comb_8006D400();
extern s32 s_bp_8006BCA0();
extern s32 s_comb_8006FB98();
extern s32 s_comb_80070760();
extern s32 s_comb_800709BC();
extern s32 WALK_HITS();
extern void WALK_REC();
extern void s_comb_80072164();
typedef struct { u8 b[0x58]; } S8006B29C_B;

#ifdef NON_MATCHING
/* bp-layout twin of s_comb_8006CB0C (fields at 0x48xx/0x49xx are 8 lower).
   Rail grinding (state at 0x48FE: 0 off, 1/2 grinding, 3 turning on the
   rail). Off a rail, on the ground and on a course section a rail covers,
   find the rail point the rider is at; when the rail runs within 0x156 of
   the travel direction, either lock on at once (rider sideways to the
   rail) or, facing along it, when a grind button (0x4908 / 0x4912) is
   pressed. On a rail the rider is carried along it at the same speed,
   steered (state 3) with left/right, the height follows the rail and the
   next point is taken at each point; at the end or when the height is
   lost the grind ends. Otherwise the normal ground step runs. */
void s_bp_8006B29C(u8 *r) {
    s32 speed = *(s32 *)(r + RO(0x48F8));
    s32 st = *(s16 *)(r + RO(0x4906));
    u32 air = *(u32 *)(r + 0x738);
    s16 dive = *(s16 *)(r + 0x740);
    s32 head = ratan2(*(s32 *)(r + RO(0x48E8)), *(s32 *)(r + RO(0x48F0)));
    u32 pad = *(u32 *)(r + 0x28);
    u32 old = *(u32 *)(r + 0x80);
    u8 *a = r + 0x28;
    u8 *b = r + 0x130;
    u8 *prev = r + 0x80;
    s32 *p0 = NULL, *p1 = NULL;
    s32 *rail;
    s32 ang = 0, side = 0, d, e, i, k, sec, h, s;
    u32 hit;

    s_comb_80072164();
    *(u16 *)(r + 0x770) = 0;
    if (st == 0) {
        if (*(s32 *)(r + 0xD0) != -2 || *(s16 *)(r + 0x96) != 0 || air != 0 || dive != 0 ||
            sd_comb_800A4B6C <= 0) {
            goto off;
        }
        sec = *(s16 *)(r + 0x94);
        for (i = 0; i < sd_comb_800A4B6C; i++) {
            rail = (s32 *)sd_comb_800A4B70[i];
            if (sec < rail[0] || rail[sd_comb_800A4B78[i] * 5 - 5] < sec) {
                continue;
            }
            k = s_comb_8006D400(r, rail, prev + 4, i, sec);
            if (k >= 0) {
                *(s8 *)(r + RO(0x4912)) = i;
                *(s8 *)(r + RO(0x4913)) = k;
                break;
            }
        }
        if (i >= sd_comb_800A4B6C) {
            goto off;
        }
        rail = (s32 *)sd_comb_800A4B70[*(s8 *)(r + RO(0x4912))];
        p0 = rail + *(s8 *)(r + RO(0x4913)) * 5 + 1;
        p1 = p0 + 5;
        ang = ratan2(p1[0] - p0[0], p1[2] - p0[2]);
        d = ((ang - head) << 20) >> 20;
        side = d > 0 ? -1 : 1;
        if ((d < 0 ? -d : d) >= 0x156) {
            goto off;
        }
        e = ((ang - *(s16 *)(r + 0x1DA)) << 20) >> 20;
        if (e < 0) {
            e = -e;
        }
        if ((e < 0x401 ? e : 0x800 - e) >= 0x155) {
            st = s_comb_80070760(p0, p1, prev + 4, a + 4);
        } else if (*(s16 *)(r + RO(0x491A)) == 0) {
            hit = (pad ^ old) & pad;
            if ((hit & sd_comb_8009FF72) || (hit & sd_comb_8009FF6E)) {
                st = s_comb_80070760(p0, p1, prev + 4, a + 4);
                if (st == 3) {
                    if (hit & sd_comb_8009FF72) {
                        st = 1;
                        *(s16 *)(r + RO(0x491A)) = 1;
                    } else {
                        st = 2;
                        *(s16 *)(r + RO(0x491A)) = 2;
                    }
                }
            }
        }
        if (st == 0) {
            goto off;
        }
        *(s16 *)(r + RO(0x4910)) = 0;
        *(s16 *)(r + RO(0x490C)) = side;
    } else {
        rail = (s32 *)sd_comb_800A4B70[*(s8 *)(r + RO(0x4912))];
        p0 = rail + *(s8 *)(r + RO(0x4913)) * 5 + 1;
        p1 = p0 + 5;
        ang = ratan2(p1[0] - p0[0], p1[2] - p0[2]);
    }

    /* on the rail */
    *(s32 *)(a + 0x50) = 0;
    *(s32 *)(b + 0x8) = 0x800;
    *(s16 *)(b + 0x14) = -1;
    *(s16 *)(b + 0x16) = 2;
    *(s32 *)(b + 0x0) = 0;
    *(s32 *)(b + 0x4) = 0;
    *(s32 *)(b + 0xC) = 0;
    *(s32 *)(b + 0x4C) = 0;
    *(s32 *)(b + 0x18) = 0;
    *(s32 *)(b + 0x54) = 0;
    *(s32 *)(b + 0x50) = 0;
    if (st == 3) {
        s = *(s16 *)(r + RO(0x490C));
        k = s / 32;
        if (s != 0) {
            k += s < 0 ? -2 : 2;
        }
        if (pad & sd_comb_8009FF58[2]) {
            k--;
            if (s >= 0) {
                k = -1;
            }
        } else if (pad & sd_comb_8009FF58[3]) {
            k++;
            if (s <= 0) {
                k = 1;
            }
        } else if (k == 0) {
            if (old & sd_comb_8009FF58[2]) {
                k = -1;
            } else if (old & sd_comb_8009FF58[3]) {
                k = 1;
            }
        }
        *(s16 *)(r + RO(0x490C)) = s + k;
    }
    *(s16 *)(r + RO(0x490A)) = ang;
    k = s_comb_800709BC(p0, p1, a + 4, a + 4, speed);
    *(s32 *)(r + RO(0x48F8)) = speed;
    *(s32 *)(r + RO(0x48E8)) = (speed >> 6) * (rsin(k) >> 6);
    *(s32 *)(r + RO(0x48F0)) = (speed >> 6) * (rcos(k) >> 6);
    s_comb_8006FB98(a + 4, *(s16 *)(a + 0x14), a, 0);
    if (*(s16 *)(a + 0x14) >= 0) {
        h = s_comb_8006FB98(a + 4, *(s16 *)(a + 0x14), b, 1);
        if (*(s16 *)(b + 0x14) >= 0) {
            if (*(s16 *)(a + 0x16) != 0) {
                *(s32 *)(r + RO(0x48EC)) += *(s32 *)(r + RO(0x48DC)) / 30;
                *(s32 *)(a + 8) += (*(s32 *)(r + RO(0x48EC)) >> 4) / 30;
                if (*(s32 *)(a + 8) >= h) {
                    *(s16 *)(a + 0x16) = 0;
                }
            }
            if (*(s16 *)(a + 0x16) == 0) {
                *(s32 *)(a + 8) = h;
                *(s32 *)(r + RO(0x48EC)) = 0;
            }
            *(s32 *)(a + 0x50) = -2;
            *(s32 *)(b + 0x18) = -1;
        } else {
            d = *(s32 *)(a + 0x4C) - *(s32 *)(a + 8);
            if ((u32)(*(s16 *)(a + 0x16) - 1) < 2) {
                if (d <= 0) {
                    *(s16 *)(a + 0x16) = 0;
                }
            } else if (d > 100) {
                *(s16 *)(a + 0x16) = 2;
            } else {
                *(s16 *)(a + 0x16) = 0;
                if (d > 0) {
                    *(s32 *)(a + 8) = *(s32 *)(a + 0x4C) - (d >> 1);
                }
            }
            *(s32 *)(a + 0x50) = 0;
            *(s32 *)(r + RO(0x48EC)) = 0;
        }
        *(s32 *)(b + 8) = *(s32 *)(a + 8);
        *(s16 *)(b + 0x16) = *(s16 *)(a + 0x16);
        WALK_HITS(r, prev + 4, a + 4, *(s32 *)(a + 0x4C));
        WALK_REC(r, prev + 4, a + 4);
    } else {
        *(s32 *)(b + 0x18) = 0;
        *(S8006B29C_B *)a = *(S8006B29C_B *)prev;
    }
    if (*(s32 *)(a + 4) == p1[0] && *(s32 *)(a + 0xC) == p1[2]) {
        if (*(s16 *)(a + 0x16) == 0 &&
            *(s8 *)(r + RO(0x4913)) < sd_comb_800A4B78[*(s8 *)(r + RO(0x4912))] - 2) {
            (*(s8 *)(r + RO(0x4913)))++;
        } else {
            st = 0;
        }
    } else if (*(s16 *)(a + 0x16) == 0) {
        if (st == 3) { /* a grind begun with a button (1, 2) goes on */
            st = 0;
        }
        e = ((ang - *(s16 *)(r + 0x1DA)) << 20) >> 20;
        if (e < 0) {
            e = -e;
            *(s16 *)(r + RO(0x490E)) = 0;
        } else {
            *(s16 *)(r + RO(0x490E)) = -1;
        }
        if ((e < 0x401 ? e : 0x800 - e) >= 0x155) {
            st = 3;
            *(s16 *)(r + 0x1DA) = ((ang + (*(s16 *)(r + RO(0x490E)) == 0 ? 0x400 : -0x400)) << 20) >> 20;
        }
    }
    *(s32 *)(r + RO(0x48D8)) = 0;
    *(s32 *)(r + RO(0x48DC)) = 0;
    *(s32 *)(r + RO(0x48E0)) = 0;
    goto done;
off:
    s_bp_8006BCA0(r, *(s32 *)(r + RO(0xC5C)));
done:
    *(u16 *)(r + 0x76E) = *(u16 *)(r + 0x770);
    *(u16 *)(r + 0x3C) = *(u16 *)(a + 0x14);
    *(u8 **)r = (u8 *)(sd_comb_800A5AE8 + *(s16 *)(a + 0x14) * 0x38);
    *(u16 *)(r + 0x14) = *(u16 *)(*(u8 **)r + 0xC);
    *(u16 *)(r + 0x16) = *(u16 *)(*(u8 **)r + 0xE);
    *(u16 *)(r + 0x18) = *(u16 *)(*(u8 **)r + 0x10);
    *(s32 *)(r + 0x4) = *(s32 *)(*(u8 **)r + 0x0);
    *(s32 *)(r + 0x8) = *(s32 *)(*(u8 **)r + 0x4);
    *(s32 *)(r + 0xC) = *(s32 *)(*(u8 **)r + 0x8);
    if (*(s32 *)(a + 0x50) == 0) {
        st = 0;
        *(s16 *)(r + RO(0x490A)) = 0;
        *(s16 *)(r + RO(0x490C)) = 0;
    }
    *(s16 *)(r + RO(0x4906)) = st;
    *(u32 *)a = pad;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006B29C);
#endif
#undef WALK_HITS
#undef WALK_REC

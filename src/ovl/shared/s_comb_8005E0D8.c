/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern s32 sd_comb_800A5AE8;
extern s32 sd_comb_800A4A28;  /* triangles drawn this frame */
extern void *sd_comb_800A4A2C; /* their list */
extern s32 sd_comb_800A4A90;  /* the rider's triangle */
extern s32 sd_comb_800A5F00;
extern s32 sd_comb_80099ED0;
extern s32 sd_comb_80099ED4;
extern u8 sd_comb_8009FF78[], sd_comb_8009FF80[]; /* screen scales near / far */
extern void GsScaleScreen();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void func_80032908();
extern void s_comb_800915B0();
#ifdef OVL_SBC2
typedef struct {
    s16 tri;
    u8 pad2;
    u8 slot;
    u8 pad4[0x1284];
} S8005E0D8_R; /* 0x1288 */
extern u8 D_80091054[];  /* 8 of these: the riders, in a short form */
extern u8 D_80091020[];  /* how far away each slot's rider is, in triangles */
#endif
extern s32 s_comb_8005EC58();
extern void s_comb_8005E9E0(s32 a0, s32 a1, s32 kind, s32 id);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);

#ifdef NON_MATCHING
/* Draw one course triangle's scenery objects (moved by -off while drawn),
   then walk on to its neighbours, `depth` steps from the start, up to
   maxd. Past `near` steps a triangle is drawn only when it is in view;
   up to `hi` steps its objects get the lit/highlight attribute. */
void s_comb_8005E0D8(u8 *ot, u8 *cam, s32 *off, s32 tri, s32 from, s32 depth, s32 maxd, s32 near, s32 hi) {
    u8 *t = (u8 *)(sd_comb_800A5AE8 + tri * 0x38);
    s32 *list = (s32 *)sd_comb_800A4A2C;
    s32 shift = 3;
    s32 course = sd_comb_800A5D5C->unk14;
    s32 i, vis, a, b, close;
    u8 *co;
    u8 *o;
    u32 *scr;
    MATRIX m;
    VECTOR d;

    for (i = 0; i < sd_comb_800A4A28; i++) {
        if (list[i] == tri) {
            break;
        }
    }
    if (i == sd_comb_800A4A28 && depth < maxd) {
        co = *(u8 **)(*(u8 **)(t + 0x20) + 4);
        *(s32 *)(co + 0x18) -= off[0];
        *(s32 *)(co + 0x1C) -= off[1];
        *(s32 *)(co + 0x20) -= off[2];
        *(s32 *)co = 0;
        vis = 0;
#ifdef OVL_SBC2
        for (i = 0; i < 8; i++) {
            S8005E0D8_R *w = (S8005E0D8_R *)D_80091054 + i;

            if (w->tri == tri) {
                D_80091020[w->slot] = sd_comb_800A4A90 >= 0 ? depth : depth + 1;
            }
        }
#endif
        if (near < depth) {
            d.vx = *(s32 *)(cam + 0x18) - *(s32 *)(cam + 0xC);
            d.vy = *(s32 *)(cam + 0x1C) - *(s32 *)(cam + 0x10);
            d.vz = *(s32 *)(cam + 0x20) - *(s32 *)(cam + 0x14);
            if (*(s32 *)(cam + 0x28) != 0) {
                PushMatrix();
                ApplyMatrixLV((MATRIX *)(cam + 0x58), &d, &d);
                PopMatrix();
            }
            vis = s_comb_8005EC58(0, co + 4, &d);
        }
        if (vis != 0 || near >= depth) {
            list[sd_comb_800A4A28++] = tri;
            if (depth < 2) {
                GsScaleScreen(sd_comb_8009FF78);
                shift = sd_comb_80099ED0 + 3;
            } else {
                GsScaleScreen(sd_comb_8009FF80);
            }
            GsGetLs(co, &m);
            GsSetLsMatrix(&m);
            a = (sd_comb_800A5F00 != 0) * 8;
            b = a;
            if (hi >= depth) {
#ifdef OVL_VS
                a |= 0x200;
#else
                a |= tri == sd_comb_800A4A90 ? 0x400 : 0x200;
#endif
                b |= 0x200;
            }
            close = depth < 2;
            scr = (u32 *)(sd_comb_80099ED4 * 4 + 0x1F800000);
#define DRAW(OFS, ATTR, BIAS, NEARFN)                              \
    o = *(u8 **)(t + (OFS));                                       \
    if (o != NULL) {                                               \
        *(s32 *)o = (ATTR);                                        \
        *(s32 *)(ot + 4) += (BIAS);                                \
        if (NEARFN && close) {                                     \
            s_comb_800915B0(o, ot, shift, scr);                    \
        } else {                                                   \
            func_80032908(o, ot, shift, scr);                      \
        }                                                          \
        *(s32 *)(ot + 4) -= (BIAS);                                \
    }
#ifdef OVL_VS
            DRAW(0x24, (sd_comb_800A5F00 != 0) * 8, 0x20, 0)
            DRAW(0x28, b, 0xC0, 0)
#else
            DRAW(0x24, b, 0x20, 0)
            DRAW(0x28, b, 0xC0, 1)
#endif
            DRAW(0x2C, b, 0x20, 1)
            DRAW(0x30, a, 0x80, 1)
#ifdef OVL_VS
            DRAW(0x34, b, 0x20, 0)
#else
            DRAW(0x34, b, 0x20, 1)
#endif
            DRAW(0x20, a, 0x60, 1)
#undef DRAW
#ifndef OVL_VS
            s_comb_8005E9E0((s32)ot, shift, course, tri);
#endif
        }
        co = *(u8 **)(*(u8 **)(t + 0x20) + 4);
        *(s32 *)(co + 0x18) += off[0];
        *(s32 *)(co + 0x1C) += off[1];
        *(s32 *)(co + 0x20) += off[2];
    }
    if (depth < maxd - 1) {
        for (i = 0; i < 3; i++) {
            s16 nb = *(s16 *)(t + 0xC + i * 2);
            if (nb != from && nb != -1 && sd_comb_800A4A28 < 20) {
                s_comb_8005E0D8(ot, cam, off, nb, tri, depth + 1,
                                *(s16 *)(t + 0x10) == -1 ? maxd : maxd - 1, near, hi);
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005E0D8);
#endif

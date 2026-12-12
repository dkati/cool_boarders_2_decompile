/* for: bp comb ending free hp main_sel omt sbc1 sbc2 tm vs */
extern MATRIX *ScaleMatrix();
extern MATRIX *TransMatrix();
typedef struct {
    VECTOR scale;
    SVECTOR rotate;
    VECTOR trans;
} S80097C3C_P; /* GsCOORD2PARAM */
#if defined(OVL_ENDING) || defined(OVL_MAIN_SEL)
#define PART_FIND s_main_sel_80074AE0
#define PART_ADD s_main_sel_80074B38
#define PART_REMOVE s_main_sel_80074C28
extern u8 *s_main_sel_80074CC8();
extern void GsLinkObject4();
#else
#define PART_FIND s_comb_800977A8
#define PART_ADD s_comb_800978B0
#define PART_REMOVE s_comb_8009797C
extern S800977A8_E *s_comb_800977A8(S800977A8 *l, s32 id);
extern S800978B0_E *s_comb_800978B0(S800978B0 *l, s32 id);
extern S8009797C_E *s_comb_8009797C(S8009797C *l, s32 id);
extern void s_comb_80097A18();
#endif
extern void GsSetFlatLight();

#ifdef NON_MATCHING
/* Turn (flag 2), size (4) and place (8) of a part: given whole, or (flag 1)
   as steps from where it is, forwards or back (sign) */
static void s_comb_800971C0_move(S80097C3C_P *p, MATRIX *m, s32 *s, s32 flags, s32 sign) {
    if (flags & 1) {
        if (flags & 2) {
            p->rotate.vx += sign * (s[0] / 360);
            p->rotate.vy += sign * (s[1] / 360);
            p->rotate.vz += sign * (s[2] / 360);
            s += 3;
        }
        if (flags & 4) {
            p->scale.vx = p->scale.vx * ((s16 *)s)[0] >> 12;
            p->scale.vy = p->scale.vy * ((s16 *)s)[1] >> 12;
            p->scale.vz = p->scale.vz * ((s16 *)s)[2] >> 12;
            s += 2;
        }
        if (flags & 8) {
            p->trans.vx += sign * s[0];
            p->trans.vy += sign * s[1];
            p->trans.vz += sign * s[2];
        }
        RotMatrix(&p->rotate, m);
        ScaleMatrix(m, &p->scale);
        TransMatrix(m, &p->trans);
    } else {
        if (flags & 2) {
            p->rotate.vx = s[0] / 360;
            p->rotate.vy = s[1] / 360;
            p->rotate.vz = s[2] / 360;
            s += 3;
            RotMatrix(&p->rotate, m);
        }
        if (flags & 4) {
            p->scale.vx = ((s16 *)s)[0];
            p->scale.vy = ((s16 *)s)[1];
            p->scale.vz = ((s16 *)s)[2];
            s += 2;
            if (!(flags & 2)) {
                RotMatrix(&p->rotate, m);
            }
            ScaleMatrix(m, &p->scale);
        }
        if (flags & 8) {
            p->trans.vx = s[0];
            p->trans.vy = s[1];
            p->trans.vz = s[2];
            TransMatrix(m, &p->trans);
        }
    }
}

/* Carry out one animation key: {id : 16, kind : 4, flags : 4, words : 8}
   and its data. list holds the parts of the figure. Kind 0 changes the
   part's attribute, 1 moves it; 2 swaps its model; 3 hangs it on another
   part (not in mode 2); 6 sets or (flag 1) adds to light id's direction
   (flag 2) and colour (4); 8 adds (flags 0) or removes the part (1).
   Returns the next key. s_comb_80097C3C does the same backwards. */
void *s_comb_800971C0(u32 *key, void *list, s32 *ids, s32 a3, s32 mode) {
    u32 w = *key;
    s32 *s = (s32 *)(key + 1);
    s32 id = w & 0xFFFF, flags = (w >> 20) & 0xF;
    u32 *part = (u32 *)PART_FIND(list, id);
    u32 none[6];
    S80097C3C_P dummy;
    MATRIX mdummy;
    MATRIX *m = &mdummy;
    S80097C3C_P *p = &dummy;
    u32 *e = none;
    u8 *co, *rgb;
    S80097074 *l;
    s32 i;

    if (part != NULL) {
        e = part;
        co = (u8 *)part[1];
        p = *(S80097C3C_P **)(co + 0x44);
        m = (MATRIX *)(co + 4);
        *(s32 *)co = 0;
    }
    switch ((w >> 16) & 0xF) {
    case 0:
        e[0] = (e[0] & s[0]) | s[1];
        break;
    case 1:
        s_comb_800971C0_move(p, m, s, flags, 1);
        break;
    case 2:
#if defined(OVL_ENDING) || defined(OVL_MAIN_SEL)
        /* the menus: link the model, once; a3 is the model file */
        if (e[2] == 0) {
            GsLinkObject4(s_main_sel_80074CC8((void *)a3, ids, *(u16 *)s), e, 0);
        }
#else
        s_comb_80097A18(list, ids, id, *(u16 *)s);
#endif
        break;
    case 3:
        if (mode != 2 && part != NULL) { /* the original has no NULL check */
            co = (u8 *)part[1];
            if (s[0] == 0 || s[0] == 0xFFFF) {
                *(u32 *)(co + 0x48) = 0;
            } else {
                *(u32 *)(co + 0x48) = ((u32 *)PART_FIND(list, s[0]))[1];
            }
        }
        break;
    case 6:
        l = &sd_comb_800A5AB0 + id;
        if (flags & 2) {
            for (i = 0; i < 3; i++) {
                l->w[i] = (flags & 1 ? l->w[i] : 0) + *s++;
            }
        }
        if (flags & 4) {
            rgb = (u8 *)&l->w[3];
            for (i = 0; i < 3; i++) {
                rgb[i] = (flags & 1 ? rgb[i] : 0) + ((u8 *)s)[i];
            }
        }
        GsSetFlatLight(id, l);
        break;
    case 8:
        if (flags == 0) {
            if (part == NULL) {
                PART_ADD(list, id);
            }
        } else if (flags == 1) {
            if (part != NULL) {
                PART_REMOVE(list, id);
            }
        }
        break;
    }
    return key + (w >> 24);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800971C0);
#endif
#undef PART_FIND
#undef PART_ADD
#undef PART_REMOVE

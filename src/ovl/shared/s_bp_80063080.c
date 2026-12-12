/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    s32 unk18, unk1C; /* offsets from this part, made pointers */
    s32 obj[6];       /* 0x20: model numbers from 1 (0 = none), made pointers */
} S80063080_P; /* 0x38 */
typedef struct {
    u32 attribute;
    void *coord2;
    void *tmd;
    u32 id;
} S80063080_O; /* a GsDOBJ2 */
typedef struct {
    s32 flg;
    u8 pad4[0x14];
    s32 x, y, z; /* 0x18 */
    u8 pad24[0x2C];
} S80063080_C; /* 0x50, a GsCOORDINATE2 */
extern void *sd_comb_800A5B04;
extern void *sd_comb_800A5D18;
extern void GsMapModelingData();
extern void GsLinkObject4();
extern void s_comb_8006C8F8();
extern void s_comb_80074D58();
extern void s_comb_80080068();
#if defined(OVL_HP) || defined(OVL_OMT)
#define PARTS_FILE sd_hp_8009A7E0
#else
#define PARTS_FILE sd_comb_800A4AA0
#endif
extern u8 *PARTS_FILE;

#ifdef NON_MATCHING
/* Set up the moving course parts: n coordinate systems at their places, the
   models of file `tmd` linked to them. On a mirrored course the course data
   is mirrored first, and the places read again. */
void s_bp_80063080(u8 *tmd, S80063080_P *parts, s32 n) {
    S80063080_C *c;
    S80063080_P *p;
    S80063080_O *o;
    s32 i, j, count;

    for (i = 0; i < n; i++) {
        p = &parts[i];
        c = (S80063080_C *)sd_comb_800A5D18 + i;
        GsInitCoordinate2(NULL, c);
        c->x = p->x;
        c->flg = 0;
        c->y = p->y;
        c->z = p->z;
        p->unk18 += (s32)p;
        p->unk1C += (s32)p;
    }
    GsMapModelingData(tmd + 4);
    count = *(s32 *)(tmd + 8);
    for (i = 0; i < count; i++) {
        GsLinkObject4(tmd + 0xC + i * 0x1C, (S80063080_O *)sd_comb_800A5B04 + i, 0);
    }
    for (i = 0; i < n; i++) {
        p = &parts[i];
        for (j = 0; j < 6; j++) {
            o = (S80063080_O *)sd_comb_800A5B04 + (p->obj[j] - 1);
            if (p->obj[j] != 0) {
                o->coord2 = (S80063080_C *)sd_comb_800A5D18 + i;
                o->attribute = 0;
                p->obj[j] = (s32)o;
            } else if (j == 0) {
                p->obj[0] = (s32)o; /* as the original, though it has no model */
            }
        }
    }
    if (sd_comb_8009A4FC == -1) {
        s_comb_8006C8F8(sd_comb_800A5D5C->unk14, -1);
        s_comb_80074D58();
        s_comb_80080068(PARTS_FILE);
        for (i = 0; i < n; i++) {
            p = &parts[i];
            c = (S80063080_C *)sd_comb_800A5D18 + i;
            c->x = p->x;
            c->y = p->y;
            c->flg = 0;
            c->z = p->z;
        }
    } else {
        s_comb_8006C8F8(sd_comb_800A5D5C->unk14, 0);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80063080);
#endif
#undef PARTS_FILE

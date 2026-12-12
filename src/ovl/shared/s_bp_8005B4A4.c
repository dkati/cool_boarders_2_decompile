/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#if OVL_RIDER == 0
#define RA_BLOCKS sd_comb_8009FFB8
#define RA_BUFS sd_comb_800A4A0C
#else
#define RA_BLOCKS sd_bp_8009D670
#define RA_BUFS sd_bp_8009E928
#endif
#ifdef OVL_SBC1
#define RA_LIST_COL D_8008A6BC
#define RA_STRIPS D_8008E6F8
#define RA_LIGHT_COL D_8008C2F4
#else
#define RA_LIST_COL sd_bp_80095904
#define RA_STRIPS sd_bp_8009D6F8
#define RA_LIGHT_COL sd_bp_80097984
#endif
#if defined(OVL_SBC1)
#define RA_LIGHT_DIR D_8008C370
#elif defined(OVL_SBC2)
#define RA_LIGHT_DIR D_8008EC78
#else
#define RA_LIGHT_DIR sd_bp_80097A00
#endif
#if defined(OVL_SBC1) || defined(OVL_SBC2)
#define RA_COURSE D_80057118
extern s32 D_80057118;
#else
#define RA_COURSE sd_comb_800A5D5C->unk14
#endif
#if defined(OVL_HP) || defined(OVL_VS)
#define RA_LIST 1
#else
#define RA_LIST 8
#endif
#ifdef OVL_VS
#define RA_VIEWS 2
extern void *D_8009D690, *D_8009D694;
#else
#define RA_VIEWS 1
#endif
#if defined(OVL_COMB) || defined(OVL_VS)
extern s32 sd_comb_8009FF90, sd_comb_8009FF94;
#endif
typedef struct {
    u8 r, g, b, pad;
    u8 pad4[4];
} S8005B4A4_C;
typedef struct {
    s16 a, el;
} S8005B4A4_L;
extern CVECTOR RA_LIST_COL;       /* list colour for mode 6 */
extern void *RA_BLOCKS[RIDERS];       /* per rider: 0x1B8-byte block */
extern u8 RA_STRIPS[];          /* per rider: three 0x300/0xA00 buffers */
extern void *RA_BUFS[RA_VIEWS][2];   /* per rider: two 0x20C0-byte buffers */
extern S8005B4A4_C RA_LIGHT_COL[]; /* per course: light colour */
extern S8005B4A4_L RA_LIGHT_DIR[]; /* per course: light direction */
extern u8 *sd_comb_800A5B10[3];     /* the riders (RO(0x4924) bytes each) */
extern void *sd_comb_800A4A2C;
extern s16 sd_comb_800A4A3C;
extern void *func_8001F1A0();
extern void *s_comb_8007A104();
extern void s_comb_8007ABC8();
extern void s_comb_80065278();

#ifdef NON_MATCHING
/* Allocate the race: the rider and its blocks and buffers, its list, the
   work area, then set the course light. 0 when memory runs out, else -1. */
s32 s_bp_8005B4A4(void) {
    s16 mode = sd_comb_800A5D5C->unk0;
    s16 course = RA_COURSE;
    CVECTOR col = RA_LIST_COL;
    u8 *r;
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        sd_comb_800A5B10[i] = func_8001F1A0(RO(0x4924));
        RA_BLOCKS[i] = func_8001F1A0(0x1B8);
        if (sd_comb_800A5B10[i] == NULL || RA_BLOCKS[i] == NULL) {
            return 0;
        }
        r = sd_comb_800A5B10[i];
        *(void **)(r + RO(0x4914)) = s_comb_8007A104(RA_LIST, sd_comb_800A5D5C->unk14 == 6 ? &col : NULL);
        s_comb_8007ABC8(*(void **)(sd_comb_800A5B10[i] + RO(0x4914)));
        *(u8 **)(sd_comb_800A5B10[i] + 0x1F4) = RA_STRIPS + i * 0x1288;
        *(u8 **)(sd_comb_800A5B10[i] + 0x1F8) = RA_STRIPS + 0x300 + i * 0x1288;
        *(u8 **)(sd_comb_800A5B10[i] + 0x1FC) = RA_STRIPS + 0xD00 + i * 0x1288;
        r = sd_comb_800A5B10[i];
#if defined(OVL_SBC2)
        s_comb_80065278(r + 0x1E4, r + RO(0xC60), i == 0 ? mode + 1 : i == 1 ? 8 : 7, 0);
#elif defined(OVL_SBC1)
        s_comb_80065278(r + 0x1E4, r + RO(0xC60), i != 0, 0);
#else
        s_comb_80065278(r + 0x1E4, r + RO(0xC60), i != 0,
                        -((i == 0 ? mode : *(s16 *)((u8 *)sd_comb_800A5D5C + 0xA)) == 6));
#endif
    }
    for (i = 0; i < RA_VIEWS; i++) {
        RA_BUFS[i][0] = func_8001F1A0(0x20C0);
        if (RA_BUFS[i][0] == NULL) {
            return 0;
        }
        RA_BUFS[i][1] = func_8001F1A0(0x20C0);
        if (RA_BUFS[i][1] == NULL) {
            return 0;
        }
    }
#ifdef OVL_VS
    D_8009D690 = func_8001F1A0(0x40);
    if (D_8009D690 == NULL) {
        return 0;
    }
    D_8009D694 = func_8001F1A0(0x40);
    if (D_8009D694 == NULL) {
        return 0;
    }
#endif
    sd_comb_800A4A2C = func_8001F1A0(0x50);
    if (sd_comb_800A4A2C == NULL) {
        return 0;
    }
    sd_comb_800A4A3C = course;
    s_comb_80078D80(RA_LIGHT_COL[course].r, RA_LIGHT_COL[course].g, RA_LIGHT_COL[course].b,
                    RA_LIGHT_DIR[course].a, RA_LIGHT_DIR[course].el);
#if defined(OVL_COMB) || defined(OVL_VS)
    sd_comb_8009FF94 = 0;
    sd_comb_8009FF90 = *(s16 *)((u8 *)sd_comb_800A5D5C + 0x1C);
#endif
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005B4A4);
#endif
#undef RA_BLOCKS
#undef RA_BUFS
#undef RA_LIST_COL
#undef RA_STRIPS
#undef RA_LIGHT_COL
#undef RA_LIGHT_DIR
#undef RA_COURSE
#undef RA_LIST
#undef RA_VIEWS

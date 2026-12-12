/* for: bp hp omt tm */
typedef struct {
    u8 r, g, b, pad;
    u8 pad4[4];
} S8005B4A4_C;
typedef struct {
    s16 a, el;
} S8005B4A4_L;
extern CVECTOR sd_bp_80095904;       /* list colour for mode 6 */
extern void *sd_bp_8009D670[1];       /* per rider: 0x1B8-byte block */
extern u8 sd_bp_8009D6F8[];          /* per rider: three 0x300/0xA00 buffers */
extern void *sd_bp_8009E928[1][2];   /* per rider: two 0x20C0-byte buffers */
extern S8005B4A4_C sd_bp_80097984[]; /* per course: light colour */
extern S8005B4A4_L sd_bp_80097A00[]; /* per course: light direction */
extern u8 *sd_comb_800A5B10[2];     /* the riders (RO(0x4924) bytes each) */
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
    s16 course = sd_comb_800A5D5C->unk14;
    CVECTOR col = sd_bp_80095904;
    u8 *r;
    s32 i;

    for (i = 0; i < 1; i++) {
        sd_comb_800A5B10[i] = func_8001F1A0(RO(0x4924));
        sd_bp_8009D670[i] = func_8001F1A0(0x1B8);
        if (sd_comb_800A5B10[i] == NULL || sd_bp_8009D670[i] == NULL) {
            return 0;
        }
        r = sd_comb_800A5B10[i];
        *(void **)(r + RO(0x4914)) = s_comb_8007A104(BY_RIDER(0, 8, 0, 1), sd_comb_800A5D5C->unk14 == 6 ? &col : NULL);
        s_comb_8007ABC8(*(void **)(sd_comb_800A5B10[i] + RO(0x4914)));
        *(u8 **)(sd_comb_800A5B10[i] + 0x1F4) = sd_bp_8009D6F8 + i * 0x1288;
        *(u8 **)(sd_comb_800A5B10[i] + 0x1F8) = sd_bp_8009D6F8 + 0x300 + i * 0x1288;
        *(u8 **)(sd_comb_800A5B10[i] + 0x1FC) = sd_bp_8009D6F8 + 0xD00 + i * 0x1288;
        r = sd_comb_800A5B10[i];
        s_comb_80065278(r + 0x1E4, r + RO(0xC60), i != 0,
                        -((i == 0 ? mode : *(s16 *)((u8 *)sd_comb_800A5D5C + 0xA)) == 6));
    }
    for (i = 0; i < 1; i++) {
        sd_bp_8009E928[i][0] = func_8001F1A0(0x20C0);
        if (sd_bp_8009E928[i][0] == NULL) {
            return 0;
        }
        sd_bp_8009E928[i][1] = func_8001F1A0(0x20C0);
        if (sd_bp_8009E928[i][1] == NULL) {
            return 0;
        }
    }
    sd_comb_800A4A2C = func_8001F1A0(0x50);
    if (sd_comb_800A4A2C == NULL) {
        return 0;
    }
    sd_comb_800A4A3C = course;
    s_comb_80078D80(sd_bp_80097984[course].r, sd_bp_80097984[course].g, sd_bp_80097984[course].b,
                    sd_bp_80097A00[course].a, sd_bp_80097A00[course].el);
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005B4A4);
#endif

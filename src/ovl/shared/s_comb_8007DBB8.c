typedef struct {
    s32 len;
    s32 div;
} S8007DBB8;
extern S8007DBB8 sd_comb_8009C52C[10];
extern s32 s_comb_8007DCE0();
extern s32 s_comb_8007DD6C();
extern s32 s_comb_8007DE04();
extern s32 s_comb_8007DE98();

#ifdef NON_MATCHING
/* Level (0-255) of fade kind k at time t */
s32 s_comb_8007DBB8(s32 k, s32 t) {
    s32 r;

    if (t < 0) {
        r = 0;
    } else {
        r = 0xFF;
        if (t <= sd_comb_8009C52C[k].len) {
            switch (k) {
            case 5:
                r = s_comb_8007DCE0(t, sd_comb_8009C52C[5].div);
                break;
            case 6:
                r = s_comb_8007DD6C(t, sd_comb_8009C52C[6].div);
                break;
            case 8:
                r = s_comb_8007DE04(t, sd_comb_8009C52C[8].div);
                break;
            case 9:
                r = s_comb_8007DE98(t, sd_comb_8009C52C[9].div);
                break;
            default:
                r = (t * 256 - t) / sd_comb_8009C52C[k].div;
                break;
            }
        }
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007DBB8);
#endif

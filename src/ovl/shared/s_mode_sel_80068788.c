typedef struct {
    s16 x, y, w, h;
} S80068788_R;
extern s32 D_80058B08;
extern u32 *sd_mode_sel_80071C0C[2];
extern s32 sd_mode_sel_80071C14;
extern S80068788_R sd_mode_sel_80071C18[2];
extern s32 sd_mode_sel_80071C28;
extern S80068788_R sd_mode_sel_80071C2C;
extern s32 sd_mode_sel_80071C34;
extern void StCdInterrupt();
extern void s_mode_sel_8006F18C();

#ifdef NON_MATCHING
/* MDEC "decoded" callback: start decoding the next slice into the other
   buffer, and load the finished one into VRAM; at the end of the frame,
   switch the display area and mark the frame done */
void s_mode_sel_80068788(void) {
    S80068788_R r;
    s32 old;

    if (D_80058B08 != 0) {
        StCdInterrupt();
        D_80058B08 = 0;
    }
    r = sd_mode_sel_80071C2C;
    old = sd_mode_sel_80071C14;
    sd_mode_sel_80071C14 = sd_mode_sel_80071C14 == 0;
    sd_mode_sel_80071C2C.x += sd_mode_sel_80071C2C.w;
    if (sd_mode_sel_80071C2C.x < sd_mode_sel_80071C18[sd_mode_sel_80071C28].x
                                 + sd_mode_sel_80071C18[sd_mode_sel_80071C28].w) {
        s_mode_sel_8006F18C(sd_mode_sel_80071C0C[sd_mode_sel_80071C14],
                            sd_mode_sel_80071C2C.w * sd_mode_sel_80071C2C.h / 2);
    } else {
        sd_mode_sel_80071C34 = 1;
        sd_mode_sel_80071C28 = sd_mode_sel_80071C28 == 0;
        sd_mode_sel_80071C2C.x = sd_mode_sel_80071C18[sd_mode_sel_80071C28].x;
        sd_mode_sel_80071C2C.y = sd_mode_sel_80071C18[sd_mode_sel_80071C28].y;
    }
    LoadImage((RECT *)&r, sd_mode_sel_80071C0C[old]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_mode_sel_80068788);
#endif

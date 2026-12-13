/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s16 unk0, unk2;
    u8 pad4[0x1A0];
    s32 unk1A4;
} S800739F0_S;
typedef struct {
    s32 v[4];
} S800739F0_V;
extern void Camera_SetView();
extern void Rider_Cry2();
extern void Rider_Cry();
#ifdef OVL_BP
#define FALL_SOUND(ch) Rider_Cry(0x1C, ch)
#elif defined(OVL_HP)
#define FALL_SOUND(ch) Rider_Cry(-9, ch)
#elif defined(OVL_SBC2)
#define FALL_SOUND(ch) Rider_Cry2(0x26, ch)
#else
#define FALL_SOUND(ch) Rider_Cry2(-7, ch)
#endif

#ifdef NON_MATCHING
/* The rider falls: remember where (v) and when (t) */
void Rider_LeaveCourse2(void *p, s32 t, S800739F0_V *v) {
    S800739F0_S *s = *(S800739F0_S **)((u8 *)p + RIDER_CAMERA);
    u8 snd = *((u8 *)p + RIDER_SOUND);
    s8 quiet = *((s8 *)p + RIDER_WHO);
    u8 ch = (*(u8 **)((u8 *)p + RIDER_START))[3];

    if (s->unk0 != 3) {
        if (s->unk2 == 1 || s->unk2 == 5) {
            s->unk0 = 3;
        } else {
            Camera_SetView(p, 3);
            s->unk1A4 = H(0x3C);
        }
        W(RIDER_GONE_PIECE) = H(0x3C);
        *(S800739F0_V *)((u8 *)p + RIDER_GONE_POS) = *v;
        W(RIDER_VELOCITY) >>= 1;
        H(RIDER_TILT) = 0;
        W(RIDER_OUT_LEFT) = t;
        H(0x7C2) = 0;
        W(RIDER_VELOCITY + 0x8) >>= 1;
        if (H(RIDER_COUNT_FALLS) != 0) {
            H(RIDER_FALLS)++;
        }
        if (quiet == 0 && snd != 0) {
            FALL_SOUND(ch);
        }
    }
}
#undef H
#undef W
#undef FALL_SOUND
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LeaveCourse2);
#endif

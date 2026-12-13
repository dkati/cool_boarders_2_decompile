/* for: comb free vs */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s16 unk0, unk2;
    u8 pad4[0x1A0];
    s32 unk1A4;
} S80075070_S;
typedef struct {
    s32 v[4];
} S80075070_V;
extern void Camera_SetView();
extern void Rider_Cry();

#ifdef OVL_VS
#define FALL_SOUND 0xE
#else
#define FALL_SOUND 0x1C
#endif

#ifdef NON_MATCHING
/* The rider falls: remember where (v) and when (t) */
void Rider_LeaveCourse(void *p, s32 t, S80075070_V *v) {
    S80075070_S *s = *(S80075070_S **)((u8 *)p + RIDER_CAMERA);
    u8 snd = *((u8 *)p + RIDER_SOUND - 0);
    s8 quiet = *((s8 *)p + RIDER_WHO - 0);
    u8 ch = (*(u8 **)((u8 *)p + RIDER_START - 0))[3];

    if (s->unk0 != 3) {
        if (s->unk2 == 1 || s->unk2 == 5) {
            s->unk0 = 3;
        } else {
            Camera_SetView(p, 3);
            s->unk1A4 = H(0x3C);
        }
        W(RIDER_GONE_PIECE - 0) = H(0x3C);
        *(S80075070_V *)((u8 *)p + RIDER_GONE_POS - 0) = *v;
        W(RIDER_VELOCITY - 0) >>= 1;
        H(RIDER_TILT - 0) = 0;
        W(RIDER_OUT_LEFT - 0) = t;
        H(0x7C2) = 0;
        W(RIDER_VELOCITY + 0x8 - 0) >>= 1;
        if (H(RIDER_COUNT_FALLS - 0) != 0) {
            H(RIDER_FALLS - 0)++;
        }
        if (quiet == 0 && snd != 0) {
            Rider_Cry(FALL_SOUND, ch);
        }
    }
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LeaveCourse);
#endif
#undef FALL_SOUND

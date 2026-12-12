extern s16 D_80010CE4[];
extern S80063E24_L sd_comb_800A5CD8[3];
extern s32 sd_comb_8009A4FC;
extern s16 *RS_SET; /* the two switches of s_comb_80063460 */
extern s16 RS_B18;
extern u8 *RS_TMD; /* the flying object of courses 3 and 4 */
extern s32 RS_LOADED; /* its model has been flipped already */
extern void RS_OPEN();
extern void RS_START();
extern void RS_WALLS(void);
#include "ovl/shared/race_calls.inc"

/* Everything that starts afresh with a race: state = see s_bp_80061FB0,
   demo = nobody plays, half = one-lane course. */
static void s_comb_80063460_start(ShRace *race, s32 state, s32 demo, s32 half) {
    s32 snow = D_80010CE4[race->unk0] != 0 ? -1 : 0;
    s16 mode = race->unk14;
    s32 a, b, i, play = -1;

    a = demo != 0 || RS_SET[0] != 0 ? -1 : 0;
    b = RS_SET[1] != 0 ? -1 : 0;
    s_comb_80063DDC();
    s_comb_80063E24(mode);
    s_comb_80097074((S80097074 *)&sd_comb_800A5CD8[0], (S80097074 *)&sd_comb_800A5CD8[1],
                    (S80097074 *)&sd_comb_800A5CD8[2]);
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
        for (i = 0; i < RS_RIDERS; i++) {
            u8 *r = (u8 *)sd_comb_800A5B10[i];

            RS_START(r, (u8 *)race + i * 10, 0);
            memcpy(r + RS_NAME, i == 0 ? "USER" : "CPU ", 4);
        }
        /* fallthrough */
    case 6:
        play = 0;
        break;
    }
    RS_WALLS();
    RS_OPEN(mode, (s16)snow, (s16)a, (s16)half, play);
    s_comb_80065BA0();
    s_comb_8006A8A8(b);
    s_comb_80074230();
    s_comb_80074D0C(mode);
    s_comb_80075A48();
    RS_B18 = 0;
    s_comb_80080938(0);
    if (mode >= 3 && mode < 5 && RS_TMD != NULL) {
        s_comb_80080AB0(RS_TMD, mode, (s16)RS_LOADED, (s16)sd_comb_8009A4FC);
        RS_LOADED = 1;
    }
    s_comb_8007FAB8(sd_comb_8009A4FC);
}

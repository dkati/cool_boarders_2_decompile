/* for: bp hp omt sbc1 tm */

#ifdef NON_MATCHING
/* Go on to the next view of the camera at 0x6D8 (as s_comb_800608D4 does),
   turned round when the rider goes backwards */
void s_bp_8005F8F8(u8 *r) {
    s16 *cam = *(s16 **)(r + 0x6D8);
    s32 view = cam[0];
    s32 turn = *(s16 *)(r + 0x1DA);

    switch (view) {
    case 0:
        view = 1;
        break;
    case 2:
        view = 6;
        break;
    case 1:
    case 5:
    case 6:
        view = 0;
        break;
    }
    cam[0] = view;
    if (*(s16 *)(r + RO(0xC54)) != 0) {
        turn += 0x800;
    }
    *(s32 *)((u8 *)cam + 0x118) = turn;
    cam[4] = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005F8F8);
#endif

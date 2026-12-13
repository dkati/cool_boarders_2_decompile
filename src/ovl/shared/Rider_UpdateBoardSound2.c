/* for: bp hp omt sbc1 sbc2 tm */
extern s32 BoardSound_Update();

#ifdef NON_MATCHING
/* The sound of the board: which way it slides against its speed (dx, dz), whether
   it is on the ground, and the snow it is on */
void Rider_UpdateBoardSound2(Rider *p, s32 a1) {
    s16 b = p->snowNow;
    s32 c = p->speeds.edgeHeld;
    s32 on = -(p->last.air == 0);
    s32 ang = ((ratan2(-p->velocity[0], -p->velocity[2]) - p->turn.vy) << 20) >> 20;

    switch (g_Race->course) {
    case 3:
    case 5:
    case 9:
        if (p->slide.slope == -1 && on == p->slide.slope) {
            b = 4;
        }
        break;
    }
    if ((u32)((u16)p->camera->view - 3) < 2) {
        on = 0;
    }
    BoardSound_Update(a1, (s16)ang, on, b, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_UpdateBoardSound2);
#endif

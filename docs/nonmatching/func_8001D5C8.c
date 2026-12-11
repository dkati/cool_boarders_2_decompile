/* func_8001D5C8 - race file loader. NEAR MATCH (same size; 23 words differ).
 * Only register allocation differs: in the original, setup->unk4 is loaded into
 * v1 and the u4*3+u6 sum is built in v0; here it is the other way round.
 * Lessons found while matching: each switch case calls File_Read itself, the
 * sums are grouped as course*9 + (...) and table*4 + (rand()%4 + 0xE5), the
 * constant 0xED needs its own variable (kept in s5), and the last switch needs
 * its own variable. Needs RaceSetup / FileIds7 / D_80010CE4 from src/game.c. */
/* Load the files for a race: rider `rider`, the course and mode in `setup` */
void func_8001D5C8(GameState *state, RaceSetup *setup, s32 rider) {
    s32 course;
    s32 u4;
    s32 u6;
    FileIds7 tbl;
    s32 riderFile;
    s32 id;
    s32 extra;
    s32 variant;
    s32 base;
    s32 last;

    course = setup->course;
    u4 = setup->unk4;
    u6 = setup->unk6;
    tbl = D_80011158;
    riderFile = rider + 0xEF;
    id = rider + 0x101;
    extra = u4 * 3 + u6 + 0xB4 + course * 9;
    variant = D_80010CE4[course] * 4 + (rand() % 4 + 0xE5);
    File_Read(id, 0, NULL, 0x104);
    base = 0xED;
    switch (setup->mode) {
        case 5:
            File_Read(0x128, 0, NULL, 0x104);
            File_Read(0x127, 0, NULL, 0x104);
            break;
        case 6:
            File_Read(0x12A, 0, NULL, 0x104);
            break;
        case 7:
            File_Read(0x12B, 0, NULL, 0x104);
            break;
        case 8:
            File_Read(0x12C, 0, NULL, 0x104);
            break;
        default:
            File_Read(0x129, 0, NULL, 0x104);
            break;
    }
    File_Read(riderFile, 0, &state->unkC[0], 1);
    File_Read(tbl.v[course], 0, &state->unkC[1], 1);
    switch (setup->mode) {
        case 6:
            File_Read(variant, 0, &state->unkC[2], 1);
            break;
        case 8:
            if (course < 6) {
                File_Read(variant, 0, &state->unkC[2], 1);
                break;
            }
            File_Read(base, 0, &state->unkC[3], 1);
            break;
        default:
            File_Read(variant, 0, &state->unkC[2], 1);
            File_Read(base, 0, &state->unkC[3], 1);
            break;
    }
    switch (course) {
        case 4:
            last = 0xD8;
            break;
        case 5:
            last = 0xDA;
            break;
        case 6:
            last = 0xDC;
            break;
        default:
            last = extra;
            if (D_800570EA != 0) {
                switch (course) {
                    case 2:
                        last = setup->unk4 + 0xDE;
                        break;
                    case 3:
                        last = setup->unk4 + 0xE1;
                        break;
                }
            }
            break;
    }
    File_Read(last, 0, &state->unkC[5], 1);
    File_Read(0xE4, 0, &state->unkC[4], 1);
}

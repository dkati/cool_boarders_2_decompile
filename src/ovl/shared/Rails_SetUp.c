extern S8006C8F8 g_RailsOfCourse3[], g_RailsOfCourse5[], g_RailsOfCourse5b[];
extern S8006C8F8 g_RailsOfCourse9[], g_RailsOfCourse15[], g_RailsOfCourse15b[];
extern s32 g_RailReach;

/* Course c's extra path tables (mirrored when mirror is -1) */
void Rails_SetUp(s32 c, s32 mirror) {
    s32 i;
    s32 j;

    switch (c) {
    case 0:
    case 9:
    case 15:
        g_RailReach = 0x7FFF;
        break;
    default:
        g_RailReach = 0x200;
        break;
    }
    switch (c) {
    case 3:
        g_Rails[0] = g_RailsOfCourse3;
        g_RailLengths[0] = 2;
        g_RailLengths[1] = 0;
        g_RailCount = 1;
        break;
    case 5:
        g_Rails[0] = g_RailsOfCourse5;
        g_Rails[1] = g_RailsOfCourse5b;
        g_RailLengths[1] = 6;
        g_RailLengths[0] = 5;
        g_RailCount = 2;
        break;
    case 9:
        g_Rails[0] = g_RailsOfCourse9;
        g_RailLengths[0] = 3;
        g_RailLengths[1] = 0;
        g_RailCount = 1;
        break;
    case 15:
        g_Rails[0] = g_RailsOfCourse15;
        g_Rails[1] = g_RailsOfCourse15b;
        g_RailLengths[0] = 4;
        g_RailLengths[1] = 2;
        g_RailCount = 2;
        break;
    default:
        g_RailLengths[0] = 0;
        g_RailLengths[1] = 0;
        g_RailCount = 0;
        break;
    }
    if (mirror == -1) {
        for (i = 0; i < g_RailCount; i++) {
            for (j = 0; j < g_RailLengths[i]; j++) {
                g_Rails[i][j].x = -g_Rails[i][j].x;
            }
        }
    }
}

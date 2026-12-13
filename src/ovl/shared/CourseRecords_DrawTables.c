extern void *CourseRecords_DrawTimes();
extern void *CourseRecords_DrawTricks();
extern void *CourseRecords_DrawTotals();

/* Three menu items in rows 0x30 apart. The selected one grows in (t goes
   0..20) and slides from its row to the top; the others slide away right */
void *CourseRecords_DrawTables(u_long *ot, void *p, s32 sel, s32 a3, s32 t, s32 *news, s32 x, s32 y) {
    s32 dx, dy, s;

    if (sel != 0) {
        dx = t * 320 * t / 400;
        dy = 0;
        s = 0;
    } else {
        dx = 0;
        dy = 0;
        s = (t << 8) / 20;
    }
    p = CourseRecords_DrawTimes(ot + 1, p, a3, dx + x, dy + y, s, news, 0);
    if (sel != 1) {
        dx = t * 320 * t / 400;
        dy = 0x30;
        s = 0;
    } else {
        dx = 0;
        dy = (20 - t) * 0x30 / 20;
        s = (t << 8) / 20;
    }
    p = CourseRecords_DrawTricks(ot + 1, p, a3, dx + x, dy + y, s, news, 0);
    if (sel != 2) {
        dx = t * 320 * t / 400;
        dy = 0x60;
        s = 0;
    } else {
        dx = 0;
        dy = (20 - t) * 0x60 / 20;
        s = (t << 8) / 20;
    }
    return CourseRecords_DrawTotals(ot + 1, p, a3, dx + x, dy + y, s, news, 0);
}

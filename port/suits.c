/* The extra clothes of Cindy and Irin, riders 2 and 3: three suits each. The PS1 has them in place of the
 * ordinary clothes after a code, so its menu loads TITLE/CHR2.DAT and not CHR.DAT. Here the menu
 * (src/ovl/main_sel.c) offers both: jackets 3 to 5 are the suits, and this is the other file for them. */
#include "runtime.h"

int cd_read_file(const char *name, u8 *out, u32 max); /* cdrom.c: size, or -1 */
void pc_GsMapModelingData(u32 tmd);                   /* libgs.c */

/* Suit n (0 to 2) of rider who: its pictures for the upper and the lower half, and the model in suits.
   0: the file is missing */
s32 port_suit(s32 who, s32 n, u32 **upper, u32 **lower, u8 **shape)
{
    static u32 file[0xA0000 / 4];
    static int there; /* 1 yes, -1 no */
    const u32 *line = file + 1 + who * 9; /* where things are: three pairs of pictures, two movements, the model */
    if (who != 2 && who != 3)
        return 0;
    if (!there) {
        there = cd_read_file("\\TITLE\\CHR2.DAT;1", (u8 *)file, sizeof file) > 0 ? 1 : -1;
        for (int i = 2; i <= 3 && there > 0; i++)
            pc_GsMapModelingData((u32)(uptr)(file + file[1 + i * 9 + 8] + 1));
    }
    if (there < 0)
        return 0;
    *upper = file + line[2 * n];
    *lower = file + line[2 * n + 1];
    *shape = (u8 *)(file + line[8]);
    return 1;
}

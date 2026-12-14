/* The extra clothes of Cindy and Irin, riders 2 and 3: three suits each. The PS1 has them in place of the
 * ordinary clothes after a code, but not in the competition, so its menu loads TITLE/CHR2.DAT and not CHR.DAT.
 * Here the menu (src/ovl/main_sel.c) offers both and always: jackets 3 to 5 are the suits, and this is the other
 * file for them. The awards at the end of the competition have no suits: they get those of the menu. */
#include "runtime.h"
#include <string.h>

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

/* ---- the awards ----------------------------------------------------------- */
/* A model there has the same parts as the menu's, but lower; object 0 is what the rider has won, and each lower
   arm and its hand are two objects. So the suit's parts take their places, and a face of an arm goes to the
   object with the nearest face. */
enum { OBJECT = 28, AWARD_OBJECTS = 16, PARTS_SIZE = 0x20000 };
static const s8 menu_part[AWARD_OBJECTS] = {-1, 0, 1, 2, 3, 4, 4, 5, 6, 6, 7, 8, 9, 10, 11, 12};
static u8 parts[PARTS_SIZE];

static u32 object(u32 tmd, int i) { return tmd + 8 + OBJECT * (u32)i; }
static u32 face_length(u32 face) { return 4 + 4 * (MEM_LW(face) >> 8 & 0xFF); }

/* The sum of a face's first three corners */
static int middle(u32 corners, u32 face, s32 *out)
{
    u32 mode = MEM_LW(face) >> 24, light = !(MEM_LW(face) >> 16 & 1); /* with light: the directions too */
    u32 at = face + 4 + (mode & 4 ? mode & 8 ? 16 : 12 : 0);
    if (!(mode & 4) || !light)
        at += 4; /* its colour */
    out[0] = out[1] = out[2] = 0;
    for (u32 i = 0; i < 3; i++) {
        u32 v = corners + 8 * (u32)MEM_LH(at + (light ? mode & 0x10 ? 2 + 4 * i : 2 + 2 * i : 2 * i));
        for (u32 j = 0; j < 3; j++)
            out[j] += (s16)MEM_LH(v + 2 * j);
    }
    return mode != 0;
}

/* How far object o of the awards is from such a sum */
static u32 distance(u32 o, const s32 *from)
{
    u32 best = 0xFFFFFFFF, face = MEM_LW(o + 16);
    for (u32 n = MEM_LW(o + 20); n > 0; n--, face += face_length(face)) {
        s32 at[3];
        u32 d = 0;
        middle(MEM_LW(o), face, at);
        for (int j = 0; j < 3; j++)
            d += (u32)((at[j] - from[j]) * (at[j] - from[j]));
        best = d < best ? d : best;
    }
    return best;
}

/* Suit n for rider who in the awards: the pictures, and the suit's parts in the rider's model there (tmd, may be
   NULL). 0: the file is missing */
s32 port_suit_ending(s32 who, s32 n, u32 *model, u32 **upper, u32 **lower)
{
    static u32 pictures[2][(64 * 144 * 2 + 0x300) / 4];
    static const u32 lines[2] = {144, 112};
    u32 *from[2], used = 0, faces[AWARD_OBJECTS], count[AWARD_OBJECTS], corners[AWARD_OBJECTS];
    u8 *shape;
    if (!port_suit(who, n, &from[0], &from[1], &shape))
        return 0;
    for (int i = 0; i < 2; i++) {
        memcpy(pictures[i], from[i], 2 * (4 + 262 + 6) + 64 * 2 * lines[i]);
        ((u16 *)pictures[i])[4 + 262 + 2] -= 0x100; /* the awards have them further to the left */
    }
    *upper = pictures[0];
    *lower = pictures[1];

    u32 tmd = (u32)(uptr)model, suit = (u32)(uptr)(shape + 4);
    if (!model || MEM_LW(tmd + 4) != AWARD_OBJECTS)
        return 1;
    s32 down = (s16)MEM_LH(MEM_LW(object(tmd, 1)) + 2) - (s16)MEM_LH(MEM_LW(object(suit, 0)) + 2);
    for (int i = 1; i < AWARD_OBJECTS; i++) {
        u32 o = object(suit, menu_part[i]), face = MEM_LW(o + 16);
        int arm = menu_part[i] == 4 || menu_part[i] == 6, first = menu_part[i - 1] != menu_part[i];
        corners[i] = (u32)(uptr)(parts + used);
        for (u32 j = 0; j < MEM_LW(o + 4); j++, used += 8) {
            memcpy(parts + used, rt_ptr(MEM_LW(o) + 8 * j, 8), 8);
            *(s16 *)(void *)(parts + used + 2) += (s16)down;
        }
        faces[i] = (u32)(uptr)(parts + used);
        count[i] = 0;
        for (u32 j = MEM_LW(o + 20); j > 0; j--, face += face_length(face)) {
            if (arm) {
                s32 at[3];
                u32 other = object(tmd, first ? i + 1 : i - 1);
                middle(corners[i], face, at);
                u32 mine = distance(object(tmd, i), at), others = distance(other, at);
                if (first ? others < mine : others <= mine)
                    continue;
            }
            memcpy(parts + used, rt_ptr(face, (int)face_length(face)), face_length(face));
            if (parts[used + 3] & 4)
                *(u16 *)(void *)(parts + used + 10) -= 4; /* the page of its picture */
            used += face_length(face);
            count[i]++;
        }
    }
    for (int i = 1; i < AWARD_OBJECTS; i++) { /* now, as an arm was compared with both its objects */
        u32 o = object(tmd, i), s = object(suit, menu_part[i]);
        MEM_SW(o, corners[i]);
        MEM_SW(o + 4, MEM_LW(s + 4));
        MEM_SW(o + 8, MEM_LW(s + 8));
        MEM_SW(o + 12, MEM_LW(s + 12));
        MEM_SW(o + 16, faces[i]);
        MEM_SW(o + 20, count[i]);
    }
    return 1;
}

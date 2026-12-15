/* own_course.c: a course of the player's own, from a file in the folder "courses". It takes the place of one of
 * the game's courses (its base): the race loads its shape and its texture sheet from the file instead of the disc
 * (the file queue in src/game.c), and the tables the game keeps for each course in its code, where the riders start,
 * where one who fell is put back, the times of the sections and how far along the course is, come from the file
 * too (src/ovl/shared/Race_Start.inc). Sky, lights, music and the rest are those of the base course.
 *
 * The file, numbers little-endian:
 *   "CB2C", u32 version 1, u32 base course (0 to 17), u32 number of parts,
 *   then the parts: char name[4], u32 size, the bytes, made up to a multiple of 4.
 *   GEOM  the course as in DATA/CRS: pieces, their models, walls and lines (needed)
 *   TEXR  its texture sheet as in DATA/CRSFBD, 512 by 512 (else that of the base course)
 *   STRT  s32 x[3], s32 z[3]: the start places, from piece 1 (else the base course's)
 *   SPOT  0x2B8 bytes: the places where a rider who fell is put back, ShPoint[58] (else the base course's)
 *   TIME  12 bytes: the times of the sections (else the base course's)
 *   PROG  s32 last piece, s32 divisor: how far along the course a piece is (else the base course's)
 *   TALK  s16 [10][3]: the pieces where the announcer speaks, his line, 0 (else the base course's; piece -1: none)
 *   CAMS  s32: how many of the base course's replay cameras it keeps (0: the replay follows the rider)
 * Records are not kept on a course of one's own: they would be those of the base course.
 *
 * Which file: for now CB2_COURSE=name, the file courses\name.cb2c (tools/course/course_file.py makes one). */
#include "runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { COURSES = 18, SETS = 10, SPOT_SIZE = 0x2B8, TIME_SIZE = 12 };

typedef struct {
    const u8 *at;
    u32 size;
} Part;

static u8 *file;
static int base = -1;
static Part geom, texr, strt, spot, timep, prog, talk, cams;

static void load(void)
{
    static int tried;
    if (tried)
        return;
    tried = 1;
    const char *name = getenv("CB2_COURSE");
    if (!name || !*name)
        return;
    char path[512];
    snprintf(path, sizeof path, "courses\\%s.cb2c", name);
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "own course: %s is not there\n", path);
        return;
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    file = n > 16 ? malloc((size_t)n) : NULL;
    if (!file || fread(file, 1, (size_t)n, f) != (size_t)n || memcmp(file, "CB2C", 4)) {
        fprintf(stderr, "own course: %s is not a course\n", path);
        fclose(f);
        free(file);
        file = NULL;
        return;
    }
    fclose(f);
    u32 version, b, count, at = 16;
    memcpy(&version, file + 4, 4);
    memcpy(&b, file + 8, 4);
    memcpy(&count, file + 12, 4);
    if (version != 1 || b >= COURSES) {
        fprintf(stderr, "own course: %s is of another version\n", path);
        return;
    }
    for (u32 i = 0; i < count && at + 8 <= (u32)n; i++) {
        u32 size;
        memcpy(&size, file + at + 4, 4);
        if (size > (u32)n - at - 8)
            break;
        Part p = {file + at + 8, size}, *to = NULL;
        const char *tag = (const char *)file + at;
        to = !memcmp(tag, "GEOM", 4)   ? &geom
             : !memcmp(tag, "TEXR", 4) ? &texr
             : !memcmp(tag, "STRT", 4) ? &strt
             : !memcmp(tag, "SPOT", 4) ? &spot
             : !memcmp(tag, "TIME", 4) ? &timep
             : !memcmp(tag, "PROG", 4) ? &prog
             : !memcmp(tag, "TALK", 4) ? &talk
             : !memcmp(tag, "CAMS", 4) ? &cams
                                       : NULL;
        if (to)
            *to = p;
        at += 8 + ((size + 3) & ~3u);
    }
    if (!geom.size) {
        fprintf(stderr, "own course: %s has no course in it\n", path);
        return;
    }
    base = (int)b;
}

/* game.c, the file queue: disc file `index` when it is the course (0xEF + course) or the texture sheet (0x101 +
 * course) of the course a course of the player's own takes the place of: its size and bytes, else -1 */
s32 port_own_course_disc_file(s32 index, const void **data)
{
    load();
    if (base < 0)
        return -1;
    const Part *p = index == 0xEF + base ? &geom : index == 0x101 + base ? &texr : NULL;
    if (!p || !p->size)
        return -1;
    *data = p->at;
    return (s32)p->size;
}

/* Run_EnterRecords.c: is course `course` one of the player's own? */
s32 port_own_course_on(s32 course)
{
    load();
    return course == base && base >= 0;
}

/* Race_Start.inc, before the race is set up: course `course`'s tables, in the overlay's variables, which are new
 * for each run of the overlay. start: s32[16][3] x then z; spots: ShPointSet[10]; times: 12 bytes [10];
 * progress: {s32 last, divisor}[10]; talks: s16 [18][10][3]; cameras: {s32 count, list}[18], or NULL */
void port_own_course_tables(s32 course, s32 *start_x, s32 *start_z, u8 *spots, u8 *times, s32 *progress, s16 *talks,
                            s32 *cameras)
{
    load();
    if (course != base || course < 0)
        return;
    if (talk.size >= 60)
        memcpy(talks + course * 30, talk.at, 60);
    if (cams.size >= 4 && cameras) {
        s32 n;
        memcpy(&n, cams.at, 4);
        if (n >= 0 && n < cameras[course * 2])
            cameras[course * 2] = n;
    }
    if (strt.size >= 24 && course < 16)
        for (int i = 0; i < 3; i++) {
            memcpy(&start_x[course * 3 + i], strt.at + 4 * i, 4);
            memcpy(&start_z[course * 3 + i], strt.at + 12 + 4 * i, 4);
        }
    if (course >= SETS)
        return;
    if (spot.size >= SPOT_SIZE)
        memcpy(spots + course * SPOT_SIZE, spot.at, SPOT_SIZE);
    if (timep.size >= TIME_SIZE)
        memcpy(times + course * TIME_SIZE, timep.at, TIME_SIZE);
    if (prog.size >= 8)
        memcpy(progress + course * 2, prog.at, 8);
}

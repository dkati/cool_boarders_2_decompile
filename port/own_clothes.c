/* Clothes of the player's own in the game (clothes.h): which there are, and their pictures in the video memory. To the
 * game they are jackets and trousers 6 and more of the rider they were made for; 3 to 5 are the suits (suits.c). */
#include "runtime.h"
#include "big_buffer.h"
#include "clothes.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>

int cd_read_file(const char *name, u8 *out, u32 max);    /* cdrom.c: size, or -1 */
void gpu_load(int x, int y, int w, int h, const u16 *p); /* gpu.c */
void gpu_store(int x, int y, int w, int h, u16 *p);

enum { MOST = 400, OWN = 6 };
typedef struct { Clothes c; wchar_t name[OWN_NAME + 16]; } One;
static One *all[KINDS];
static int count[KINDS];
static struct { int rider, worn[KINDS]; Clothes c[KINDS]; int own[KINDS]; } race[2]; /* what the players wear in the race */

static int in_order(const void *a, const void *b)
{
    const One *p = a, *q = b;
    return p->c.rider != q->c.rider ? p->c.rider - q->c.rider : _wcsicmp(p->name, q->name);
}

s32 port_own_clothes_of(s32 who, s32 kind)
{
    int n = 0;
    for (int i = 0; i < count[kind]; i++)
        n += all[kind][i].c.rider == who;
    return n;
}

static One *one(int who, int kind, int number) /* number: as the game has it */
{
    for (int i = 0, n = OWN; i < count[kind]; i++)
        if (all[kind][i].c.rider == who && n++ == number)
            return &all[kind][i];
    return NULL;
}

/* Look for the files. sel: rider, board, jacket, trousers and one more of both players, who keep what they wear if it is
   still there */
void port_own_clothes_find(s16 *sel)
{
    static wchar_t kept[2][KINDS][OWN_NAME + 16];
    for (int i = 0; i < 2 * KINDS; i++) {
        One *q = one(sel[i / KINDS * 5], i % KINDS, sel[i / KINDS * 5 + 2 + i % KINDS]);
        wcscpy(kept[i / KINDS][i % KINDS], q ? q->name : L"");
    }
    for (int kind = 0; kind < KINDS; kind++) {
        WIN32_FIND_DATAW d;
        wchar_t path[MAX_PATH + 16];
        int known = all[kind] != NULL;
        count[kind] = 0;
        if (!known && !(all[kind] = calloc(MOST, sizeof(One))))
            continue;
        _snwprintf(path, MAX_PATH, CLOTHES_FOLDER L"\\*%ls", clothes_ext(kind));
        HANDLE h = FindFirstFileW(path, &d);
        if (h != INVALID_HANDLE_VALUE) {
            do {
                One *q = &all[kind][count[kind]];
                if (wcslen(d.cFileName) >= OWN_NAME + 16)
                    continue;
                wcscpy(q->name, d.cFileName);
                _snwprintf(path, MAX_PATH, CLOTHES_FOLDER L"\\%ls", d.cFileName);
                count[kind] += clothes_read(&q->c, path, kind);
            } while (count[kind] < MOST && FindNextFileW(h, &d));
            FindClose(h);
        }
        qsort(all[kind], (size_t)count[kind], sizeof(One), in_order);
        for (int p = 0; p < 2; p++) {
            s16 *v = &sel[p * 5 + 2 + kind];
            int n = OWN, now = 0;
            if (*v < OWN)
                continue;
            for (One *q; (q = one(sel[p * 5], kind, n)); n++)
                if (!_wcsicmp(q->name, kept[p][kind]))
                    now = n;
            if (now || known || *v >= n) /* (not known: a saved competition, where it has only its number) */
                *v = (s16)now;
        }
    }
}

/* ---- pictures ------------------------------------------------------------------------------------ */
static int folds_there(void)
{
    static int tried, there;
    u8 *p[2] = {NULL, NULL};
    if (tried++)
        return there;
    p[0] = malloc(ENEMY1_SIZE);
    p[1] = malloc(ENEMY2_SIZE);
    if (p[0] && p[1] && cd_read_file("\\DATA\\CHR\\ENEMY1.FBD;1", p[0], ENEMY1_SIZE) > 0 &&
        cd_read_file("\\DATA\\CHR\\ENEMY2.FBD;1", p[1], ENEMY2_SIZE) > 0)
        there = cloth_folds(p[0], p[1]);
    free(p[0]);
    free(p[1]);
    return there;
}

/* For race_files.c, which loads the rider's picture: own clothes give way to the original ones 0 in jacket and trousers,
   and are painted over them later. rider: 0 to 3, others have none */
void port_own_clothes_wear(s32 player, s32 rider, s32 *jacket, s32 *trousers)
{
    s32 *n[KINDS] = {jacket, trousers};
    memset(&race[player], 0, (player ? 1 : 2) * sizeof race[0]); /* player 1 is the first: there may be no other */
    race[player].rider = rider;
    for (int kind = 0; kind < KINDS; kind++) {
        One *q = rider >= 0 && rider < OWN_RIDERS ? one(rider, kind, *n[kind]) : NULL;
        if (q) {
            race[player].own[kind] = 1;
            race[player].c[kind] = q->c;
        }
        if (*n[kind] >= OWN)
            *n[kind] = 0;
        race[player].worn[kind] = *n[kind];
    }
    if (*jacket >= ORIGINALS) /* a suit has its trousers */
        race[player].own[PANTS] = 0;
}

/* The race has the player's picture at x, 0 with its colours in line cy */
void port_own_clothes_race(s32 player, s32 x, s32 cy)
{
    static u16 *points, *colours;
    const Clothes *c = race[player].c;
    if ((!race[player].own[JACKET] && !race[player].own[PANTS]) || !folds_there())
        return;
    if (!points) {
        points = big_buffer(WEAR_W * WEAR_H * 2);
        colours = big_buffer(WEAR_COLOURS * 2);
    }
    gpu_store(x, 0, WEAR_W, WEAR_H, points);
    gpu_store(0x300, cy, 256, 2, colours);
    clothes_dress(race[player].rider, race[player].worn[JACKET], race[player].own[JACKET] ? &c[JACKET] : NULL,
                  race[player].own[PANTS] ? &c[PANTS] : NULL, points, colours);
    gpu_load(x, 0, WEAR_W, WEAR_H, points);
    gpu_load(0x300, cy, 256, 2, colours);
}

/* The same in the competition, where the first riders have their pictures beside each other */
void port_own_clothes_racer(void)
{
    port_own_clothes_race(0, 0x200 + race[0].rider * 0x20, 0x1ED + race[0].rider * 2);
}

/* The menu and the awards have the picture of rider who at x, 0, in the original clothes where he or she has no own ones,
   and its colours in lines cy and cy + 1 */
void port_own_clothes_show(s32 who, s32 jacket, s32 trousers, s32 x, s32 cy)
{
    static u16 *file, *menu, *menu_colours;
    One *j = one(who, JACKET, jacket), *t = one(who, PANTS, trousers);
    char name[60] = "\\DATA\\CHR\\FR\\FBD\\";
    if ((!j && !t) || !folds_there())
        return;
    if (who >= 2)
        strcpy(name, "\\DATA\\CHR\\FR\\FBD2\\");
    jacket = jacket < ORIGINALS ? jacket : 0;
    trousers = trousers < ORIGINALS ? trousers : 0;
    if (!file) {
        file = big_buffer(WEAR_SIZE);
        menu = big_buffer(64 * 256 * 2);
        menu_colours = big_buffer(512 * 2);
    }
    clothes_sheet(name + strlen(name), who, jacket, trousers);
    if (cd_read_file(name, (u8 *)file, WEAR_SIZE) != WEAR_SIZE)
        return;
    u16 *colours = file + WEAR_HEAD / 2, *points = colours + WEAR_COLOURS;
    clothes_dress(who, jacket, j ? &j->c : NULL, t ? &t->c : NULL, points, colours);
    gpu_store(x, 0, 64, 256, menu);
    gpu_store(0x300, cy, 256, 2, menu_colours);
    clothes_to_menu(points, colours, j != NULL, t != NULL, (u8 *)menu, menu_colours);
    gpu_load(x, 0, 64, 256, menu);
    gpu_load(0x300, cy, 256, 2, menu_colours);
}

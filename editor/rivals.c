/* Jicchi, Nick and Kelly for the page of the clothes: their pictures and models are made by the game's own code
 * (port/rivals.c), which is here a second time with the workshop's way to the disc in place of the game's. */
#include "editor.h"
#include <stdlib.h>
#include <string.h>

#define cd_read_file read_for_rivals
#define movie_still no_movie
#define gpu_load no_load
#define gpu_store no_store
#define port_own_clothes_race no_race
#define port_own_clothes_racer no_racer
#define port_own_clothes_rival no_rival
#define port_own_clothes_competition no_competition
#define port_own_clothes_guest no_guest
#include "../port/rivals.c"

int read_for_rivals(const char *name, u8 *out, u32 max) /* \FOLDER\NAME;1, all of it */
{
    static const unsigned sizes[2] = {236116, 236140}; /* PLAYER0.DAT, PLAYER1.DAT */
    char folder[60] = "";
    const char *end = strrchr(name, '\\'), *player = strstr(name, "PLAYER");
    unsigned size = player ? sizes[player[6] == '1'] : max;
    for (int i = 1; name + i < end && i < 59; i++) {
        folder[i - 1] = name[i] == '\\' ? '/' : name[i];
        folder[i] = 0;
    }
    uint8_t *p = size <= max ? game_file(0, folder, end + 1, size) : NULL;
    if (!p)
        return -1;
    memcpy(out, p, size);
    free(p);
    return (int)size;
}

const u8 *movie_still(const char *name, u32 n) { return (void)name, (void)n, NULL; }
void gpu_load(int x, int y, int w, int h, const u16 *p) { (void)x, (void)y, (void)w, (void)h, (void)p; }
void gpu_store(int x, int y, int w, int h, u16 *p) { (void)x, (void)y, memset(p, 0, (size_t)(w * h) * 2); }
void port_own_clothes_race(s32 player, s32 x, s32 cy) { (void)player, (void)x, (void)cy; }
void port_own_clothes_racer(void) {}
void port_own_clothes_rival(s32 rival, s32 jacket, s32 trousers, s32 x, s32 cy) { (void)rival, (void)jacket, (void)trousers, (void)x, (void)cy; }
void port_own_clothes_competition(void) {}
void port_own_clothes_guest(s32 x, s32 y, s32 line) { (void)x, (void)y, (void)line; }

int rival_clothes(int n, int jacket, int trousers, uint16_t *points, uint16_t *colours)
{
    return port_rival_sheet(FIRST + n, jacket, trousers, points, colours);
}

const uint8_t *rival_body(int n, const uint8_t *board)
{
    static u8 *bodies[3];
    if (!bodies[n] && build((u8 *)room_rough, FIRST + n, NULL, at[0][0], at[0][1]) && (bodies[n] = malloc(FINE_SIZE)))
        build_round(bodies[n], FIRST + n, (u8 *)room_rough, board);
    return bodies[n];
}

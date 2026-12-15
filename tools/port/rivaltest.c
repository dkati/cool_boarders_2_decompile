/* Test of the rivals as riders to choose (port/rivals.c), without the game: sh tools/port/rivaltest.sh.
 * Reads the disc's files from the folder disc. */
#include "../../port/rivals.c"
#include <stdio.h>

/* in place of gpu.c and cdrom.c */
static u16 vram[512][1024];
void gpu_load(int x, int y, int w, int h, const u16 *p)
{
    for (int i = 0; i < h; i++)
        memcpy(&vram[y + i][x], p + i * w, (size_t)w * 2);
}
void gpu_store(int x, int y, int w, int h, u16 *p)
{
    for (int i = 0; i < h; i++)
        memcpy(p + i * w, &vram[y + i][x], (size_t)w * 2);
}
int cd_read_file(const char *name, u8 *out, u32 max)
{
    char path[200] = "disc";
    snprintf(path + 4, sizeof path - 4, "%.*s", (int)strlen(name) - 2, name);
    for (char *c = path; *c; c++)
        *c = *c == '\\' ? '/' : *c;
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    int n = (int)fread(out, 1, max, f), more = fgetc(f) != EOF;
    fclose(f);
    return more ? -1 : n;
}

/* in place of runtime.c: nothing here is outside the memory */
u32 rt_watch;
void rt_watch_hit(u32 a, u32 v) { (void)a, (void)v; }
u32 rt_io_read(u32 a, int size) { (void)a, (void)size; abort(); }
void rt_io_write(u32 a, u32 v, int size) { (void)a, (void)v, (void)size; abort(); }

/* in place of own_clothes.c */
void port_own_clothes_race(s32 player, s32 x, s32 cy) { (void)player, (void)x, (void)cy; }
void port_own_clothes_racer(void) {}
void port_own_clothes_competition(void) {}
void port_own_clothes_guest(s32 x, s32 y, s32 line) { (void)x, (void)y, (void)line; }
void port_own_clothes_rival(s32 rival, s32 jacket, s32 trousers, s32 x, s32 cy) { (void)rival, (void)jacket, (void)trousers, (void)x, (void)cy; }

/* in place of movie.c: the drawings' picture is grey, then there is none */
static int movies = 1;
const u8 *movie_still(const char *name, u32 n)
{
    static u8 grey[240][320][3];
    memset(grey, 0x80, sizeof grey);
    return movies && name && n ? grey[0][0] : NULL;
}

static int wrong;
#define CHECK(what) do { if (!(what)) { wrong++; printf("wrong: %s (line %d)\n", #what, __LINE__); } } while (0)

static u8 file[0x100000], own_model[16];
static int read(const char *name) { return cd_read_file(name, file, sizeof file); }

/* Every packet of a model: lengths, codes, and pictures only at the rider's place; those of the board are
 * boards triangles */
static void check_model(const u8 *m, int room_for, int page, int line, int boards)
{
    const u8 *t = m + 16;
    int total = 0, others = 0, top = 0;
    CHECK(word(m) == 0x42 && word(m + 12) == 12);
    for (int i = 0; i < 12; i++) {
        CHECK(word(t) >= 1 && word(t) <= 16);
        for (u32 g = 0; g < word(t); g++) {
            const u8 *p = m + word(t + 4 + 4 * g) + 4;
            const Face *f = &faces[word(p - 4) >> 16 & 7];
            int n = (int)(word(p - 4) & 0xFFFF), size = 2 * f->size + 8 * f->corners;
            CHECK(n > 0 && p + n * size <= m + room_for);
            top = (int)(p + n * size - m) > top ? (int)(p + n * size - m) : top;
            for (int j = 0; j < 2 * n; j++) {
                const u8 *q = p + j / 2 * size + j % 2 * f->size;
                int at = half(q + 14 + f->step) & 31, cy = half(q + 14) >> 6;
                total++;
                CHECK(q[3] == f->size / 4 - 1 && (q[7] & ~3) == f->code);
                if (at != page || (cy != line && cy != line + 1)) {
                    others += f->corners - 2;
                    CHECK(i == BOARD_PART);
                }
            }
        }
        t += 4 + 4 * word(t);
    }
    CHECK(total > 400);
    CHECK(others == 2 * boards);
    CHECK(top + 0x400 < room_for); /* nothing was left out */
}

static void check_menu(const u8 *m)
{
    int total = 0;
    CHECK(word(m) == 0x41 && word(m + 4) == 1 && word(m + 8) == 13);
    for (int i = 0; i < 13; i++) {
        u32 in[7];
        memcpy(in, m + 12 + 28 * i, 28);
        CHECK(in[5] >= 12 && in[0] % 4 == 0 && in[2] % 4 == 0 && in[4] % 4 == 0);
        for (u32 j = 0; j < in[5]; j++) {
            const u8 *p = (const u8 *)(uptr)in[4] + 28 * j;
            int page = half(p + 10) & 0x1FF; /* the clothes have 16 colours, the head its own picture of 256 */
            CHECK(word(p) == 0x34000609 && (page == 8 || (i == 0 && page == (0x80 | LOOK_X / 64) && half(p + 6) >> 6 == LOOK_COLOURS)));
            for (int k = 0; k < 3; k++)
                CHECK(half(p + 16 + 4 * k) < in[3] && half(p + 18 + 4 * k) < in[1]);
        }
        for (u32 j = 0; j < in[1]; j++) {
            const u8 *v = (const u8 *)(uptr)in[0] + 8 * j, *n = (const u8 *)(uptr)in[2] + 8 * j;
            s32 len = 0;
            for (int k = 0; k < 3; k++)
                len += (s16)half(n + 2 * k) * (s16)half(n + 2 * k);
            CHECK(len == 0 || (len > 4080 * 4080 && len < 4110 * 4110));
            CHECK((s16)half(v) > -900 && (s16)half(v) < 900 && (s16)half(v + 2) > -500 && (s16)half(v + 2) < 3300);
        }
        total += (int)in[5];
    }
    CHECK(total > 200);
}

#include "../../port/suits.c"
void pc_GsMapModelingData(u32 tmd)
{
    CHECK(MEM_LW(tmd - 4) == 0x41 && (MEM_LW(tmd + 4) == TMD_PARTS || MEM_LW(tmd + 4) == AWARD_OBJECTS));
    for (u32 i = 0; i < MEM_LW(tmd + 4); i++)
        for (u32 j = 0; j <= 16; j += 8)
            MEM_SW(object(tmd, (int)i) + j, MEM_LW(object(tmd, (int)i) + j) + tmd + 8);
}

/* A suit in the awards: every part of it, at the height of the model there, with the pictures for that place */
static void check_awards(void)
{
    for (int who = 2; who < 4; who++)
        for (int place = 1; place < 4; place++) {
            char name[60];
            snprintf(name, sizeof name, "\\ENDING\\M_CHR\\ED_CHR%d%d.DAT;1", who, place);
            CHECK(read(name) > 0);
            u32 *tmd = (u32 *)(void *)file + word(file + 4) + 1, at = (u32)(uptr)tmd, *upper, *lower, old[AWARD_OBJECTS];
            pc_GsMapModelingData(at);
            for (int i = 0; i < AWARD_OBJECTS; i++)
                old[i] = MEM_LW(object(at, i) + 20);
            CHECK(port_suit_ending(who, 1, tmd, &upper, &lower) == 1);
            CHECK(((u16 *)upper)[268] == 0x180 + 64 * (who - 2) && ((u16 *)lower)[268] == 0x180 + 64 * (who - 2));
            for (int i = 1; i < AWARD_OBJECTS; i++) {
                u32 o = object(at, i), face = MEM_LW(o + 16);
                if (i < 10) /* only the legs have another shape */
                    CHECK(MEM_LW(o + 20) == old[i]);
                for (u32 n = MEM_LW(o + 20); n > 0; n--, face += face_length(face)) {
                    s32 sum[3];
                    middle(MEM_LW(o), face, sum);
                    CHECK(sum[1] / 3 > -3800 && sum[1] / 3 < 600 && abs(sum[0] / 3) < 700 && abs(sum[2] / 3) < 700);
                    if (MEM_LW(face) >> 24 & 4)
                        CHECK(MEM_LH(face + 10) == (u32)0x86 + (u32)who - 2 && MEM_LH(face + 6) >> 6 == 0x1E0 + 2 * ((u32)who - 2));
                }
            }
        }
}

static void check_suits(void) /* the same pictures in the same places as the ordinary clothes */
{
    for (int who = 0; who < 7; who++)
        for (int n = 0; n < 3; n++) {
            u32 *upper = NULL, *lower = NULL;
            u8 *shape = NULL;
            CHECK(port_suit(who, n, &upper, &lower, &shape) == (who == 2 || who == 3));
            if (!shape)
                continue;
            const u16 *u = (const u16 *)upper, *l = (const u16 *)lower; /* TIMs of 8 bits with 256 colours */
            CHECK(upper[0] == 0x10 && upper[1] == 9 && u[6] == 0x300 && u[7] == 0x1C0 + 16 * 2 + 2 * (who - 2));
            CHECK(lower[0] == 0x10 && lower[1] == 9);
            CHECK(u[4 + 262 + 2] == 0x200 + 64 * who && u[4 + 262 + 3] == 0 && l[4 + 262 + 3] == 0x90);
        }
}

/* Clothes that are painted: nothing clear, the rest of the picture as it was, and the same in the race */
static void check_clothes(int r)
{
    static u16 own[SKIN_H][SKIN_W], own_colours[0x200], now[SKIN_H][SKIN_W], colours[0x200];
    for (int jacket = 0; jacket < CLOTHES + 1; jacket++)
        for (int trousers = 0; trousers < CLOTHES; trousers++) {
            int painted[4] = {jacket % CLOTHES, jacket % CLOTHES, jacket % CLOTHES + trousers, trousers}, other = 0;
            port_rival_dress(r, jacket, trousers);
            gpu_store(0x200, 0, SKIN_W, SKIN_H, now[0]);
            gpu_store(0x300, 0x1DC, 256, 2, colours);
            if (!jacket && !trousers) {
                memcpy(own, now, sizeof own);
                memcpy(own_colours, colours, sizeof colours);
            }
            for (int i = 0; i < 128 * SKIN_H; i++) {
                int x = i % 128, y = i / 128, part = -1;
                for (int j = 0; j < 10; j++)
                    if (x >= cloth_at[j].x && x < cloth_at[j].x + cloth_at[j].w && y >= cloth_at[j].y && y < cloth_at[j].y + cloth_at[j].h)
                        part = j;
                int a = now[y][x / 4] >> x % 4 * 4 & 15, b = own[y][x / 4] >> x % 4 * 4 & 15;
                if (part >= 0 && painted[cloth_at[part].kind])
                    other += !colours[cloth_at[part].colours * 16 + a];
                else
                    other += a != b;
            }
            CHECK(other == 0);
            for (int i = 0; i < 0x200; i++) {
                int mine = 0;
                for (int j = 0; j < 10; j++)
                    mine |= cloth_at[j].colours == i / 16;
                other += !mine && colours[i] != own_colours[i];
            }
            CHECK(other == 0);
            CHECK(port_rival_wear(1, 0, jacket, trousers) == 1);
            CHECK(read("\\DATA\\CHR\\FR\\2P\\FRM1.PMD;1") > 0);
            port_rival_model(1, file);
            static u16 race[SKIN_H][SKIN_W];
            gpu_store(0x260, 0, SKIN_W, SKIN_H, race[0]);
            CHECK(!memcmp(race, now, sizeof race));
        }
    port_rival_dress(r, 0, 0);
    port_rival_wear(1, 0, 0, 0);
}

/* Boss, Gray and Snowman in the competition: the model with its pictures at the places of that race, the movements,
 * the names for the results and the awards */
static void check_guest_model(const u8 *m, int r, int x, int cy, int board, int board_cy)
{
    const u8 *t = m + 16;
    int worn_faces = 0, board_faces = 0, edges = 0;
    CHECK(word(m) == 0x42 && word(m + 12) == (r == SNOWMAN ? 7u : 12u));
    for (u32 part = 0; part < word(m + 12); part++, t += 4 + 4 * word(t))
        for (u32 g = 0; g < word(t); g++) {
            const u8 *p = m + word(t + 4 + 4 * g) + 4;
            u32 head = word(p - 4);
            const Face *f = &faces[head >> 16 & 7];
            int size = 2 * f->size + (head >> 16 & 8 ? 4 : 8) * f->corners;
            CHECK(p + (int)(head & 0xFFFF) * size <= m + GUEST_MODEL);
            for (int j = 0; j < 2 * (int)(head & 0xFFFF); j++) {
                const u8 *q = p + j / 2 * size + j % 2 * f->size;
                int page = half(q + 14 + f->step) & 31, line = half(q + 14) >> 6;
                if (page == x / 64 && (line == cy || line == cy + 1)) {
                    worn_faces++;
                    for (int k = 0; k < f->corners; k++)
                        CHECK(q[12 + k * f->step] >= x % 64 * 4 && q[12 + k * f->step] < x % 64 * 4 + 128);
                } else if (page == board / 64 && line == board_cy) {
                    board_faces++;
                } else {
                    edges++;
                    CHECK(line == 0x1F0 && page == board / 64);
                }
            }
        }
    CHECK(worn_faces > 500);
    CHECK(board_faces == (r == BOSS ? 24 : 0) && edges == board_faces);
}

static void check_guests(void)
{
    static u8 own[80];
    static const int base[GUESTS] = {1, 0, 0};
    for (int r = BOSS; r <= SNOWMAN; r++) {
        port_rival_set(0, r);
        CHECK(port_rival(0) == r && port_rival_base(r) == base[r - BOSS] && port_rival_skills(0) == (u8 *)guest_skills[r - BOSS]);
        CHECK(port_rival_look(1) == (r == BOSS ? 7 : 1) && port_rival_look(7) == (r == BOSS ? 1 : 7) && port_rival_look(0) == 0);
        CHECK(port_rival_wear(0, 0, 2, 1) == 1 && port_rival_copy(0, own) == own);
        CHECK((port_guest_board() >= 0) == (r != BOSS) && (port_guest_speeds() >= 0) == (r != BOSS));
        check_guest_model(port_rival_model(0, file), r, 0x240, 0x1ED, 0x200, 0x1EF);
        CHECK(half((u8 *)&vram[0x1ED][0x301]) != 0);

        s32 list[9] = {0};
        port_rival_racers(list);
        for (int i = 1; i < 9; i++)
            CHECK((list[i] != 0) == (i == base[r - BOSS] + 1 || (r == BOSS && i == 8)));
        int at = r == BOSS ? 7 : 0;
        check_guest_model(rt_ptr((u32)list[base[r - BOSS] + 1], 4), r, skin_x[at], skin_colours[at], 0x140, 0x1FD);

        u8 *moves = port_guest_moves();
        CHECK((moves != NULL) == (r == SNOWMAN));
        for (int i = 1; moves && i <= 100; i++)
            CHECK(port_guest_order()[i] <= moves[3]);

        const u8 *plate = port_rival_plate(base[r - BOSS], own);
        CHECK((plate == own + 70) == (r == BOSS) && port_rival_plate(3, own) == own + 30);
        u32 *award = port_guest_award();
        CHECK((award != NULL) == (r != BOSS));
        if (!award)
            continue;
        CHECK(half(plate + 2) <= 56 && plate[0] + half(plate + 2) <= PLATES_W && plate[1] == 128);
        u32 tmd = (u32)(uptr)(award + award[1] + 1);
        CHECK(award[award[1]] == 0x41 && MEM_LW(tmd + 4) == (r == SNOWMAN ? 5u : 11u));
        for (int i = 2; i < 6; i++)
            CHECK(award[award[i]] == 0x50 && award[award[i] + 1] == (i == 2 ? 1u : 31u) && award[award[i] + 3] == 0);
        for (u32 i = 0; i < MEM_LW(tmd + 4); i++) {
            u32 o = object(tmd, (int)i), face = tmd + 8 + MEM_LW(o + 16);
            for (u32 n = MEM_LW(o + 20); n > 0; n--, face += face_length(face))
                if (MEM_LW(face) >> 24 & 4)
                    CHECK(MEM_LH(face + 10) == 0x88 && MEM_LH(face + 6) == (0x1DC << 6 | 0x30));
        }
        s16 m[3][3] = {{4096, 0, 0}, {0, 4096, 0}, {0, 0, 4096}};
        s32 t[3] = {0, 0, 0};
        port_guest_award_place(m, t);
        CHECK(m[0][0] == -614 && m[1][1] == 614 && m[2][2] == -614 && m[0][1] == 0 && t[1] < -400);
        char name[40];
        snprintf(name, sizeof name, "build/rivaltest/guest%d.bin", r);
        FILE *f = fopen(name, "wb"); /* to look at: the picture of the awards and the names */
        if (f) {
            fwrite(vram, 1, sizeof vram, f);
            fclose(f);
        }
    }
    port_rival_set(0, 0);
}

/* The two clothes of Boss: in a race those of the file, for either player and in the competition; in the menu and the
 * awards, whose model is the same, only the clothes differ */
static u32 looks(int x, int y, int cy) /* how bright his chest is in the menu's picture: the skeleton has more white */
{
    u32 white = 0;
    for (int i = 0; i < 96 * 48; i++) {
        int c = vram[cy][0x300 + (vram[y + i / 96][x + i % 96 / 2] >> i % 2 * 8 & 255)];
        white += (c & 31) > 24 && (c >> 10 & 31) > 24;
    }
    return white;
}

static void check_boss(void)
{
    static const int at[3] = {0x240, 0x260, 0x1E0}, line[3] = {0x1ED, 0x1F4, 0x1F5};
    for (int jacket = 0; jacket < 2; jacket++) {
        for (int where = 0; where < 3; where++) {
            s32 list[9] = {0};
            memset(vram, 0, sizeof vram);
            port_rival_set(0, where == 2 ? BOSS : 0);
            CHECK(port_rival_wear(where & 1, where == 2 ? 1 : 4, jacket, 0) == (where == 2));
            if (where == 2)
                port_rival_racers(list);
            else
                CHECK(port_rival_model(where, own_model) == own_model);
            CHECK(read(jacket ? "\\DATA\\CHR\\FR\\FBD3\\BOSS1.FBD;1" : "\\DATA\\CHR\\FR\\FBD3\\BOSS0.FBD;1") == GUEST_CLOTHES);
            CHECK(!memcmp(&vram[line[where]][0x300], file + 0x14, 0x200));
            for (int y = 0; y < SKIN_H; y++)
                CHECK(!memcmp(&vram[y][at[where]], file + 0x414 + y * SKIN_W * 2, SKIN_W * 2));
        }
        memset(vram, 0, sizeof vram);
        port_boss_award(jacket); /* chosen[0] is Boss */
        CHECK((looks(0x2C0, 256, 0x1E4) > 1000) == (jacket == 1) && vram[0x1E4][0x300 + 1] != 0);
        port_guest_dress(4, jacket);
        CHECK((looks(0x280, 256, 0x1E4) > 1000) == (jacket == 1));
        CHECK(!memcmp(&vram[300][0x280], &vram[300][0x2C0], 128));
        port_rival_set(0, 0);
        memset(vram, 0, sizeof vram);
        port_boss_award(jacket);
        CHECK(vram[300][0x2C0] == 0);
        /* no other rider gets them */
        port_rival_wear(0, 5, jacket, 0);
        port_rival_model(0, own_model);
        CHECK(vram[10][0x240] == 0);
    }
}

int main(void)
{
    static u8 picture[0x20000]; /* the results' pictures, for the names */
    static const char *const effects[2] = {"\\DATA\\EFFECT\\EFCT_SBC.FBD;1", "\\DATA\\EFFECT\\EFCT_S1.FBD;1"};
    for (int i = 0; i < 2; i++) {
        CHECK(cd_read_file(effects[i], picture, sizeof picture) > 0);
        const u16 *h = (const u16 *)(void *)picture + 2;
        gpu_load(h[0], h[1], h[2], h[3], h + 8);
        gpu_load(h[4], h[5], h[6], h[7], h + 8 + h[2] * h[3]);
    }
    check_guests();
    check_boss();
    check_suits();
    check_awards();
    static const struct { const char *path; int player, boards; } models[] = {
        {"\\DATA\\CHR\\FR\\1P\\FRM1.PMD;1", 0, 40},  {"\\DATA\\CHR\\FR\\2P\\FRM1.PMD;1", 1, 40},
        {"\\DATA\\CHR\\FR\\1P\\FRM2.PMD;1", 0, 48},  {"\\DATA\\CHR\\VS\\2P\\VSM2.PMD;1", 1, 48},
        {"\\DATA\\CHR\\VS\\1P\\VSFM1.PMD;1", 0, 48}, {"\\DATA\\CHR\\FR\\2P\\FRFM1.PMD;1", 1, 48},
    };
    CHECK(port_rival_names(0x3C0, 0x140, 0x300, 0x1D0) == 1);
    CHECK(port_rival_model(0, file) == file && port_rival_skills(0) == NULL && port_rival_look(4) == 4);

    for (int r = FIRST; r <= LAST; r++) {
        int me = port_rival_base(r);
        port_rival_set(0, r);
        port_rival_set(1, r);
        CHECK(port_rival(0) == r && port_rival_skills(1) != NULL);
        CHECK(port_rival_look(me) == r && port_rival_look(r) == me && port_rival_look(7) == 7);

        check_clothes(r);
        u8 *m = port_rival_show(r);
        CHECK(m != NULL);
        if (m)
            check_menu(m);
        movies = r != LAST;
        port_rival_portrait(r);

        u8 mark[2] = {9, 9}, uv[4];
        u16 page = 0;
        CHECK(port_rival_face(mark, 0, uv, &page) == 0);
        port_rival_mark(mark);
        for (int menu = 0; menu < 3; menu++) {
            CHECK(port_rival_face(mark, menu, uv, &page) == r);
            int clut = half(uv + 2), many = 0;
            for (int i = 0; i < 16; i++)
                many += vram[clut >> 6][(clut & 63) * 16 + i] >> 15;
            CHECK(many == 16 && uv[0] <= 240 && uv[1] <= 240 && page < 32);
        }
        for (int i = 0; i < 6; i++) {
            CHECK(read(models[i].path) > 0);
            m = port_rival_model(models[i].player, file);
            CHECK(m != file);
            check_model(m, FINE_SIZE, 9, models[i].player ? 0x1F4 : 0x1ED, models[i].boards);
        }

        char pack[] = "\\DATA\\CHR\\PLAYER0.DAT;1";
        s32 list[9] = {0}, was;
        pack[16] = (char)('0' + me);
        CHECK(read(pack) > 0);
        for (int i = 1; i < 9; i++)
            list[i] = (s32)(uptr)(file + 4 * word(file + 4 * i));
        was = list[8];
        port_rival_racers(list);
        CHECK(list[8] == was);
        check_model(rt_ptr((u32)list[me + 1], 4), FINE_SIZE, skin_x[r] / 64, skin_colours[r], 24);
        CHECK(word(rt_ptr((u32)list[r + 1], 4)) == 0x42);
    }
    port_rival_set(0, 10);
    u8 none[2] = {'R', 5};
    port_rival_mark(none);
    CHECK(none[0] == 0 && none[1] == 0);
    CHECK(port_rival(0) == 0);
    FILE *f = fopen("build/rivaltest/vram.bin", "wb"); /* to look at */
    if (f) {
        fwrite(vram, 1, sizeof vram, f);
        fclose(f);
    }
    printf("%d wrong\n", wrong);
    return wrong != 0;
}

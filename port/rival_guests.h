/* Boss, Gray and Snowman in the competition (part of rivals.c). The PS1 has them only in the other modes. There
 * they are riders 4 to 6, but in the competition those are rivals; so like a rival each counts as one of the first
 * riders, and port_rival(0) tells who it is: 7 to 9. Boss is the last of the eight riders of the competition, and he
 * and Jin change places. Gray and Snowman ride instead of Yaggi. Their models and clothes are those of free ride.
 * The names of Gray and Snowman for the results are made of the letters of other names and words. */
enum { GUEST_MODEL = 0x9600, GUEST_CLOTHES = 0x14 + 0x400 + SKIN_W * SKIN_H * 2, MOVES_SIZE = 0x14400 };

static const char *const guest_files[GUESTS][2] = {
    {"\\DATA\\CHR\\FR\\1P\\BOSS.PMD;1", NULL},
    {"\\DATA\\CHR\\FR\\1P\\GRAY.PMD;1", "\\DATA\\CHR\\FR\\FBD3\\GRAY0.FBD;1"},
    {"\\DATA\\CHR\\FR\\1P\\SNOW.PMD;1", "\\DATA\\CHR\\FR\\FBD3\\SNOW0.FBD;1"},
};

/* Boss has two clothes: his skin with its drawings, and the skeleton of the competition. Both are pictures for the same
 * places. In free ride the PS1 has the skeleton only for player 2; the menu has no picture of it, but the awards
 * have one for the same model, and they have none of the other. So each gets what it lacks from the other's file. */
static const char *const boss_clothes[2] = {"\\DATA\\CHR\\FR\\FBD3\\BOSS0.FBD;1", "\\DATA\\CHR\\FR\\FBD3\\BOSS1.FBD;1"};

/* Clothes of Boss for a race, jacket 1 the skeleton, over those loaded */
static void boss_wear(int jacket, int x, int cy)
{
    static u16 *clothes;
    if (!clothes)
        clothes = big_buffer(GUEST_CLOTHES);
    if (cd_read_file(boss_clothes[jacket == 1], (u8 *)clothes, GUEST_CLOTHES) != GUEST_CLOTHES)
        return;
    gpu_load(0x300, cy, 256, 2, clothes + 10);
    gpu_load(x, 0, SKIN_W, SKIN_H, clothes + 10 + 0x200);
}

/* The same for the model of the menu and the awards: n 0 and 1 the clothes of Boss, 2 Gray, 3 Snowman. x: the column */
static void guest_dress(int n, int x)
{
    enum { SHEET = 0x2C0, SHEET_X = 0x140, FILE_SIZE = 0x14 + SHEET * 512 * 2, W = 64 };
    static const struct { const char *file; s16 x, y, line; } from_of[4] = {
        {"\\TITLE\\MAIN_SEL.FBD;1", 0x280, 256, 0x1E4}, {"\\ENDING\\ENDING.FBD;1", 0x2C0, 256, 0x1E4},
        {"\\TITLE\\MAIN_SEL.FBD;1", 0x2C0, 256, 0x1E5}, {"\\TITLE\\MAIN_SEL.FBD;1", 0x1C0, 0, 0x1DA}};
    static u16 (*kept[4])[W]; /* 256 lines, then the colours in four */
    if (!kept[n]) {
        u16 *sheet = malloc(FILE_SIZE), *from = sheet + 10;
        if (!sheet || cd_read_file(from_of[n].file, (u8 *)sheet, FILE_SIZE) < FILE_SIZE) {
            free(sheet);
            return;
        }
        kept[n] = big_buffer(260 * sizeof *kept[n]);
        for (int y = 0; y < 256; y++)
            memcpy(kept[n][y], from + (from_of[n].y + y) * SHEET + from_of[n].x - SHEET_X, W * 2);
        memcpy(kept[n][256], from + from_of[n].line * SHEET + 0x300 - SHEET_X, 256 * 2);
        free(sheet);
    }
    gpu_load(x, from_of[n].y, W, 256, kept[n][0]);
    gpu_load(0x300, from_of[n].line, 256, 1, kept[n][256]);
    port_own_clothes_guest(x, from_of[n].y, from_of[n].line); /* HD pictures */
}

/* who: 4 Boss, 5 Gray, 6 Snowman */
void port_guest_dress(s32 who, s32 jacket) { guest_dress(who == 4 ? jacket == 1 : who - 3, who == 4 ? 0x280 : who == 5 ? 0x2C0 : 0x1C0); }

/* The awards, if the player is Boss */
void port_boss_award(s32 jacket)
{
    if (chosen[0] == BOSS)
        guest_dress(jacket == 1, 0x2C0);
}

/* The abilities of free ride (g_RiderSkills of src/ovl/free.c) */
static u32 guest_skills[GUESTS][4] = {
    {0x1400, 0x1400, 0x000BFFA5, 0x006F0000},
    {0x1400, 0x2200, 0x001DFF78, 0x00680000},
    {0x0C00, 0x0800, 0x00050000, 0x00760000},
};

/* Gray and Snowman have a board of their own: its kind in the results (the special ones of the first and the last
   style are the most like theirs), and its line in the table of speeds. -1: another rider */
s32 port_guest_board(void) { return chosen[0] == GRAY_RIDER ? 3 : chosen[0] == SNOWMAN ? 11 : -1; }
s32 port_guest_speeds(void) { return chosen[0] == GRAY_RIDER ? 12 : chosen[0] == SNOWMAN ? 13 : -1; }
/* Gray is smaller than the others: 4096 = the size of all others */
s32 port_guest_size(void) { return chosen[0] == GRAY_RIDER ? 0xC00 : 0x1000; }

/* The model and the clothes of guest r for a race: the clothes to column x, colours in line cy, the picture of the
   board in column board and its colours in line board_cy. NULL: a file is missing */
static u8 *guest_model(int r, int x, int cy, int board, int board_cy)
{
    static u16 *clothes;
    u8 *m = (u8 *)room[0]; /* a rival's: a player has either */
    const u8 *t = m + 16;
    if (!clothes)
        clothes = big_buffer(GUEST_CLOTHES);
    if (cd_read_file(guest_files[r - BOSS][0], m, GUEST_MODEL) <= 0 ||
        cd_read_file(r == BOSS ? boss_clothes[worn[0][0] == 1] : guest_files[r - BOSS][1], (u8 *)clothes, GUEST_CLOTHES) != GUEST_CLOTHES)
        return NULL;
    gpu_load(0x300, cy, 256, 2, clothes + 10);
    gpu_load(x, 0, SKIN_W, SKIN_H, clothes + 10 + 0x200);
    for (u32 part = 0; part < word(m + 12); part++, t += 4 + 4 * word(t))
        for (u32 g = 0; g < word(t); g++) {
            u8 *p = m + (word(t + 4 + 4 * g) & ~3u);
            u32 head = word(p);
            const Face *f = &faces[head >> 16 & 7];
            int corner = head >> 16 & 8 ? 4 : 8;
            p += 4;
            for (u32 i = 0; i < (head & 0xFFFF) && f->code & 4; i++, p += 2 * f->size + corner * f->corners)
                for (int j = 0; j < 2; j++) {
                    u8 *q = p + j * f->size;
                    int line = half(q + 14) >> 6, worn_here = line == 0x1ED || line == 0x1EE;
                    int to = worn_here ? cy + line - 0x1ED : line == 0x1EF ? board_cy : line;
                    u16 colours = (u16)((half(q + 14) & 0x3F) | to << 6);
                    u16 page = (u16)((half(q + 14 + f->step) & ~0x1F) | (worn_here ? x : board) / 64);
                    for (int k = 0; worn_here && k < f->corners; k++)
                        q[12 + k * f->step] = (u8)(q[12 + k * f->step] + x % 64 * 4);
                    memcpy(q + 14, &colours, 2);
                    memcpy(q + 14 + f->step, &page, 2);
                    /* the edge of the board has a picture that the race of eight has not: no edge there */
                    for (int k = 1; line == 0x1F0 && board != 0x200 && k < f->corners; k++)
                        memcpy(p + 2 * f->size + corner * k, p + 2 * f->size, (size_t)corner);
                }
        }
    return m;
}

/* Snowman's movements, in place of those of the others; anew for each race, as the game changes them. NULL: the
   player is not Snowman */
u8 *port_guest_moves(void)
{
    u8 *moves = (u8 *)room[1]; /* player 2 has no rival here. The game has addresses of 32 bits: no big_buffer */
    if (chosen[0] != SNOWMAN)
        return NULL;
    return cd_read_file("\\DATA\\CHR\\TOD_SM.DAT;1", moves, MOVES_SIZE) > 0 ? moves : NULL;
}

/* Which of its movements is the game's number i (g_AnimationOrder2nd, which the race of eight has not) */
static const u8 guest_order[101] = {
    1, 1, 2, 3, 4, 5, 6, 7, 8, 7, 9, 10, 9, 10, 7, 8, 9, 10, 4, 5, 11, 12, 13, 14, 15, 16,
    17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 4, 4, 2, 3, 4, 5, 6, 33, 34, 33,
    9, 10, 9, 10, 33, 34, 9, 10, 4, 5, 44, 45, 46, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26,
    27, 28, 30, 29, 32, 31, 4, 4, 40, 41, 42, 43, 38, 39, 38, 39, 38, 39, 35, 36, 37, 36, 37,
};

u8 *port_guest_order(void) { return (u8 *)(uptr)guest_order; }

/* ---- the results ---------------------------------------------------------- */
enum { SHEET_W = 768, LETTER_H = 12, PLATE_X = 0x140, PLATE_Y = 384, PLATES_W = 128 };
/* A letter in the picture at (0x140, 256): its corner there, and its sides, which lean: at the top and the bottom */
typedef struct { s16 x, y; float left, left_low, right, right_low; } Letter;
enum { L_Y, L_A, L_G, L_R, L_N, L_S, L_O };
static const Letter letters[] = {
    {464, 160, 0, 0, 10, 5.5f}, {464, 160, 10, 5.5f, 16, 14}, {464, 160, 16, 14, 24.5f, 24},
    {200, 192, 5, 5, 17, 17.5f}, {448, 100, 14, 10, 24, 21}, {344, 176, 32.5f, 29.5f, 40, 38}, {344, 176, 13, 10, 24, 20.5f},
};
/* size: how wide, 0 the end */
typedef struct { int letter; float x, size; } Placed;
static const struct { int x, w; Placed at[6]; } plates[2] = {
    {0, 44, {{L_G, 1, 1}, {L_R, 11, 1}, {L_A, 22, 1}, {L_Y, 32, 1}}},
    {48, 56, {{L_S, 0, 0.72f}, {L_N, 6.6f, 0.72f}, {L_O, 14, 0.72f}, {L_A, 41.6f, 0.72f}, {L_N, 47.6f, 0.72f}}},
};
static const float written_wm[][3] = { /* brushed: no word there has a W or M that fits */
    {24.2f, 1.6f, 0.9f}, {24, 5.5f, 1.2f}, {24.4f, 9.8f, 1.1f}, PEN_UP, {24.6f, 9.6f, 0.9f}, {26.2f, 6.4f, 0.9f}, {27.4f, 3.4f, 0.8f}, PEN_UP,
    {27.4f, 3.4f, 0.9f}, {27.6f, 6.4f, 1}, {28, 9.8f, 1.1f}, PEN_UP, {28.2f, 9.6f, 0.9f}, {30, 5.6f, 1}, {31.6f, 1.6f, 0.9f}, PEN_UP,
    {32.2f, 10, 0.9f}, {33.2f, 5.6f, 1.1f}, {34.4f, 1.8f, 1}, PEN_UP, {34.6f, 2, 0.9f}, {35.4f, 5, 1}, {36.2f, 8, 0.9f}, PEN_UP,
    {36.2f, 8, 0.8f}, {37.8f, 4.8f, 0.9f}, {39.2f, 1.8f, 1}, PEN_UP, {39.2f, 2, 1}, {39.4f, 6, 1.2f}, {39.6f, 10, 1}, PEN_UP, PEN_UP,
};

static void draw_plates(void)
{
    static u16 (*sheet)[SHEET_W / 4];
    u16 colours[16], out[LETTER_H][PLATES_W / 4];
    int clear = 0;
    if (!sheet)
        sheet = big_buffer(256 * sizeof *sheet);
    gpu_store(0x140, 256, SHEET_W / 4, 256, sheet[0]);
    gpu_store(0x370, 0x1D1, 16, 1, colours);
    for (int i = 0; i < 16; i++)
        clear = colours[i] ? clear : i;
    memset(out, 0, sizeof out);
    for (int i = 0; i < PLATES_W * LETTER_H; i++) {
        int x = i % PLATES_W, y = i / PLATES_W, n = x >= plates[1].x, px = x - plates[n].x, best = clear;
        Ink ink = n ? brushed(written_wm, (float)px, (float)y) : (Ink){0, 0};
        float least = 99;
        for (const Placed *l = plates[n].at; l->size > 0 && px < plates[n].w; l++) {
            const Letter *a = &letters[l->letter];
            float low = (float)y / (LETTER_H - 1), left = a->left + (a->left_low - a->left) * low;
            float right = a->right + (a->right_low - a->right) * low;
            Ink sum = {0, 0};
            for (int k = 0; k < 8; k++) {
                float from = ((float)px + ((float)k + 0.5f) / 8 - l->x) / l->size + a->left_low;
                if (from < left - 0.5f || from >= right + 0.5f)
                    continue;
                int u = a->x + (int)from;
                u16 c = colours[sheet[a->y + y][u / 4] >> u % 4 * 4 & 15];
                sum.light += c ? (float)(c & 31) : 0;
                sum.there += c ? 1 : 0;
            }
            if (sum.there >= 4 && (ink.there < 0.5f || sum.light / sum.there > ink.light))
                ink = (Ink){sum.light / sum.there, 1};
        }
        for (int c = 0; c < 16 && ink.there >= 0.5f; c++) {
            float far = (float)(colours[c] & 31) - ink.light;
            if (colours[c] && far * far < least) {
                least = far * far;
                best = c;
            }
        }
        out[y][x / 4] |= (u16)(best << x % 4 * 4);
    }
    gpu_load(PLATE_X, PLATE_Y, PLATES_W / 4, LETTER_H, out[0]);
}

/* The name of rider who in the results: 10 bytes, u and v, then width, height, colours and page as 2 bytes each.
   own: those of the competition's eight riders */
u8 *port_rival_plate(s32 who, void *own)
{
    static u16 plate[5];
    int n = chosen[0] - GRAY_RIDER;
    if (n < 0 || who != port_rival_base(chosen[0]))
        return (u8 *)own + 10 * port_rival_look(who);
    plate[0] = (u16)(plates[n].x | (PLATE_Y - 256) << 8);
    plate[1] = (u16)plates[n].w;
    plate[2] = LETTER_H;
    plate[3] = 0x7477;
    plate[4] = 0x10 | PLATE_X / 64;
    return (u8 *)plate;
}

/* ---- the awards ----------------------------------------------------------- */
/* The awards have Boss, but not Gray and Snowman: they get their models and movements of the menu, in a file like
   those there: the model, then four movements. Their pictures are in the menu's big picture, and go where Yaggi's
   are. NULL: another rider, or a file is missing */
u32 *port_guest_award(void)
{
    enum { AWARD = 0x9000, PICTURE_W = 0x2C0, PICTURE_X = 0x140, PICTURE_SIZE = 0x14 + PICTURE_W * 512 * 2 };
    static const struct { u8 model, waits, waves; s16 x, y, cy; } from[2] = {{42, 40, 41, 0x2C0, 256, 0x1E5}, {45, 43, 44, 0x1C0, 0, 0x1DA}};
    u32 *file = room[1]; /* as in port_guest_moves */
    static u16 (*points)[64];
    u32 at = 8;
    int n = chosen[0] - GRAY_RIDER;
    u8 *picture;
    if (n < 0 || !get(&menu_models, "\\TITLE\\CHR.DAT;1", MENU_SIZE) || !(picture = malloc(PICTURE_SIZE)))
        return NULL;
    if (cd_read_file("\\TITLE\\MAIN_SEL.FBD;1", picture, PICTURE_SIZE) != PICTURE_SIZE) {
        free(picture);
        return NULL;
    }
    if (!points)
        points = big_buffer(256 * sizeof *points);
    for (int y = 0; y < 256; y++)
        memcpy(points[y], picture + 0x14 + 2 * ((from[n].y + y) * PICTURE_W + from[n].x - PICTURE_X), sizeof points[y]);
    gpu_load(0x200, 0, 64, 256, points[0]);
    memcpy(points, picture + 0x14 + 2 * (from[n].cy * PICTURE_W + 0x300 - PICTURE_X), 256 * 2);
    gpu_load(0x300, 0x1DC, 256, 1, points[0]);
    free(picture);

    const u8 list[5] = {from[n].model, from[n].waits, from[n].waves, from[n].waves, from[n].waves};
    for (int i = 0; i < 5; i++) {
        u32 start = word(menu_models + 4 * list[i]), end = word(menu_models + 4 * (list[i] + 1));
        if (list[i] == 45) /* the last one of the file */
            end = start + 0x3108 / 4;
        if (i > 2) {
            file[1 + i] = file[3];
            continue;
        }
        if (at + end - start > AWARD / 4)
            return NULL;
        file[1 + i] = at;
        memcpy(file + at, menu_models + 4 * start, 4 * (size_t)(end - start));
        at += end - start;
    }
    u8 *parts = (u8 *)(file + file[1] + 3);
    for (u32 i = 0; i < word(parts - 4); i++) {
        u8 *p = parts + word(parts + 28 * i + 16);
        for (u32 j = word(parts + 28 * i + 20); j > 0; j--, p += 4 + 4 * p[1]) {
            u16 colours = 0x1DC << 6 | 0x30, page = (u16)((half(p + 10) & ~0x1F) | 0x200 / 64);
            if (!(p[3] & 4))
                continue;
            memcpy(p + 6, &colours, 2);
            memcpy(p + 10, &page, 2);
        }
    }
    return file;
}

/* The menu's figures are bigger than those of the awards, look the other way and stand lower */
void port_guest_award_place(s16 (*m)[3], s32 *t)
{
    enum { SMALLER = 614 }; /* of 4096, as in the files there */
    for (int i = 0; i < 3; i++) {
        t[i] -= m[i][1] * (chosen[0] == GRAY_RIDER ? 440 : 472) >> 12;
        for (int j = 0; j < 3; j++)
            m[i][j] = (s16)(m[i][j] * (j == 1 ? SMALLER : -SMALLER) >> 12);
    }
}

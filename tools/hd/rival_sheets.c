/* Writes each rival's race picture in every jacket and trousers as port/rivals.c makes it (port_rival_sheet): the
 * points, then the colours. For tools/hd/make_hd.py, which builds it with tools/port/rivaltest.c (the game's code
 * without the game) and runs it where the folder disc has the disc's files: rival_sheets OUT_FOLDER */
#define main rivaltest_main
#include "../port/rivaltest.c"
#undef main

int main(int argc, char **argv)
{
    static u16 p[SKIN_W * SKIN_H], colours[0x200];
    if (argc < 2)
        return 2;
    for (int k = FIRST; k <= LAST; k++)
        for (int j = 0; j < CLOTHES; j++)
            for (int t = 0; t < CLOTHES; t++) {
                char name[400];
                if (!port_rival_sheet(k, j, t, p, colours))
                    return 1;
                snprintf(name, sizeof name, "%s/rival%d_%d%d.bin", argv[1], k, j, t);
                FILE *f = fopen(name, "wb");
                if (!f)
                    return 1;
                fwrite(p, 2, SKIN_W * SKIN_H, f);
                fwrite(colours, 2, 0x200, f);
                fclose(f);
            }
    return 0;
}

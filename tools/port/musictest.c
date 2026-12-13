/* Test of the playlist (port/music.c, music_window.c) without the game: plays the files that are named, and
 * makes a picture of the window. See musictest.sh */
#include "runtime.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "music.h"

const OverlayInfo *rt_current_overlay(void)
{
    static const OverlayInfo race = {.name = "free"};
    return &race;
}
int sound_has_track(int track) { return track == 4 || track == 5; }
int sound_read_track(int track, u32 sector, void *out) /* half a second: a sound of 100 * track a second */
{
    s16 *p = out;
    if (!sound_has_track(track) || sector >= 150 + 38)
        return 0;
    for (u32 i = 0; i < 588; i++)
        p[i * 2] = p[i * 2 + 1] = (s16)(8000 * sin(((sector - 150) * 588 + i) * 6.283185307 * 100 * track / 44100));
    return 1;
}
void sound_hold(int on) { (void)on; }
void sound_list_changed(void) {}
void setting_changed(const int *value) { (void)value; }

/* how often a second it goes up through 0, from what is ready */
static void hear(const char *what, double seconds)
{
    s32 before = 0, top = 0;
    int ups = 0, n = (int)(seconds * 44100), idle = 0;
    for (int i = 0; i < n;) {
        s32 l = 0x7FFFFF, r = 0;
        if (!music_next(&l, &r)) {
            printf("%-34s cannot be played\n", what);
            return;
        }
        if (l == 0x7FFFFF) { /* nothing ready */
            if (++idle > 3000)
                break;
            Sleep(1);
            continue;
        }
        l -= 0x7FFFFF;
        if (l < -1000) /* not the noise in an encoder's silence */
            before = l;
        if (l > 1000) {
            ups += before < 0;
            before = l;
        }
        top = abs(l) > top ? abs(l) : top;
        i++;
    }
    printf("%-34s %5.0f Hz, as loud as %d\n", what, ups / seconds, (int)top);
}

static void picture(HWND w, const char *path)
{
    RECT r;
    GetWindowRect(w, &r);
    int wide = r.right - r.left, high = r.bottom - r.top;
    BITMAPINFO b = {{sizeof b.bmiHeader, wide, -high, 1, 32, BI_RGB, 0, 0, 0, 0, 0}, {{0}}};
    void *bits;
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP m = CreateDIBSection(dc, &b, DIB_RGB_COLORS, &bits, NULL, 0);
    SelectObject(dc, m);
    PrintWindow(w, dc, 2);
    GdiFlush();
    BITMAPFILEHEADER h = {0x4D42, 54 + (DWORD)(wide * high * 4), 0, 0, 54};
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    fwrite(&h, 1, 14, f);
    fwrite(&b.bmiHeader, 1, 40, f);
    fwrite(bits, 4, (size_t)(wide * high), f);
    fclose(f);
}

static DWORD WINAPI press(LPVOID arg) /* what a player would do in the window */
{
    HWND w = NULL;
    (void)arg;
    for (int i = 0; i < 100 && !(w = FindWindowA("cb2_music", NULL)); i++)
        Sleep(50);
    Sleep(700);
    SendMessageA(GetDlgItem(w, 107), BM_CLICK, 0, 0); /* play this list in races */
    picture(w, "window.bmp");
    SendMessageA(GetDlgItem(w, 106), BM_CLICK, 0, 0); /* done */
    return 0;
}

int main(int argc, char **argv)
{
    static Song list[MAX_SONGS];
    wchar_t path[1024];
    int n = 0;
    setvbuf(stdout, NULL, _IONBF, 0);
    music_init();
    printf("%d songs at first\n", music_get_list(list));
    for (int i = 1; i < argc; i++) {
        MultiByteToWideChar(CP_ACP, 0, argv[i], -1, path, 1024);
        Song s = {path, 0, 1};
        music_preview(&s);
        hear(argv[i], 0.9);
        list[n++] = (Song){_wcsdup(path), 0, 1};
    }
    music_preview(NULL);
    list[n++] = (Song){NULL, 4, 1};
    list[n++] = (Song){NULL, 5, 0};
    opt_playlist = 1;
    music_set_list(list + n - 2, 2);
    printf("takes 4: %d, the finish: %d\n", music_takes(4), music_takes(17));
    music_start(0);
    hear("track 4, over and over", 1.5);
    list[n - 1].on = 1;
    music_set_list(list, n);
    opt_playlist = 0;
    music_window_open(NULL);
    CreateThread(NULL, 0, press, NULL, 0, NULL);
    music_window_wait();
    printf("after the window: in races %d, %d songs\n", opt_playlist, music_get_list(list));
    return 0;
}

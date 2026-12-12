/* Platform layer (Windows): window, picture, keyboard, frame timing.
 *
 * Keys: arrows = d-pad, Z = cross, X = circle, A = square, S = triangle,
 *       Enter = start, Space = select, Q/W = L1/R1, 1/2 = L2/R2, Esc = quit.
 * Environment: CB2_HEADLESS=1 (no window), CB2_FAST=1 (no 60 fps limit),
 *       CB2_FRAMES=n (stop after n frames), CB2_SHOT=n[,n...] (save frame n as
 *       build/port/shot_n.bmp). */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include "runtime.h"
#include <stdio.h>
#include <stdlib.h>

void rt_dump_trace(void);
void gpu_display(u32 *out, int *w, int *h);
extern u16 rt_pad_buttons;

void (*rt_exit_hook)(void); /* set by tools/port/cover.c */
static volatile unsigned frames;
static int headless, fast;
static HWND wnd;
static u32 pixels[640 * 480];
static int pic_w = 320, pic_h = 240;

/* ---- watchdog: if no frame finishes for 5 seconds, show where the code is --- */
static DWORD WINAPI watchdog(LPVOID arg)
{
    unsigned last = ~0u;
    int still = 0;
    (void)arg;
    for (;;) {
        Sleep(1000);
        if (frames == last) {
            if (++still == 5) {
                fprintf(stderr, "watchdog: no frame for 5 seconds (frame %u)\n", frames);
                rt_dump_trace();
                if (getenv("CB2_DUMP")) {
                    FILE *d = fopen(getenv("CB2_DUMP"), "wb");
                    if (d) {
                        fwrite(rt_ram, 1, RAM_SIZE, d);
                        fclose(d);
                    }
                }
                ExitProcess(2);
            }
        } else {
            still = 0;
            last = frames;
        }
    }
    return 0;
}

static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_CLOSE:
    case WM_DESTROY:
        ExitProcess(0);
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE)
            ExitProcess(0);
        break;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);
        BITMAPINFO bi = {0};
        bi.bmiHeader.biSize = sizeof bi.bmiHeader;
        bi.bmiHeader.biWidth = pic_w;
        bi.bmiHeader.biHeight = -pic_h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        StretchDIBits(dc, 0, 0, rc.right, rc.bottom, 0, 0, pic_w, pic_h, pixels, &bi,
                      DIB_RGB_COLORS, SRCCOPY);
        EndPaint(h, &ps);
        return 0;
    }
    }
    return DefWindowProcA(h, msg, wp, lp);
}

void plat_init(void)
{
    headless = getenv("CB2_HEADLESS") != NULL;
    fast = getenv("CB2_FAST") != NULL || headless;
    if (!getenv("CB2_NO_WATCHDOG"))   /* for long tests inside one frame */
        CreateThread(NULL, 0, watchdog, NULL, 0, NULL);
    if (headless)
        return;
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = wndproc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.lpszClassName = "cb2";
    wc.hCursor = LoadCursorA(NULL, (LPCSTR)IDC_ARROW);
    RegisterClassA(&wc);
    RECT r = {0, 0, 960, 720};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    wnd = CreateWindowA("cb2", "Cool Boarders 2 (native)", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                        CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, NULL,
                        NULL, wc.hInstance, NULL);
}

static void save_bmp(const char *path)
{
    FILE *f = fopen(path, "wb");
    if (!f)
        return;
    u32 size = 54 + pic_w * pic_h * 4;
    u8 h[54] = {'B', 'M'};
    memcpy(h + 2, &size, 4);
    h[10] = 54;
    h[14] = 40;
    s32 w = pic_w, hh = -pic_h;
    memcpy(h + 18, &w, 4);
    memcpy(h + 22, &hh, 4);
    h[26] = 1;
    h[28] = 32;
    fwrite(h, 1, 54, f);
    fwrite(pixels, 4, (size_t)pic_w * pic_h, f);
    fclose(f);
}

/* CB2_INPUT=frame:button,frame:button,...  presses a button for 6 frames from
   that frame on, frame-frame:button holds it (for testing without a keyboard).
   Buttons: select start up right
   down left l2 r2 l1 r1 triangle circle cross square */
static void scripted_input(void)
{
    static const char *names[16] = {"select", "", "", "start", "up", "right", "down", "left",
                                    "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square"};
    const char *e = getenv("CB2_INPUT");
    if (!e)
        return;
    char buf[4096], *tok, *save;
    snprintf(buf, sizeof buf, "%s", e);
    for (tok = strtok_r(buf, ",", &save); tok; tok = strtok_r(NULL, ",", &save)) {
        char *colon = strchr(tok, ':');
        if (!colon)
            continue;
        unsigned f = (unsigned)atoi(tok);
        char *to = strchr(tok, '-');
        if (frames < f || frames >= (to && to < colon ? (unsigned)atoi(to + 1) : f + 6))
            continue;
        for (int i = 0; i < 16; i++)
            if (names[i][0] && !strcmp(colon + 1, names[i]))
                rt_pad_buttons &= ~(1u << i);
    }
}

/* CB2_POKE=frame:addr=value,... writes a word into the game's memory (tests) */
static void poke_script(unsigned frames)
{
    static const char *e;
    static int init;
    if (!init) { e = getenv("CB2_POKE"); init = 1; }
    for (const char *t = e; t && *t; t = strchr(t, ','), t = t ? t + 1 : NULL) {
        unsigned f, a, v;
        if (sscanf(t, "%u:%x=%x", &f, &a, &v) == 3 && f == frames && a >= 0x80000000u && a < 0x80200000u)
            *(u32 *)(uintptr_t)a = v;
    }
}

/* Game controllers. PlayStation 4 and 5 pads (and most others) come through winmm,
   Xbox pads through XInput. A file controller.txt with lines like "cross 1" gives other
   button numbers for winmm, for adapters of old pads; it may also say "show 1" to print
   the number of each button pressed. Buttons have the bits of the PS1 pad, pressed = 1 */
static int pad_map[16] = {8, 10, 11, 9, -1, -1, -1, -1, 6, 7, 4, 5, 3, 2, 1, 0};

static void controller_file(int *show)
{
    static const char *names[16] = {"select", "l3", "r3", "start", "", "", "", "",
                                    "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square"};
    FILE *f = fopen("controller.txt", "r");
    char name[32];
    int n;
    if (!f)
        return;
    while (fscanf(f, "%31s %d", name, &n) == 2) {
        if (!strcmp(name, "show"))
            *show = n;
        for (int i = 0; i < 16; i++)
            if (names[i][0] && !strcmp(name, names[i]))
                pad_map[i] = n;
    }
    fclose(f);
}

static u16 stick(int x, int y) /* -100 to 100, y down */
{
    return (x < -50 ? 1 << 7 : 0) | (x > 50 ? 1 << 5 : 0) | (y < -50 ? 1 << 4 : 0) | (y > 50 ? 1 << 6 : 0);
}

static u16 read_xinput(int *found)
{
    typedef struct { DWORD packet; WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; } State;
    static DWORD (WINAPI *get)(DWORD, State *);
    static int init, wait;
    /* PS1 bit of each XInput button: up down left right start back L3 R3 LB RB - - A B X Y */
    static const signed char bit[16] = {4, 6, 7, 5, 3, 0, 1, 2, 10, 11, -1, -1, 14, 13, 15, 12};
    State st;
    u16 b = 0;
    if (!init) {
        HMODULE m = LoadLibraryA("xinput1_4.dll");
        if (!m)
            m = LoadLibraryA("xinput9_1_0.dll");
        if (m)
            get = (DWORD (WINAPI *)(DWORD, State *))(void *)GetProcAddress(m, "XInputGetState");
        init = 1;
    }
    *found = 0;
    if (!get || (wait > 0 && wait--))
        return 0;
    for (DWORD i = 0; i < 4; i++) {
        if (get(i, &st) != 0)
            continue;
        *found = 1;
        for (int k = 0; k < 16; k++)
            if (bit[k] >= 0 && (st.buttons >> k & 1))
                b |= 1u << bit[k];
        if (st.lt > 60)
            b |= 1 << 8;
        if (st.rt > 60)
            b |= 1 << 9;
        return b | stick(st.lx / 328, -st.ly / 328);
    }
    wait = 120; /* asking for a missing pad is slow: again in two seconds */
    return 0;
}

static u16 read_controller(void)
{
    static int init, show, id = -1, wait;
    static DWORD shown;
    JOYINFOEX j;
    JOYCAPSA c;
    int found;
    u16 b = read_xinput(&found);
    if (!init) {
        controller_file(&show);
        init = 1;
    }
    if (found)
        return b;
    memset(&j, 0, sizeof j);
    j.dwSize = sizeof j;
    j.dwFlags = JOY_RETURNBUTTONS | JOY_RETURNPOV | JOY_RETURNX | JOY_RETURNY;
    if (id < 0) {
        if (wait > 0 && wait--)
            return 0;
        for (UINT i = 0; i < 16 && id < 0; i++)
            if (joyGetPosEx(i, &j) == JOYERR_NOERROR)
                id = (int)i;
        wait = 120;
        if (id < 0)
            return 0;
        memset(&c, 0, sizeof c);
        joyGetDevCapsA((UINT)id, &c, sizeof c);
        fprintf(stderr, "controller %d: %04X:%04X, %u buttons\n", id, c.wMid, c.wPid, c.wNumButtons);
    } else if (joyGetPosEx((UINT)id, &j) != JOYERR_NOERROR) {
        id = -1; /* unplugged */
        return 0;
    }
    if (show && j.dwButtons & ~shown)
        for (int k = 0; k < 32; k++)
            if ((j.dwButtons & ~shown) >> k & 1)
                fprintf(stderr, "controller button %d\n", k);
    shown = j.dwButtons;
    for (int k = 0; k < 16; k++)
        if (pad_map[k] >= 0 && pad_map[k] < 32 && (j.dwButtons >> pad_map[k] & 1))
            b |= 1u << k;
    if (j.dwPOV != JOY_POVCENTERED) {
        int a = (int)(j.dwPOV / 100) % 360;
        if (a > 290 || a < 70) b |= 1 << 4;
        if (a > 20 && a < 160) b |= 1 << 5;
        if (a > 110 && a < 250) b |= 1 << 6;
        if (a > 200 && a < 340) b |= 1 << 7;
    }
    return b | stick(((int)j.dwXpos - 32768) / 328, ((int)j.dwYpos - 32768) / 328);
}

static void read_keys(void)
{
    static const struct { int vk, bit; } map[] = {
        {VK_SPACE, 0}, {VK_RETURN, 3}, {VK_UP, 4}, {VK_RIGHT, 5}, {VK_DOWN, 6}, {VK_LEFT, 7},
        {'1', 8}, {'2', 9}, {'Q', 10}, {'W', 11}, {'S', 12}, {'X', 13}, {'Z', 14}, {'A', 15},
    };
    u16 b = 0xFFFF;
    if (wnd && GetForegroundWindow() == wnd)
        for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++)
            if (GetAsyncKeyState(map[i].vk) & 0x8000)
                b &= ~(1u << map[i].bit);
    u16 pad = read_controller();
    if (wnd && GetForegroundWindow() == wnd)
        b &= ~pad;
    rt_pad_buttons = b;
}

void plat_frame(void)
{
    static int max_frames = -1;
    static LARGE_INTEGER freq, next;
    if (max_frames < 0) {
        const char *e = getenv("CB2_FRAMES");
        max_frames = e ? atoi(e) : 0;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&next);
    }
    frames++;
    gpu_display(pixels, &pic_w, &pic_h);

    /* CB2_PROBE=x,y,frame: log what draws on screen pixel x,y during that frame */
    {
        extern int gpu_probe_x, gpu_probe_y;
        static int px = -2, py, pf;
        if (px == -2) {
            const char *e = getenv("CB2_PROBE");
            px = -1;
            if (e)
                sscanf(e, "%d,%d,%d", &px, &py, &pf);
        }
        if (px >= 0) {
            int on = (int)frames >= pf - 4 && (int)frames < pf;
            gpu_probe_x = on ? px : -1;
            gpu_probe_y = on ? py : -1;
        }
    }

    const char *shots = getenv("CB2_SHOT");
    if (shots) {
        char buf[256], *tok;
        snprintf(buf, sizeof buf, "%s", shots);
        for (tok = strtok(buf, ","); tok; tok = strtok(NULL, ","))
            if ((unsigned)atoi(tok) == frames) {
                char path[64];
                snprintf(path, sizeof path, "build/port/shot_%u.bmp", frames);
                save_bmp(path);
                fprintf(stderr, "saved %s\n", path);
            }
    }
    if (wnd) {
        MSG m;
        while (PeekMessageA(&m, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&m);
            DispatchMessageA(&m);
        }
        InvalidateRect(wnd, NULL, FALSE);
        UpdateWindow(wnd);
        read_keys();
    } else {
        rt_pad_buttons = 0xFFFF;
    }
    scripted_input();
    poke_script(frames);
    if (!fast) { /* 60 frames a second */
        LARGE_INTEGER now;
        next.QuadPart += freq.QuadPart / 60;
        QueryPerformanceCounter(&now);
        if (next.QuadPart > now.QuadPart)
            Sleep((DWORD)((next.QuadPart - now.QuadPart) * 1000 / freq.QuadPart));
        else
            next = now;
    }
    if (frames % 600 == 0)
        fprintf(stderr, "frame %u\n", frames);
    if (max_frames && frames >= (unsigned)max_frames) {
        fprintf(stderr, "stopping after %u frames (CB2_FRAMES)\n", frames);
        {
            void rt_print_counts(void);
            rt_print_counts();
        }
        void gpu_debug(void);
        gpu_debug();
        if (getenv("CB2_DUMP")) { /* PS1 RAM at the stop, for comparing builds */
            FILE *d = fopen(getenv("CB2_DUMP"), "wb");
            if (d) {
                fwrite(rt_ram, 1, RAM_SIZE, d);
                fclose(d);
            }
        }
        rt_dump_trace();
        if (rt_exit_hook)
            rt_exit_hook();
        ExitProcess(0);
    }
}

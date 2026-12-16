/* Game controllers: PlayStation 4 and 5 pads are read directly (HID, by cable or Bluetooth),
 * Xbox pads through XInput, others through winmm. Everything here gives the buttons with the
 * bits in controller.h. */
#include <windows.h>
#include <mmsystem.h>
#include <hidsdi.h>
#include <setupapi.h>
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
#include "controller.h"
#include "controls.h"

/* A file controller.txt with lines like "cross 1" gives other button numbers for winmm, for
   adapters of old pads; "show 1" prints the number of each button pressed. */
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

static uint32_t stick(int x, int y) /* -100 to 100, y down */
{
    return (uint32_t)((x < -50 ? 1 << 7 : 0) | (x > 50 ? 1 << 5 : 0) | (y < -50 ? 1 << 4 : 0) | (y > 50 ? 1 << 6 : 0)) << 16;
}

/* Asking Windows for a pad that is not there is slow (40 ms a time): the game stood still every two seconds. So a
   thread of its own looks for new pads (looker), and the game only reads those that are there */
typedef struct { DWORD packet; WORD buttons; BYTE lt, rt; SHORT lx, ly, rx, ry; } XState;
static DWORD (WINAPI *xinput_get)(DWORD, XState *);
static volatile LONG xinput_here;  /* bit i: Xbox pad i is there */
static volatile LONG winmm_usable; /* bit i: winmm's pad i is a pad (not a keyboard or a mouse, not a PlayStation one) */
static volatile LONG winmm_pov;    /* bit i: it has a cross of buttons (POV) */
#define SONY 0x054C

static DWORD WINAPI looker(LPVOID arg)
{
    (void)arg;
    for (;;) {
        XState st;
        for (DWORD i = 0; i < 4; i++)
            if (xinput_get && !(xinput_here >> i & 1) && xinput_get(i, &st) == 0)
                InterlockedOr(&xinput_here, 1 << i);
        LONG usable = 0, pov = 0;
        for (UINT i = 0; i < 16; i++) {
            JOYINFOEX j;
            JOYCAPSA c;
            memset(&j, 0, sizeof j);
            memset(&c, 0, sizeof c);
            j.dwSize = sizeof j;
            j.dwFlags = JOY_RETURNBUTTONS;
            /* some keyboards and mice also show up here, without buttons */
            if (joyGetPosEx(i, &j) == JOYERR_NOERROR && joyGetDevCapsA(i, &c, sizeof c) == JOYERR_NOERROR &&
                c.wNumButtons >= 8 && c.wNumAxes >= 2 && c.wMid != SONY) {
                usable |= 1 << i;
                pov |= (c.wCaps & JOYCAPS_HASPOV) ? 1 << i : 0;
            }
        }
        winmm_pov = pov;
        winmm_usable = usable;
        Sleep(2000);
    }
    return 0;
}

/* Xbox pad number i */
static uint32_t read_xinput(DWORD i, int *found)
{
    /* PS1 bit of each XInput button: up down left right start back L3 R3 LB RB - - A B X Y */
    static const signed char bit[16] = {4, 6, 7, 5, 3, 0, 1, 2, 10, 11, -1, -1, 14, 13, 15, 12};
    XState st;
    uint32_t b = 0;
    *found = 0;
    if (!xinput_get || !(xinput_here >> i & 1))
        return 0;
    if (xinput_get(i, &st) != 0) {
        InterlockedAnd(&xinput_here, ~(1 << i)); /* unplugged */
        return 0;
    }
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

/* ---- PlayStation 4 and 5 pads ---------------------------------------------- */
#define SONYS 2 /* pads at once, a thread for each */
#define TOUCHPAD 0x10000 /* pressed; no button of the PS1's */
#define R3 (1 << 2)
static volatile LONG sony_buttons[SONYS], sony_on[SONYS]; /* on: 1 none, 4 PS4, 5 PS5 */
static char sony_path[SONYS][1024]; /* which device each thread has */
static CRITICAL_SECTION sony_lock;

/* One input report. len: the device's report length (64 by cable). -1 = not an input report */
int sony_parse(const u8 *r, int len, int ps5)
{
    static const u8 hat[8] = {1, 1 | 2, 2, 2 | 4, 4, 4 | 8, 8, 8 | 1}; /* up right down left */
    const u8 *s, *k; /* sticks, buttons */
    int b;
    if (r[0] == 0x01) {
        s = r + 1;
        k = r + (ps5 && len == 64 ? 8 : 5); /* Bluetooth starts with short reports, as on the PS4 */
    } else if (ps5 && r[0] == 0x31) {
        s = r + 2;
        k = r + 9;
    } else if (!ps5 && r[0] == 0x11) {
        s = r + 3;
        k = r + 7;
    } else {
        return -1;
    }
    b = (k[0] & 15) < 8 ? hat[k[0] & 15] << 4 : 0;
    b |= (k[0] & 0x10 ? 1 << 15 : 0) | (k[0] & 0x20 ? 1 << 14 : 0) | (k[0] & 0x40 ? 1 << 13 : 0) |
         (k[0] & 0x80 ? 1 << 12 : 0);
    b |= (k[1] & 1 ? 1 << 10 : 0) | (k[1] & 2 ? 1 << 11 : 0) | (k[1] & 4 ? 1 << 8 : 0) |
         (k[1] & 8 ? 1 << 9 : 0) | (k[1] & 0x10 ? 1 : 0) | (k[1] & 0x20 ? 1 << 3 : 0) |
         (k[1] & 0x40 ? 1 << 1 : 0) | (k[1] & 0x80 ? R3 : 0);
    b |= k[2] & 2 ? TOUCHPAD : 0;
    return b | (int)stick((s[0] - 128) * 100 / 128, (s[1] - 128) * 100 / 128);
}

/* Opens the first PlayStation pad that the other thread does not have */
static HANDLE sony_open(int slot, int *len, int *ps5)
{
    GUID guid;
    HDEVINFO list;
    SP_DEVICE_INTERFACE_DATA di = {.cbSize = sizeof di};
    HANDLE found = INVALID_HANDLE_VALUE;
    HidD_GetHidGuid(&guid);
    list = SetupDiGetClassDevsA(&guid, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (list == INVALID_HANDLE_VALUE)
        return found;
    for (DWORD i = 0; found == INVALID_HANDLE_VALUE && SetupDiEnumDeviceInterfaces(list, NULL, &guid, i, &di); i++) {
        union { SP_DEVICE_INTERFACE_DETAIL_DATA_A d; char room[1024]; } u;
        HIDD_ATTRIBUTES at = {.Size = sizeof at};
        PHIDP_PREPARSED_DATA pp;
        HIDP_CAPS caps;
        HANDLE f;
        u.d.cbSize = sizeof u.d;
        if (!SetupDiGetDeviceInterfaceDetailA(list, &di, &u.d, sizeof u, NULL, NULL))
            continue;
        if (!strcmp(u.d.DevicePath, sony_path[!slot]))
            continue;
        f = CreateFileA(u.d.DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
        if (f == INVALID_HANDLE_VALUE)
            continue;
        memset(&caps, 0, sizeof caps);
        if (HidD_GetAttributes(f, &at) && at.VendorID == SONY && HidD_GetPreparsedData(f, &pp)) {
            HidP_GetCaps(pp, &caps);
            HidD_FreePreparsedData(pp);
        }
        CloseHandle(f);
        if (caps.UsagePage != 1 || (caps.Usage != 4 && caps.Usage != 5) || caps.InputReportByteLength < 10)
            continue;
        *ps5 = at.ProductID == 0x0CE6 || at.ProductID == 0x0DF2;
        if (!*ps5 && at.ProductID != 0x05C4 && at.ProductID != 0x09CC && at.ProductID != 0x0BA0)
            continue;
        *len = caps.InputReportByteLength;
        found = CreateFileA(u.d.DevicePath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                            OPEN_EXISTING, 0, NULL);
        if (found != INVALID_HANDLE_VALUE)
            snprintf(sony_path[slot], sizeof sony_path[slot], "%s", u.d.DevicePath);
    }
    SetupDiDestroyDeviceInfoList(list);
    return found;
}

static DWORD WINAPI sony_thread(LPVOID arg)
{
    int slot = (int)(INT_PTR)arg;
    u8 buf[2048];
    for (;;) {
        int len = 0, ps5 = 0;
        DWORD got;
        HANDLE f;
        EnterCriticalSection(&sony_lock);
        f = sony_open(slot, &len, &ps5);
        LeaveCriticalSection(&sony_lock);
        if (f != INVALID_HANDLE_VALUE) {
            while (len <= (int)sizeof buf && ReadFile(f, buf, (DWORD)len, &got, NULL)) {
                int b = got >= 10 ? sony_parse(buf, len, ps5) : -1;
                if (b >= 0) {
                    InterlockedExchange(&sony_buttons[slot], b);
                    InterlockedExchange(&sony_on[slot], ps5 ? 5 : 4);
                }
            }
            CloseHandle(f);
            EnterCriticalSection(&sony_lock);
            sony_path[slot][0] = 0;
            LeaveCriticalSection(&sony_lock);
        }
        InterlockedExchange(&sony_on[slot], 1);
        InterlockedExchange(&sony_buttons[slot], 0);
        Sleep(1000); /* look again */
    }
    return 0;
}

/* ---- other pads (winmm) ------------------------------------------------------ */
#define OTHERS 2 /* pads at once */
typedef struct {
    int id, has_pov, centred; /* id: winmm's number + 1, 0 = none */
    DWORD shown;
} Other;

/* Takes a pad that the looker found and is not in use */
static void find_winmm(Other *pad, int used)
{
    LONG usable = winmm_usable;
    for (int i = 0; i < 16; i++)
        if (i + 1 != used && (usable >> i & 1)) {
            pad->id = i + 1;
            pad->has_pov = (int)(winmm_pov >> i & 1);
            pad->centred = 0;
            pad->shown = 0;
            return;
        }
}

static uint32_t read_winmm(int slot, int *found, int show)
{
    static Other pads[OTHERS];
    Other *pad = &pads[slot];
    JOYINFOEX j;
    uint32_t b = 0;
    int x, y;
    *found = 0;
    if (!pad->id) {
        find_winmm(pad, pads[!slot].id);
        if (!pad->id)
            return 0;
    }
    memset(&j, 0, sizeof j);
    j.dwSize = sizeof j;
    j.dwFlags = JOY_RETURNBUTTONS | JOY_RETURNPOV | JOY_RETURNX | JOY_RETURNY;
    if (joyGetPosEx((UINT)pad->id - 1, &j) != JOYERR_NOERROR) {
        InterlockedAnd(&winmm_usable, ~(1 << (pad->id - 1))); /* unplugged */
        pad->id = 0;
        return 0;
    }
    *found = 1;
    if (show && j.dwButtons & ~pad->shown)
        for (int k = 0; k < 32; k++)
            if ((j.dwButtons & ~pad->shown) >> k & 1)
                fprintf(stderr, "controller button %d\n", k);
    pad->shown = j.dwButtons;
    for (int k = 0; k < 16; k++)
        if (pad_map[k] >= 0 && pad_map[k] < 32 && (j.dwButtons >> pad_map[k] & 1))
            b |= 1u << k;
    if (pad->has_pov && j.dwPOV < 36000) {
        int a = (int)(j.dwPOV / 100);
        if (a > 290 || a < 70) b |= 1 << 4;
        if (a > 20 && a < 160) b |= 1 << 5;
        if (a > 110 && a < 250) b |= 1 << 6;
        if (a > 200 && a < 340) b |= 1 << 7;
    }
    x = ((int)j.dwXpos - 32768) / 328;
    y = ((int)j.dwYpos - 32768) / 328;
    if (x > -30 && x < 30 && y > -30 && y < 30)
        pad->centred = 1;
    return pad->centred ? b | stick(x, y) : b; /* a stick counts once it has been in the middle */
}

/* A pad without a touchpad: the right stick's button is in its place, unless it has got something else to do */
static uint32_t no_touchpad(uint32_t b)
{
    for (int i = 0; i < CONTROLS; i++)
        if (opt_pads[i] == B_r3)
            return b;
    return b & R3 ? (b & ~(uint32_t)R3) | TOUCHPAD : b;
}

/* The buttons of every controller. Each has a place of its own as long as it is connected:
   two PlayStation pads, four Xbox pads, two others. names[i] = NULL: there is none. */
void read_controllers(uint32_t buttons[PAD_SLOTS], const char *names[PAD_SLOTS])
{
    static int init, show;
    int found, xbox = 0, n = 0;
    if (!init) {
        controller_file(&show);
        InitializeCriticalSection(&sony_lock);
        for (int i = 0; i < SONYS; i++)
            CreateThread(NULL, 0, sony_thread, (LPVOID)(INT_PTR)i, 0, NULL);
        HMODULE m = LoadLibraryA("xinput1_4.dll");
        if (!m)
            m = LoadLibraryA("xinput9_1_0.dll");
        if (m)
            xinput_get = (DWORD (WINAPI *)(DWORD, XState *))(void *)GetProcAddress(m, "XInputGetState");
        CreateThread(NULL, 0, looker, NULL, 0, NULL);
        init = 1;
    }
    for (int i = 0; i < SONYS; i++, n++) {
        names[n] = sony_on[i] == 5 ? "PS5 controller" : sony_on[i] == 4 ? "PS4 controller" : NULL;
        buttons[n] = names[n] ? (uint32_t)sony_buttons[i] : 0;
    }
    for (int i = 0; i < 4; i++, n++) {
        buttons[n] = no_touchpad(read_xinput((DWORD)i, &found));
        names[n] = found ? "Xbox controller" : NULL;
        xbox |= found;
    }
    for (int i = 0; i < OTHERS; i++, n++) {
        /* winmm has the Xbox pads too */
        buttons[n] = 0;
        found = 0;
        if (!xbox)
            buttons[n] = no_touchpad(read_winmm(i, &found, show));
        names[n] = found ? "controller" : NULL;
    }
}

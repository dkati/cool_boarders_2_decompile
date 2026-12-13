/* Game controllers: PlayStation 4 and 5 pads are read directly (HID, by cable or Bluetooth),
 * Xbox pads through XInput, others through winmm. Everything here gives the buttons as the
 * bits of the PS1 pad, pressed = 1. */
#include <windows.h>
#include <mmsystem.h>
#include <hidsdi.h>
#include <setupapi.h>
#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
typedef unsigned short u16;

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

/* ---- PlayStation 4 and 5 pads ---------------------------------------------- */
#define SONY 0x054C
static volatile LONG sony_buttons, sony_on; /* on: 1 none, 4 PS4, 5 PS5 */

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
         (k[1] & 8 ? 1 << 9 : 0) | (k[1] & 0x10 ? 1 : 0) | (k[1] & 0x20 ? 1 << 3 : 0);
    return b | stick((s[0] - 128) * 100 / 128, (s[1] - 128) * 100 / 128);
}

/* Opens the first PlayStation pad */
static HANDLE sony_open(int *len, int *ps5)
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
    }
    SetupDiDestroyDeviceInfoList(list);
    return found;
}

static DWORD WINAPI sony_thread(LPVOID arg)
{
    static u8 buf[2048];
    (void)arg;
    for (;;) {
        int len = 0, ps5 = 0;
        DWORD got;
        HANDLE f = sony_open(&len, &ps5);
        if (f != INVALID_HANDLE_VALUE) {
            while (len <= (int)sizeof buf && ReadFile(f, buf, (DWORD)len, &got, NULL)) {
                int b = got >= 10 ? sony_parse(buf, len, ps5) : -1;
                if (b >= 0) {
                    InterlockedExchange(&sony_buttons, b);
                    InterlockedExchange(&sony_on, ps5 ? 5 : 4);
                }
            }
            CloseHandle(f);
        }
        InterlockedExchange(&sony_on, 1);
        InterlockedExchange(&sony_buttons, 0);
        Sleep(1000); /* look again */
    }
    return 0;
}

/* ---- other pads (winmm) ------------------------------------------------------ */
static u16 read_winmm(int *found, int show)
{
    static int id = -1, wait, has_pov, centred;
    static DWORD shown;
    JOYINFOEX j;
    JOYCAPSA c;
    u16 b = 0;
    int x, y;
    *found = 0;
    memset(&j, 0, sizeof j);
    j.dwSize = sizeof j;
    j.dwFlags = JOY_RETURNBUTTONS | JOY_RETURNPOV | JOY_RETURNX | JOY_RETURNY;
    if (id < 0) {
        if (wait > 0 && wait--)
            return 0;
        wait = 120;
        for (UINT i = 0; i < 16 && id < 0; i++) {
            memset(&c, 0, sizeof c);
            /* some keyboards and mice also show up here, without buttons */
            if (joyGetPosEx(i, &j) == JOYERR_NOERROR && joyGetDevCapsA(i, &c, sizeof c) == JOYERR_NOERROR &&
                c.wNumButtons >= 8 && c.wNumAxes >= 2 && c.wMid != SONY) {
                id = (int)i;
                has_pov = (c.wCaps & JOYCAPS_HASPOV) != 0;
                centred = 0;
            }
        }
        if (id < 0)
            return 0;
    } else if (joyGetPosEx((UINT)id, &j) != JOYERR_NOERROR) {
        id = -1; /* unplugged */
        return 0;
    }
    *found = 1;
    if (show && j.dwButtons & ~shown)
        for (int k = 0; k < 32; k++)
            if ((j.dwButtons & ~shown) >> k & 1)
                fprintf(stderr, "controller button %d\n", k);
    shown = j.dwButtons;
    for (int k = 0; k < 16; k++)
        if (pad_map[k] >= 0 && pad_map[k] < 32 && (j.dwButtons >> pad_map[k] & 1))
            b |= 1u << k;
    if (has_pov && j.dwPOV < 36000) {
        int a = (int)(j.dwPOV / 100);
        if (a > 290 || a < 70) b |= 1 << 4;
        if (a > 20 && a < 160) b |= 1 << 5;
        if (a > 110 && a < 250) b |= 1 << 6;
        if (a > 200 && a < 340) b |= 1 << 7;
    }
    x = ((int)j.dwXpos - 32768) / 328;
    y = ((int)j.dwYpos - 32768) / 328;
    if (x > -30 && x < 30 && y > -30 && y < 30)
        centred = 1;
    return centred ? b | stick(x, y) : b; /* a stick counts once it has been in the middle */
}

/* The buttons of the controller in use; *name says which, NULL = none */
u16 read_controller(const char **name)
{
    static int init, show;
    int found;
    u16 b;
    if (!init) {
        controller_file(&show);
        CreateThread(NULL, 0, sony_thread, NULL, 0, NULL);
        init = 1;
    }
    if (sony_on >= 4) {
        *name = sony_on == 5 ? "PS5 controller" : "PS4 controller";
        return (u16)sony_buttons;
    }
    *name = "Xbox controller";
    b = read_xinput(&found);
    if (!found) {
        *name = "controller";
        b = read_winmm(&found, show);
    }
    if (!found)
        *name = NULL;
    return b;
}

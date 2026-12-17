/* The page of the controls: a line for each button of the PS1's controller, with the key and the controller's button
 * that do it. Click one of the two and press the new one. If that did something else, the two change places, so that
 * nothing is without a key. Lines whose key or button is held now are lit, to try them out.
 * The lists are in port/controls.h, what is chosen is in cb2.ini */
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include <stdio.h>
#include <string.h>
#include "editor.h"
#include "look.h"
#include "../port/settings.h"
#include "../port/controls.h"
#include "../port/controller.h"

enum { KEY = 100, PAD = 200, STANDARD = 300, F9, TIMER = 1 };

static const struct { const wchar_t *name, *hint; } lines[CONTROLS] = {
    {L"Up", L"Lean forward, flip forwards, menus"},
    {L"Down", L"Lean back, flip backwards, menus"},
    {L"Left", L"Steer and spin to the left, menus"},
    {L"Right", L"Steer and spin to the right, menus"},
    {L"Cross", L"Jump. Choose in menus"},
    {L"Circle", L"Hold with a direction: tricks on the snow. With X in the crouch: Rodeo and Cork. With Triangle: change "
                L"the view. Go back in menus"},
    {L"Square", L"Sharp turns"},
    {L"Triangle", L"With Circle: change the view. Go back in menus"},
    {L"L1", L"Grabs, ride fakie, get off a rail"},
    {L"R1", L"Grabs, ride fakie, get off a rail"},
    {L"L2", L"Grabs"},
    {L"R2", L"Grabs"},
    {L"Start", L"Pause"},
    {L"Select", L"With two players: how the screen is split"},
    {L"Fast forward", L"The game runs faster while you hold it"},
};

/* the window's own keys (port/platform.c) */
static const wchar_t fixed[] = /* \xA0: the line does not end there */
    L"F2\xA0Save\xA0state,  F3\xA0Load\xA0state,  F4\xA0Kicker\xA0here\xA0(trick\xA0contest),  F5\xA0Modern\xA0or\xA0PS1\xA0graphics,  F6\xA0High\xA0quality,  "
    L"F7\xA0Old\xA0television\xA0" L"effect,  F8\xA0Widescreen,  F11\xA0" L"Full\xA0screen,  Alt+F4\xA0Quit";

#define SHOWN(name, vk, text) text,
static const wchar_t *const key_texts[KEYS] = {L"None", KEY_LIST(SHOWN)};
#define THREE(name, bit, sony, xbox, brief) {sony, xbox, brief},
static const wchar_t *const pad_texts[PAD_BUTTONS][3] = {{L"None", L"None", L"None"}, PAD_LIST(THREE)};

static HWND win;
static HFONT font, bold, large;
static int dpi = 96, row_high, top, left, right, below; /* below: where the fixed keys begin */
static int waiting;         /* the button that gets a new key, 0 = none */
static uint32_t pad_before; /* what was pressed the last time */
static unsigned lit;        /* lines */
static const char *pad_name; /* the controller that is there */
static wchar_t news[200];   /* below the lines */

static int px(int n) { return MulDiv(n, dpi, 96); }
static HWND item(int id) { return GetDlgItem(win, id); }

const wchar_t *control_key_text(int control)
{
    static wchar_t own[CONTROLS][4];
    int k = opt_keys[control];
    if (key_texts[k])
        return key_texts[k];
    UINT c = MapVirtualKeyW(key_codes[k], MAPVK_VK_TO_CHAR) & 0x7FFFFFFF;
    _snwprintf(own[control], 4, L"%lc", c ? (wint_t)c : L'?');
    return own[control];
}

const wchar_t *control_pad_text(int control) { return pad_texts[opt_pads[control]][2]; }

static const wchar_t *long_pad_text(int control)
{
    return pad_texts[opt_pads[control]][pad_name && strstr(pad_name, "Xbox") ? 1 : 0];
}

static void set_text(int id, const wchar_t *s)
{
    wchar_t is[80];
    GetWindowTextW(item(id), is, 80);
    if (wcscmp(is, s))
        SetWindowTextW(item(id), s);
}

static void show(void)
{
    for (int i = 0; i < CONTROLS; i++) {
        set_text(KEY + i, waiting == KEY + i ? L"Press a key..." : control_key_text(i));
        set_text(PAD + i, waiting == PAD + i ? L"Press a button..." : long_pad_text(i));
    }
    Button_SetCheck(item(F9), opt_f9 ? BST_CHECKED : BST_UNCHECKED);
    InvalidateRect(win, NULL, FALSE);
}

static void stop(void)
{
    if (!waiting)
        return;
    waiting = 0;
    news[0] = 0;
    show();
}

static void wait_for(int id)
{
    waiting = id;
    if (id < PAD)
        wcscpy(news, L"Press the new key. Esc leaves it as it is");
    else
        wcscpy(news, pad_name ? L"Press the new button on your controller. Esc leaves it as it is"
                              : L"No controller is there yet. Connect one and press the new button, or press Esc");
    show();
}

/* The waiting line gets this one; the line that had it gets the old one */
static void give(int *all, int new_one)
{
    int i = waiting % 100, old = all[i];
    news[0] = 0;
    waiting = 0;
    for (int k = 0; k < CONTROLS; k++)
        if (k != i && all[k] == new_one && old != new_one) {
            all[k] = old;
            setting_changed(&all[k]);
            _snwprintf(news, 200, L"%ls had this one. The two have changed places", lines[k].name);
        }
    if (old != new_one) {
        all[i] = new_one;
        setting_changed(&all[i]);
    }
    show();
}

int controls_message(MSG *m) /* every key belongs to the line that waits for one */
{
    if (!waiting)
        return 0;
    if (m->message == WM_LBUTTONDOWN || m->message == WM_RBUTTONDOWN || m->message == WM_NCLBUTTONDOWN)
        stop();
    if (m->message != WM_KEYDOWN && m->message != WM_SYSKEYDOWN)
        return m->message == WM_KEYUP || m->message == WM_CHAR;
    int vk = (int)m->wParam;
    if (vk == VK_ESCAPE) {
        stop();
        return 1;
    }
    if (vk == VK_F4 && m->message == WM_SYSKEYDOWN) /* Alt+F4 closes the window */
        return 0;
    if (m->lParam & 1 << 30 || waiting >= PAD) /* still held from before */
        return 1;
    if (vk == VK_SHIFT)
        vk = (int)MapVirtualKeyW(m->lParam >> 16 & 0xFF, MAPVK_VSC_TO_VK_EX);
    if (vk == VK_CONTROL)
        vk = m->lParam & 1 << 24 ? VK_RCONTROL : VK_LCONTROL;
    for (int k = 1; k < KEYS; k++)
        if (key_codes[k] == vk) {
            give(opt_keys, k);
            return 1;
        }
    wcscpy(news, L"This key cannot be used: F1 to F12, Esc, Alt and the Windows key have other work. Press another one");
    InvalidateRect(win, NULL, FALSE);
    return 1;
}

void controls_pad_now(uint32_t pad) /* what is pressed on the controllers */
{
    uint32_t pressed = pad & ~pad_before;
    pad_before = pad;
    if (waiting >= PAD)
        for (int k = 1; k < PAD_BUTTONS; k++)
            if (pressed >> pad_bits[k] & 1) {
                give(opt_pads, k);
                break;
            }
}

static void look(void)
{
    const char *names[PAD_SLOTS], *name = NULL;
    uint32_t pads[PAD_SLOTS], all = 0;
    unsigned now = 0;
    if (GetActiveWindow() != frame) { /* what is pressed is for another program */
        stop();
        return;
    }
    read_controllers(pads, names);
    for (int i = PAD_SLOTS - 1; i >= 0; i--)
        if (names[i]) {
            all |= pads[i];
            name = names[i];
        }
    if (name != pad_name) {
        pad_name = name;
        if (waiting >= PAD)
            wait_for(waiting);
        show();
    }
    controls_pad_now(all);
    for (int i = 0; i < CONTROLS && !waiting; i++)
        if ((opt_keys[i] && GetAsyncKeyState(key_codes[opt_keys[i]]) & 0x8000) || (opt_pads[i] && all >> pad_bits[opt_pads[i]] & 1))
            now |= 1u << i;
    if (now != lit) {
        lit = now;
        InvalidateRect(win, NULL, FALSE);
    }
}

static void paint(HDC to)
{
    Canvas c;
    RECT all, r;
    wchar_t s[60];
    GetClientRect(win, &all);
    if (!canvas_begin(&c, to, all))
        return;
    int keys = right - px(16) - 2 * px(170) - px(12), pads = right - px(16) - px(170), bottom = top + CONTROLS * row_high;
    FillRect(c.dc, &all, GetSysColorBrush(COLOR_BTNFACE));
    r = (RECT){left, px(14), keys - px(12), px(44)};
    words(&c, L"Controls", r, large, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE);
    r = (RECT){left, px(44), right, px(64)};
    words(&c, L"Click a button here, then press the key or the controller's button that you want for it. Two players share these", r, font, quiet(),
          DT_SINGLELINE | DT_END_ELLIPSIS);
    r = (RECT){left + px(16), top - px(22), keys, top};
    words(&c, L"Button of the PS1", r, font, quiet(), DT_SINGLELINE);
    r = (RECT){keys, top - px(22), pads, top};
    words(&c, L"Keyboard", r, font, quiet(), DT_SINGLELINE);
    _snwprintf(s, 60, pad_name ? L"%hs" : L"Controller (none found)", pad_name);
    s[59] = 0;
    if (s[0] == L'c')
        s[0] = L'C';
    r = (RECT){pads, top - px(22), right, top};
    words(&c, s, r, font, quiet(), DT_SINGLELINE);
    box(&c, left, top, right, bottom, px(8), line_colour());
    box(&c, left + 1, top + 1, right - 1, bottom - 1, px(8) - 1, GetSysColor(COLOR_WINDOW));
    for (int i = 0; i < CONTROLS; i++) {
        int y = top + i * row_high;
        if (i)
            box(&c, left, y, right, y + 1, 0, line_colour());
        if (lit >> i & 1 || (waiting && waiting % 100 == i))
            box(&c, left + px(4), y + px(3), right - px(4), y + row_high - px(2), px(5), mix(COLOR_HIGHLIGHT, COLOR_WINDOW, 20));
        r = (RECT){left + px(16), y, left + px(130), y + row_high};
        words(&c, lines[i].name, r, bold, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_VCENTER);
        r = (RECT){left + px(130), y, keys - px(12), y + row_high};
        words(&c, lines[i].hint, r, font, quiet(), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    }
    box(&c, left, below, right, below + px(80), px(8), line_colour());
    box(&c, left + 1, below + 1, right - 1, below + px(80) - 1, px(8) - 1, GetSysColor(COLOR_WINDOW));
    box(&c, left, below + px(46), right, below + px(46) + 1, 0, line_colour());
    r = (RECT){left + px(16), below + px(6), left + px(130), below + px(46)};
    words(&c, L"Fixed keys", r, bold, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE);
    r.top += px(17);
    words(&c, L"Cannot be changed", r, font, quiet(), DT_SINGLELINE);
    r = (RECT){left + px(130), below + px(6), right - px(16), below + px(46)};
    words(&c, fixed, r, font, quiet(), DT_WORDBREAK);
    r = (RECT){left + px(16), below + px(46), left + px(130), below + px(80)};
    words(&c, L"F9", r, bold, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_VCENTER);
    r = (RECT){left + px(130), below + px(46), right - px(120), below + px(80)};
    words(&c, L"In the competition: straight to the finish line of Snow Ruins. For testing", r, font, quiet(),
          DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    r = (RECT){left, all.bottom - px(38), right - px(170), all.bottom - px(12)};
    words(&c, news[0] ? news : L"Saved at once. The game uses changes the next time it starts", r, news[0] ? bold : font,
          news[0] ? GetSysColor(COLOR_WINDOWTEXT) : quiet(), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    canvas_end(&c);
}

static void layout(void)
{
    RECT r;
    GetClientRect(win, &r);
    left = px(24);
    right = r.right - px(24);
    if (right > left + px(940))
        right = left + px(940);
    top = px(94);
    row_high = (r.bottom - px(46) - px(90) - top) / CONTROLS;
    row_high = row_high > px(38) ? px(38) : row_high < px(24) ? px(24) : row_high;
    int high = row_high - px(6) > px(28) ? px(28) : row_high - px(6);
    for (int i = 0; i < CONTROLS; i++) {
        int y = top + i * row_high + (row_high - high) / 2;
        MoveWindow(item(KEY + i), right - px(16) - 2 * px(170) - px(12), y, px(170), high, TRUE);
        MoveWindow(item(PAD + i), right - px(16) - px(170), y, px(170), high, TRUE);
    }
    below = top + CONTROLS * row_high + px(10);
    MoveWindow(item(F9), right - px(16) - px(96), below + px(49), px(96), px(28), TRUE);
    MoveWindow(item(STANDARD), right - px(150), r.bottom - px(38), px(150), px(28), TRUE);
    InvalidateRect(win, NULL, FALSE);
}

static void standard(void)
{
    if (MessageBoxW(frame, L"Put all keys and the controller's buttons back to the standard ones, and switch F9 on?", L"Reset controls",
                    MB_OKCANCEL | MB_ICONQUESTION) != IDOK)
        return;
    for (int i = 0; i < setting_count; i++)
        if (is_control(i) && *settings[i].value != settings[i].standard) {
            *settings[i].value = settings[i].standard;
            setting_changed(settings[i].value);
        }
    news[0] = 0;
    show();
}

int is_control(int setting) { return settings[setting].choices == key_names || settings[setting].choices == pad_names || settings[setting].value == &opt_f9; }

void controls_page_show(void)
{
    static wchar_t disc[PATH_LONG];
    settings_read(disc);
    settings_complete();
    show();
}

static HWND make(int id, const wchar_t *text, DWORD style)
{
    HWND w = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | style, 0, 0, 10, 10, win, (HMENU)(INT_PTR)id,
                             GetModuleHandleW(NULL), NULL);
    SendMessageW(w, WM_SETFONT, (WPARAM)font, 0);
    return w;
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    int id = LOWORD(wp);
    switch (m) {
    case WM_CREATE:
        win = w;
        for (int i = 0; i < CONTROLS; i++) {
            make(KEY + i, L"", 0);
            make(PAD + i, L"", 0);
        }
        make(F9, L"F9: to the finish line of Snow Ruins", BS_AUTOCHECKBOX);
        make(STANDARD, L"&Reset controls", 0);
        return 0;
    case WM_SIZE:
        layout();
        return 0;
    case WM_SHOWWINDOW:
        stop();
        news[0] = 0;
        if (wp)
            SetTimer(w, TIMER, 20, NULL);
        else
            KillTimer(w, TIMER);
        return 0;
    case WM_TIMER:
        look();
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT p;
        paint(BeginPaint(w, &p));
        EndPaint(w, &p);
        return 0;
    }
    case WM_PRINTCLIENT:
        paint((HDC)wp);
        return 0;
    case WM_CTLCOLORSTATIC: /* the switch */
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_NOTIFY: {
        const NMCUSTOMDRAW *d = (const NMCUSTOMDRAW *)lp;
        if (d->hdr.code == NM_CUSTOMDRAW && d->hdr.idFrom == F9) {
            if (d->dwDrawStage == CDDS_PREERASE || d->dwDrawStage == CDDS_PREPAINT)
                draw_switch(d, font);
            return CDRF_SKIPDEFAULT;
        }
        break;
    }
    case WM_CTLCOLORBTN:
        return (LRESULT)GetSysColorBrush(GetDlgCtrlID((HWND)lp) == STANDARD ? COLOR_BTNFACE : COLOR_WINDOW);
    case WM_COMMAND:
        if (HIWORD(wp) != BN_CLICKED)
            return 0;
        if (id == F9) {
            opt_f9 = Button_GetCheck(item(F9)) == BST_CHECKED;
            setting_changed(&opt_f9);
        } else if (id == STANDARD)
            standard();
        else if ((id >= KEY && id < KEY + CONTROLS) || (id >= PAD && id < PAD + CONTROLS))
            wait_for(id);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

HWND controls_page(HWND parent)
{
    NONCLIENTMETRICSW metrics = {.cbSize = sizeof metrics};
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_controls"};
    HDC dc = GetDC(NULL);
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfWeight = FW_SEMIBOLD;
    bold = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfHeight = metrics.lfMessageFont.lfHeight * 5 / 3;
    large = CreateFontIndirectW(&metrics.lfMessageFont);
    c.hInstance = GetModuleHandleW(NULL);
    c.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassW(&c);
    return CreateWindowExW(WS_EX_CONTROLPARENT, L"cb2_controls", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10, parent, NULL,
                           c.hInstance, NULL);
}

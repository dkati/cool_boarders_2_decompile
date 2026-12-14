/* The page of the guide: how to do the tricks, and what riders and boards are won with. All of it is from the
 * game's code: the grabs' buttons from Rider_Init, spins and flips from Rider_Move and Rider_WindSpins, points from
 * Trick_CountPoints, names from Trick_GetName; the riders from End_ShowPrize, Run_EnterRecords and Park_Finish,
 * the boards from Run_EnterRecords */
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include "editor.h"
#include "look.h"

enum { NAV = 10 };

/* keys: the controller's buttons with spaces between them; + is drawn as it is. The keyboard's are found with them */
typedef struct { const wchar_t *text, *hint, *keys; } Line;
typedef struct { const wchar_t *name, *about; Line line[14]; } Part;
static const Part parts[] = {
    {L"Grabs", L"In the air, press these quickly one after the other and hold the last one. Let go before you land, or you fall", {
        {L"Shifty", L"50 points", L"L1"},
        {L"Shuffle", L"100 points", L"L1 L2"},
        {L"Mute Grab", L"100 points", L"Up R1"},
        {L"Indy Grab", L"100 points", L"Up R2"},
        {L"Lien Air", L"80 points", L"Down R1"},
        {L"Stalefish", L"100 points", L"Down R2"},
        {L"Method", L"80 points", L"Down L2"},
        {L"Stiffie", L"130 points", L"Up R1 L2"},
        {L"Indy Nosebone", L"140 points", L"Up R2 L2"},
        {L"Tweak", L"150 points", L"Down R1 L1"},
        {L"Melancholy", L"135 points", L"Down R1 L2"},
        {L"Nose Grab", L"130 points", L"Up Up R1"},
        {L"Tail Grab", L"125 points", L"Down Down R2"}}},
    {L"Spins and flips", L"You prepare them on the snow, before the jump. They only work when you ride fast enough", {
        {L"Jump", L"Hold it to crouch, let go to jump", L"Cross"},
        {L"Spin", L"Hold both, then let go of Cross. The longer you hold them, the more you turn. 50 points for every 180 degrees",
         L"Cross + Left/Right"},
        {L"Flip", L"The same with Up: you turn over forwards. 200 points for each", L"Cross + Up"},
        {L"BackFlip", L"The same with Down: you turn over backwards. 200 points for each", L"Cross + Down"},
        {L"Misty", L"A flip and a spin in one jump: hold Up or Down together with Left or Right. 50 points extra",
         L"Cross + Up/Down + Left/Right"},
        {L"Wind up", L"Turns you half as much again. Hold Cross and one side, tap the other side, press the first side again and "
                     L"let go of Cross at once. Here for a spin to the right", L"Cross + Right Left Right"},
        {L"Corkscrew", L"A Misty with a wind up. 100 points extra instead of 50", NULL}}},
    {L"More tricks", L"These can go together with the grabs, spins and flips", {
        {L"Two grabs in one jump", L"Do a second grab while you still hold the first. The second one gives half as many points again. "
                                   L"The name is then for example \"Mute Grab to Method\"", NULL},
        {L"Fakie", L"Turns you round on the snow, so that you ride with the other foot in front. A trick from there gives 40 points more",
         L"L1 / R1"},
        {L"BackSide", L"A spin to the right, or to the left when you ride fakie. 30 points extra", L"Cross + Right"},
        {L"Rail slide", L"Press one of them as you ride or jump onto a rail. Left and Right keep your balance, and L1 or R1 takes you off again",
         L"L1 / R1"},
        {L"A good landing", L"Your board must point where you are going, and you must not be upside down. "
                            L"After a spin, the straighter you land, the more points: up to 150", NULL},
        {L"More points", L"Ride fast, jump far and hold your grab for long. All of that counts too", NULL}}},
    {L"Half pipe", L"The grabs are the same. The judges call flips by other names, and they give more points for turning", {
        {L"Spin", L"The first 180 degrees give nothing, as you need them to ride back. 100 points for each 180 after them, "
                  L"a little less after 900", L"Cross + Left/Right"},
        {L"JohanFlip", L"A flip forwards. 400 points", L"Cross + Up"},
        {L"BackFlip", L"A flip backwards. 400 points", L"Cross + Down"},
        {L"McTwist", L"A flip backwards with a spin to the right", L"Cross + Down + Right"},
        {L"Crippler", L"A flip backwards with a spin to the left", L"Cross + Down + Left"},
        {L"JohanTwist", L"A flip forwards with a spin to either side", L"Cross + Up + Left/Right"},
        {L"Alley_Oop", L"A spin of 360 degrees or more to the uphill side: left on one wall, right on the other. 30 points extra", NULL},
        {L"Freshfish", L"A Stalefish that is done backside", L"Down R2"},
        {L"Change your grabs", L"The same grab as in the jump before gives only 80 percent of the points", NULL}}},
    {L"Unlock riders", L"To have all of them at once, switch on \"Unlock all riders\" in Settings, under Gameplay", {
        {L"Boss", L"Finish first in the competition in mirror mode", NULL},
        {L"Gray", L"Get 376 points or more in the half pipe, or the best grade in the board park", NULL},
        {L"Snowman", L"Finish first in the competition after you have opened hard mode. Or be first in all three records, best time, "
                     L"best trick and best total, on all ten courses", NULL},
        {L"Jicchi, Nick and Kelly", L"Finish first in the competition in hard mode. They are not riders to choose on the PS1", NULL},
        {L"To open mirror mode", L"Finish the competition in the first three. Then hold R1 while you choose a new competition or free style with Cross",
         L"R1 + Cross"},
        {L"To open hard mode", L"Finish the competition in mirror mode in the first three. Then hold L1 while you choose a new competition with Cross",
         L"L1 + Cross"},
        {L"Where they can ride", L"Boss, Gray and Snowman are not in the competition and the big air contest, and Snowman is not in the half pipe", NULL}}},
    {L"Unlock boards", L"Every style has one special board. You win it with first places in the records of the courses", {
        {L"Special free style board", L"Be first in the list of the best tricks on five courses", NULL},
        {L"Special all-around board", L"Be first in the list of the best totals on five courses", NULL},
        {L"Special alpine board", L"Be first in the list of the best times on five courses", NULL},
        {L"Where it counts", L"In free style, alone. Not in mirror mode", NULL},
        {L"Where you find them", L"In the choice of the board, as the last type of the style, after TYPE 3", NULL},
        {L"More courses for it", L"Three courses are open at first. The competition opens more after its third and sixth stage, "
                                 L"and all ten when you finish in the first three", NULL},
        {L"Boards that need no winning", L"Your own ones from the Boards tab are under CUSTOM. Those of the Japanese version come after the game's own "
                                         L"when its disc is there, see Game discs in Settings", NULL}}},
};
enum { PARTS = sizeof parts / sizeof parts[0], MOST = sizeof parts[0].line / sizeof parts[0].line[0] };

static const struct { const wchar_t *button, *show, *key; } buttons[] = {
    {L"Up", L"\x2191", L"\x2191"}, {L"Down", L"\x2193", L"\x2193"}, {L"Left", L"\x2190", L"\x2190"}, {L"Right", L"\x2192", L"\x2192"},
    {L"Left/Right", L"\x2190 \x2192", L"\x2190 \x2192"}, {L"Up/Down", L"\x2191 \x2193", L"\x2191 \x2193"},
    {L"L1", L"L1", L"Q"}, {L"R1", L"R1", L"W"}, {L"L2", L"L2", L"1"}, {L"R2", L"R2", L"2"}, {L"Cross", L"Cross", L"Z"},
};

static HWND win, nav;
static HFONT font, bold, large;
static int dpi = 96, now;

static int px(int n) { return MulDiv(n, dpi, 96); }

/* The buttons as small keys, from x on; keyboard: those there. Returns where they end; c NULL: only that */
static int keys(Canvas *c, HDC dc, const wchar_t *s, int x, int middle, int keyboard)
{
    while (*s) {
        wchar_t one[20];
        size_t n = wcscspn(s, L" ");
        const wchar_t *show = one;
        int cap = 0;
        SIZE z;
        wcsncpy(one, s, n);
        one[n] = 0;
        s += n + (s[n] == L' ');
        for (size_t i = 0; i < sizeof buttons / sizeof buttons[0]; i++)
            if (!wcscmp(one, buttons[i].button)) {
                show = keyboard ? buttons[i].key : buttons[i].show;
                cap = 1;
            }
        if (!cap && one[0] == L'/')
            show = L"or";
        SelectObject(dc, cap ? bold : font);
        GetTextExtentPoint32W(dc, show, (int)wcslen(show), &z);
        int wide = cap ? z.cx + px(14) : z.cx;
        if (cap && wide < px(26))
            wide = px(26);
        RECT r = {x, middle - px(12), x + wide, middle + px(12)};
        if (c && cap) {
            box(c, r.left, r.top, r.right, r.bottom, px(5), mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 35));
            box(c, r.left + 1, r.top + 1, r.right - 1, r.bottom - px(2), px(5) - 1, mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 4));
        }
        if (c)
            words(c, show, r, cap ? bold : font, cap ? GetSysColor(COLOR_WINDOWTEXT) : quiet(), DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        x += wide + px(5);
    }
    return x - px(5);
}

static void paint(HDC to)
{
    Canvas c;
    RECT all, r;
    const Part *p = &parts[now];
    int wide = 0, top = px(80), count = 0, short_lines = 1;
    GetClientRect(win, &all);
    if (!canvas_begin(&c, to, all))
        return;
    FillRect(c.dc, &all, GetSysColorBrush(COLOR_BTNFACE));
    int left = px(232), right = all.right - px(24);
    if (right > left + px(860))
        right = left + px(860);
    while (count < MOST && p->line[count].text) {
        const Line *q = &p->line[count++];
        int n = q->keys ? keys(NULL, c.dc, q->keys, 0, 0, 0) : 0;
        wide = n > wide ? n : wide;
        short_lines &= wcslen(q->hint) < 12;
    }
    wide = wide && wide < px(90) ? px(90) : wide;
    int second = right - px(16) - wide, first = second - px(24) - wide; /* the two columns of buttons */
    r = (RECT){left, px(18), right, px(48)};
    words(&c, p->name, r, large, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE);
    r = (RECT){left, px(48), right, px(70)};
    words(&c, p->about, r, font, quiet(), DT_SINGLELINE | DT_END_ELLIPSIS);
    if (wide) {
        top += px(20);
        r = (RECT){first, px(76), second, top};
        words(&c, L"Controller", r, font, quiet(), DT_SINGLELINE);
        r = (RECT){second, px(76), right, top};
        words(&c, L"Keyboard", r, font, quiet(), DT_SINGLELINE);
    }

    int y[MOST + 1], text_right = first - px(20); /* a line without buttons is as wide as the card */
    y[0] = top;
    for (int i = 0; i < count; i++) {
        RECT t = {0, 0, (p->line[i].keys ? text_right : right - px(16)) - left - px(16), 0};
        SelectObject(c.dc, font);
        DrawTextW(c.dc, p->line[i].hint, -1, &t, DT_CALCRECT | DT_NOPREFIX | DT_WORDBREAK);
        y[i + 1] = y[i] + (short_lines ? px(36) : px(8) + px(19) + t.bottom + px(9));
    }
    box(&c, left, top, right, y[count], px(8), line_colour());
    box(&c, left + 1, top + 1, right - 1, y[count] - 1, px(8) - 1, GetSysColor(COLOR_WINDOW));
    for (int i = 0; i < count; i++) {
        const Line *q = &p->line[i];
        int middle = (y[i] + y[i + 1]) / 2;
        if (i)
            box(&c, left, y[i], right, y[i] + 1, 0, line_colour());
        if (short_lines) {
            r = (RECT){left + px(16), y[i], left + px(170), y[i + 1]};
            words(&c, q->text, r, bold, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_VCENTER);
            r = (RECT){left + px(170), y[i], first, y[i + 1]};
            words(&c, q->hint, r, font, quiet(), DT_SINGLELINE | DT_VCENTER);
        } else {
            r = (RECT){left + px(16), y[i] + px(8), q->keys ? text_right : right - px(16), y[i + 1]};
            words(&c, q->text, r, bold, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_END_ELLIPSIS);
            r.top += px(19);
            words(&c, q->hint, r, font, quiet(), DT_WORDBREAK);
        }
        if (q->keys) {
            keys(&c, c.dc, q->keys, first, middle, 0);
            keys(&c, c.dc, q->keys, second, middle, 1);
        }
    }
    if (wide) {
        r = (RECT){left, y[count] + px(8), right, y[count] + px(30)};
        words(&c, L"The buttons are those of a PlayStation controller with the game's standard controls", r, font, quiet(),
              DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    canvas_end(&c);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    RECT r;
    switch (m) {
    case WM_CREATE:
        win = w;
        nav = CreateWindowExW(0, L"LISTBOX", L"Guide", WS_CHILD | WS_VISIBLE | WS_TABSTOP | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS |
                              LBS_NOTIFY | LBS_NOINTEGRALHEIGHT, 0, 0, 10, 10, w, (HMENU)(INT_PTR)NAV, GetModuleHandleW(NULL), NULL);
        SendMessageW(nav, WM_SETFONT, (WPARAM)font, 0);
        SendMessageW(nav, LB_SETITEMHEIGHT, 0, px(38));
        for (int i = 0; i < PARTS; i++)
            SendMessageW(nav, LB_ADDSTRING, 0, (LPARAM)parts[i].name);
        SendMessageW(nav, LB_SETCURSEL, 0, 0);
        return 0;
    case WM_SIZE:
        GetClientRect(w, &r);
        MoveWindow(nav, px(16), px(18), px(192), r.bottom - px(36), TRUE);
        InvalidateRect(w, NULL, FALSE);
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
    case WM_CTLCOLORLISTBOX:
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    case WM_DRAWITEM:
        if (((const DRAWITEMSTRUCT *)lp)->itemID < PARTS)
            group_line((const DRAWITEMSTRUCT *)lp, parts[((const DRAWITEMSTRUCT *)lp)->itemID].name, font, bold);
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wp) == NAV && HIWORD(wp) == LBN_SELCHANGE) {
            LRESULT n = SendMessageW(nav, LB_GETCURSEL, 0, 0);
            now = n < 0 ? now : (int)n;
            InvalidateRect(w, NULL, FALSE);
        }
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

HWND guide_page(HWND parent)
{
    NONCLIENTMETRICSW metrics = {.cbSize = sizeof metrics};
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_guide"};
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
    return CreateWindowExW(WS_EX_CONTROLPARENT, L"cb2_guide", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10, parent, NULL,
                           c.hInstance, NULL);
}

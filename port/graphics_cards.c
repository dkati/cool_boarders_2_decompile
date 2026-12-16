/* The graphics cards that Windows has, for the setting graphics_card (settings.c). video.c draws
 * with the one that is chosen; the workshop lists them.
 *
 * dxgi.dll is loaded by hand, as d3d11.dll in video.c: the game still starts without it, and its
 * DLLs must not take the addresses that the game needs. */
#define COBJMACROS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dxgi.h>
#include <string.h>
#include "graphics_cards.h"

/* IDXGIFactory1, here so that no other file needs INITGUID */
static const GUID factory_id = {0x770aae78, 0xf26f, 0x4dba, {0xa8, 0x29, 0x25, 0x3c, 0x83, 0xd1, 0xb3, 0x87}};

static IDXGIFactory1 *factory(void)
{
    typedef HRESULT(WINAPI * Make)(REFIID, void **);
    HMODULE m = LoadLibraryA("dxgi.dll");
    Make make = m ? (Make)(void *)GetProcAddress(m, "CreateDXGIFactory1") : NULL;
    IDXGIFactory1 *f = NULL;
    if (!make || FAILED(make(&factory_id, (void **)&f)))
        return NULL;
    return f;
}

/* The i-th real card (not the one that draws with the processor), with its name; NULL = no more */
static IDXGIAdapter1 *card(IDXGIFactory1 *f, UINT *at, wchar_t name[CARD_NAME])
{
    IDXGIAdapter1 *a;
    while (SUCCEEDED(IDXGIFactory1_EnumAdapters1(f, (*at)++, &a))) {
        DXGI_ADAPTER_DESC1 d;
        if (SUCCEEDED(IDXGIAdapter1_GetDesc1(a, &d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)) {
            wcsncpy(name, d.Description, CARD_NAME - 1);
            name[CARD_NAME - 1] = 0;
            return a;
        }
        IDXGIAdapter1_Release(a);
    }
    return NULL;
}

int graphics_cards(wchar_t names[CARDS_MOST][CARD_NAME])
{
    IDXGIFactory1 *f = factory();
    IDXGIAdapter1 *a;
    UINT at = 0;
    int n = 0;
    if (!f)
        return 0;
    while (n < CARDS_MOST && (a = card(f, &at, names[n]))) {
        IDXGIAdapter1_Release(a);
        int twice = 0; /* two cards of the same kind: the game takes the first */
        for (int i = 0; i < n; i++)
            twice |= !wcscmp(names[i], names[n]);
        n += !twice;
    }
    IDXGIFactory1_Release(f);
    return n;
}

void *graphics_card_find(const char *name)
{
    wchar_t want[CARD_NAME], have[CARD_NAME];
    IDXGIFactory1 *f;
    IDXGIAdapter1 *a, *found = NULL;
    UINT at = 0;
    if (!name[0] || !MultiByteToWideChar(CP_UTF8, 0, name, -1, want, CARD_NAME) || !(f = factory()))
        return NULL;
    while (!found && (a = card(f, &at, have))) {
        if (!wcscmp(have, want))
            found = a;
        else
            IDXGIAdapter1_Release(a);
    }
    IDXGIFactory1_Release(f);
    return found;
}

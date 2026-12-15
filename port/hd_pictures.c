/* HD pictures: the player's own finer versions of the game's flat pictures (menus, the race screen, words), in the folder
 * textures beside the game. video.c knows each picture by a fingerprint of the colours it shows (VIDEO_KEY_DIGITS hex
 * digits), so the American and the Japanese menus, which put different pictures at the same place, each have their own.
 * A file's name begins with its fingerprint; what follows is free, for the player's own words. Folders in textures are
 * looked into too, but not textures\dump: there the game puts the pictures it shows (save_pictures), for the player to
 * make finer ones from. Windows' own decoders (WIC) read and write them; they are loaded when the game starts using
 * them, so that the game needs nothing more to start. */
#define INITGUID
#define COBJMACROS
#include <windows.h>
#include <wincodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "video.h"

#define FOLDER L"textures"
#define DUMP L"textures\\dump"

typedef struct {
    u64 key;
    wchar_t *path;
    int bad; /* it could not be read */
} Found;
static Found *found;
static int found_count, found_room, looked;

static IWICImagingFactory *factory(void)
{
    static IWICImagingFactory *f;
    static int tried;
    if (!f && !tried) {
        tried = 1;
        HMODULE ole = LoadLibraryW(L"ole32.dll");
        HRESULT(WINAPI * start)(LPVOID, DWORD) = ole ? (void *)GetProcAddress(ole, "CoInitializeEx") : NULL;
        HRESULT(WINAPI * make)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID *) = ole ? (void *)GetProcAddress(ole, "CoCreateInstance") : NULL;
        if (start && make) {
            start(NULL, COINIT_MULTITHREADED); /* already started in another way is good too */
            if (FAILED(make(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&f)))
                f = NULL;
        }
        if (!f)
            fprintf(stderr, "hd pictures: Windows cannot read PNG files here\n");
    }
    return f;
}

#define RELEASE(type, p) do { if (p) type##_Release(p); } while (0)

static int hex(wchar_t c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }

static void add(u64 key, const wchar_t *path)
{
    if (found_count == found_room) {
        int room = found_room ? found_room * 2 : 256;
        Found *more = realloc(found, (size_t)room * sizeof *found);
        if (!more)
            return;
        found = more, found_room = room;
    }
    found[found_count++] = (Found){key, _wcsdup(path), 0};
}

static void look_in(const wchar_t *dir, int depth)
{
    wchar_t pattern[MAX_PATH], path[MAX_PATH];
    WIN32_FIND_DATAW d;
    _snwprintf(pattern, MAX_PATH, L"%ls\\*", dir);
    pattern[MAX_PATH - 1] = 0;
    HANDLE h = FindFirstFileW(pattern, &d);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        _snwprintf(path, MAX_PATH, L"%ls\\%ls", dir, d.cFileName);
        path[MAX_PATH - 1] = 0;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (d.cFileName[0] != '.' && depth < 4 && _wcsicmp(path, DUMP))
                look_in(path, depth + 1);
            continue;
        }
        size_t n = wcslen(d.cFileName);
        if (n < VIDEO_KEY_DIGITS + 4 || _wcsicmp(d.cFileName + n - 4, L".png"))
            continue;
        u64 key = 0;
        int i = 0;
        for (; i < VIDEO_KEY_DIGITS && hex(d.cFileName[i]) >= 0; i++)
            key = key << 4 | (u64)hex(d.cFileName[i]);
        if (i == VIDEO_KEY_DIGITS && hex(d.cFileName[i]) < 0)
            add(key, path);
    } while (FindNextFileW(h, &d));
    FindClose(h);
}

static int by_key(const void *a, const void *b)
{
    u64 x = ((const Found *)a)->key, y = ((const Found *)b)->key;
    return x < y ? -1 : x > y;
}

/* What is in the folder now */
void hd_look(void)
{
    for (int i = 0; i < found_count; i++)
        free(found[i].path);
    found_count = 0;
    looked = 1;
    look_in(FOLDER, 0);
    qsort(found, (size_t)found_count, sizeof *found, by_key);
    if (found_count)
        fprintf(stderr, "hd pictures: %d in textures\n", found_count);
}

static const Found *find(u64 key)
{
    if (!looked)
        hd_look();
    int lo = 0, hi = found_count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (found[mid].key == key)
            return &found[mid];
        if (found[mid].key < key)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return NULL;
}

int hd_any(void)
{
    if (!looked)
        hd_look();
    return found_count > 0;
}

int hd_known(u64 key)
{
    const Found *f = find(key);
    return f && !f->bad;
}

/* The picture of this fingerprint, in RGBA with the colours already times how solid they are (premultiplied), to free
   with free(); NULL = there is none, or it cannot be read */
u8 *hd_load(u64 key, int *w, int *h)
{
    const Found *f = find(key);
    IWICImagingFactory *wic = f ? factory() : NULL;
    IWICBitmapDecoder *file = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *colours = NULL;
    UINT pw = 0, ph = 0;
    u8 *p = NULL;
    if (wic && SUCCEEDED(IWICImagingFactory_CreateDecoderFromFilename(wic, f->path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &file)) &&
        SUCCEEDED(IWICBitmapDecoder_GetFrame(file, 0, &frame)) && SUCCEEDED(IWICImagingFactory_CreateFormatConverter(wic, &colours)) &&
        SUCCEEDED(IWICFormatConverter_Initialize(colours, (IWICBitmapSource *)frame, &GUID_WICPixelFormat32bppPRGBA, WICBitmapDitherTypeNone,
                                                 NULL, 0, WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(IWICFormatConverter_GetSize(colours, &pw, &ph)) && pw && ph && pw <= 8192 && ph <= 8192 &&
        (p = malloc((size_t)pw * ph * 4)) &&
        FAILED(IWICBitmapSource_CopyPixels((IWICBitmapSource *)colours, NULL, pw * 4, pw * ph * 4, p))) {
        free(p);
        p = NULL;
    }
    RELEASE(IWICFormatConverter, colours);
    RELEASE(IWICBitmapFrameDecode, frame);
    RELEASE(IWICBitmapDecoder, file);
    if (f && !p) {
        fprintf(stderr, "hd pictures: %ls cannot be read\n", f->path);
        ((Found *)f)->bad = 1;
    }
    *w = (int)pw, *h = (int)ph;
    return p;
}

/* Keep a picture the game shows in textures\dump, once: rgba w x h, see-through where it is 0 */
void hd_dump(u64 key, const u8 *rgba, int w, int h)
{
    wchar_t path[MAX_PATH];
    IWICImagingFactory *wic = factory();
    IWICStream *file = NULL;
    IWICBitmapEncoder *png = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppRGBA;
    _snwprintf(path, MAX_PATH, DUMP L"\\%0*llx_%dx%d.png", VIDEO_KEY_DIGITS, (unsigned long long)key, w, h);
    path[MAX_PATH - 1] = 0;
    if (!wic || GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES)
        return;
    CreateDirectoryW(FOLDER, NULL);
    CreateDirectoryW(DUMP, NULL);
    int good = SUCCEEDED(IWICImagingFactory_CreateStream(wic, &file)) && SUCCEEDED(IWICStream_InitializeFromFilename(file, path, GENERIC_WRITE)) &&
               SUCCEEDED(IWICImagingFactory_CreateEncoder(wic, &GUID_ContainerFormatPng, NULL, &png)) &&
               SUCCEEDED(IWICBitmapEncoder_Initialize(png, (IStream *)file, WICBitmapEncoderNoCache)) &&
               SUCCEEDED(IWICBitmapEncoder_CreateNewFrame(png, &frame, NULL)) && SUCCEEDED(IWICBitmapFrameEncode_Initialize(frame, NULL)) &&
               SUCCEEDED(IWICBitmapFrameEncode_SetSize(frame, (UINT)w, (UINT)h)) &&
               SUCCEEDED(IWICBitmapFrameEncode_SetPixelFormat(frame, &format)) && IsEqualGUID(&format, &GUID_WICPixelFormat32bppRGBA) &&
               SUCCEEDED(IWICBitmapFrameEncode_WritePixels(frame, (UINT)h, (UINT)w * 4, (UINT)(w * h * 4), (BYTE *)rgba)) &&
               SUCCEEDED(IWICBitmapFrameEncode_Commit(frame)) && SUCCEEDED(IWICBitmapEncoder_Commit(png));
    RELEASE(IWICBitmapFrameEncode, frame);
    RELEASE(IWICBitmapEncoder, png);
    RELEASE(IWICStream, file);
    if (!good) {
        DeleteFileW(path);
        fprintf(stderr, "hd pictures: cannot write %ls\n", path);
    }
}

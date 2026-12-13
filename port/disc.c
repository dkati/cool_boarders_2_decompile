/* Start-up: find the folder with the player's files and the disc image, and take the game's
 * program from the image. The image is, in this order: CB2_DISC, a file dropped on the exe, the
 * one named in cb2.ini, the one in original_rom/, or what the player picks (kept in cb2.ini). */
#include "runtime.h"
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void cd_set_image(FILE *f);                          /* cdrom.c */
int cd_read_file(const char *name, u8 *out, u32 max); /* size, or -1 */

#define INI L"cb2.ini"
#define DEFAULT_IMAGE L"original_rom\\Cool Boarders 2 (Track 01).bin"
enum { EXE_SIZE = 266240, PATH_MAX_ = 1024 };
#define EXE_HASH 0x49E5F3C0u /* FNV-1a of SCUS_943.58, the version this port was made from */

u8 disc_exe[EXE_SIZE];

static int exists(const wchar_t *dir, const wchar_t *name)
{
    wchar_t p[PATH_MAX_];
    _snwprintf(p, PATH_MAX_, L"%ls\\%ls", dir, name);
    p[PATH_MAX_ - 1] = 0;
    return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}

static int players_folder(const wchar_t *dir)
{
    return exists(dir, INI) || exists(dir, L"saves") || exists(dir, L"original_rom");
}

/* Saves and settings are in the current folder, or else beside the exe or up to 3 folders above */
static void find_folder(void)
{
    wchar_t own[PATH_MAX_], dir[PATH_MAX_], *slash;
    if (players_folder(L".") || !GetModuleFileNameW(NULL, own, PATH_MAX_ - 1))
        return;
    own[PATH_MAX_ - 1] = 0;
    if (!(slash = wcsrchr(own, L'\\')))
        return;
    *slash = 0;
    wcscpy(dir, own);
    for (int i = 0; i < 4; i++) {
        if (players_folder(dir)) {
            SetCurrentDirectoryW(dir);
            return;
        }
        if (!(slash = wcsrchr(dir, L'\\')))
            break;
        *slash = 0;
    }
    SetCurrentDirectoryW(own);
}

/* A .cue names its tracks' files; the first is the one with the game's files */
static int first_track(const wchar_t *cue, wchar_t *out)
{
    char line[1024];
    wchar_t name[PATH_MAX_];
    FILE *f = _wfopen(cue, L"r");
    int found = 0;
    while (f && !found && fgets(line, sizeof line, f)) {
        char *p = line + (strncmp(line, "\xEF\xBB\xBF", 3) ? 0 : 3), *end;
        p += strspn(p, " \t");
        if (_strnicmp(p, "FILE", 4))
            continue;
        p += 4 + strspn(p + 4, " \t");
        if (*p == '"') {
            end = strchr(++p, '"');
        } else {
            end = p + strcspn(p, " \t\r\n");
        }
        if (!end)
            break;
        *end = 0;
        if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, p, -1, name, PATH_MAX_))
            MultiByteToWideChar(CP_ACP, 0, p, -1, name, PATH_MAX_);
        found = 1;
    }
    if (f)
        fclose(f);
    if (!found)
        return 0;
    const wchar_t *slash = wcsrchr(cue, L'\\'), *s2 = wcsrchr(cue, L'/');
    if (s2 > slash)
        slash = s2;
    int whole = name[0] == L'\\' || (name[0] && name[1] == L':');
    _snwprintf(out, PATH_MAX_, L"%.*ls%ls", whole || !slash ? 0 : (int)(slash + 1 - cue), cue, name);
    out[PATH_MAX_ - 1] = 0;
    return 1;
}

/* Use this image. NULL = good, otherwise what is wrong with it */
static const char *use_image(const wchar_t *path)
{
    static const u8 sync[12] = {0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0};
    wchar_t bin[PATH_MAX_];
    const wchar_t *dot = wcsrchr(path, L'.');
    u8 head[12];
    u32 hash = 0x811C9DC5u;
    if (dot && !_wcsicmp(dot, L".cue")) {
        if (!first_track(path, bin))
            return "This .cue file does not name a track file.";
        path = bin;
    }
    FILE *f = _wfopen(path, L"rb");
    if (!f)
        return "The disc image cannot be opened.";
    if (fread(head, 1, 12, f) != 12 || memcmp(head, sync, 12)) {
        fclose(f);
        return "This is not a complete copy of the disc's first track. Movies and music need a "
               ".bin with all data (usually with a .cue beside it).";
    }
    cd_set_image(f);
    int size = cd_read_file("\\SCUS_943.58;1", disc_exe, EXE_SIZE);
    for (int i = 0; i < size; i++)
        hash = (hash ^ disc_exe[i]) * 0x01000193u;
    if (size == EXE_SIZE && hash == EXE_HASH)
        return NULL;
    cd_set_image(NULL);
    fclose(f);
    return size < 0 ? "This is not the US version of Cool Boarders 2 (SCUS-94358)."
                    : "The game's program in this image is not the known US version.";
}

/* cb2.ini has lines like name=value */
static const char *ini_value(char *line, const char *name)
{
    char *p = line + strspn(line, " \t");
    size_t n = strlen(name);
    if (_strnicmp(p, name, n))
        return NULL;
    p += n + strspn(p + n, " \t");
    if (*p++ != '=')
        return NULL;
    p += strspn(p, " \t");
    p[strcspn(p, "\r\n")] = 0;
    return p;
}

extern int skip_loading; /* cdrom.c */
static int skip_intro, skip_uep_systems, skip_sony_presents;
int port_skip_intro(void) { return skip_intro; }             /* for src/ovl/mode_sel.c */
int port_skip_uep_systems(void) { return skip_uep_systems; } /* for src/ovl/init.c */
int port_skip_sony_presents(void) { return skip_sony_presents; }

/* the true/false settings; the values above are the defaults */
static struct { const char *name; int *value, in_ini; } settings[] = {
    {"skip_loading", &skip_loading, 0},
    {"skip_intro", &skip_intro, 0},
    {"skip_uep_systems", &skip_uep_systems, 0},
    {"skip_sony_presents", &skip_sony_presents, 0},
};
enum { SETTINGS = sizeof settings / sizeof settings[0] };

static int is_true(const char *v)
{
    return !_strnicmp(v, "true", 4) || !_strnicmp(v, "yes", 3) || !_strnicmp(v, "on", 2) || *v == '1';
}

/* Add the settings that are not in the file, so that the player can see what can be set */
static void complete_ini(int new_line)
{
    FILE *f = NULL;
    for (int i = 0; i < SETTINGS; i++) {
        if (settings[i].in_ini || (!f && !(f = _wfopen(INI, L"a"))))
            continue;
        fprintf(f, "%s%s=%s\n", new_line ? "\n" : "", settings[i].name, *settings[i].value ? "true" : "false");
        new_line = 0;
    }
    if (f)
        fclose(f);
}

static int ini_open_line; /* the file's last line has no end */

static int from_ini(wchar_t *path) /* 1 = it names a disc image */
{
    char line[PATH_MAX_ * 3];
    const char *v;
    FILE *f = _wfopen(INI, L"r");
    int found = 0;
    ini_open_line = 0;
    while (f && fgets(line, sizeof line, f)) {
        ini_open_line = !strchr(line, '\n');
        if ((v = ini_value(line, "disc")))
            found = MultiByteToWideChar(CP_UTF8, 0, v, -1, path, PATH_MAX_) > 1;
        for (int i = 0; i < SETTINGS; i++)
            if ((v = ini_value(line, settings[i].name))) {
                settings[i].in_ini = 1;
                *settings[i].value = is_true(v);
            }
    }
    if (f)
        fclose(f);
    return found;
}

static void to_ini(const wchar_t *path) /* remember this image */
{
    char s[PATH_MAX_ * 3];
    FILE *f = _wfopen(INI, L"w");
    if (!f)
        return;
    if (WideCharToMultiByte(CP_UTF8, 0, path, -1, s, sizeof s, NULL, NULL))
        fprintf(f, "disc=%s\n", s);
    fclose(f);
    for (int i = 0; i < SETTINGS; i++)
        settings[i].in_ini = 0;
    complete_ini(0);
}

static int ask(wchar_t *path)
{
    OPENFILENAMEW o = {0};
    path[0] = 0;
    o.lStructSize = sizeof o;
    o.lpstrFilter = L"Disc image (*.cue, *.bin)\0*.cue;*.bin;*.img\0All files\0*.*\0";
    o.lpstrFile = path;
    o.nMaxFile = PATH_MAX_;
    o.lpstrTitle = L"Choose your Cool Boarders 2 disc image";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    /* not linked: at program start its DLLs would take the addresses the game needs */
    HMODULE m = LoadLibraryA("comdlg32.dll");
    BOOL(WINAPI *open)(OPENFILENAMEW *) = m ? (void *)GetProcAddress(m, "GetOpenFileNameW") : NULL;
    return open && open(&o);
}

/* 1 = there is an image and disc_exe has the program */
int disc_start(const char *dropped)
{
    wchar_t path[PATH_MAX_], ini[PATH_MAX_];
    const char *env = getenv("CB2_DISC"), *wrong;
    int named = 1, save = 0;
    if (!env && dropped) { /* before the folder changes */
        wchar_t rel[PATH_MAX_];
        if (!MultiByteToWideChar(CP_ACP, 0, dropped, -1, rel, PATH_MAX_) ||
            !GetFullPathNameW(rel, PATH_MAX_, path, NULL))
            return 0;
        save = 1;
    }
    find_folder();
    int in_ini = from_ini(ini);
    if (env)
        MultiByteToWideChar(CP_ACP, 0, env, -1, path, PATH_MAX_);
    else if (!dropped) {
        wcscpy(path, in_ini ? ini : DEFAULT_IMAGE);
        named = in_ini;
    }
    while ((wrong = use_image(path))) {
        fprintf(stderr, "disc image %ls: %s\n", path, wrong);
        if (getenv("CB2_HEADLESS"))
            return 0;
        if (named)
            MessageBoxA(NULL, wrong, "Cool Boarders 2", MB_OK | MB_ICONWARNING);
        if (!ask(path))
            return 0;
        named = save = 1;
    }
    if (save)
        to_ini(path);
    else
        complete_ini(ini_open_line);
    return 1;
}

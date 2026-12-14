/* cb2.ini, the folder with the player's files and the files of the disc image. It needs nothing of the
 * game, so that the workshop (editor/) has the same settings. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "settings.h"
#include "controls.h"

#define INI L"cb2.ini"

static int exists(const wchar_t *dir, const wchar_t *name)
{
    wchar_t p[PATH_LONG];
    _snwprintf(p, PATH_LONG, L"%ls\\%ls", dir, name);
    p[PATH_LONG - 1] = 0;
    return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}

static int players_folder(const wchar_t *dir)
{
    return exists(dir, INI) || exists(dir, L"saves") || exists(dir, IMAGES_FOLDER);
}

/* Saves and settings are in the current folder, or else beside the exe or up to 3 folders above */
void find_folder(void)
{
    wchar_t own[PATH_LONG], dir[PATH_LONG], *slash;
    if (players_folder(L".") || !GetModuleFileNameW(NULL, own, PATH_LONG - 1))
        return;
    own[PATH_LONG - 1] = 0;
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

wchar_t *disc_files[100];
int disc_file_count;

static const wchar_t *file_part(const wchar_t *path)
{
    const wchar_t *a = wcsrchr(path, L'\\'), *b = wcsrchr(path, L'/');
    return a || b ? (a > b ? a : b) + 1 : path;
}

static void add_file(const wchar_t *path)
{
    if (disc_file_count < 100)
        disc_files[disc_file_count++] = _wcsdup(path);
}

static void forget_files(void)
{
    while (disc_file_count)
        free(disc_files[--disc_file_count]);
}

/* Take the files that a .cue names */
static int read_cue(const wchar_t *cue)
{
    char line[1024];
    wchar_t name[PATH_LONG], path[PATH_LONG];
    FILE *f = _wfopen(cue, L"r");
    forget_files();
    while (f && fgets(line, sizeof line, f)) {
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
        if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, p, -1, name, PATH_LONG))
            MultiByteToWideChar(CP_ACP, 0, p, -1, name, PATH_LONG);
        int whole = name[0] == L'\\' || (name[0] && name[1] == L':');
        _snwprintf(path, PATH_LONG, L"%.*ls%ls", whole ? 0 : (int)(file_part(cue) - cue), cue, name);
        path[PATH_LONG - 1] = 0;
        add_file(path);
    }
    if (f)
        fclose(f);
    return disc_file_count;
}

/* For a .bin: a .cue beside it that begins with it names the files with the music */
static void find_cue(const wchar_t *bin)
{
    WIN32_FIND_DATAW d;
    wchar_t path[PATH_LONG];
    int folder = (int)(file_part(bin) - bin), found = 0;
    _snwprintf(path, PATH_LONG, L"%.*ls*.cue", folder, bin);
    path[PATH_LONG - 1] = 0;
    HANDLE h = FindFirstFileW(path, &d);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            _snwprintf(path, PATH_LONG, L"%.*ls%ls", folder, bin, d.cFileName);
            path[PATH_LONG - 1] = 0;
            found = read_cue(path) && !_wcsicmp(file_part(disc_files[0]), file_part(bin));
        } while (!found && FindNextFileW(h, &d));
        FindClose(h);
    }
    if (!found) {
        forget_files();
        add_file(bin);
    }
}

int disc_find_files(const wchar_t *path)
{
    const wchar_t *dot = wcsrchr(path, L'.');
    if (dot && !_wcsicmp(dot, L".cue"))
        return read_cue(path);
    find_cue(path);
    return disc_file_count;
}

/* The files of another edition's disc (killing_session.c): the .cue in its folder */
wchar_t *second_files[100], *europe_files[100];

static int find_in(const wchar_t *folder, wchar_t **files)
{
    wchar_t *keep[100];
    WIN32_FIND_DATAW d;
    int kept = disc_file_count, count = 0;
    wchar_t path[MAX_PATH + 32];
    _snwprintf(path, MAX_PATH + 32, L"%ls\\*.cue", folder);
    HANDLE h = FindFirstFileW(path, &d);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    memcpy(keep, disc_files, sizeof keep);
    disc_file_count = 0;
    do {
        _snwprintf(path, MAX_PATH + 32, L"%ls\\%ls", folder, d.cFileName);
        path[MAX_PATH + 31] = 0;
        count = read_cue(path);
    } while (!count && FindNextFileW(h, &d));
    FindClose(h);
    memcpy(files, disc_files, (size_t)count * sizeof files[0]);
    memcpy(disc_files, keep, sizeof keep);
    disc_file_count = kept;
    return count;
}

int disc_find_second(void) { return find_in(JAPAN_FOLDER, second_files); }

int disc_find_europe(void)
{
    int count = find_in(EUROPE_FOLDER, europe_files);
    return count == 20 ? count : 0; /* the other editions have 21 tracks */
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

/* The settings' values: these are the standard ones */
int opt_graphics, opt_resolution, opt_smooth = 1, opt_effect, opt_fullscreen, opt_wide = 1; /* video.c */
int opt_fast_forward = 4;                                   /* platform.c: how many times faster, less 2 */
int opt_playlist, opt_playlist_menus, opt_playlist_mix;     /* music.c */
int opt_menu_music = 1, opt_race_music = 3, opt_ks_voices = 1, opt_ks_loading = 2, opt_ks_menus, opt_ks_movies; /* killing_session.c */
int opt_title;                                              /* the same: the disc that the title screen is from */
int opt_metres = 1;                                         /* units.c */
int skip_loading = 1;                                       /* cdrom.c: 1 = do not wait for the drive */
static int skip_intro = 1, skip_uep_systems = 1, skip_sony_presents = 1, unlock_players, unlock_boards, extra_clothes = 1;
int port_extra_clothes(void) { return extra_clothes; }       /* for src/ovl/init.c and mode_sel.c */
int port_unlock_players(void) { return unlock_players; }     /* for src/ovl/main_sel.c */
int port_unlock_boards(void) { return unlock_boards; }       /* the same */
int port_skip_intro(void) { return skip_intro; }             /* for src/ovl/mode_sel.c */
int port_skip_uep_systems(void) { return skip_uep_systems; } /* for src/ovl/init.c */
int port_skip_sony_presents(void) { return skip_sony_presents; }

/* controls.c */
#define STANDARD_KEY(name, bit, key) K_##key,
#define STANDARD_PAD(name, bit, key) B_##name,
#define B_fast_forward B_touchpad
int opt_f9 = 1; /* platform.c: F9 leads to the finish line of Snow Ruins */
int opt_keys[CONTROLS] = {CONTROL_LIST(STANDARD_KEY)}, opt_pads[CONTROLS] = {CONTROL_LIST(STANDARD_PAD)};
#define KEY_NAME(name, vk, text) "," #name
#define PAD_NAME(name, bit, sony, xbox, brief) "," #name
const char key_names[] = "none" KEY_LIST(KEY_NAME), pad_names[] = "none" PAD_LIST(PAD_NAME);

const char yes_no[] = "false,true";
#define WHICH_DISC "cool_boarders_2,killing_session,both"
Setting settings[] = {
    {"graphics", &opt_graphics, "modern,ps1", 0, 0},
    {"resolution", &opt_resolution, "auto,1,2,3,4,5,6,7,8,9,10,11,12", 0, 0},
    {"smooth_textures", &opt_smooth, yes_no, 0, 0},
    {"screen_effect", &opt_effect, "none,scanlines,crt", 0, 0},
    {"widescreen", &opt_wide, yes_no, 0, 0},
    {"fullscreen", &opt_fullscreen, yes_no, 0, 0},
    {"fast_forward", &opt_fast_forward, "2,3,4,5,6", 0, 0},
    {"playlist", &opt_playlist, yes_no, 0, 0},
    {"playlist_in_menus", &opt_playlist_menus, yes_no, 0, 0},
    {"playlist_shuffle", &opt_playlist_mix, yes_no, 0, 0},
    {"extra_clothes", &extra_clothes, yes_no, 0, 0},
    {"unlock_players", &unlock_players, yes_no, 0, 0},
    {"unlock_boards", &unlock_boards, yes_no, 0, 0},
    {"units", &opt_metres, "miles,metres", 0, 0},
    {"menu_music", &opt_menu_music, "cool_boarders_2,europe,both", 0, 0},
    {"race_music", &opt_race_music, "cool_boarders_2,new,all,europe", 0, 0},
    {"killing_session_voices", &opt_ks_voices, yes_no, 0, 0},
    {"killing_session_loading", &opt_ks_loading, WHICH_DISC, 0, 0},
    {"title_screen", &opt_title, "cool_boarders_2,killing_session,europe", 0, 0},
    {"killing_session_menus", &opt_ks_menus, yes_no, 0, 0},
    {"killing_session_movies", &opt_ks_movies, yes_no, 0, 0},
    {"skip_loading", &skip_loading, yes_no, 0, 0},
    {"skip_intro", &skip_intro, yes_no, 0, 0},
    {"skip_uep_systems", &skip_uep_systems, yes_no, 0, 0},
    {"skip_sony_presents", &skip_sony_presents, yes_no, 0, 0},
#define KEY_SETTING(name, bit, key) {"key_" #name, &opt_keys[CONTROL_##name], key_names, 0, 0},
#define PAD_SETTING(name, bit, key) {"pad_" #name, &opt_pads[CONTROL_##name], pad_names, 0, 0},
    CONTROL_LIST(KEY_SETTING)
    CONTROL_LIST(PAD_SETTING)
    {"f9_snow_ruins", &opt_f9, yes_no, 0, 0},
};
enum { SETTINGS = sizeof settings / sizeof settings[0] };
const int setting_count = SETTINGS;

static int is_true(const char *v)
{
    return !_strnicmp(v, "true", 4) || !_strnicmp(v, "yes", 3) || !_strnicmp(v, "on", 2) || *v == '1';
}

static int choice(int setting, const char *v) /* -1 = none of them */
{
    const char *c = settings[setting].choices;
    size_t n = strcspn(v, " \t\r\n");
    if (c == yes_no)
        return is_true(v);
    for (int i = 0;; i++) {
        size_t len = strcspn(c, ",");
        if (len == n && !_strnicmp(c, v, n))
            return i;
        if (!c[len])
            return -1;
        c += len + 1;
    }
}

static void write_setting(FILE *f, int setting)
{
    const char *c = settings[setting].choices;
    for (int i = *settings[setting].value; i > 0; i--)
        c += strcspn(c, ",") + 1;
    fprintf(f, "%s=%.*s\n", settings[setting].name, (int)strcspn(c, ","), c);
}

/* A setting was changed with a key or in a window: change its line too */
static void change_line(const int *value)
{
    static char text[16384];
    char line[PATH_LONG * 3];
    size_t n;
    FILE *f = _wfopen(INI, L"r");
    if (!f)
        return;
    n = fread(text, 1, sizeof text, f);
    int whole = n < sizeof text && feof(f);
    fclose(f);
    if (!whole || !(f = _wfopen(INI, L"w")))
        return;
    text[n] = 0;
    for (char *p = text; *p;) {
        size_t len = strcspn(p, "\n");
        int own = -1;
        snprintf(line, sizeof line, "%.*s", (int)len, p);
        for (int i = 0; i < SETTINGS; i++)
            if (settings[i].value == value && ini_value(line, settings[i].name))
                own = i;
        if (own >= 0)
            write_setting(f, own);
        else
            fprintf(f, "%.*s\n", (int)len, p);
        p += len + (p[len] == '\n');
    }
    fclose(f);
}

void setting_changed(const int *value)
{
    change_line(value);
}

/* Add the settings that are not in the file, so that the player can see what can be set */
static void complete_ini(int new_line)
{
    FILE *f = NULL;
    for (int i = 0; i < SETTINGS; i++) {
        if (settings[i].in_ini || (!f && !(f = _wfopen(INI, L"a"))))
            continue;
        if (new_line)
            fputc('\n', f);
        write_setting(f, i);
        new_line = 0;
        settings[i].in_ini = 1;
    }
    if (f)
        fclose(f);
}

static int ini_open_line; /* the file's last line has no end */

int settings_read(wchar_t *path)
{
    char line[PATH_LONG * 3];
    const char *v;
    FILE *f = _wfopen(INI, L"r");
    int found = 0;
    static int before;
    if (!before++)
        for (int i = 0; i < SETTINGS; i++)
            settings[i].standard = *settings[i].value;
    for (int i = 0; i < SETTINGS; i++)
        settings[i].in_ini = 0;
    ini_open_line = 0;
    while (f && fgets(line, sizeof line, f)) {
        ini_open_line = !strchr(line, '\n');
        if ((v = ini_value(line, "disc")))
            found = MultiByteToWideChar(CP_UTF8, 0, v, -1, path, PATH_LONG) > 1;
        for (int i = 0; i < SETTINGS; i++)
            if ((v = ini_value(line, settings[i].name))) {
                settings[i].in_ini = 1;
                int c = choice(i, v);
                if (c >= 0)
                    *settings[i].value = c;
            }
    }
    if (f)
        fclose(f);
    for (int i = 0; i < SETTINGS; i++) /* a file from when that setting was for the title screen too */
        if (settings[i].value == &opt_title && !settings[i].in_ini)
            opt_title = opt_ks_menus;
    return found;
}

void settings_disc(const wchar_t *path)
{
    char s[PATH_LONG * 3];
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

void settings_complete(void)
{
    complete_ini(ini_open_line);
    ini_open_line = 0;
}

/* The sound for the page of the music (music_window.c): port/music.c reads the songs as in the game. Here is
 * what the game has in port/sound.c: the disc's tracks and the way to the loudspeakers */
#include "../port/music.h"
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "editor.h"
#include "../port/settings.h"

enum { RATE = 44100, RAW = 2352, BUFFERS = 8, PART = 441 }; /* as in port/sound.c */

static CRITICAL_SECTION lock;
static wchar_t *tracks[300]; /* from 100 on: those of Killing Session, from 200 on: Europe (port/killing_session.c) */
static int count, opened; /* tracks; which one is open */
static FILE *file;
static int other; /* the second disc has been looked for */

const OverlayInfo *rt_current_overlay(void) { return NULL; }
int sound_has_track(int track) { return track > 1 && track <= 300 && tracks[track - 1] && (track <= count || track > 100); }

int sound_read_track(int track, u32 sector, void *out)
{
    int good = 0;
    EnterCriticalSection(&lock);
    if (sound_has_track(track)) {
        if (opened != track) {
            if (file)
                fclose(file);
            file = _wfopen(tracks[track - 1], L"rb");
            opened = track;
        }
        good = file && !_fseeki64(file, (long long)sector * RAW, SEEK_SET) && fread(out, 1, RAW, file) == RAW;
    }
    LeaveCriticalSection(&lock);
    return good;
}

void music_page_disc(void)
{
    EnterCriticalSection(&lock);
    while (count) {
        free(tracks[--count]);
        tracks[count] = NULL;
    }
    if (file)
        fclose(file);
    file = NULL;
    opened = 0;
    for (; count < disc_file_count; count++)
        tracks[count] = _wcsdup(disc_files[count]);
    if (!other) {
        other = 1;
        for (int i = disc_find_second() - 1; i > 0; i--)
            tracks[100 + i] = _wcsdup(second_files[i]);
        for (int i = disc_find_europe() - 1; i > 0; i--)
            tracks[200 + i] = _wcsdup(europe_files[i]);
    }
    LeaveCriticalSection(&lock);
}

static void play(void) /* until the song is over or stopped */
{
    static s16 data[BUFFERS][PART * 2];
    WAVEHDR head[BUFFERS] = {0};
    WAVEFORMATEX f = {WAVE_FORMAT_PCM, 2, RATE, RATE * 4, 4, 16, 0};
    HANDLE done = CreateEventW(NULL, FALSE, FALSE, NULL);
    HWAVEOUT out;
    if (waveOutOpen(&out, WAVE_MAPPER, &f, (DWORD_PTR)done, 0, CALLBACK_EVENT) != MMSYSERR_NOERROR) {
        CloseHandle(done);
        music_preview(NULL);
        return;
    }
    for (int i = 0; i < BUFFERS; i++) {
        head[i].lpData = (char *)data[i];
        head[i].dwBufferLength = sizeof data[i];
        waveOutPrepareHeader(out, &head[i], sizeof head[i]);
        head[i].dwFlags |= WHDR_DONE;
    }
    for (int i = 0; music_previewing(); i = (i + 1) % BUFFERS) {
        while (!(head[i].dwFlags & WHDR_DONE))
            WaitForSingleObject(done, 100);
        for (int k = 0; k < PART; k++) {
            s32 left = 0, right = 0;
            music_next(&left, &right);
            data[i][k * 2] = (s16)left;
            data[i][k * 2 + 1] = (s16)right;
        }
        if (waveOutWrite(out, &head[i], sizeof head[i]) != MMSYSERR_NOERROR) {
            music_preview(NULL); /* unplugged */
            break;
        }
    }
    waveOutReset(out);
    for (int i = 0; i < BUFFERS; i++)
        waveOutUnprepareHeader(out, &head[i], sizeof head[i]);
    waveOutClose(out);
    CloseHandle(done);
}

static DWORD WINAPI player(LPVOID arg)
{
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    for (;; Sleep(30))
        if (music_previewing())
            play();
    return 0;
}

HWND music_page(HWND parent)
{
    InitializeCriticalSection(&lock);
    music_page_disc();
    music_init();
    CreateThread(NULL, 0, player, NULL, 0, NULL);
    return music_window(parent);
}

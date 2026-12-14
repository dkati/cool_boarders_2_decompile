/* The sound for the page of the music (music_window.c): port/music.c reads the songs as in the game. Here is
 * what the game has in port/sound.c: the disc's tracks and the way to the loudspeakers */
#include "../port/music.h"
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "editor.h"
#include "../port/discs.h"

enum { RATE = 44100, RAW = 2352, BUFFERS = 8, PART = 441 }; /* as in port/sound.c */

static CRITICAL_SECTION lock;
static DiscTrack tracks[300]; /* from 100 on: those of Killing Session, from 200 on: Europe (port/killing_session.c) */
static int opened; /* which one is open */
static FILE *file;

const OverlayInfo *rt_current_overlay(void) { return NULL; }
int sound_has_track(int track) { return track > 1 && track <= 300 && tracks[track - 1].there; }

int sound_read_track(int track, u32 sector, void *out)
{
    int good = 0;
    EnterCriticalSection(&lock);
    if (sound_has_track(track)) {
        if (opened != track) {
            if (file)
                fclose(file);
            file = _wfopen(tracks[track - 1].path, L"rb");
            opened = track;
        }
        good = file && disc_read(file, &tracks[track - 1], sector, out);
    }
    LeaveCriticalSection(&lock);
    return good;
}

void music_page_disc(void)
{
    EnterCriticalSection(&lock);
    for (int i = 0; i < 300; i++)
        free(tracks[i].path);
    memset(tracks, 0, sizeof tracks);
    if (file)
        fclose(file);
    file = NULL;
    opened = 0;
    for (int d = 0; d < DISC_COUNT; d++)
        for (int i = 1; i < discs[d].tracks; i++) {
            tracks[d * 100 + i] = discs[d].track[i];
            tracks[d * 100 + i].path = _wcsdup(discs[d].track[i].path);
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

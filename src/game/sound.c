/* Sound of the main program: loading sound data, effects, the speaker's phrases, the waiting sounds
 * and the music (audio tracks of the disc). Part of game.c. */

/* A sound waiting in g_SoundQueue */
typedef struct {
    s32 voice; /* 0 = the next of 8, 1 = voice 15 with `pitch`, 255 = free, else voice bits */
    u8 id;
    u8 vol;
    s16 pitch;
} QueuedSound;

extern u16 g_SoundPaused;
extern struct SoundLoad *g_SoundLoad; /* the sound data being read */
extern CdlLOC g_TuneStart[];
extern volatile u16 g_SoundLoading; /* changed by an interrupt callback */
extern QueuedSound g_SoundQueue[16];
extern s32 g_QueueFirst;
extern s32 g_QueueNext;
extern s32 g_QueueVoices;
extern s32 g_MusicState;
extern CdlLOC g_ResumePos;
extern s32 g_ResumeState;
extern s32 g_FadeStep;
extern s32 g_FadeVolume;
extern s32 g_SpeechFirst;
extern u8 g_SpeechQueue[64];
extern s32 g_SpeechNext;

#ifdef NON_MATCHING
/* Sound data on the disc: a file, where each sound is in it (the last entry = its size), how many */
typedef struct {
    s32 file;
    s32 *offsets;
    s32 count;
    s32 pitch;
} SoundFile;

/* Sound data being read: first files[1], then files[0] */
typedef struct SoundLoad {
    s16 left;   /* the one being read */
    u8 tune;    /* sound to play at the end, 255 = none */
    u8 started; /* a sector has arrived */
    CdlLOC pos[2];
    s32 size[2];
    s32 lba; /* the last sector read */
    s32 sectors;
    u8 buf[2048];
} SoundLoad;

extern SoundFile g_SoundFiles[66];
extern SpuCommonAttr g_SpuAttr;
extern s32 g_EffectVoice; /* effect voice used last, 0-7 */
extern void Sound_SetVolumes(s32 effects, s32 voices, s32 cd);
extern void Sound_ReadNextFile(void);
extern void Sound_OnSector(u8 intr, u8 *result);
extern s32 SoundQueue_AddPhrase(s32 voice, s32 id);
extern void SpuInit(void);
extern u32 SpuWrite(void *data, u32 size);

static s16 _volume(s32 v) {
    return v <= 0 ? 0 : v >= 0x4000 ? 0x3FFF : v;
}

static void _set_bank(SoundBank *bank, s32 id, s32 addr) {
    bank->id = id;
    bank->addr = addr;
    bank->size = g_SoundFiles[id].offsets[g_SoundFiles[id].count];
    bank->offsets = g_SoundFiles[id].offsets;
    bank->count = g_SoundFiles[id].count;
}

/* Key on at once */
static void _play(u_long voice, s32 pitch, s32 volume, SoundBank *bank, s32 id) {
    SpuVoiceAttr attr;

    attr.voice = voice;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
    attr.pitch = pitch;
    attr.volume.left = attr.volume.right = _volume(volume);
    attr.addr = bank->addr + bank->offsets[id];
    SpuSetKeyOnWithAttr(&attr);
}

/* Set up all voices: full attack and release speed, no decay */
static void _reset_voices(u_long mask, s32 volume) {
    SpuVoiceAttr attr;

    attr.voice = 0xFFFFFF;
    attr.mask = mask;
    attr.volume.left = attr.volume.right = volume;
    attr.volmode.left = attr.volmode.right = 0;
    attr.pitch = 0x1000;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = attr.dr = attr.sr = attr.rr = 0;
    attr.sl = 15;
    SpuSetVoiceAttr(&attr);
}

#ifdef PORT /* port/killing_session.c: the other discs' sounds and songs, tunes 22 to 40 */
s32 port_europe_music(void);
s32 port_sound_offsets(s32 n, s32 *offsets, s32 count);
s32 port_other_tune(s32 n, u32 *start, u32 *end);
s32 port_tune(s32 tune);
#endif

/* Start the sound system */
void Sound_Init(void) {
    SpuQuit();
    SpuInit();
    SpuSetMute(0);
    SpuSetTransferMode(0);
    g_SpuAttr.mask = 0x23CF;
    g_SpuAttr.mvol.left = 0x3FFF;
    g_SpuAttr.mvol.right = 0x3FFF;
    g_SpuAttr.mvolmode.left = 0;
    g_SpuAttr.mvolmode.right = 0;
    g_SpuAttr.cd.volume.left = 0x7FFF;
    g_SpuAttr.cd.volume.right = 0x7FFF;
    g_SpuAttr.cd.reverb = 0;
    g_SpuAttr.cd.mix = 1;
    g_SpuAttr.ext.mix = 0;
    SpuSetCommonAttr(&g_SpuAttr);
    _reset_voices(0xFF1F, 0x2FFF);
    SpuSetNoiseVoice(0, 0xFFFFFF);
    Sound_SetVolumes(192, 192, 192);
    g_QueueVoices = 0;
    g_SoundLoading = 0;
#ifdef PORT /* the voices of the other disc: port/killing_session.c */
    {
        s32 i;

        for (i = 0; i < 66; i++) {
            port_sound_offsets(i, g_SoundFiles[i].offsets, g_SoundFiles[i].count);
        }
    }
#endif
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_Init);
#endif

#ifdef NON_MATCHING
/* Copy sound data that is already in memory (effects and voices; id -1 = none) */
void Sound_LoadFromMemory(void *effects, s32 effects_id, void *voices, s32 voices_id) {
    s32 addr = 0x1010;

    SpuSetKey(SpuOff, 0xFFFFFF);
    SpuQuit();
    SpuStart();
    _reset_voices(0xFF1C, 0);
    if (effects_id >= 0) {
        _set_bank(&g_SoundBanks[0], effects_id, addr);
        SpuSetTransferStartAddr(addr);
        SpuWrite(effects, g_SoundBanks[0].size);
        VSync(0);
        SpuIsTransferCompleted(1);
        addr += (g_SoundBanks[0].size + 15) & ~15;
    }
    if (voices_id >= 0) {
        _set_bank(&g_SoundBanks[1], voices_id, addr);
        g_SetupBlock.phrasePitch = g_SoundFiles[voices_id].pitch;
        SpuSetTransferStartAddr(addr);
        SpuWrite(voices, g_SoundBanks[1].size);
        VSync(0);
        SpuIsTransferCompleted(1);
    }
    g_QueueVoices = 0;
    g_SoundLoading = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_LoadFromMemory);
#endif

#ifdef NON_MATCHING
/* Play effect `id` on the next of 8 voices at the usual pitch; returns the voice after it */
s32 Sound_PlayEffect(s32 id, s32 vol) {
    if (g_SoundLoading == 0 && id < g_SoundBanks[0].count) {
        _play(1 << g_EffectVoice, 0x5CE, (s16)(((vol * g_SetupBlock.effectVolume) >> 2) - 1), &g_SoundBanks[0], id);
        g_EffectVoice = (g_EffectVoice + 1) % 8;
    }
    return g_EffectVoice;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_PlayEffect);
#endif

#ifdef NON_MATCHING
/* Play effect `id` on `voice` (pitch 0 = that of the voices' data) */
void Sound_PlayEffectOn(s32 pitch, s32 voice, s32 id, s32 vol) {
    if (g_SoundLoading == 0 && id < g_SoundBanks[0].count) {
        _play(voice, pitch != 0 ? pitch : g_SetupBlock.phrasePitch,
              (s16)(((vol * (voice == 0x800000 ? g_SetupBlock.musicVolume : g_SetupBlock.effectVolume)) >> 2) - 1), &g_SoundBanks[0], id);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_PlayEffectOn);
#endif

/* Set a voice's volume, scaled by the music or effects master volume */
void Sound_SetVoiceVolume(s32 voice, s32 vol) {
    SpuVoiceAttr attr;
    s16 v;

    attr.voice = voice;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    v = ((vol * ((voice == 0x800000) ? g_SetupBlock.musicVolume : g_SetupBlock.effectVolume)) >> 2) - 1;
    if (v > 0) {
        if (v >= 0x4000) {
            v = 0x3FFF;
        }
        attr.volume.left = v;
    } else {
        attr.volume.left = 0;
    }
    attr.volume.right = attr.volume.left = attr.volume.left;
    SpuSetVoiceAttr(&attr);
}

/* Play sound effect `id` on `voice` at the effects volume */
void Sound_PlayPhraseOn(s32 voice, s32 id) {
    SpuVoiceAttr attr;
    s16 v;

    if (g_SoundLoading == 0) {
        attr.voice = voice;
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
        attr.pitch = g_SetupBlock.phrasePitch;
        v = g_SetupBlock.phraseVolume * 32 - 1;
        if (v > 0) {
            attr.volume.left = (v >= 0x4000) ? 0x3FFF : v;
        } else {
            attr.volume.left = 0;
        }
        attr.volume.right = attr.volume.left = attr.volume.left;
        attr.addr = g_SoundBanks[1].addr + g_SoundBanks[1].offsets[id];
        SpuSetKeyOnWithAttr(&attr);
    }
}

#ifdef NON_MATCHING
/* Set the volumes, 0-255 (others, like -1: leave it); `cd` also is the volume of effects on voice 23 */
void Sound_SetVolumes(s32 effects, s32 voices, s32 cd) {
    CdlATV vol;

    if ((u16)effects < 0x100) {
        g_SetupBlock.effectVolume = effects;
    }
    if ((u16)voices < 0x100) {
        g_SetupBlock.phraseVolume = voices;
    }
    if ((u16)cd < 0x100) {
        g_SetupBlock.musicVolume = cd;
        g_SetupBlock.cdVolume = cd;
    }
    vol.val0 = vol.val2 = g_SetupBlock.cdVolume / 2;
    vol.val1 = vol.val3 = 0;
    CdMix(&vol);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_SetVolumes);
#endif

/* Take a lock/flag: fails (-1) if already set */
s32 Sound_SetPaused(void) {
    if (g_SoundPaused != 0) {
        return -1;
    }
    g_SoundPaused = 1;
    return 0;
}

/* Release the flag: fails (-1) if it wasn't set */
s32 Sound_ClearPaused(void) {
    if (g_SoundPaused == 0) {
        return -1;
    }
    g_SoundPaused = 0;
    return 0;
}

void Sound_PrepareLoad(void) {
    u_char mode;

    SpuSetKey(SpuOff, 0xFFFFFF);
    mode = CdlModeSpeed | CdlModeSize1;
    CdControl(CdlSetmode, &mode, 0);
    g_SoundLoading = 0;
}

#ifdef NON_MATCHING
/* Start reading sound data from the disc (voices -1 = none); g_SoundLoading is 0 when it is done.
   Then the effect `tune` plays (-1 = none). */
void Sound_StartLoad(s32 effects, s32 voices, s32 tune) {
    SoundLoad *load = Heap_Alloc(sizeof(SoundLoad));
    FileEntry *place;

    g_SoundLoad = load;
    _set_bank(&g_SoundBanks[0], effects, 0x1010);
    place = &g_FileTable[g_SoundFiles[effects].file];
    load->pos[0] = *(CdlLOC *)&place->pos;
    load->size[0] = place->size;
    if (voices >= 0) {
        _set_bank(&g_SoundBanks[1], voices, ((g_SoundBanks[0].size + 2048) & ~2047) + 0x1010);
        g_SetupBlock.phrasePitch = g_SoundFiles[voices].pitch;
        place = &g_FileTable[g_SoundFiles[voices].file];
        load->pos[1] = *(CdlLOC *)&place->pos;
        load->size[1] = place->size;
        load->left = 1;
    } else {
        load->left = 0;
    }
    load->tune = tune;
    Sound_ReadNextFile();
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_StartLoad);
#endif

s16 Sound_IsLoading(void) {
    if (g_SoundLoading == 0 && g_SoundLoad != NULL) {
        Heap_Free(g_SoundLoad);
        g_SoundLoad = NULL;
    }
    return g_SoundLoading;
}

#ifdef NON_MATCHING
/* Start reading the next sound file */
void Sound_ReadNextFile(void) {
    SoundLoad *load = g_SoundLoad;

    load->lba = CdPosToInt(&load->pos[load->left]) - 1;
    load->started = 0;
    load->sectors = (u32)(load->size[load->left] + 2047) >> 11;
    g_SoundLoading = 2;
    SpuSetTransferStartAddr(g_SoundBanks[load->left].addr);
    CdReadyCallback((void (*)())Sound_OnSector);
    CdControl(CdlReadN, (u_char *)&load->pos[load->left], 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_ReadNextFile);
#endif

#ifdef NON_MATCHING
/* A sector of sound data has arrived */
void Sound_OnSector(u8 intr, u8 *result) {
    SoundLoad *load = g_SoundLoad;
    CdlLOC pos;

    CdReadyCallback(0);
    if (intr == 1) { /* data ready */
        CdGetSector(load->buf, 3); /* its place, then 8 bytes about it */
        pos = *(CdlLOC *)load->buf;
        if ((load->started && SpuIsTransferCompleted(0) == 0) || CdPosToInt(&pos) != load->lba + 1) {
            CdIntToPos(load->lba + 1, &pos); /* too early or the wrong one: read it again */
            CdReadyCallback((void (*)())Sound_OnSector);
            CdControl(CdlReadN, (u_char *)&pos, 0);
        } else {
            CdGetSector(load->buf, 512);
            SpuWritePartly(load->buf, 2048);
            if (--load->sectors != 0) {
                load->lba++;
                CdReadyCallback((void (*)())Sound_OnSector);
            } else if (--load->left >= 0) {
                CdControl(CdlPause, 0, 0);
                Sound_ReadNextFile();
            } else {
                CdControl(CdlPause, 0, 0);
                g_SoundLoading = 0;
                if (load->tune < g_SoundBanks[0].count) {
                    _play(0x800000, 0x1000, g_SetupBlock.musicVolume * 32 - 1, &g_SoundBanks[0], load->tune);
                }
            }
        }
    } else if (intr == 5) { /* disc error: the file again */
        Sound_ReadNextFile();
    }
    load->started = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Sound_OnSector);
#endif

void Speech_Clear(void) {
    s32 i;
    u8 *p;
    u8 value;

    value = 0xFF;
    g_SpeechFirst = 0;
    g_SpeechNext = 0;
    for (i = 63, p = &g_SpeechQueue[63]; i >= 0; i--) {
        *p-- = value;
    }
}

/* Push a byte into the 64-slot ring buffer (0xFF = empty slot) */
s32 Speech_Say(u8 value) {
    u8 *slot;

    slot = &g_SpeechQueue[g_SpeechNext];
    if (*slot != 0xFF) {
        return -1;
    }
    *slot = value;
    g_SpeechNext = (g_SpeechNext + 1) % 64;
    return 0;
}

#ifdef NON_MATCHING
/* Say the next waiting phrase once the one before is over */
void Speech_Update(void) {
    if (g_SpeechQueue[g_SpeechFirst] != 0xFF && SpuGetKeyStatus(0x20000) != 1) {
        SoundQueue_AddPhrase(0x20000, g_SpeechQueue[g_SpeechFirst]);
        g_SpeechQueue[g_SpeechFirst] = 0xFF;
        g_SpeechFirst = (g_SpeechFirst + 1) % 64;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Speech_Update);
#endif

void SoundQueue_Clear(void) {
    s32 i;

    g_QueueNext = 0;
    g_QueueFirst = 0;
    for (i = 0; i < 16; i++) {
        g_SoundQueue[i].voice = 0xFF;
        g_SoundQueue[i].id = 0xFF;
        g_SoundQueue[i].vol = 0;
    }
    g_QueueVoices = 0;
}

#ifdef NON_MATCHING
/* Sounds wait in 16 slots until SoundQueue_Play starts them. Each function returns -1 if there is no place. */
/* An effect */
s32 SoundQueue_AddEffect(s32 id, s32 vol) {
    QueuedSound *q = &g_SoundQueue[g_QueueNext];

    if (g_SoundLoading != 0 || id >= g_SoundBanks[0].count || q->voice != 0xFF) {
        return -1;
    }
    q->id = id;
    q->voice = 0;
    q->vol = vol;
    g_QueueNext = (g_QueueNext + 1) % 16;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", SoundQueue_AddEffect);
#endif

#ifdef NON_MATCHING
/* An effect with a higher pitch (256 = twice) */
s32 SoundQueue_AddEffectPitched(s32 id, s32 vol, s32 pitch) {
    QueuedSound *q = &g_SoundQueue[g_QueueNext];

    if (g_SoundLoading != 0 || id >= g_SoundBanks[0].count || q->voice != 0xFF) {
        return -1;
    }
    q->id = id;
    q->voice = 1;
    q->vol = vol;
    q->pitch = (pitch + 256) * 0x5CE / 256;
    g_QueueNext = (g_QueueNext + 1) % 16;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", SoundQueue_AddEffectPitched);
#endif

#ifdef NON_MATCHING
/* A phrase on `voice` */
s32 SoundQueue_AddPhrase(s32 voice, s32 id) {
    QueuedSound *q = &g_SoundQueue[g_QueueNext];

    if (g_SoundLoading != 0 || id >= g_SoundBanks[1].count || q->voice != 0xFF) {
        return -1;
    }
    q->id = id;
    q->voice = voice;
    q->vol = 0x80;
    g_QueueNext = (g_QueueNext + 1) % 16;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", SoundQueue_AddPhrase);
#endif

#ifdef NON_MATCHING
/* Start the waiting sounds (once a picture) */
void SoundQueue_Play(void) {
    SpuVoiceAttr attr;
    SoundBank *bank;
    QueuedSound *q;
    s32 i, vol;
    s32 voice = g_EffectVoice;
    u_long on = 0;

    /* their voices stop first */
    for (i = g_QueueFirst; i != g_QueueNext; i = (i + 1) % 16) {
        q = &g_SoundQueue[i];
        if (q->voice == 0) {
            voice = (voice + 1) % 8;
            g_QueueVoices |= 1 << voice;
        } else if (q->voice == 1) {
            g_QueueVoices |= 0x8000;
        } else if (q->voice != 0xFF) {
            g_QueueVoices |= q->voice;
        }
    }
    SpuSetKey(SpuOff, g_QueueVoices);

    for (; g_QueueFirst != g_QueueNext; g_QueueFirst = (g_QueueFirst + 1) % 16) {
        q = &g_SoundQueue[g_QueueFirst];
        if (q->voice == 0xFF) {
            continue;
        }
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
        bank = &g_SoundBanks[0];
        vol = ((q->vol * g_SetupBlock.effectVolume) >> 2) - 1;
        if (q->voice == 0) {
            g_EffectVoice = (g_EffectVoice + 1) % 8;
            attr.voice = 1 << g_EffectVoice;
            attr.pitch = 0x5CE;
        } else if (q->voice == 1) {
            attr.voice = 0x8000;
            attr.pitch = q->pitch;
        } else {
            attr.voice = q->voice;
            attr.pitch = g_SetupBlock.phrasePitch;
            bank = &g_SoundBanks[1];
            vol = g_SetupBlock.phraseVolume * 32 - 1;
        }
        attr.volume.left = attr.volume.right = _volume(vol);
        attr.addr = bank->addr + bank->offsets[q->id];
        SpuSetVoiceAttr(&attr);
        on |= attr.voice;
        q->voice = 0xFF;
    }
    SpuSetKey(1, on);
    g_QueueVoices = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", SoundQueue_Play);
#endif

#ifdef NON_MATCHING
extern char g_TunePath[];      /* "\\CDDA\\BGM?.DA;1" */
extern CdlLOC g_TuneEnd[26];  /* where each tune ends */
#ifdef PORT
#define TUNES 41 /* the PS1's tables have 26 */
static CdlLOC tune_start[TUNES], tune_end[TUNES];
#define g_TuneStart tune_start
#define g_TuneEnd tune_end
#else
#define TUNES 26
#endif
extern s32 g_TuneOrder[10];     /* tunes in a random order */
extern u8 g_CdReport[8];       /* the drive's last report */
extern CdlLOC g_CdPos;      /* place on the disc */
extern CdlLOC g_TunePos;      /* place in the tune */
extern CdlLOC g_MusicEnd;      /* end of the tune; .track = its number */
extern s32 g_MusicEndSector;         /* the same as a sector number */
extern s32 g_MusicCount;         /* place in the random order, or times played */
extern s16 g_RandomTunes[10];     /* tunes for the random order */
extern s32 g_TunesEndEarly;         /* not 0: tunes end a second early */
extern s32 g_LastTune;         /* number of the last tune */
extern void Music_OnReport(u8 intr, u8 *result);
/* g_MusicState: 0 = no music, 1 = play once, 2 = again and again, 3 = fading out, 5 = random tunes, 6 = paused */

/* Find the tunes on the disc: 2 = BGMA, 3 = BGMB... (their track numbers) */
void Music_FindTunes(void) {
    CdlFILE file;
    s32 n;

    *(s32 *)&g_CdPos = 0;
    *(s32 *)&g_TunePos = 0;
    for (n = 1; n < TUNES; n++) {
        g_TuneStart[n].track = 0xFF;
    }
    g_LastTune = 1;
    g_TunesEndEarly = 0;
    for (n = 2; n < 26; n++) {
        g_TunePath[9] = 'A' + n - 2;
        if (CdSearchFile(&file, g_TunePath) == 0) {
            break;
        }
        g_LastTune++;
        g_TuneStart[n] = file.pos;
        g_TuneStart[n].track = n;
        CdIntToPos(CdPosToInt(&file.pos) + ((u32)(file.size + 2047) >> 11), &g_TuneEnd[n]);
    }
#ifdef PORT
    for (n = 22; n < TUNES; n++) {
        u32 start, end;

        if (port_other_tune(n - 22, &start, &end)) {
            CdIntToPos(start - 150, &g_TuneStart[n]); /* CdIntToPos counts from the end of the lead-in */
            g_TuneStart[n].track = n;
            CdIntToPos(end - 150, &g_TuneEnd[n]);
        }
    }
#endif
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Music_FindTunes);
#endif

void Music_SeekTune(s32 index) {
    CdControlF(CdlSeekP, (u_char *)&g_TuneStart[index]);
}

#ifdef NON_MATCHING
static void _set_tune(s32 tune) {
    g_MusicEnd = g_TuneEnd[tune];
    g_MusicEnd.track = tune;
    g_MusicEndSector = CdPosToInt(&g_MusicEnd);
    if (g_TunesEndEarly != 0) {
        g_MusicEndSector -= 75;
    }
}

/* Play a tune (how: 1 = once, 2 = again and again); 0 = random tunes */
void Music_Play(s32 tune, s32 how) {
    u_char mode;
    s32 i, a, b, t;

#ifdef PORT
    if (tune < 100 || port_europe_music()) {
        tune = port_tune(tune % 100);
    } else {
        tune -= 100; /* the player chose this one */
    }
    if (tune < 0 || tune >= TUNES || (tune != 0 && g_TuneStart[tune].track == 0xFF)) {
        return;
    }
#else
    if (g_LastTune < tune) {
        return;
    }
#endif
    CdReadyCallback((void (*)())Music_OnReport);
    mode = CdlModeRept;
    CdControl(CdlSetmode, &mode, 0);
    g_MusicCount = 0;
    if (tune == 0) {
        how = 5;
        for (i = 0; i < 10; i++) {
#ifdef PORT
            t = port_tune(g_RandomTunes[i]);
            g_TuneOrder[i] = t != 0 ? t : port_tune(g_RandomTunes[rand() % 9]);
#else
            g_TuneOrder[i] = g_RandomTunes[i];
#endif
        }
        for (i = 0; i < 100; i++) {
            a = rand() % 10;
            b = rand() % 10;
            t = g_TuneOrder[a];
            g_TuneOrder[a] = g_TuneOrder[b];
            g_TuneOrder[b] = t;
        }
        tune = g_TuneOrder[0];
    }
    _set_tune(tune);
    g_MusicState = how;
    g_ResumePos = g_TuneStart[tune];
    g_ResumeState = how;
    CdControlF(CdlPlay, (u_char *)&g_TuneStart[tune]);
    Sound_SetVolumes(-1, -1, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Music_Play);
#endif

void Music_Stop(void) {
    CdControlF(CdlPause, 0);
    g_MusicState = 0;
}

#ifdef NON_MATCHING
/* Pause the music; Music_Resume goes on from there */
void Music_Pause(void) {
    u_char result[8];

    if (CdControl(CdlNop, 0, result) == 1 && (result[0] & CdlStatPlay)) {
        if (CdControl(CdlGetlocP, 0, result) == 1) {
            g_ResumePos.minute = result[5];
            g_ResumePos.second = result[6];
            g_ResumePos.sector = result[7];
            g_ResumePos.track = result[0];
        } else {
            g_ResumePos = g_TuneStart[g_MusicEnd.track];
        }
        CdControlF(CdlPause, 0);
    }
    if (g_MusicState != 6) {
        g_ResumeState = g_MusicState;
        g_MusicState = 6;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Music_Pause);
#endif

/* When the CD stops playing, resume at g_ResumePos */
void Music_Resume(void) {
    u_char status;

    if (g_MusicState == 6) {
        CdControl(CdlNop, 0, &status);
        if (!(status & CdlStatPlay)) {
            g_MusicState = g_ResumeState;
            CdControlF(CdlPlay, (u_char *)&g_ResumePos);
        }
    }
}

void Music_FadeOut(s32 arg0) {
    if (g_MusicState == 1 || g_MusicState == 2) {
        g_FadeStep = arg0;
        g_MusicState = 3;
        g_FadeVolume = g_SetupBlock.cdVolume;
    }
}

#ifdef NON_MATCHING
/* The drive reports its place while music plays: fade, and what comes after the end */
void Music_OnReport(u8 intr, u8 *result) {
    CdlATV vol;
    s32 i;

    if (g_MusicState == 0) {
        CdControlF(CdlPause, 0);
        return;
    }
    if (g_MusicState == 6) {
        Music_Pause();
        return;
    }
    if (g_MusicState == 3) {
        vol.val0 = vol.val2 = g_FadeVolume / 2;
        vol.val1 = vol.val3 = 0;
        CdMix(&vol);
        g_FadeVolume -= g_FadeVolume < 33 ? g_FadeStep / 2 : g_FadeStep;
        if (g_FadeVolume <= 0) {
            CdControlF(CdlPause, 0);
            g_MusicState = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        g_CdReport[i] = result[i];
    }
    if (result[4] & 0x80) {
        g_TunePos.minute = result[3];
        g_TunePos.second = result[4];
        g_TunePos.sector = result[5];
        g_TunePos.track = result[1];
        return;
    }
    g_CdPos.minute = result[3];
    g_CdPos.second = result[4];
    g_CdPos.sector = result[5];
    g_CdPos.track = result[1];
    if (g_MusicEndSector >= CdPosToInt(&g_CdPos)) {
        return;
    }
    switch (g_MusicState) {
    case 1:
    case 3:
        CdControlF(CdlPause, 0);
        g_MusicState = 0;
        break;
    case 2:
        CdControlF(CdlPlay, (u_char *)&g_TuneStart[g_MusicEnd.track]);
        g_MusicCount++;
        break;
    case 5:
        g_MusicCount = (g_MusicCount + 1) % 10;
        _set_tune(g_TuneOrder[g_MusicCount]);
        CdControlF(CdlPlay, (u_char *)&g_TuneStart[g_MusicEnd.track]);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Music_OnReport);
#endif

/* The memory card: the settings and records with auto save (Save_, AutoSave_), the championship
   (ChampSave_, the rest of it is in src/ovl/sbc2.c), ghosts (GhostSave_) and the boards of the board
   editor (BoardSave_). Part of src/game.c.

   File "SAVE0", 0x2000 bytes: 0x000 title and icon for the PS1's own card screen (Card_MakeHeader),
   0x200 header: "CB2ASAVE", checksum of the 0x10 bytes at 0x20C, 0x20C where the settings and records are
   (0x1C from the header, 0 = none), 0x210 where the championship is (0x9B4), 0x214 and 0x218
   their checksums. PC: a trick contest at 0x1000 (CHAMP_TRICK_AT in include/game.h). */

void Card_Init(void) {
    InitCARD(1);
    StartCARD();
    _bu_init();
}

void Card_Stop(void) {
    StopCARD();
}

/* Open and enable the 8 memory card events (software and hardware, 4 kinds each) */
void Card_OpenEvents(s32 *events) {
    s32 i;

    EnterCriticalSection();
    events[0] = OpenEvent(0xF4000001, 4, 0x2000, NULL);
    events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, NULL);
    events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    events[4] = OpenEvent(0xF0000011, 4, 0x2000, NULL);
    events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, NULL);
    events[7] = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    ExitCriticalSection();
    for (i = 0; i < 8; i++) {
        EnableEvent(events[i]);
    }
}

/* Close the events of Card_OpenEvents */
void Card_CloseEvents(s32 *events) {
    s32 i;

    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(events[i]);
    }
    ExitCriticalSection();
}

/* Wait until one of 4 events fires; returns its index: 0 done, 1 error, 2 timeout, 3 new card */
s32 Card_WaitEvent(s32 *events) {
    s32 i;

    for (;;) {
        for (i = 0; i < 4; i++) {
            if (TestEvent(events[i]) != 0) {
                return i;
            }
        }
    }
}

/* Index of the first of 4 events that has fired, or -1 */
s32 Card_TestEvents(s32 *events) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (TestEvent(events[i]) != 0) {
            return i;
        }
    }
    return -1;
}

/* Forget the 4 events that may have fired already */
void Card_ClearEvents(s32 *events) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TestEvent(events[i]);
    }
}

/* Check the memory card in slot 1. Returns 0 OK, 1 new card, -1 error, -2 timeout, -3 bad new card */
s32 Card_Check(s32 *events) {
    CardResults results;
    s32 i;
    s32 j;
    s32 r;
    s32 retry;
    s32 *p;
    s32 *q;

    results = g_CardCheckResults;
    for (i = 0, p = events; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    do {
        _card_info(0);
        j = 0;
    wait1:
        q = events;
        while (TestEvent(*q) == 0) {
            j++;
            q++;
            if (j >= 4) {
                j = 0;
                goto wait1;
            }
        }
        r = j;
        if (r == 0) {
            break;
        }
        if (r == 3) {
            goto newcard;
        }
        retry++;
    } while (retry < 16);
    if (r != 3) {
        goto end;
    }
newcard:
    for (i = 0, p = events + 4; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    events += 4;
    do {
        _card_clear(0);
        i = 0;
    wait2:
        p = events;
        while (TestEvent(*p) == 0) {
            i++;
            p++;
            if (i >= 4) {
                i = 0;
                goto wait2;
            }
        }
        if (i == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    r = 3;
    if (i != 0) {
        r = 4;
    }
end:
    return results.v[r];
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match drafts (step 61).
   Card_Format (format the card) is Card_OpenEvents + Card_CheckFormat + Card_CloseEvents
   inlined, then format("bu00:"). Marking 178CC and 17A00 `inline` (GCC 2.7 still emits
   them) reproduces the extra pointer copy the original has for the inlined parameter.
   Still wrong in both: the original computes j*4 (the index into `results`) inside
   the wait loop, in the delay slot of the TestEvent call, and keeps it in a saved
   register. Here it is computed after the loop. */

/* Read the card's directory: 0 the card can be used, 1 it is not formatted, else error */
s32 Card_CheckFormat(s32 *events) {
    CardResults4 results;
    s32 i;
    s32 j;
    s32 retry;
    s32 *p;

    results = g_CardFormatResults;
    for (i = 0, p = events; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    do {
        _card_load(0);
        j = 0;
    wait:
        p = events;
        while (TestEvent(*p) == 0) {
            j++;
            p++;
            if (j >= 4) {
                j = 0;
                goto wait;
            }
        }
        if (j == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    return results.v[j];
}

extern char g_CardDrive[]; /* "bu00:" */

/* Format the card, if it isn't: 0 done, below 0 not */
s32 Card_Format(void) {
    s32 events[8];
    CardResults4 results;
    s32 i;
    s32 j;
    s32 r;
    s32 retry;
    s32 *p;

    Card_OpenEvents(events);
    results = g_CardFormatResults;
    for (i = 0; i < 4; i++) {
        TestEvent(events[i]);
    }
    retry = 0;
    do {
        _card_load(0);
        j = 0;
    wait:
        p = events;
        while (TestEvent(*p) == 0) {
            j++;
            p++;
            if (j >= 4) {
                j = 0;
                goto wait;
            }
        }
        if (j == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    r = results.v[j];
    Card_CloseEvents(events);
    j = -1;
    if (r == 1) {
        j = format(g_CardDrive) - 1;
    }
    return j;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Card_CheckFormat);
INCLUDE_ASM("asm/nonmatchings/game", Card_Format);
#endif


/* Build a memory card file header in buf: "SC", icon flag + frame count, the
   Shift-JIS title, the 16-colour CLUT, then each 128-byte icon frame. Returns
   the number of 128-byte blocks used (frames + 1) */
s32 Card_MakeHeader(u8 *buf, s32 type, s32 frames, u8 *clut, u8 *icon, u8 *title) {
    s32 n;
    s32 i;
    u8 *src;

    n = frames + 1;
    for (i = 0; i < n * 128; i++) {
        buf[i] = 0;
    }
    buf[0] = 'S';
    buf[1] = 'C';
    buf[2] = frames % 4 + 0x10;
    buf[3] = type;
    src = title;
    for (i = 0; i < 0x40; i += 2) {
        if (src[0] == 0) {
            break;
        }
        (buf + i)[4] = src[0];
        (buf + i)[5] = src[1];
        src += 2;
    }
    for (i = 0; i < 0x20; i++) {
        (buf + i)[0x60] = *clut++;
    }
    for (i = 0; i < frames; i++) {
        type = 0;
        /* the original reuses the title pointer variable for the row offset */
        src = FROM32(u8 *, i << 7);
        clut = buf + 0x80;
        for (; type < 0x80; type++) {
            *clut++ = icon[TO32(src) + type];
        }
        buf += 0x80;
    }
    return n;
}

/* Open a memory card file for writing, creating it (`blocks` long) if needed */
s32 Card_OpenForWriting(char *name, s32 blocks) {
    s32 fd;

    fd = open(name, 1);
    if (fd < 0) {
        fd = open(name, (blocks << 16) | 0x200);
    }
    if (fd >= 0) {
        close(fd);
        if (fd >= 0) {
            fd = open(name, 0x8002);
        }
    }
    return fd;
}

/* Checksum of a part of a save file */
u32 Card_Checksum(u8 *data, u32 size) {
    u32 sum;
    u32 i;

    sum = 0x6B383658;
    for (i = 0; i < size; i++) {
        s32 c = *data++;

        sum ^= (c << (i & 31)) | (c << ((32 - i) & 31));
    }
    return sum;
}

/* Save now and from now on after every race */
s32 AutoSave_Start(void) {
    g_AutoSave = 1;
    g_SaveNeeded = 0;
    return Save_Write();
}

/* No saving until the player saves or loads again */
void AutoSave_Stop(void) {
    g_AutoSave = 0;
    g_SaveNeeded = 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* AutoSave_Run. NEAR MATCH (5 instructions longer).
 * The logic and call order are right. The difference: here the address of the
 * `prims` buffer (sp+0xA0) is kept in a saved register (one extra: s5, frame 0x10D8
 * instead of 0x10D0). The original recomputes it at each call. After the switch,
 * the original also uses fresh registers for ot/font/colour (s2/s1/s0), which hints
 * at an inline helper. Tried: a block with fresh local pointers for the two hint
 * lines. Needs Draw_Text / RgbPair / string externs from src/game.c. */
/* The "Auto Saving..." screen, if there is something new to save: save (Save_Write) and show
   the result, an error for 3 s (no more saving then) or "Save Successful." for 2 s; a button
   press skips the wait */
void AutoSave_Run(void) {
    DRAWENV draw;
    DISPENV disp;
    u8 prims[0x1000];
    RECT font;
    RgbPair col;
    u_long ot[1];
    s32 ret;
    s32 wait;
    s32 pad;
    s32 prev;
    void *p;

    font = g_AutoSaveFont;
    col = g_AutoSaveColors;
    if (g_AutoSave == 0 || g_SaveNeeded == 0) {
        return;
    }
    SetDefDrawEnv(&draw, 0, 0, 320, 240);
    draw.dtd = 0;
    draw.r0 = draw.g0 = draw.b0 = 0;
    draw.isbg = 1;
    draw.r0 = draw.g0 = draw.b0 = 0;
    SetDefDispEnv(&disp, 0, 0, 320, 240);
    PutDrawEnv(&draw);
    PutDispEnv(&disp);
    ClearOTag(ot, 1);
    Screen_DrawBlack(ot, Draw_Text(ot, prims, &font, 0x733E, 0xB0, 0xC0, g_TextSaving, &col.c[0], 0));
    DrawOTag(ot);
    DrawSync(0);
    SetDispMask(1);
    ret = Save_Write();
    ClearOTag(ot, 1);
    if (ret < 0) {
        switch (ret) {
            case -1:
                p = Draw_Text(ot, prims, &font, 0x733E, 0x64, 0x72, g_TextNoCard, &col.c[4], 0);
                break;
            case -2:
            case -3:
            case -7:
                p = Draw_Text(ot, prims, &font, 0x733E, 0x20, 0x72, g_TextOtherCard, &col.c[4], 0);
                break;
            default:
                p = Draw_Text(ot, prims, &font, 0x733E, 0x70, 0x72, g_TextWriteError, &col.c[4], 0);
                break;
        }
        p = Draw_Text(ot, p, &font, 0x733E, 0x6C, 0x8A, g_TextDidNotSave, &col.c[4], 0);
        p = Draw_Text(ot, p, &font, 0x733E, 0x68, 0xA2, g_TextAutoSaveOff, &col.c[4], 0);
        wait = 180;
    } else {
        p = Draw_Text(ot, prims, &font, 0x733E, 0xA0, 0xC0, g_TextSaved, &col.c[0], 0);
        wait = 120;
    }
    Screen_DrawBlack(ot, p);
    DrawOTag(ot);
    DrawSync(0);
    SetDispMask(1);
    pad = -1;
    while (--wait > 0) {
        prev = pad;
        pad = Pad_Read(0, 0);
        if (pad != (prev & pad)) {
            break;
        }
        VSync(0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", AutoSave_Run);
#endif

/* Add a black full-screen (320x240) rectangle to the ordering table */
TILE *Screen_DrawBlack(u_long *ot, TILE *tile) {
    setTile(tile);
    setRGB0(tile, 0, 0, 0);
    setXY0(tile, 0, 0);
    setWH(tile, 320, 240);
    addPrim(ot, tile);
    return tile + 1;
}

/* Is there a save file on the card? 1 yes, with settings and records, 0 no, or only a
   championship in it; -4 bad file, -1 no card, -2 not formatted, -6 error */
s32 Save_Find(void) {
    u8 header[0x80];
    s32 events[8];
    s32 ret;
    s32 r;
    s32 fd;

    ret = 0;
    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = open(g_MainSaveFile, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, header, 0x80) == 0x80) {
                    r = Save_CheckHeader(header);
                    ret = -4;
                    if (r >= 0) {
                        ret = r & 1;
                    }
                } else {
                    ret = -6;
                }
                close(fd);
            }
        } else if (r == 1) {
            ret = -2;
        } else {
            ret = -6;
        }
    } else {
        ret = -1;
    }
    Card_CloseEvents(events);
    return ret;
}

/* Check the header of the save file ("CB2ASAVE"): -1 another file, -2 bad checksum, 1 it has
   settings and records, 0 it has none */
s32 Save_CheckHeader(u8 *data) {
    s32 i;
    s32 ret = 0;
    u8 *magic = g_MainSaveMagic;
    u8 *save = data;

    for (i = 0; i < 7; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (Card_Checksum(save + 0xC, 0x10) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (*(s32 *)(save + 0xC) != 0) {
        ret = 1;
    }
    return ret;
}

/* Save the settings and records, if auto save is on. 0 done, -1 no card, -2 not formatted,
   -3 no room, -6 error, -7 another card; auto save is off after an error */
s32 Save_Write(void) {
    u8 buf[0x2000];
    s32 events[8];
    s32 r;
    s32 fd;
    s32 result = 0;

    if (g_AutoSave == 0) {
        return 0;
    }
    g_AutoSave = 0;
    Card_OpenEvents(events);
    r = Card_Check(events);
    if (r == 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = Save_OpenFile(g_MainSaveFile, buf);
            if (fd >= 0) {
                *(s32 *)(buf + 0x20C) = 0x1C;
                Save_Pack(buf + 0x21C);
                *(s32 *)(buf + 0x214) = Card_Checksum(buf + 0x21C, 0x998);
                *(s32 *)(buf + 0x208) = Card_Checksum(buf + 0x20C, 0x10);
                lseek(fd, 0, 0);
                write(fd, buf, 0x2000);
                if (Card_WaitEvent(events) > 0) {
                    result = -6;
                } else {
                    g_AutoSave = 1;
                    g_SaveNeeded = 0;
                }
                close(fd);
            } else {
                result = -3;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
        if (r == 1) {
            result = -7;
        }
    }
    Card_CloseEvents(events);
#ifdef PORT
    g_AutoSave = 1; /* on the PC it is always on (there is no switch in the options): an error does not stop it */
#endif
    return result;
}

/* Open memory card file `name` (a `buf` of 0x2000 bytes is read from it). If
   it doesn't exist or its tag is wrong, create a fresh header in `buf`.
   Returns the file opened for writing, or < 0 */
s32 Save_OpenFile(char *name, u8 *buf) {
    CardTitle title;
    CardClut clut;
    CardIcon icon;
    s32 fd;
    s32 create;
    u8 *hdr;
    u8 *src;
    s32 i;

    create = 0;
    src = g_MainSaveMagic;
    title = g_MainSaveTitle;
    clut = g_MainSavePalette;
    icon = g_MainSaveIcon;
    fd = open(name, 1);
    hdr = buf + 0x200;
    if (fd >= 0) {
        read(fd, buf, 0x2000);
        close(fd);
        for (i = 0; i < 8; i++) {
            if (hdr[i] != src[i]) {
                create = 1;
            }
        }
    } else {
        fd = open(name, 0x10200);
        if (fd >= 0) {
            close(fd);
            create = 1;
        }
    }
    if (create && fd >= 0) {
        for (i = 0x1FFF; i >= 0; i--) {
            buf[i] = 0;
        }
        Card_MakeHeader(buf, 1, 3, clut.b, icon.b, title.b);
        for (i = 0; i < 8; i++) {
            hdr[i] = src[i];
        }
        ((s32 *)hdr)[3] = 0;
        ((s32 *)hdr)[4] = 0;
        ((s32 *)hdr)[5] = 0;
        ((s32 *)hdr)[6] = 0;
    }
    if (fd >= 0) {
        fd = open(name, 0x8002);
    }
    return fd;
}

/* The settings and records as they are in the save file. The types are only there to copy
   everything in one go; include/game.h says what is in them */
typedef struct { s16 h[13]; } SaveBlob1A;
typedef struct { s16 h[5]; } SaveBlob0A;
typedef struct { s32 w[0x30]; } SaveRecC0;
typedef struct { s32 w[0x1A]; } SaveRec68;
typedef struct { s32 w[0x1B]; } SaveRec6C;
typedef struct { s32 w[4]; } SaveRec10;
typedef struct {
    s32 size;
    SaveBlob1A progress;   /* 0x004 GameSetup.playerName and what follows: what is open, won, ... */
    SaveBlob0A volumes;    /* 0x01E */
    SaveBlob1A pads;       /* 0x028 settings of the analog controllers */
    SaveRecC0 courses[10]; /* 0x044 CourseRecords */
    SaveRec68 bigAir[3];   /* 0x7C4 EventRecords */
    SaveRec6C halfPipe;    /* 0x8FC */
    SaveRec10 park[3];     /* 0x968 */
} SaveBody;              /* 0x998 */

/* Collect the settings and records for the save file */
void Save_Pack(u8 *data) {
    SaveBody *body = (SaveBody *)data;
    s32 i;
    u8 *base;
    SaveRecC0 *src;

    body->size = 0x998;
    base = g_SetupBlock.playerName;
    body->progress = *(SaveBlob1A *)base;
    body->volumes = *(SaveBlob0A *)&g_SetupBlock.cdVolume;
    body->pads = *(SaveBlob1A *)g_SetupBlock.sticks;
    for (i = 0, src = (SaveRecC0 *)(base + 0x570); i < 10; i++) {
        body->courses[i] = *src++;
    }
    for (i = 0; i < 3; i++) {
        body->bigAir[i] = ((SaveRec68 *)g_SetupBlock.eventRec)[i];
    }
    body->halfPipe = *(SaveRec6C *)g_SetupBlock.pipeRec;
    for (i = 0; i < 3; i++) {
        body->park[i] = ((SaveRec10 *)g_SetupBlock.parkRec)[i];
    }
}

/* Load the settings and records (at the start of the game): 1 done, 0 no file, -4 bad file,
   -1/-2/-6 card errors. Auto save is on if it worked */
s32 Save_Load(void) {
    u8 buf[0xA80];
    s32 events[8];
    s32 fd;
    s32 r;
    s32 result = 0;

    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = open((char *)g_MainSaveFile2, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, buf, 0xA80) == 0xA80) {
                    r = Save_Check(buf);
                    if (r >= 0 && (r & 1)) {
                        result = Save_Unpack(buf, buf + 0x1C) == 0;
                    } else {
                        result = -4;
                    }
                } else {
                    result = -6;
                }
                close(fd);
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    Card_CloseEvents(events);
    g_AutoSave = result > 0;
    return result;
}

/* Check the save file and its settings and records: -1/-2 bad header, 0 there are none,
   1 good, 0x10000 bad. The last letter of "CB2ASAVE" is a version (g_SaveVersion) */
s32 Save_Check(u8 *data) {
    s32 i;
    s32 ret = 0;
    u8 *magic = g_MainSaveMagic2;
    u8 *save = data;
    u8 *body = save + *(s32 *)(save + 0xC);

    for (i = 0; i < 7; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (save[7] != magic[7]) {
        g_SaveVersion = save[7];
        if (g_SaveVersion <= 0) {
            g_SaveVersion = 1;
        }
    }
    if (Card_Checksum(save + 0xC, 0x10) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (*(s32 *)(save + 0xC) != 0) {
        ret = 0x10000;
        if (Card_Checksum(body, 0x998) == *(u32 *)(save + 0x14)) {
            ret = 1;
        }
    }
    return ret;
}

/* Put the settings and records of a save file where the game has them: 0 done */
s32 Save_Unpack(u8 *data, u8 *in) {
    SaveBody *body = (SaveBody *)in;
    s32 i;
    u8 *base;
    SaveRecC0 *src;

    if (body->size != 0x998) {
        return -1;
    }
    if (Card_Checksum(in, 0x998) != *(u32 *)(data + 0x14)) {
        return -2;
    }
    base = g_SetupBlock.playerName;
    *(SaveBlob1A *)base = body->progress;
    *(SaveBlob0A *)&g_SetupBlock.cdVolume = body->volumes;
    *(SaveBlob1A *)g_SetupBlock.sticks = body->pads;
    for (i = 0, src = (SaveRecC0 *)(base + 0x570); i < 10; i++) {
        src[i] = body->courses[i];
    }
    for (i = 0; i < 3; i++) {
        ((SaveRec68 *)g_SetupBlock.eventRec)[i] = body->bigAir[i];
    }
    *(SaveRec6C *)g_SetupBlock.pipeRec = body->halfPipe;
    for (i = 0; i < 3; i++) {
        ((SaveRec10 *)g_SetupBlock.parkRec)[i] = body->park[i];
    }
    return 0;
}

/* Load the championship, which is in the same file: 1 done, 0 no file, -4 no championship,
   -1/-2/-6 card errors */
s32 ChampSave_Load(void) {
    u8 buf[0xA80];
    s32 events[8];
    s32 fd;
    s32 r;
    s32 result = 0;

    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = open((char *)g_MainSaveFile3, 1);
#ifdef PORT /* the trick contest's own place: the mark, the checksum, the championship */
            if (fd >= 0 && g_SetupBlock.trickContest != 0) {
                lseek(fd, CHAMP_TRICK_AT, 0);
                if (read(fd, buf, 8 + 0xC4) == 8 + 0xC4) {
                    result = -4;
                    if (*(u32 *)buf == CHAMP_TRICK_MARK) {
                        *(u32 *)(buf + 0x200 + 0x18) = *(u32 *)(buf + 4); /* where ChampSave_Unpack wants it */
                        result = ChampSave_Unpack(buf + 0x200, buf + 8) == 0;
                        g_SetupBlock.trickContest = 1;
                    }
                } else {
                    result = -6;
                }
                close(fd);
                fd = -1;
            }
#endif
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, buf, 0xA80) == 0xA80) {
                    r = ChampSave_Check(buf);
                    if (r >= 0 && (r & 2)) {
                        result = ChampSave_Unpack(buf, buf + 0x9B4) == 0;
                    } else {
                        result = -4;
                    }
                } else {
                    result = -6;
                }
                close(fd);
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    Card_CloseEvents(events);
    return result;
}

/* Check the save file and the championship in it: -1/-2 bad header, 0 there is none, 2 good,
   0x20000 bad */
s32 ChampSave_Check(u8 *data) {
    s32 i;
    s32 ret = 0;
    u8 *magic = g_MainSaveMagic3;
    u8 *save = data;
    u8 *body = save + *(s32 *)(save + 0x10);

    for (i = 0; i < 8; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (Card_Checksum(save + 0xC, 0x10) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (*(s32 *)(save + 0x10) != 0) {
        ret = 0x20000;
        if (Card_Checksum(body, 0xC4) == *(u32 *)(save + 0x18)) {
            ret = 2;
        }
    }
    return ret;
}

/* Put a saved championship (ContestSave of src/ovl/sbc2.c) into the setup: 0 done */
s32 ChampSave_Unpack(u8 *data, u8 *body) {
    s32 i;
    s32 j;
    s32 off;
    s32 *base;
    u8 *p;
    u8 *q;
    u8 *r;
    u16 *src;
    u16 *dst;

    if (*(s32 *)body != 0xC4) {
        return -1;
    }
    if (Card_Checksum(body, 0xC4) != *(u32 *)(data + 0x18)) {
        return -2;
    }
    base = &g_SetupBlock.stage;
    *base = *(s16 *)(body + 4);
    g_SetupBlock.hardMode = *(u16 *)(body + 0x10);
#ifdef PORT /* a trick contest (port/trick_contest.c): in the upper half */
    g_SetupBlock.trickContest = g_SetupBlock.hardMode >> 8 & 1;
    g_SetupBlock.hardMode &= 0xFF;
#endif
    g_SetupBlock.mirrorMode = *(u16 *)(body + 0x12);
    g_SetupBlock.sel[0].v[0] = *(u16 *)(body + 6);
#ifdef PORT /* a rival (port/rivals.c): in the upper half */
    port_rival_set(0, g_SetupBlock.sel[0].v[0] >> 8);
    g_SetupBlock.sel[0].v[0] &= 0xFF;
#endif
    i = 0;
    g_SetupBlock.sel[0].v[1] = *(u16 *)(body + 8);
    p = body;
    g_SetupBlock.sel[0].v[2] = *(u16 *)(p + 0xA);
    off = 0;
    g_SetupBlock.sel[0].v[3] = *(u16 *)(p + 0xC);
    r = (u8 *)base + 0xA0;
    g_SetupBlock.sel[0].v[4] = *(u16 *)(p + 0xE);
#ifdef PORT /* a board of the other disc (port/killing_session.c): in the upper half */
    port_other_board_set(0, g_SetupBlock.sel[0].v[4] >> 8);
    g_SetupBlock.sel[0].v[4] &= 0xFF;
#endif
    q = p;
    for (; i < 8; p += 0x14, r += 0xA8, off += 0xA8, i++, q += 2) {
        *(u16 *)((u8 *)g_SetupBlock.rec + off) = *(u16 *)(q + 0x14);
        j = 0;
        dst = (u16 *)r;
        src = (u16 *)(p + 0x24);
        for (; j < 10; j++) {
            *dst++ = *src++;
        }
    }
    if (g_SetupBlock.hardMode != 0) {
        g_SetupBlock.stages = 10;
    } else {
        g_SetupBlock.stages = 9;
    }
    return 0;
}

/* Save a recorded run (GhostInfo and what follows) as ghost `slot` (0-1): 0 done, -1 no card,
   -2 not formatted, -3 no room, -6 error */
s32 GhostSave_Write(u32 slot, u8 *data, s32 size) {
    s32 events[8];
    CardName name;
    u8 *buf;
    s32 fd;
    s32 r;
    s32 result;

    result = 0;
    name = g_GhostSaveFile;
    if (slot >= 2) {
        return -6;
    }
    name.s[22] = slot + '1';
    buf = Heap_Alloc(0x4000);
    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = GhostSave_OpenFile(name.s, buf, slot, *(s16 *)(data + 0xA));
            if (fd >= 0) {
                *(s32 *)(buf + 0x10C) = 0x18;
                *(s32 *)(buf + 0x110) = size;
                Memory_Copy(buf + 0x118, data, size);
                *(s32 *)(buf + 0x114) = Card_Checksum(buf + 0x118, size);
                *(s32 *)(buf + 0x108) = Card_Checksum(buf + 0x10C, 0xC);
                lseek(fd, 0, 0);
                write(fd, buf, 0x4000);
                Card_WaitEvent(events);
                close(fd);
            } else {
                result = -3;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    Card_CloseEvents(events);
    Heap_Free(buf);
    return result;
}

typedef struct { u8 b[0x80]; } CardIcon1; /* one 16x16 4-bit icon frame */
extern CardTitle g_GhostSaveTitle;
extern u8 g_GhostSaveMagic[];
extern CardClut g_GhostPalette0, g_GhostPalette1, g_GhostPalette2, g_GhostPalette3, g_GhostPalette4, g_GhostPalette5, g_GhostPalette6;
extern CardIcon1 g_GhostIcon0, g_GhostIcon1, g_GhostIcon2, g_GhostIcon3, g_GhostIcon4, g_GhostIcon5, g_GhostIcon6;

/* Open the ghost file `name` for writing, or make it, and build its header in `buf`: the
   title ends with the slot's number, the icon is the picture of the rider `kind` */
s32 GhostSave_OpenFile(char *name, u8 *buf, u32 slot, s32 kind) {
    s32 ok = 1;
    CardTitle title = g_GhostSaveTitle;
    CardClut clut0 = g_GhostPalette0;
    CardIcon1 icon0 = g_GhostIcon0;
    CardClut clut1 = g_GhostPalette1;
    CardIcon1 icon1 = g_GhostIcon1;
    CardClut clut2 = g_GhostPalette2;
    CardIcon1 icon2 = g_GhostIcon2;
    CardClut clut3 = g_GhostPalette3;
    CardIcon1 icon3 = g_GhostIcon3;
    CardClut clut4 = g_GhostPalette4;
    CardIcon1 icon4 = g_GhostIcon4;
    CardClut clut5 = g_GhostPalette5;
    CardIcon1 icon5 = g_GhostIcon5;
    CardClut clut6 = g_GhostPalette6;
    CardIcon1 icon6 = g_GhostIcon6;
    u8 *icons[7] = {icon0.b, icon1.b, icon2.b, icon3.b, icon4.b, icon5.b, icon6.b};
    u8 *cluts[7] = {clut0.b, clut1.b, clut2.b, clut3.b, clut4.b, clut5.b, clut6.b};
    s32 fd;
    s32 i;
    u8 *hdr;
    u8 *src;

    title.b[0x3B] = slot + 0x50;
    fd = open(name, 1);
    if (fd >= 0 || (fd = open(name, 0x20200)) >= 0) {
        close(fd);
    } else {
        ok = 0;
    }
    if (ok) {
        fd = open(name, 0x8002);
    }
    for (i = 0x1FFF; i >= 0; i--) {
        buf[i] = 0;
    }
    Card_MakeHeader(buf, 2, 1, cluts[kind], icons[kind], title.b);
    hdr = buf + 0x100;
    src = g_GhostSaveMagic;
    for (i = 0; i < 8; i++) {
        hdr[i] = src[i];
    }
    ((s32 *)hdr)[3] = 0;
    ((s32 *)hdr)[4] = 0;
    ((s32 *)hdr)[5] = 0;
    return fd;
}

void Memory_Copy(u8 *dst, u8 *src, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        *dst++ = *src++;
    }
}

/* Look at both ghosts: buf gets a GhostInfo for each, bit i of the result is set if there is
   ghost i. (s16) -1, -2 or -6 when the card can't be read */
s32 GhostSave_List(u8 *buf) {
    s32 events[8];
    s32 mask;
    s32 r;
    s32 i;

    mask = 0;
    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            for (i = 0; i < 2; i++) {
                if (GhostSave_ReadInfo(i, buf + i * 16) == 0) {
                    mask |= 1 << i;
                }
            }
        } else if (r == 1) {
            mask = 0xFFFE;
        } else {
            mask = 0xFFFA;
        }
    } else {
        mask = 0xFFFF;
    }
    Card_CloseEvents(events);
    return mask & 0xFFFF;
}

/* Read the GhostInfo of ghost `slot`: 0 done, -1 there is none */
s32 GhostSave_ReadInfo(s32 slot, u8 *out) {
    u8 buf[0x80];
    CardName name;
    s32 fd;
    s32 result;

    name = g_GhostSaveFile2;
    result = -1;
    name.s[22] = slot + '1';
    fd = open(name.s, 1);
    if (fd >= 0) {
        lseek(fd, 0x100, 0);
        if (read(fd, buf, 0x80) == 0x80 && GhostSave_Check(buf, 0) == 0) {
            result = 0;
            *(GhostInfo *)out = *(GhostInfo *)(buf + *(s32 *)(buf + 0xC));
        }
        close(fd);
    }
    return result;
}

/* Check a ghost file ("GHOSTDAT"), with check_body its run too: 0 good */
s32 GhostSave_Check(u8 *data, s32 check_body) {
    s32 i;
    u8 *magic = g_GhostSaveMagic2;
    u8 *save = data;
    u8 *body = save + *(s32 *)(save + 0xC);

    for (i = 0; i < 8; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (Card_Checksum(save + 0xC, 0xC) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (check_body && Card_Checksum(body, *(u32 *)(save + 0x10)) != *(u32 *)(save + 0x14)) {
        return -1;
    }
    return 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (step 61). Logic is right; the only difference is that buf and
   out sit in swapped saved registers (original: buf s2, out s3). */

/* Load ghost `slot`: 1 done, -4 bad file, -1 no card, -2 not formatted, -6 error */
s32 GhostSave_Load(s32 slot, u8 *out) {
    CardName name;
    s32 events[8];
    u8 *buf;
    u8 *src;
    s32 fd;
    s32 r;
    s32 result;
    u32 i;
    s32 k;
    u8 *magic;
    u8 *data;
    u8 *save;
    u8 *body;

    name = g_GhostSaveFile2;
    buf = Heap_Alloc(0x3F00);
    Card_OpenEvents(events);
    name.s[22] = slot + '1';
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = open(name.s, 1);
            if (fd >= 0) {
                lseek(fd, 0x100, 0);
                if (read(fd, buf, 0x3F00) != 0x3F00) {
                    result = -6;
                } else {
                    save = buf;
                    magic = g_GhostSaveMagic2;
                    data = buf;
                    body = save + *(s32 *)(save + 0xC);
                    for (k = 0; k < 8; k++) {
                        if (data[k] != magic[k]) {
                            r = -1;
                            goto checked;
                        }
                    }
                    if (Card_Checksum(save + 0xC, 0xC) != *(u32 *)(save + 8)) {
                        r = -2;
                    } else if (Card_Checksum(body, *(u32 *)(save + 0x10)) != *(u32 *)(save + 0x14)) {
                        r = -1;
                    } else {
                        r = 0;
                    }
                checked:
                    result = -4;
                    if (r == 0) {
                        data = buf;
                        src = data + *(s32 *)(data + 0xC);
                        for (i = 0; i < *(u32 *)(data + 0x10); i++) {
                            *out++ = *src++;
                        }
                        result = 1;
                    }
                }
                close(fd);
            } else {
                result = -6;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    Card_CloseEvents(events);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", GhostSave_Load);
#endif

/* Save a board of the board editor as file `slot` (0-6): 0 done, -1 no card, -2 not formatted,
   -3 no room, -6 error. kind: 4 * style + type */
s32 BoardSave_Write(u32 slot, s16 kind, u16 *clut, u8 *pixels) {
    s32 events[8];
    CardName name;
    u8 *buf;
    s32 fd;
    s32 r;
    s32 result;

    name = g_BoardSaveFile;
    if (slot >= 7) {
        return -6;
    }
    name.s[22] = slot + '1';
    buf = Heap_Alloc(0x4000);
    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = BoardSave_OpenFile(name.s, buf, slot);
            if (fd >= 0) {
                *(s32 *)(buf + 0x208) = kind;
                BoardSave_Pack((Image8 *)(buf + 0x200), clut, pixels);
                *(s32 *)(buf + 0x20C) = Card_Checksum(buf + 0x210, 0x2200);
                lseek(fd, 0, 0);
                write(fd, buf, 0x4000);
                result = (Card_WaitEvent(events) > 0) ? -6 : 0;
                close(fd);
            } else {
                result = -3;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    Card_CloseEvents(events);
    Heap_Free(buf);
    return result;
}

/* Create (or reopen) memory card file `name` for writing and build its header
   in `buf`; `n` > 0 puts a full-width digit at the end of the title */
s32 BoardSave_OpenFile(char *name, u8 *buf, s32 n) {
    CardTitle title;
    CardClut clut;
    CardIcon icon;
    s32 fd;
    s32 ok;
    u8 *p;
    u8 *hdr;
    u8 *src;
    s32 i;

    ok = 1;
    title = g_BoardSaveTitle;
    clut = g_BoardSavePalette;
    icon = g_BoardSaveIcon;
    if (n > 0) {
        title.b[0x3E] = 0x82;
        title.b[0x3F] = n + 0x50;
    }
    fd = open(name, 1);
    if (fd >= 0 || (fd = open(name, 0x20200)) >= 0) {
        close(fd);
    } else {
        ok = 0;
    }
    if (ok) {
        fd = open(name, 0x8002);
    }
    p = buf;
    do {
        *p++ = 0;
    } while (p < buf + 0x2280);
    Card_MakeHeader(buf, 2, 1, clut.b, icon.b, title.b);
    hdr = buf + 0x200;
    src = g_BoardSaveMagic;
    for (i = 0; i < 8; i++) {
        hdr[i] = src[i];
    }
    ((s32 *)hdr)[2] = 0;
    ((s32 *)hdr)[3] = 0;
    return fd;
}

/* Put the palette and the pixels of a board into the file */
void BoardSave_Pack(Image8 *dst, u16 *clut, u8 *pixels) {
    s32 i;

    for (i = 0; i < 256; i++) {
        dst->clut[i] = clut[i];
    }
    for (i = 0; i < 0x2000; i++) {
        dst->pixels[i] = pixels[i];
    }
}

/* Look at all 7 boards: out[i] gets the kind of board i, or -1; bit i of the result is set if
   there is board i. -1, -2 or -6 when the card can't be read */
s32 BoardSave_List(s16 *out) {
    s32 events[8];
    s32 mask;
    s32 r;
    s32 i;
    s32 v;

    mask = 0;
    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            for (i = 0; i < 7; i++) {
#ifdef PORT
                v = BoardSave_ReadKind(i);
#else
                /* called before its definition in the original: implicit int return */
                v = (s16)((s32 (*)(s32))BoardSave_ReadKind)(i);
#endif
                if (v >= 0) {
                    mask |= 1 << i;
                }
                out[i] = v;
            }
        } else if (r == 1) {
            mask = -2;
        } else {
            mask = -6;
        }
    } else {
        mask = -1;
    }
    Card_CloseEvents(events);
    return mask;
}

/* The kind of saved board `slot` (4 * style + type), -1 = there is none */
s16 BoardSave_ReadKind(s32 slot) {
    u8 buf[0x80];
    CardName name;
    s32 fd;
    s32 result;

    name = g_BoardSaveFile2;
    result = -1;
    name.s[22] = slot + '1';
    fd = open(name.s, 1);
    if (fd >= 0) {
        lseek(fd, 0x200, 0);
        if (read(fd, buf, 0x80) == 0x80) {
            result = *(s32 *)(buf + 8);
        }
        close(fd);
    }
    return result;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* BoardSave_Load - load a custom board design from the card. NEAR MATCH: same size,
 * 9 differing words. Keys found: one variable `ret` holds first the work buffer, then
 * the result (the original shares s0 between slot, buffer and result), and the
 * buffer goes through a temp `buf` assigned after the slot digit is stored.
 * Left: the original schedules `addiu a0, sp, 0x10` before the slot-digit store,
 * and copies the buffer into a0 (not a3) for the copy loops. */
/* Load custom board design `slot` from the memory card: 256 CLUT entries into
   clut and 0x2000 pixel bytes into pixels. Returns the design's word at +8, or
   -4 bad data, -5 no file, -6 read error, -1/-2/-6 card errors */
s32 BoardSave_Load(s32 slot, u16 *clut, u8 *pixels) {
    s32 events[8];
    CardName name;
    s32 fd;
    u8 *buf;
    s32 r;
    s32 ret; /* first the work buffer, then the result */
    s32 i;

    name = g_BoardSaveFile2;
    buf = Heap_Alloc(0x4000);
    name.s[0x16] = slot + '1';
    ret = TO32(buf);
    Card_OpenEvents(events);
    if (Card_Check(events) >= 0) {
        r = Card_CheckFormat(events);
        if (r == 0) {
            fd = open(name.s, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, FROM32(u8 *, ret), 0x2280) == 0x2280) {
                    if (BoardSave_Check(FROM32(u8 *, ret)) == 0) {
                        buf = FROM32(u8 *, ret);
                        ret = *(s32 *)(buf + 8);
                        for (i = 0; i < 0x100; i++) {
                            clut[i] = ((u16 *)(buf + 0x10))[i];
                        }
                        for (i = 0; i < 0x2000; i++) {
                            pixels[i] = buf[0x210 + i];
                        }
                    } else {
                        ret = -4;
                    }
                } else {
                    ret = -6;
                }
                close(fd);
            } else {
                ret = -5;
            }
        } else if (r == 1) {
            ret = -2;
        } else {
            ret = -6;
        }
    } else {
        ret = -1;
    }
    Card_CloseEvents(events);
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", BoardSave_Load);
#endif

/* Check a board file ("ORGBOARD"): 0 = good, -1 = another file, -2 = bad checksum */
s32 BoardSave_Check(u8 *data) {
    s32 i;
    u8 *magic = g_BoardSaveMagic2;
    u8 *save = data;

    for (i = 0; i < 8; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    return (Card_Checksum(save + 0x10, 0x2200) != *(u32 *)(save + 0xC)) ? -2 : 0;
}

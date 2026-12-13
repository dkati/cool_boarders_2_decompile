/* Files from the CD, pictures into video memory, and the heap. Part of src/game.c. */

void File_InitCd(void) {
    CdInit();
}

/* Read a whole file from the CD into buf; returns its size, or -1 */
s32 File_LoadTo(char *name, u_long *buf) {
    CdlFILE file;
    u_char result[8];

    if (CdSearchFile(&file, name) == 0) {
        return -1;
    }
    do {
        while (CdControlB(CdlSetloc, (u_char *)&file.pos, 0) == 0) {
        }
        CdRead((file.size + 0x7FF) >> 11, buf, CdlModeSpeed);
    } while (CdReadSync(0, result) != 0);
    return file.size;
}

/* Load a whole CD file into a new heap block (from the back if `high`).
 * Returns the file size, or -1. */
s32 File_Load(char *name, void **out, s32 high) {
    CdlFILE file;
    u_char result[8];
    s32 size;
    void *buf;

    if (CdSearchFile(&file, name) == 0) {
        return -1;
    }
    size = (file.size + 0x7FF) & ~0x7FF;
    if (high) {
        buf = Heap_AllocHigh(size);
    } else {
        buf = Heap_Alloc(size);
    }
    *out = buf;
    if (buf == NULL) {
        return -1;
    }
    do {
        while (CdControlB(CdlSetloc, (u_char *)&file.pos, 0) == 0) {
        }
        CdRead(size / 2048, buf, CdlModeSpeed);
    } while (CdReadSync(0, result) != 0);
    Heap_Resize(buf, file.size);
    return file.size;
}

/* Read `count` sectors of file `name` starting `offset` sectors in.
 * buf == NULL: allocate it. Returns buf, or 0. */
void *File_LoadPart(char *name, void *buf, s32 offset, s32 count) {
    CdlFILE file;
    u_char result[8];
    CdlLOC loc;
    void *dest;

    if (buf == NULL) {
        dest = Heap_Alloc(count << 11);
        if (dest == NULL) {
            return NULL;
        }
    } else {
        dest = buf;
    }
    if (CdSearchFile(&file, name) == 0) {
        return NULL;
    }
    CdIntToPos(CdPosToInt(&file.pos) + offset, &loc);
    do {
        while (CdControlB(CdlSetloc, (u_char *)&loc, 0) == 0) {
        }
        CdRead(count, dest, CdlModeSpeed);
    } while (CdReadSync(0, result) != 0);
    return dest;
}

/* Load file `name` into the heap, process it with Image_Load, then free it */
s32 Image_LoadFile(char *name) {
    void *buf;
    s32 ret;

    if (File_Load(name, &buf, 0) < 0) {
        return -1;
    }
    ret = Image_Load(buf);
    DrawSync(0);
    Heap_Free(buf);
    if (ret == 0) {
        return -1;
    }
    return ret;
}

/* Set up the 2D sprite state for a texture at VRAM (x, y) with CLUT at
   (cx, cy): u/v offset, CLUT id, neutral colour, 320x240, texture page */
void SpriteSheet_Set(s32 x, s32 y, s32 cx, s32 cy) {
    g_SpriteSheetU = (x % 64) * 4;
    g_SpriteSheetV = y % 256;
    g_SpriteSheetClut = (cy << 6) | ((cx >> 4) & 0x3F);
    g_SpriteSheetPage = ((y & 0x100) >> 4) | ((x & 0x3C0) >> 6);
    g_SpriteSheetR = g_SpriteSheetG = g_SpriteSheetB = 0x80;
    g_SpriteSheetScreenW = 320;
    g_SpriteSheetScreenH = 240;
    g_SpriteSheetExtra = 0;
}

void SpriteSheet_SetScreen(s32 arg0, s32 arg1) {
    g_SpriteSheetScreenW = arg0;
    g_SpriteSheetScreenH = arg1;
}

void SpriteSheet_SetExtra(s32 arg0) {
    g_SpriteSheetExtra = arg0;
}

/* Upload a TIM image to VRAM at the places stored in it: the palette (if the
   flags have bit 3) and then the pixels. Returns 2 if a palette was loaded, plus
   1 for the pixels */
s32 Image_LoadTim(u16 *p) {
    RECT r;
    s32 n;
    u32 flags;

    n = 0;
    p += 2;
    flags = *(u32 *)p;
    p += 2;
    if (flags & 8) {
        p += 2;
        r.x = *p++;
        r.y = *p++;
        r.w = *p++;
        r.h = *p++;
        LoadImage(&r, (u_long *)p);
        n = 2;
        p += r.h * r.w;
    }
    p += 2;
    r.x = *p++;
    r.y = *p++;
    r.w = *p++;
    r.h = *p++;
    if (r.w > 0 && r.h > 0) {
        LoadImage(&r, (u_long *)p);
        n++;
    }
    return n;
}

/* Like Image_LoadTim, but the palette goes to (cx, cy) and the pixels to (x, y);
   a negative coordinate keeps the one stored in the TIM */
s32 Image_LoadTimAt(u16 *p, s32 cx, s32 cy, s32 x, s32 y) {
    RECT r;
    s32 n;
    u32 flags;

    n = 0;
    p += 2;
    flags = *(u32 *)p;
    p += 2;
    if (flags & 8) {
        p += 2;
        r.x = *p++;
        r.y = *p++;
        r.w = *p++;
        r.h = *p++;
        r.x = (cx >= 0) ? cx : r.x;
        r.y = (cy >= 0) ? cy : r.y;
        LoadImage(&r, (u_long *)p);
        n += 2;
        p += r.h * r.w;
    }
    p += 2;
    r.x = *p++;
    r.y = *p++;
    r.w = *p++;
    r.h = *p++;
    r.x = (x >= 0) ? x : r.x;
    r.y = (y >= 0) ? y : r.y;
    if (r.w > 0 && r.h > 0) {
        LoadImage(&r, (u_long *)p);
        n++;
    }
    return n;
}

/* Upload a packed image: a 4-byte header, two rectangles, then their pixels;
   an empty rectangle is skipped. Returns 2 + 1 as Image_LoadTim, or -1 if neither */
s32 Image_Load(u16 *p) {
    RECT r[2];
    s32 n;

    n = 0;
    p += 2;
    r[0].x = *p++;
    r[0].y = *p++;
    r[0].w = *p++;
    r[0].h = *p++;
    r[1].x = *p++;
    r[1].y = *p++;
    r[1].w = *p++;
    r[1].h = *p++;
    if (r[0].w > 0 && r[0].h > 0) {
        LoadImage(&r[0], (u_long *)p);
        n = 2;
        p += r[0].w * r[0].h;
    }
    if (r[1].w > 0 && r[1].h > 0) {
        LoadImage(&r[1], (u_long *)p);
        n++;
    }
    if (n == 0) {
        return -1;
    }
    return n;
}

/* Like Image_Load, with the first rectangle moved to (x, y) and the second
   to (cx, cy); a negative coordinate keeps the stored one */
s32 Image_LoadAt(u16 *p, s32 x, s32 y, s32 cx, s32 cy) {
    RECT r[2];
    s32 n;

    n = 0;
    p += 2;
    r[0].x = *p++;
    r[0].y = *p++;
    r[0].w = *p++;
    r[0].h = *p++;
    r[1].x = *p++;
    r[1].y = *p++;
    r[1].w = *p++;
    r[1].h = *p++;
    r[0].x = (x >= 0) ? x : r[0].x;
    r[0].y = (y >= 0) ? y : r[0].y;
    r[1].x = (cx >= 0) ? cx : r[1].x;
    r[1].y = (cy >= 0) ? cy : r[1].y;
    if (r[0].w > 0 && r[0].h > 0) {
        LoadImage(&r[0], (u_long *)p);
        n += 2;
        p += r[0].w * r[0].h;
    }
    if (r[1].w > 0 && r[1].h > 0) {
        LoadImage(&r[1], (u_long *)p);
        n++;
    }
    if (n == 0) {
        return -1;
    }
    return n;
}

/* Set up the heap between start and end (16-byte aligned) */
void Heap_Init(s32 start, s32 end) {
    HeapBlock *block;

    start += 15;
    start &= ~15;
    end &= ~15;
    g_HeapEnd = end;
    g_HeapLast = FROM32(HeapBlock *, start);
    g_HeapFirst = FROM32(HeapBlock *, start);
    block = FROM32(HeapBlock *, start);
    block->prev = NULL;
    block->next = NULL;
    block->size = end - start - HEAP_HEAD;
    block->used = 0;
    g_HeapCount = 0;
}

/* the out-of-memory trap: `break 1, 7` on the PS1 (maspsx turns break N into
   break N>>10, N&0x3FF), a crash with a call trace on the PC */
#ifdef __mips__
#define HEAP_TRAP() __asm__ volatile("break 0x407")
#else
#define HEAP_TRAP() __builtin_trap()
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Heap_Alloc - heap alloc from the front. NEAR MATCH (56 vs 59 instructions).
 * The out-of-memory trap is `break 1, 7`: maspsx turns `break N` into
 * `break N>>10, N&0x3FF`, so write it as __asm__ volatile("break 0x407").
 * The loop must stay a goto loop (unrotated). Left: the original reloads
 * b->size after the search, while this version keeps it in v1 from the loop test.
 * Tried: for(;;) with break and while(...): both get rotated. */
/* Heap alloc from the front: first free block big enough, split off the rest.
   Out of memory hits a debug trap and returns NULL */
void *Heap_Alloc(u32 size) {
    HeapBlock *b;
    HeapBlock *n;

    b = g_HeapFirst;
    size = (size + 15) & ~15;
loop:
    if (b->used != 0 || b->size < (u32)size) {
        n = b->next;
        if (n == NULL) {
            goto oom;
        }
        b = n;
        goto loop;
    }
    if ((u32)(size + HEAP_HEAD) < b->size) {
        n = (HeapBlock *)((u8 *)b + size + HEAP_HEAD);
        n->prev = b;
        n->next = b->next;
        n->used = 0;
        n->size = b->size - size - HEAP_HEAD;
        b->next = n;
        b->size = size;
        if (n->next == NULL) {
            g_HeapLast = n;
        } else {
            n->next->prev = n;
        }
    }
    b->used = 1;
    g_HeapCount++;
    return b + 1;
oom:
    HEAP_TRAP(); /* out of memory */
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Heap_Alloc);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Heap_AllocHigh - heap alloc from the back. NEAR MATCH (58 vs 59 instructions).
 * Same problem as Heap_Alloc: the original reloads b->size after the search
 * loop, while GCC reuses the value from the loop test. The original also puts the
 * out-of-memory block between the "last block" and "else" branches.
 * Needs the u32 prototype; break 1,7 is written as break 0x407. */
/* Heap alloc from the back: walk from the last block towards the first and take
   the first free block that fits, splitting off its tail end */
void *Heap_AllocHigh(s32 size) {
    HeapBlock *b;
    HeapBlock *n;

    b = g_HeapLast;
    size = (size + 15) & ~15;
loop:
    if (b->used != 0 || b->size < (u32)size) {
        n = b->prev;
        if (n == NULL) {
            goto oom;
        }
        b = n;
        goto loop;
    }
    if ((u32)(size + HEAP_HEAD) < b->size) {
        n = b;
        b = (HeapBlock *)((u8 *)b + (b->size - size));
        b->prev = n;
        b->size = size;
        b->next = n->next;
        n->next = b;
        n->used = 0;
        n->size = n->size - size - HEAP_HEAD;
        if (b->next == NULL) {
            g_HeapLast = b;
        } else {
            b->next->prev = b;
        }
    }
    b->used = 1;
    g_HeapCount++;
    return b + 1;
oom:
    HEAP_TRAP(); /* out of memory */
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Heap_AllocHigh);
#endif

/* Heap free: mark the block unused and merge it with free neighbours */
s32 Heap_Free(void *ptr) {
    HeapBlock *b;
    HeapBlock *prev;
    HeapBlock *next;

    if (ptr == NULL) {
        return -1;
    }
    prev = ((HeapBlock *)ptr)[-1].prev;
    next = ((HeapBlock *)ptr)[-1].next;
    b = (HeapBlock *)ptr - 1;
    if (prev != NULL && prev->used == 0) {
        if (next != NULL && next->used == 0) {
            prev->next = next->next;
            prev->size += 2 * HEAP_HEAD + (b->size + next->size);
            if (next->next != NULL) {
                next->next->prev = prev;
            } else {
                g_HeapLast = prev;
            }
        } else {
            prev->next = next;
            prev->size += HEAP_HEAD + b->size;
            if (next != NULL) {
                next->prev = prev;
            } else {
                g_HeapLast = prev;
            }
        }
        prev->used = 0;
    } else {
        if (next != NULL && next->used == 0) {
            b->next = next->next;
            b->size += HEAP_HEAD + next->size;
            if (next->next != NULL) {
                next->next->prev = b;
            } else {
                g_HeapLast = b;
            }
        }
        b->used = 0;
    }
    g_HeapCount--;
    return 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Near match (76 vs 77 instructions): the original computes the return value
   b + 1 from b (t1 + 0x10) instead of reusing ptr, and stores n->used later. */
/* Heap resize in place: shrink the block, or grow it into the free block after
   it. Returns ptr, or NULL if the block is free or there is no room. (Like the
   original, it does not fix the following block's `prev` link.) */
void *Heap_Resize(void *ptr, u32 size) {
    HeapBlock *b;
    HeapBlock *next;
    HeapBlock *n;
    HeapBlock t;
    u32 asize;

    asize = (size + 15) & ~15;
    next = ((HeapBlock *)ptr)[-1].next;
    b = (HeapBlock *)ptr - 1;
    if (b->used == 0) {
        return NULL;
    }
    if (size == b->size) {
        return ptr;
    }
    if (next == NULL || next->used == 1) {
        if (b->size < (u32)size) {
            return NULL;
        }
        n = (HeapBlock *)((u8 *)b + asize) + 1;
        n->prev = b;
        n->next = b->next;
        n->used = 0;
        n->size = b->size - asize - HEAP_HEAD;
        b->next = n;
        b->size = asize;
        if (n->next == NULL) {
            g_HeapLast = n;
        }
        return b + 1;
    }
    t = *next;
    t.size = b->size + (t.size + HEAP_HEAD);
    if (t.size < asize) {
        return NULL;
    }
    n = (HeapBlock *)((u8 *)b + asize) + 1;
    n->prev = b;
    n->next = t.next;
    n->used = 0;
    n->size = t.size - asize - HEAP_HEAD;
    b->next = n;
    b->size = asize;
    return b + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Heap_Resize);
#endif

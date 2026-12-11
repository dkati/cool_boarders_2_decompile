/* func_8001F1A0 - heap alloc from the front. NEAR MATCH (56 vs 59 instructions).
 * The out-of-memory trap is `break 1, 7`: maspsx turns `break N` into
 * `break N>>10, N&0x3FF`, so write it as __asm__ volatile("break 0x407").
 * The loop must stay a goto loop (unrotated). Left: the original reloads
 * b->size after the search, while this version keeps it in v1 from the loop test.
 * Tried: for(;;) with break and while(...): both get rotated. */
/* Heap alloc from the front: first free block big enough, split off the rest.
   Out of memory hits a debug trap and returns NULL */
void *func_8001F1A0(u32 size) {
    HeapBlock *b;
    HeapBlock *n;

    b = D_80058F7C;
    size = (size + 15) & ~15;
loop:
    if (b->used != 0 || b->size < size) {
        n = b->next;
        if (n == NULL) {
            goto oom;
        }
        b = n;
        goto loop;
    }
    if (size + 0x10 < b->size) {
        n = (HeapBlock *)((u8 *)b + size + 0x10);
        n->prev = b;
        n->next = b->next;
        n->used = 0;
        n->size = b->size - size - 0x10;
        b->next = n;
        b->size = size;
        if (n->next == NULL) {
            D_8005AB1C = n;
        } else {
            n->next->prev = n;
        }
    }
    b->used = 1;
    D_80058C14++;
    return b + 1;
oom:
    __asm__ volatile("break 0x407"); /* break 1, 7 */
    return NULL;
}

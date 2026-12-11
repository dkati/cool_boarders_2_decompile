/* func_8001F28C - heap alloc from the back. NEAR MATCH (58 vs 59 instructions).
 * Same problem as func_8001F1A0: the original reloads b->size after the search
 * loop, while GCC reuses the value from the loop test. The original also puts the
 * out-of-memory block between the "last block" and "else" branches.
 * Needs the u32 prototype; break 1,7 is written as break 0x407. */
/* Heap alloc from the back: walk from the last block towards the first and take
   the first free block that fits, splitting off its tail end */
void *func_8001F28C(u32 size) {
    HeapBlock *b;
    HeapBlock *n;

    b = D_8005AB1C;
    size = (size + 15) & ~15;
loop:
    if (b->used != 0 || b->size < size) {
        n = b->prev;
        if (n == NULL) {
            goto oom;
        }
        b = n;
        goto loop;
    }
    if (size + 0x10 < b->size) {
        n = b;
        b = (HeapBlock *)((u8 *)b + (b->size - size));
        b->prev = n;
        b->size = size;
        b->next = n->next;
        n->next = b;
        n->used = 0;
        n->size = n->size - size - 0x10;
        if (b->next == NULL) {
            D_8005AB1C = b;
        } else {
            b->next->prev = b;
        }
    }
    b->used = 1;
    D_80058C14++;
    return b + 1;
oom:
    __asm__ volatile("break 0x407"); /* break 1, 7 */
    return NULL;
}

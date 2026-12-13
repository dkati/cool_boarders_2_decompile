/* Set up a drawing table (the library's GsOT) of 1 << shift words at base */
void DrawTable_Init(DrawTable *t, void *base, s32 shift) {
    t->org = base;
    t->length = shift;
    t->tag = (u32 *)((u8 *)base + (4 << shift) - 4);
    t->offset = 0;
    t->point = 0;
}

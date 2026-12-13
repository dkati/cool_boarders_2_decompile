typedef struct {
    s32 length; /* 1 << length words */
    s32 org;
    s32 offset;
    s32 point;
    s32 tag;    /* the last word: what is drawn first */
} DrawTable;

/* Set up a drawing table (the library's GsOT) of 1 << shift words at base */
void DrawTable_Init(DrawTable *t, void *base, s32 shift) {
    t->org = TO32(base);
    t->length = shift;
    t->tag = TO32(base) + (4 << shift) - 4;
    t->offset = 0;
    t->point = 0;
}

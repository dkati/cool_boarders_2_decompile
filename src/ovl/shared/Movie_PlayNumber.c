typedef struct {
    s32 v[3];
} MovieNumbers;
extern MovieNumbers g_MovieFiles;
extern MovieNumbers g_MovieLengths;
typedef struct {
    u32 pos, size;
} FileTableEntry;
extern FileTableEntry g_FileTable[];
extern void Movie_Play();

/* Play movie i */
void Movie_PlayNumber(s32 i) {
    MovieNumbers file = g_MovieFiles;
    MovieNumbers frames = g_MovieLengths;

    Movie_Play(&g_FileTable[file.v[i]], frames.v[i]);
}

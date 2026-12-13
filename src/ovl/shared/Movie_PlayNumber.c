typedef struct {
    s32 v[3];
} S800681B0;
extern S800681B0 g_MovieFiles;
extern S800681B0 g_MovieLengths;
typedef struct {
    u32 pos, size;
} S800681B0_F;
extern S800681B0_F g_FileTable[];
extern void Movie_Play();

/* Play movie i */
void Movie_PlayNumber(s32 i) {
    S800681B0 file = g_MovieFiles;
    S800681B0 frames = g_MovieLengths;

    Movie_Play(&g_FileTable[file.v[i]], frames.v[i]);
}

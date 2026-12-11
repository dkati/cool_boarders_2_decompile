typedef struct {
    s32 v[3];
} S800681B0;
extern S800681B0 sd_mode_sel_8006FFD8; /* file numbers */
extern S800681B0 sd_mode_sel_8006FFE4; /* frame counts */
typedef struct {
    u32 pos, size;
} S800681B0_F;
extern S800681B0_F g_FileTable[];
extern void s_mode_sel_80068230();

/* Play movie i */
void s_mode_sel_800681B0(s32 i) {
    S800681B0 file = sd_mode_sel_8006FFD8;
    S800681B0 frames = sd_mode_sel_8006FFE4;

    s_mode_sel_80068230(&g_FileTable[file.v[i]], frames.v[i]);
}

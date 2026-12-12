typedef struct { u32 flg; MATRIX coord; u8 rest[0x2C]; } S80080AB0_C; /* GsCOORDINATE2 */
extern S80080AB0_C sd_comb_800A5138;
extern s32 sd_comb_800A5108[2];
extern s32 sd_comb_800A5110[2];
extern s32 sd_comb_800A5118[2];
extern s32 sd_comb_800A5120[2];
extern s32 sd_comb_800A5128[2];
extern s32 sd_comb_800A5130[2];
extern s32 sd_comb_800A5188[4];
extern s16 sd_comb_800A5198[2];
extern SVECTOR sd_comb_800A519C[2];
extern s16 sd_comb_800A51AC[2];
extern void s_comb_800800B8();
extern void GsLinkObject4();

#ifdef NON_MATCHING
/* Set up the flying course object of course 3 (two parts) or 4 (one):
   start, speed per frame and last frame; mirrored on a mirrored course.
   Unless `loaded`, also flip the model tmd (mirror) and link it. Drawn by
   s_comb_80080D78. */
void s_comb_80080AB0(u8 *tmd, s32 course, s32 loaded, s32 mirror) {
    course = (s16)course;
    if (course == 3) {
        sd_comb_800A5120[0] = 0x31413;
        sd_comb_800A5128[0] = 0x303B5;
        sd_comb_800A5130[0] = 0xFFFC5EAE;
        sd_comb_800A5108[0] = -0xC7;
        sd_comb_800A5110[0] = 0;
        sd_comb_800A5118[0] = -0xE7;
        sd_comb_800A5198[0] = 0x96;
        sd_comb_800A519C[0].vx = 0;
        sd_comb_800A519C[0].vy = 0x1C6;
        sd_comb_800A519C[0].vz = 0;
        sd_comb_800A51AC[0] = 0;
        sd_comb_800A5120[1] = 0x381A8;
        sd_comb_800A5128[1] = 0x48A31;
        sd_comb_800A5130[1] = 0xFFF9FBCC;
        sd_comb_800A5108[1] = -0x13;
        sd_comb_800A5110[1] = 0xE;
        sd_comb_800A5118[1] = -0x38;
        sd_comb_800A5198[1] = 0x168;
        sd_comb_800A519C[1].vx = 0x8B;
        sd_comb_800A519C[1].vy = 0xD4;
        sd_comb_800A519C[1].vz = -0xA0;
        sd_comb_800A51AC[1] = 0;
        if ((s16)mirror != 0) {
            sd_comb_800A5108[0] = 0xC7;
            sd_comb_800A5108[1] = 0x13;
            sd_comb_800A5120[0] = 0xFFFCEBED;
            sd_comb_800A5120[1] = 0xFFFC7E58;
            sd_comb_800A519C[0].vy = -0x1C6;
            sd_comb_800A519C[1].vy = -0xD4;
        }
    } else if (course == 4) {
        sd_comb_800A5120[0] = 0xFFFBB629;
        sd_comb_800A5128[0] = 0x309E4;
        sd_comb_800A5130[0] = 0xFFFE1F56;
        sd_comb_800A5108[0] = 0x79;
        sd_comb_800A5110[0] = 0x2F;
        sd_comb_800A5118[0] = -0x87;
        sd_comb_800A5198[0] = 0x78;
        sd_comb_800A519C[0].vx = 0;
        sd_comb_800A519C[0].vy = 0;
        sd_comb_800A519C[0].vz = 0;
        sd_comb_800A51AC[0] = 0;
        if ((s16)mirror != 0) {
            sd_comb_800A5108[0] = -0x79;
            sd_comb_800A5120[0] = 0x449D7;
        }
    }
    if ((s16)loaded == 0) {
        if ((s16)mirror != 0) {
            s_comb_800800B8(tmd);
        }
        GsInitCoordinate2(0, &sd_comb_800A5138);
        GsLinkObject4(tmd + 0xC, sd_comb_800A5188, 0);
        sd_comb_800A5188[1] = (s32)&sd_comb_800A5138;
        sd_comb_800A5188[0] = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80080AB0);
#endif

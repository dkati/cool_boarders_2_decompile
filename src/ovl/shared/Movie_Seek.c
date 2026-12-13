extern int CdRead2();

#ifdef NON_MATCHING
/* Seek to pos and start reading the stream (double speed), retrying */
void Movie_Seek(u8 *pos) {
    u8 mode = 0x80;

    do {
        while (CdControl(2, pos, 0) == 0) {
        }
        while (CdControl(0xE, &mode, 0) == 0) {
        }
        VSync(3);
    } while (CdRead2(0x1E0) == 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Movie_Seek);
#endif

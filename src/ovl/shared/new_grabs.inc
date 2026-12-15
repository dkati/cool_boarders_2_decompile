/* The new grabs (port/new_grabs.c): their button sequences, after the game's 13 in Rider.commands */
#if defined(PORT) && !defined(NEW_GRABS_INC)
#define NEW_GRABS_INC
/* Of the player, and of a replay (who < 0); the others never press them */
static inline RiderCommand *NewGrabs_Commands(Rider *r) {
    return (s8)r->who <= 0 ? port_grab_commands(r, PORT_GRABS * sizeof(RiderCommand)) : NULL;
}

/* Japan Air Up L1, Rocket Air Up L2, Roast Beef Down L1, Crail Up Up R2 */
static inline void NewGrabs_SetUp(Rider *r) {
    static const u8 keys[PORT_GRABS][4] = {{2, 0, 13}, {2, 0, 14}, {2, 1, 13}, {3, 0, 0, 12}}; /* how many, g_Buttons */
    RiderCommand *e = port_grab_commands(r, PORT_GRABS * sizeof(RiderCommand));
    s32 i, k;

    for (i = 0; e != NULL && i < PORT_GRABS; i++, e++) {
        e->done = 0;
        e->step = 0;
        e->complete = 0;
        e->frames = 0xF;
        e->trick = PORT_GRAB_MOVE + i;
        e->count = keys[i][0];
        for (k = 0; k < e->count; k++) {
            e->keys[k] = g_Buttons[keys[i][k + 1]];
        }
    }
}
#endif

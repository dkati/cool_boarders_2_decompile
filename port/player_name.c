/* The player's name, which the game fills in for a new record, and the three volumes. On the PS1 they were set in the
 * options and kept on the memory card; here they are in cb2.ini, and the workshop changes them. */
#include "runtime.h"
#include "settings.h"
#include <string.h>

/* src/ovl/init.c, after the memory card was read. name: as the game has it, '@' = no letter there, 0 = no name */
void port_player_name(u8 *name)
{
    char s[NAME_LETTERS + 1] = "";
    if (opt_name[0]) {
        for (int i = 0; i < NAME_LETTERS; i++)
            name[i] = opt_name[0] == '-' ? 0 : opt_name[i] == '?' ? '@' : (u8)opt_name[i];
    } else if (name[0]) { /* one from an older version */
        for (int i = 0; i < NAME_LETTERS; i++)
            s[i] = name[i] == '@' || !name[i] ? '?' : (char)name[i];
        settings_name(s);
    }
}

extern int opt_music_volume, opt_voice_volume, opt_effect_volume; /* settings.c: steps of 5 percent */

/* The volume as the game has it, 0-255: 0 music, 1 voices, 2 effects. For src/ovl/init.c, after the memory card was read */
s32 port_volume(s32 which)
{
    int v = which == 0 ? opt_music_volume : which == 1 ? opt_voice_volume : opt_effect_volume;
    v = v < 0 ? 0 : v > VOLUME_STEPS ? VOLUME_STEPS : v;
    return v * 255 / VOLUME_STEPS;
}

/* After a saved state: the volumes of now, not of then. volumes: g_SetupBlock.cdVolume and the three after it */
void port_volumes_put(s16 *volumes)
{
    volumes[0] = volumes[3] = (s16)port_volume(0); /* the CD and the music */
    volumes[1] = (s16)port_volume(1);
    volumes[2] = (s16)port_volume(2);
}

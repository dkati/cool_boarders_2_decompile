/* The player's name, which the game fills in for a new record. On the PS1 it was typed in the options and kept on the memory
 * card; here it is in cb2.ini, and the workshop changes it. */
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

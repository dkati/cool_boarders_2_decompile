#ifndef OVL_SHARED_H
#define OVL_SHARED_H

/* Included by every overlay C file (src/ovl/<overlay>.c). Functions written
   once for several overlays are in src/ovl/shared/NAME.c; tools/use_shared.py
   puts `#include "ovl/shared/NAME.c"` in each overlay that has them. Their
   names (s_<overlay>_<address>, variables sd_...) are the same in every
   overlay (tools/align_shared.py). */

#include "common.h"
#include "psyq.h"
#include "game.h"

#endif /* OVL_SHARED_H */

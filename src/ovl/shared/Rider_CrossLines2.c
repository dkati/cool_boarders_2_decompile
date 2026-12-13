/* for: bp omt sbc1 sbc2 tm */

#ifdef NON_MATCHING
/* Which lines of the course did this step cross? See the header. */
#define LINES_CROSSED Rider_CrossLines2
#include "ovl/shared/lines_crossed.h"
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_CrossLines2);
#endif

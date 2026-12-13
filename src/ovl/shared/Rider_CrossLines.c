/* for: comb free hp vs */

#ifdef NON_MATCHING
/* Which lines of the course did this step cross? See the header. */
#define LINES_CROSSED Rider_CrossLines
#include "ovl/shared/lines_crossed.h"
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_CrossLines);
#endif

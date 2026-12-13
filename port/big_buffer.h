/* Memory for large buffers that only the PC side uses. As ordinary variables they would push the
 * game's own variables out of the 16 MB that the GPU's links reach (link_ptr in runtime.h). */
#ifndef BIG_BUFFER_H
#define BIG_BUFFER_H
#include <stdio.h>
#include <stdlib.h>

static inline void *big_buffer(size_t bytes) /* zeros; never given back */
{
    void *p = calloc(1, bytes);
    if (!p) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    return p;
}
#endif

/* Platform layer: window, picture, input. For now: count frames only. */
#include "runtime.h"
#include <stdio.h>
#include <stdlib.h>

void rt_dump_trace(void);

static volatile unsigned frames;

/* watchdog: if no frame finishes for 5 seconds, show where the code is */
#include <pthread.h>
#include <unistd.h>
static void *watchdog(void *arg)
{
    unsigned last = ~0u;
    int still = 0;
    (void)arg;
    for (;;) {
        sleep(1);
        if (frames == last) {
            if (++still == 5) {
                fprintf(stderr, "watchdog: no frame for 5 seconds (frame %u)\n", frames);
                rt_dump_trace();
                if (getenv("CB2_DUMP")) {
                    extern u8 rt_ram[];
                    FILE *d = fopen(getenv("CB2_DUMP"), "wb");
                    if (d) {
                        fwrite(rt_ram, 1, RAM_SIZE, d);
                        fclose(d);
                    }
                }
                _exit(2);
            }
        } else {
            still = 0;
            last = frames;
        }
    }
    return NULL;
}

void plat_init(void)
{
    pthread_t t;
    pthread_create(&t, NULL, watchdog, NULL);
}

void plat_frame(void)
{
    static int max_frames = -1;
    if (max_frames < 0) {
        const char *e = getenv("CB2_FRAMES");
        max_frames = e ? atoi(e) : 0;
    }
    frames++;
    if (frames % 60 == 0)
        fprintf(stderr, "frame %u\n", frames);
    if (max_frames && frames >= (unsigned)max_frames) {
        fprintf(stderr, "stopping after %u frames (CB2_FRAMES)\n", frames);
        rt_dump_trace();
        exit(0);
    }
}

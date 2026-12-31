/*
 * input_delay.c  The input delay for local play, cvs2.cfg's input_delay: the game gets the sticks and buttons of a few
 * frames ago, as on the arcade board, which shows an input later than the port does. Netplay has a delay of its own
 */

#include <stdio.h>
#include <stdlib.h>

#include "input_delay.h"
#include "naomi_host.h"

static int delay = -1;      /* -1: not read yet */

static int in_range(int frames) {
    return frames < 0 ? 0 : frames > INPUT_DELAY_MOST ? INPUT_DELAY_MOST : frames;
}

/* CVS2_INPUT_DELAY, or cvs2.cfg's input_delay (not in a test run) */
int input_delay(void) {
    if (delay < 0) {
        const char* v = getenv("CVS2_INPUT_DELAY") != NULL ? getenv("CVS2_INPUT_DELAY")
                        : getenv("CVS2_FRAMES") == NULL    ? config_get("input_delay")
                                                           : NULL;
        delay = v != NULL ? in_range(atoi(v)) : 0;
        if (delay > 0) {
            host_log("input delay: %d of the game's frames, in local play", delay);
        }
    }
    return delay;
}

void input_delay_set(int frames) {
    char text[8];
    delay = in_range(frames);
    snprintf(text, sizeof text, "%d", delay);
    config_set("input_delay", text);
}

/* before each of the game's frames: this frame's sticks and buttons kept, and the ones from delay frames ago in their
   place. They're kept with no delay too, so that one set in the middle of a game has them. Coins and the test button
   aren't delayed */
void input_delay_frame(HOST_INPUT* in) {
    static uint32_t kept[INPUT_DELAY_MOST + 1][2];
    static unsigned at;
    unsigned from = (at + INPUT_DELAY_MOST + 1 - (unsigned)input_delay()) % (INPUT_DELAY_MOST + 1);
    int p;
    for (p = 0; p < 2; p++) {
        kept[at][p] = in->player[p];
        in->player[p] = kept[from][p];
    }
    at = (at + 1) % (INPUT_DELAY_MOST + 1);
}

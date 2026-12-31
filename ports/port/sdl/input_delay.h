/*
 * input_delay.h  The input delay for local play (input_delay.c)
 */

#ifndef INPUT_DELAY_H
#define INPUT_DELAY_H

#include "naomi_input.h"

enum { INPUT_DELAY_MOST = 4 };

int input_delay(void);              /* frames, 0 to INPUT_DELAY_MOST */
void input_delay_set(int frames);   /* at once, and kept in cvs2.cfg */
void input_delay_frame(HOST_INPUT* in);

#endif

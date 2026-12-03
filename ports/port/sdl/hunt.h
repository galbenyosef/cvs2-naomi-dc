/*
 * hunt.h  A scripted run for comparing moves with an emulator (hunt.c)
 */

#ifndef HUNT_H
#define HUNT_H

#include "naomi_input.h"

int hunt_init(int no_log);     /* CVS2_HUNT's script, if set; no_log: no line for each step */
int hunt_frame(HOST_INPUT* in, unsigned frame);

extern int hunt_poked;     /* the script wrote the game's memory */

/* netplay: the script's writes before this frame kept, and written again as it is run again */
void hunt_keep(unsigned frame);
void hunt_again(unsigned frame);

#endif

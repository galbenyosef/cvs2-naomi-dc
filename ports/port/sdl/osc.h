/*
 * osc.h  Live fight state streamed over UDP OSC from the SDL front end.
 *
 * Built only with -DCVS2_OSC=ON. Reads the game's PLAYER_WORK and SYSTEM_WORK
 * from the running program's host-native objects (the addresses the program
 * carries in HOST_PROGRAM) and sends them as OSC messages, once per game frame,
 * to CVS2_OSC_HOST:CVS2_OSC_PORT (default 127.0.0.1:9000). Nothing in src/ is
 * touched, so the byte match stays.
 */
#ifndef CVS2_OSC_H
#define CVS2_OSC_H

void osc_init(void);    /* open the socket (reads CVS2_OSC_HOST / CVS2_OSC_PORT) */
void osc_update(void);  /* read the fight state and send it; call once a frame */
void osc_close(void);   /* close the socket */

#endif

/* ctr_front.h  The 3DS front end's messages (main_3ds.c), bottom screen (ctr_art.c) and image reads (ctr_rom.c)
 */

#ifndef CTR_FRONT_H
#define CTR_FRONT_H

#include <stdint.h>

#include "naomi_input.h"

void ctr_tell(const char* title, const char* text);    /* shown on the bottom screen until START */
void ctr_stop(const char* text);                        /* said as ctr_tell, then the program ends (main thread) */
void ctr_hung(const char* text, int cpu_too);           /* the same with the GPU stuck (or another thread too) */
extern volatile int ctr_ending;                         /* the program is ending: no stop reported after */
extern const char* ctr_alloc_error;                     /* another thread's failed allocation, or NULL */
int ctr_ask(const char* text);                          /* 0 arcade, 1 Dreamcast, -1 quit (START) */
int ctr_ask_english(const char* text);                  /* 1 install the English patch, 0 no, -1 not now */
uint32_t* ctr_art_pillars(int target_w, int bar);       /* the bars beside the game: CvS2's diamonds, or NULL */
int ctr_ask_bottom(int current);                        /* the version chooser alone: 0, 1, or -1 for neither */
int ctr_ask_disc(int current);                          /* the arcade's disc: 0 GDL-0007A, 1 GDL-0008, -1 neither */
/* drawing on the bottom screen (320 by 240, RGB565), colours 0xRRGGBB, in CvS2's look (front_art.h): its font read
   from the player's files (the console's 8x8 font until then), size the letters' height in pixels */
uint16_t* ctr_art_bottom(void);
void ctr_art_flush(void);
void ctr_art_font(void);                                /* the font read, if it can be yet */
void ctr_art_fill(uint16_t* fb, int x, int y, int w, int h, uint32_t c);
void ctr_art_ground(uint16_t* fb);                      /* the whole screen: CvS2's ground and bands */
void ctr_art_button(uint16_t* fb, int x, int y, int w, int h, const char* s, uint32_t diamond, int down);
void ctr_art_text(uint16_t* fb, int x, int y, const char* s, uint32_t c, int size);
void ctr_art_label(uint16_t* fb, int x, int y, int w, int h, const char* s, uint32_t c, int size);  /* centred */
void ctr_art_cell(uint16_t* fb, int x, int y, char c, uint32_t colour, int size);  /* the test program's letters */
void ctr_art_logo(uint16_t* fb, int x, int y, int h);   /* x < 0: centred */
extern volatile int ctr_bottom_lost;                    /* the bottom screen to draw again (after the HOME Menu) */
/* a touch on the bottom screen's boxes, steadied (ctr_art.c): each frame after hidScanInput, with at the box at a
   point (-1 none); returns the box held (-1 none) and sets *act to the box let go on (-1 none) */
typedef struct {
    int readings, latched, first, box, changing;
} CTR_TOUCH;
int ctr_touch(CTR_TOUCH* s, int (*at)(const void* ctx, int x, int y), const void* ctx, int* act);

/* the options on the bottom screen while the game runs (ctr_options.c); OPT_NET: the Netplay page asked for, OPT_LEAVE:
   the session left */
enum { OPT_NONE, OPT_SWITCH, OPT_RESTART, OPT_NET, OPT_LEAVE };
void ctr_options_show(void);                            /* after a start or a switch */
int ctr_options_input(void);                            /* each frame, after hidScanInput: OPT_ */
uint32_t ctr_options_keys(uint32_t held);               /* the 3DS's buttons as the player's (JVS_), and service */
int ctr_options_test(void);                             /* the arcade's test button, held on the bottom screen */
void ctr_options_print(void);                           /* each frame: the test program's text, shown there */
void ctr_options_net(const char* text);                 /* netplay: the session's line there */

/* netplay (ctr_net.c), delay-based. A session that doesn't start is let go, why kept for the page */
int ctr_net_start(void);                                /* before the game starts: 0 when asked for and not started */
void ctr_net_choose(const char* flag, const char* value);  /* the page's: --host PORT, or --join lan, CODE or IP:PORT */
int ctr_net_chosen(void);                               /* with the game stopped: 1 when the page's session started */
const char* ctr_net_unable(void);                       /* why this 3DS can't play netplay, or NULL */
const char* ctr_net_why(void);                          /* why the last ended or didn't start, "" if cancelled */
int ctr_net_frame(HOST_INPUT* in, int test_run);        /* 1 when a frame of the game ran */
void ctr_net_end(void);                                 /* the session over or left: logged and let go */
/* netplay's screens (ctr_netmenu.c) */
int ctr_netmenu(const char* said);                      /* the page, the game held (said, if any, first): 1 when it
                                                           chose a session (ctr_net_choose), 0 back to the game */
int ctr_netmenu_lobby(void);                            /* while the other side is found: 0 when the player cancels */
int ctr_netmenu_scripted(void);                         /* CVS2_NET_MENU (tests) works the screens */
void ctr_shot_bottom(const char* name);                 /* the bottom screen saved as a BMP (tests) */

#define CTR_HOME "sdmc:/3ds/cvs2"
#ifdef OLD_3DS_TEST
#define CTR_LOG "cvs2_o3ds.log"
#define CTR_PROF "prof_o3ds"
#else
#define CTR_LOG "cvs2.log"
#define CTR_PROF "prof"
#endif
#define CTR_ROM_BUFFERS (16u << 16)                     /* the read-ahead's memory */
void ctr_rom_start(void);
void ctr_rom_poll(void);                                /* between frames */
void ctr_unpack_screen(const char* text);               /* a long unpack's text on the bottom screen, or NULL to clear it */
void ctr_unpack_progress(uint32_t done, uint32_t total);   /* its bar */
int ctr_card_free_mb(void);                             /* the SD card's free space, or -1 */
void ctr_pause(int ms);                                 /* a screen held for ms, the system kept answering */
extern const char* ctr_rom_error;                       /* or NULL */
extern int ctr_memcpy_fast;                             /* CVS2_MEMCPY_FAST=1: memcpy by ldm and stm (ctr_memcpy.c) */
extern int ctr_vram_writable;                           /* the CPU may write VRAM: not in the Homebrew Launcher's 3dsx */
void* ctr_memcpy(void* to, const void* from, size_t n);
void* __real_memcpy(void* to, const void* from, size_t n);
#include <stdio.h>
void ctr_log_start(FILE* f);                            /* host_log's lines written to f by a thread (ctr_log.c) */
void ctr_log_flush(void);                               /* all written, and the rest as they come */
void ctr_leaks_report(const char* when);                /* CVS2_LEAKS=1: the blocks a restart forgets */
void ctr_log_settle(void);                             /* the writer below the game, once it has started */

#endif

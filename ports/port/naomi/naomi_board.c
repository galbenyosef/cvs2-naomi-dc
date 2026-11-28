/*
 * naomi_board.c  The NAOMI board as the game sees it: main RAM at NAOMI_RAM_BASE (the game keeps fixed
 * addresses there), a program from the image (the game's or the test program's), the program as a coroutine
 * that yields in nlWaitVSync, interrupts, and the boot ROM's jump between the two programs
 */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#elif defined(__linux__)
#include <errno.h>
#include <sys/mman.h>
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000    /* an older kernel takes it as a hint, checked below */
#endif
#endif

#include "naomi_host.h"
#include "naomi_input.h"
#include "coro.h"
#include "prof.h"
#include "nl_port.h"
#include "snd.h"
#include "frame_log.h"

FRAME_LOG fl;               /* the frame's counters, for CVS2_FRAMELOG (frame_log.h) */

typedef int (*INTR_FUNC)(void);

static const HOST_PROGRAM* program;
static coro* host_coro;
static coro* game_coro;
static INTR_FUNC intr[8];
static int render_done;
static unsigned frames;
static uint64_t frames_us;          /* the timer at this frame's start: the frames' lengths so far */
static uint32_t this_frame_us = SND_FRAME_US;
static void (*stop_fn)(void);
static void (*frame_fn)(void);
static int arcade;              /* the cartridge's program, not the Dreamcast's */
#ifdef __3DS__
int ctr_log_line(const char* fmt, va_list ap);  /* port/ctr/ctr_log.c: queued for a thread to write */
#endif
#ifdef __PSP__
void psp_log_line(const char* fmt, va_list ap); /* port/psp/psp_log.c: written through to the file */
#endif
#ifdef CVS2_MISTER
int mister_log_line(const char* fmt, va_list ap);   /* port/mister/mister_log.c: queued for a thread to write */
#endif

void (*host_crumb)(const char* what);

void host_log(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
#ifdef __3DS__
    if (ctr_log_line(fmt, ap)) {
        va_end(ap);
        return;
    }
#endif
#ifdef __PSP__
    psp_log_line(fmt, ap);
    va_end(ap);
    return;
#endif
#ifdef CVS2_MISTER
    if (mister_log_line(fmt, ap)) {
        va_end(ap);
        return;
    }
#endif
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    fflush(stderr);
}

/* a float returned to a caller expecting an int stays on the x87 stack, which then fills */
static void x87_check(void) {
#if defined(__i386__)
    static int reported;
    unsigned short env[14];
    int i, n = 0;
    __asm__ volatile("fnstenv %0" : "=m"(env));
    __asm__ volatile("fldenv %0" : : "m"(env));
    for (i = 0; i < 8; i++) {
        n += (env[4] >> (i * 2) & 3) != 3;
    }
    if (n != 0) {
        if (reported++ < 10) {
            host_log("x87 stack holds %d at frame %u: a float returned to a caller that takes an int?", n, frames);
        }
        __asm__ volatile("fninit");
    }
#endif
}

static const char* stub_name[1024];
static unsigned stub_calls[1024];
static int nstubs;
#ifdef CVS2_MISTER
int host_stubs_quiet;
#endif

void host_stub(const char* name) {
    int i;
    for (i = 0; i < nstubs; i++) {
        if (stub_name[i] == name) {
            stub_calls[i]++;
            return;
        }
    }
    if (nstubs < 1024) {
        stub_name[nstubs] = name;
        stub_calls[nstubs++] = 1;
    }
#ifdef CVS2_MISTER
    if (host_stubs_quiet) {
        return;
    }
#endif
    host_log("stub: %s (frame %u)", name, frames);
}

void host_stub_report(void) {
    int i;
    for (i = 0; i < nstubs; i++) {
        host_log("calls: %8u %s", stub_calls[i], stub_name[i]);
    }
}

/* first thing in main(), before SDL or a GPU driver takes the addresses */
uint32_t host_ram_size = NAOMI_RAM_SIZE;

int naomi_map_ram(void) {
#ifdef _WIN32
    void* p = VirtualAlloc((void*)(uintptr_t)NAOMI_RAM_BASE, NAOMI_RAM_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (NAOMI_RAM_BASE != SH4_RAM_BASE) {
        /* with the RAM moved, an SH-4 address that was not moved faults */
        VirtualAlloc((void*)(uintptr_t)SH4_RAM_BASE, SH4_RAM_SIZE, MEM_RESERVE, PAGE_NOACCESS);
    }
    return p == (void*)(uintptr_t)NAOMI_RAM_BASE;
#elif defined(__3DS__)
    extern int ctr_ram_mapped;      /* mapped before libctru's heaps (port/ctr/main_3ds.c) */
    return ctr_ram_mapped;
#elif defined(__PSP__)
    extern int psp_ram_mapped;      /* taken before newlib's heap (port/psp/psp_mem.c) */
    return psp_ram_mapped;
#elif defined(__linux__)
    void* want = (void*)(uintptr_t)NAOMI_RAM_BASE;
    void* p = mmap(want, NAOMI_RAM_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p == MAP_FAILED) {
        host_log("main RAM: %s at %08X", strerror(errno), NAOMI_RAM_BASE);
        return 0;
    }
    if (p != want) {
        host_log("main RAM: the kernel gave %p, not %08X", p, NAOMI_RAM_BASE);
        munmap(p, NAOMI_RAM_SIZE);
        return 0;
    }
    return 1;
#else
    return 0;
#endif
}

/* as the boot ROM loads a program, from its table in the image's header; then the start-up's clearing of
   B and BSG (strt1.src), which the program's load covers in part */
static int load_program(const HOST_PROGRAM* prog) {
    static uint8_t hdr[0x500];
    int i;
    if (!naomi_rom_read(0, hdr, sizeof hdr) || memcmp(hdr, "NAOMI", 5) != 0) {
        host_log("not a NAOMI image");
        return 0;
    }
    for (i = 0; i < 8; i++) {
        uint32_t src, dst, size;
        memcpy(&src, hdr + prog->table + i * 12, 4);
        memcpy(&dst, hdr + prog->table + 4 + i * 12, 4);
        memcpy(&size, hdr + prog->table + 8 + i * 12, 4);
        if (src == 0xFFFFFFFF) {
            break;
        }
        if (dst < SH4_RAM_BASE || dst + size > SH4_RAM_BASE + NAOMI_RAM_SIZE || !naomi_rom_read(src, HOST_RAM(dst), size)) {
            return 0;
        }
    }
    memset(HOST_RAM(prog->bss), 0, prog->bss_end - prog->bss);
    return 1;
}

/* the data stays where it loaded; its words that point at the C's routines or data are moved */
static void init_data(void) {
    const HOST_RELOC* r;
    for (r = program->reloc; r->at != NULL; r++) {
        uint32_t v = (uint32_t)(uintptr_t)r->to;
        memcpy(r->at, &v, 4);
    }
}

static void game_entry(void* arg) {
    (void)arg;
    HOST_CRUMB("the game's main");
    program->main();
    host_log("the game's main() returned");
    for (;;) {
        coro_switch(host_coro);
    }
}

/* the game's deepest use is about 29 KB */
#if defined(__3DS__) || defined(__PSP__)
#define GAME_STACK (256u << 10)
#else
#define GAME_STACK (1u << 20)
#endif

void board_start(const HOST_PROGRAM* prog) {
    program = prog;
    HOST_CRUMB("init_data");
    init_data();
    host_coro = coro_self();
    HOST_CRUMB("coro_create");
    game_coro = coro_create(game_entry, NULL, GAME_STACK);
    HOST_CRUMB("board started");
}

void board_at_stop(void (*fn)(void)) {
    stop_fn = fn;
}

void board_at_frame(void (*fn)(void)) {
    frame_fn = fn;
}

/* nlaJumpTestMode: the boot ROM takes the board from the game to the test program and back. The program is
   dropped at the front end's next frame, and never runs again */
static const HOST_PROGRAM* jump;

void naomi_jump_to(const HOST_PROGRAM* prog) {
    jump = prog;
    for (;;) {
        coro_switch(host_coro);
    }
}

const HOST_PROGRAM* naomi_jump(void) {
    return jump;
}

const HOST_PROGRAM* naomi_program(void) {
    return program;
}

const HOST_PROGRAM* naomi_game(void) {
    return host_arcade.game;
}

/* between frames: the program, waiting in nlWaitVSync or in naomi_jump_to, is dropped there */
void board_stop(void) {
    if (stop_fn != NULL) {
        stop_fn();
    }
    frame_fn = NULL;
    if (game_coro != NULL) {
        coro_delete(game_coro);
        game_coro = NULL;
    }
    jump = NULL;
    intr[0] = intr[1] = NULL;
    naomi_rom_close();
    nl_tex_free_all();
    nl_obj_free_all();
    nl_surface_free_all();
    snd_free();
    memset((void*)(uintptr_t)NAOMI_RAM_BASE, 0, host_ram_size);
    arcade = 0;
}

int naomi_init(const HOST_PROGRAM* prog, const char* rom_path) {
    if (host_ram_size < SH4_RAM_SIZE) {
        host_log("the arcade program needs 32 MB of RAM: this build maps %u KB", (unsigned)host_ram_size >> 10);
        return 0;
    }
    if (!naomi_rom_open(rom_path)) {
        return 0;
    }
    /* a game: the one for the image's disc */
    if (!prog->test) {
        if (prog != host_arcade.us) {
            host_arcade.arc = prog;
        }
        prog = naomi_rom_version() == NAOMI_0008 ? host_arcade.us : host_arcade.arc;
        if (prog == NULL) {
            host_log("the image is GDL-0008, the US disc: this build plays GDL-0007A's alone");
            naomi_rom_close();
            return 0;
        }
        host_arcade.game = prog;
        host_keep_program(prog);
    }
    if (!load_program(prog)) {
        return 0;
    }
    arcade = 1;
    board_start(prog);
    return 1;
}

void naomi_run_frame(void) {
    PROF_START(t0);
    frames++;
    this_frame_us = snd_base_us();
    frames_us += this_frame_us;
    render_done = 0;
    nla_frame_input();
    if (frame_fn != NULL) {
        frame_fn();
    }
    PROF_STOP(PZ_GAME_SETUP, t0);
    if (intr[1] != NULL) {
        PROF_START(t1);
        intr[1]();                  /* vertical blank in */
        PROF_STOP(PZ_GAME_IRQ, t1);
    }
    if (frames == 1) {
        HOST_CRUMB("the first switch to the game");
    }
    coro_switch(game_coro);
}

__attribute__((section(".text.nlhot"))) unsigned host_frame(void) {
    return frames;
}

/* the render started at the last nlWaitVSync ends at the game's first poll */
void host_poll(void) {
    if (!render_done) {
        render_done = 1;
        if (intr[0] != NULL) {
            PROF_START(t0);
            intr[0]();
            PROF_STOP(PZ_GAME_IRQ, t0);
        }
    }
}

void nlWaitVSync(void) {
    static int trace_at = -2;
    if (trace_at == -2) {
        const char* e = getenv("CVS2_TRACE_DRAW");
        trace_at = e != NULL ? atoi(e) : -1;
    }
    nl_trace = (int)frames + 1 == trace_at;
    x87_check();
    nl_tex_frame();
    host_present();
    coro_switch(host_coro);
}

void nlInitInterrupt(void) {
}

void nlSetIntrFunction(int no, INTR_FUNC f) {
    if (no >= 0 && no < 8) {
        intr[no] = f;
    }
}

/* Shinobi's timer, in microseconds: it follows the frames, each as long as its sound (snd_set_rate: 16683 at the
   default rate), and moves on a little each read, so a run is the same every time. On the board it is real time, as
   the sound is, so the opening's scenes and voices, timed by it, keep to the music at any refresh */
static unsigned frame_polls, polls_frame;

static uint64_t timer_us(void) {
    host_poll();
    if (polls_frame != frames) {
        polls_frame = frames;
        frame_polls = 0;
    }
    if (frame_polls + 683 < this_frame_us) {
        frame_polls++;
    }
    return frames_us + frame_polls;
}

uint64_t host_time_us(void) {
    return frames_us;
}

uint32_t syTmrGetCount(void) {
    return (uint32_t)timer_us();
}

uint32_t syTmrDiffCount(uint32_t start, uint32_t end) {
    return end - start;
}

uint32_t syTmrCountToMicro(uint32_t count) {
    return count;
}

/* the general timer the game counts its play time by: the same time, in the board's peripheral clock (50 MHz) over
   4, 16, 64, 256 or 1024 (clock 0 to 4; the game sets 4, so a second is 48828 counts) */
static int gen_clock = 4;

uint32_t syTmrGenGetCount(void) {
    return (uint32_t)(timer_us() * 50u / (4u << 2 * gen_clock));
}

void syTmrGenSetClock(int32_t clock) {
    gen_clock = clock >= 0 && clock <= 4 ? (int)clock : 4;
}

void syTmrGenStart(void) {
}

/* SHC's interrupt mask built-ins */
static int imask;

int host_get_imask(void) {
    return imask;
}

void host_set_imask(int mask) {
    imask = mask;
}

void cache_inv(void* p, int size) {
    (void)p;
    (void)size;
}

void cache_purge(void* p, int size) {
    (void)p;
    (void)size;
}

void syCacheOCWB(void* p, int size) {
    (void)p;
    (void)size;
}

void syHwInit_NAOMI(void) {
}

void syHwInit2(void) {
}

static int trace_rom(void) {
    static int on = -1;
    if (on < 0) {
        on = getenv("CVS2_TRACE_ROM") != NULL;
    }
    return on;
}

/* the DIMM board serves the image as a cartridge's ROM */
int nlaReadROMDMA(uint32_t offset, char* dst, uint32_t size, int wait) {
    (void)wait;
    if (trace_rom()) {
        host_log("rom %08X -> %08X %X", offset, (uint32_t)(uintptr_t)dst, size);
    }
    host_fills++;
#ifdef __3DS__
    if (ctr_rom_dma(offset, dst, size)) {
        return 0;
    }
#endif
    if (!naomi_rom_read(offset, dst, size)) {
        host_log("image read past the end: %08X + %X", offset, size);
        return -1;
    }
    return 0;
}

int nlaCheckWaitROMDMA(void) {
    return 1;
}

/* The frame's CPU time so far, in microseconds. The arcade game times a 4 KB read of the ROM and an 8 KB copy with it
   (system.c's load_speed_set) and divides the frame's spare time by those: a fixed 30 makes them both 30, and the load
   queue reads 2 MB of ROM or copies 4 MB a frame. The Dreamcast's program reads its disc apart from it, and is given 0. */
void nlSysMetricsCpuPowerStart(void) {
}

int32_t nlSysMetricsCpuPowerGet(void) {
    return arcade ? 30 : 0;
}

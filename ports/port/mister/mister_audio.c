/*
 * mister_audio.c  The sound to /dev/MrAudio, the MiSTer's ring in DDR3 that the core's ALSA mixer plays at 48 kHz:
 * each frame's 44.1 kHz samples resampled, stretched by up to 0.5% to keep about three frames queued by the
 * FPGA's own count (a read of the device says how many bytes it has left).
 *
 * Each frame's sound is made on a thread of its own (the second core) while the game makes the next frame
 * (CVS2_SNDTHREAD=0: on the game's thread): a sound call from the game first waits for it, and the calls the game
 * makes at a frame's start are kept and run after it, in their order, as on the PSP.
 *
 * Where a frame is so late that the ring would run dry (a load), a guard thread plays its last sample down to silence
 * first, and the frame after is brought back up from it, so that neither end clicks; CVS2_SNDDRY=n logs where, n
 * times at most (40).
 */

#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include "mister_front.h"
#include "naomi_host.h"
#include "snd.h"

#define OUT_RATE 48000
#define TARGET 3.0                  /* frames kept queued */
#define FRAME_BYTES (OUT_RATE * 4 * snd_base_us() / 1e6)    /* a frame's, at the game's rate */
#define FADE 128                    /* samples to silence where the ring runs dry, and back after */
#define GUARD_BYTES (OUT_RATE / 250 * 4)    /* 4 ms: less left than this with no frame come, the guard fades out */

static int dev = -1;
static int64_t pos;                 /* in 2^-32 of an input sample */
static int16_t in_last[2];
static double level = -1;
static int dry, dropped, played;
static FILE* wav;                   /* CVS2_WAV: the frames' sound before the stretch */
static uint32_t wav_samples;
uint32_t mister_audio_queued, mister_audio_dry, mister_audio_dropped;
uint32_t mister_audio_make_us, mister_audio_wait_us;

static int threaded;
static pthread_t maker;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static int go, busy, quit;
static struct {
    SND_WORK work;
    int a, b;
} pending[32];                      /* the game's calls while a frame is being made, run after it */
static int pending_n;

/* the device's writes, the frames' and the guard's */
static pthread_mutex_t out_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t out_changed = PTHREAD_COND_INITIALIZER;
static pthread_t guard;
static int guarded, guard_quit;
static int16_t out_last[2];         /* the last sample written */
static uint64_t put_at;             /* when the last frame was written */
static int faded;                   /* the guard brought out_last down to silence: the next frame fades in */
static unsigned dry_left = 40;

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)v, p[1] = (uint8_t)(v >> 8), p[2] = (uint8_t)(v >> 16), p[3] = (uint8_t)(v >> 24);
}

static void wav_header(void) {
    uint8_t h[44] = { 'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 2, 0,
                      0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 16, 0, 'd', 'a', 't', 'a' };
    put32(h + 4, 36 + wav_samples * 4);
    put32(h + 24, SND_RATE);
    put32(h + 28, SND_RATE * 4);
    put32(h + 40, wav_samples * 4);
    fseek(wav, 0, SEEK_SET);
    fwrite(h, 1, 44, wav);
    fseek(wav, 0, SEEK_END);
}

static unsigned read_at;    /* the core's read pointer */

/* the bytes the core has still to play, read from a new open as Pinedra's SDL does */
static int queued(void) {
    char text[128];
    unsigned rptr, wptr, len;
    ssize_t n;
    int fd = open("/dev/MrAudio", O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        return -1;
    }
    n = read(fd, text, sizeof text - 1);
    close(fd);
    if (n <= 0) {
        return -1;
    }
    text[n] = 0;
    if (sscanf(text, "rptr: %u, wptr: %u, len: %u", &rptr, &wptr, &len) != 3) {
        return -1;
    }
    read_at = rptr;
    return (int)len;
}

static void put(const int16_t* s, int n) {
    const char* p = (const char*)s;
    size_t left = (size_t)n * 4;
    while (left > 0) {
        ssize_t w = write(dev, p, left);
        if (w <= 0) {
            return;
        }
        p += w, left -= (size_t)w;
    }
}

/* the frame's samples at the output's rate, stretched; after the ring has run dry, brought up from silence */
static void queue(const int16_t* in, int n, double stretch, int fade_in) {
    static int16_t out[2 * 2048];
    int64_t step = (int64_t)(4294967296.0 * SND_RATE / (OUT_RATE * (1.0 + stretch)));
    int o = 0, k;
    while (o < 2048) {
        int i = (int)(pos >> 32), c;
        int32_t f = (int32_t)((uint32_t)pos >> 17);
        if (i >= n) {
            break;
        }
        for (c = 0; c < 2; c++) {
            int32_t a = i == 0 ? in_last[c] : in[(i - 1) * 2 + c], b = in[i * 2 + c];
            out[o * 2 + c] = (int16_t)(a + (((b - a) * f + 16384) >> 15));
        }
        o++;
        pos += step;
    }
    pos -= (int64_t)n << 32;
    in_last[0] = in[(n - 1) * 2];
    in_last[1] = in[(n - 1) * 2 + 1];
    for (k = 0; fade_in && k < FADE && k < o; k++) {
        out[k * 2] = (int16_t)(out[k * 2] * k / FADE);
        out[k * 2 + 1] = (int16_t)(out[k * 2 + 1] * k / FADE);
    }
    if (o > 0) {
        out_last[0] = out[(o - 1) * 2];
        out_last[1] = out[(o - 1) * 2 + 1];
    }
    put(out, o);
}

/* the guard's thread: while a frame is overdue, the ring watched every 2 ms; with less than GUARD_BYTES left, the last
   sample written is played down to silence after it */
static void* guard_thread(void* arg) {
    (void)arg;
    pthread_mutex_lock(&out_lock);
    while (!guard_quit) {
        uint64_t now = mister_us();
        struct timespec t;
        int q;
        if (!faded && put_at != 0 && now - put_at > snd_base_us() && (q = queued()) >= 0 && q < GUARD_BYTES) {
            int16_t tail[FADE * 2];
            int i;
            for (i = 0; i < FADE; i++) {
                tail[i * 2] = (int16_t)(out_last[0] * (FADE - 1 - i) / FADE);
                tail[i * 2 + 1] = (int16_t)(out_last[1] * (FADE - 1 - i) / FADE);
            }
            put(tail, FADE);
            faded = 1;
        }
        /* until the next frame is due, or 2 ms while it is late */
        now = faded || put_at == 0 ? now + 20000 : now - put_at < snd_base_us() ? put_at + snd_base_us() : now + 2000;
        t.tv_sec = (time_t)(now / 1000000u);     /* mister_us's clock, the condition's (mister_audio_open) */
        t.tv_nsec = (long)(now % 1000000u) * 1000;
        pthread_cond_timedwait(&out_changed, &out_lock, &t);
    }
    pthread_mutex_unlock(&out_lock);
    return NULL;
}

/* a frame's samples saved and played */
static void publish(const int16_t* s, int n) {
    static const int16_t quiet[2 * 2048];
    static unsigned last = ~0u;
    double frames, stretch;
    int q, stuck, fade = 0;
    if (n > 0 && wav != NULL) {
        fwrite(s, 4, (size_t)n, wav);
        wav_samples += (uint32_t)n;
    }
    if (dev < 0 || n <= 0) {
        return;
    }
    pthread_mutex_lock(&out_lock);
    if ((q = queued()) < 0) {
        pthread_mutex_unlock(&out_lock);
        return;
    }
    mister_audio_queued = (uint32_t)q;
    /* a queue the core doesn't read isn't dropped: a core just loaded starts at the next write it sees */
    stuck = read_at == last;
    last = read_at;
    frames = q / FRAME_BYTES;
    if (frames < 0.25 || faded) {
        /* ran dry: silence ahead to fill the ring again, then this frame, brought up from it */
        int fill = (int)((TARGET - 1) * OUT_RATE * snd_base_us() / 1e6);
        if (dry_left > 0 && put_at != 0) {
            dry_left--;
            host_log("audio: ran dry at frame %u, %u us after the last frame's sound%s", host_frame(),
                     (unsigned)(mister_us() - put_at), faded ? ", faded out" : "");
        }
        put(quiet, fill < 2048 ? fill : 2048);
        level = TARGET - 1;
        fade = 1;
        faded = 0;
        dry++;
        mister_audio_dry++;
    } else if (frames > 4 * TARGET && !stuck) {
        level = TARGET;
        dropped++;
        mister_audio_dropped++;
        pthread_mutex_unlock(&out_lock);
        return;
    }
    level = level < 0 ? frames : level + (frames - level) * 0.05;
    stretch = (TARGET - level) * 0.0025;
    stretch = stretch > 0.005 ? 0.005 : stretch < -0.005 ? -0.005 : stretch;
    queue(s, n, stretch, fade);
    put_at = mister_us();
    pthread_cond_broadcast(&out_changed);
    pthread_mutex_unlock(&out_lock);
    played++;
}

/* the thread's own CPU time, so a core shared with another process doesn't count */
static uint64_t cpu_us(void) {
    struct timespec t;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
    return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u;
}

static void make(void) {
    const int16_t* s;
    uint64_t t0 = mister_timed ? cpu_us() : 0;
    int n = snd_frame(&s);
    if (mister_timed) {
        mister_audio_make_us = (uint32_t)(cpu_us() - t0);
    }
    publish(s, n);
}

static void run_pending(void) {
    int i;
    pthread_mutex_lock(&lock);
    for (i = 0; i < pending_n; i++) {
        pthread_mutex_unlock(&lock);
        pending[i].work(pending[i].a, pending[i].b);
        pthread_mutex_lock(&lock);
    }
    pending_n = 0;
    pthread_mutex_unlock(&lock);
}

#ifndef SCHED_RESET_ON_FORK
#define SCHED_RESET_ON_FORK 0x40000000
#endif

static void* make_thread(void* arg) {
    /* CVS2_SNDCPU=N's CPU, CVS2_PIN's, else any: not the game thread's alone, which Pinedra's driver pins to one */
    const char* on = getenv("CVS2_SNDCPU");
    const char* nice = getenv("CVS2_SNDNICE");
    const char* fifo = getenv("CVS2_SNDFIFO");
    cpu_set_t set;
    long c, n = sysconf(_SC_NPROCESSORS_ONLN);
    (void)arg;
    pthread_setname_np(pthread_self(), "SDLAudio");    /* the name Pinedra's PND_AUDIO_CORE places */
    /* ahead of MiSTer's main program on CPU1, as Pinedra's driver thread is (nice -10, or CVS2_SNDNICE): behind it,
       a frame's sound can take a frame or more while the driver is busy, and the game waits for it */
    setpriority(PRIO_PROCESS, (id_t)syscall(SYS_gettid), nice != NULL ? atoi(nice) : -10);
    /* SCHED_FIFO 5 (CVS2_SNDFIFO=P, 0 for the nice alone): ahead of the driver's thread on CPU1 for the make's
       millisecond, so the game's sound calls wait for the make alone (their wait's p99 3.2 ms, now 1.2) */
    if (fifo == NULL || atoi(fifo) > 0) {
        struct sched_param sp;
        sp.sched_priority = fifo != NULL ? atoi(fifo) : 5;
        if (sched_setscheduler(0, SCHED_FIFO | SCHED_RESET_ON_FORK, &sp) == 0) {
            host_log("audio: its thread SCHED_FIFO %d", sp.sched_priority);
        } else {
            host_log("audio: its thread SCHED_FIFO %d: %s", sp.sched_priority, strerror(errno));
        }
    }
    CPU_ZERO(&set);
    if (on != NULL) {
        CPU_SET(atoi(on), &set);
        pthread_setaffinity_np(pthread_self(), sizeof set, &set);
    } else if (!mister_pin(1)) {
        for (c = 0; c < n && c < CPU_SETSIZE; c++) {
            CPU_SET(c, &set);
        }
        pthread_setaffinity_np(pthread_self(), sizeof set, &set);
    }
    for (;;) {
        pthread_mutex_lock(&lock);
        while (!go && !quit) {
            pthread_cond_wait(&changed, &lock);
        }
        go = 0;
        pthread_mutex_unlock(&lock);
        if (quit) {
            break;
        }
        make();
        run_pending();
        pthread_mutex_lock(&lock);
        busy = 0;
        pthread_cond_broadcast(&changed);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

/* the frame being made finished, and the calls kept meanwhile run (not from the maker's own calls) */
static void settle(void) {
    uint64_t t0;
    if (!threaded || pthread_equal(pthread_self(), maker)) {
        return;
    }
    pthread_mutex_lock(&lock);
    if (busy) {
        t0 = mister_us();
        while (busy) {
            pthread_cond_wait(&changed, &lock);
        }
        mister_audio_wait_us += (uint32_t)(mister_us() - t0);
    }
    pthread_mutex_unlock(&lock);
}

static int defer(SND_WORK work, int a, int b) {
    int taken = 0;
    pthread_mutex_lock(&lock);
    if (busy && pending_n < 32 && !pthread_equal(pthread_self(), maker)) {
        pending[pending_n].work = work;
        pending[pending_n].a = a;
        pending[pending_n].b = b;
        pending_n++;
        taken = 1;
    }
    pthread_mutex_unlock(&lock);
    return taken;
}

void mister_audio_open(void) {
    const char* w = getenv("CVS2_WAV");
    const char* t = getenv("CVS2_SNDTHREAD");
    if (w != NULL && (wav = fopen(w, "wb")) != NULL) {
        wav_header();
    }
    /* CVS2_MRAUDIO=0: the sound made but not played */
    if (snd_enabled() && (getenv("CVS2_MRAUDIO") == NULL || atoi(getenv("CVS2_MRAUDIO")) != 0)) {
        dev = open("/dev/MrAudio", O_WRONLY | O_CLOEXEC);
        if (dev < 0) {
            host_log("audio: /dev/MrAudio can't be opened");
        } else {
            static const int16_t quiet[2 * 512];
            pthread_condattr_t a;
            put(quiet, 512);    /* a period of silence first: what a core just loaded starts from */
            if (getenv("CVS2_SNDDRY") != NULL) {
                dry_left = (unsigned)atoi(getenv("CVS2_SNDDRY"));
            }
            pthread_condattr_init(&a);
            pthread_condattr_setclock(&a, CLOCK_MONOTONIC);
            pthread_cond_init(&out_changed, &a);
            pthread_condattr_destroy(&a);
            guarded = pthread_create(&guard, NULL, guard_thread, NULL) == 0;
        }
    }
    /* with the driver ordering the translucent list, CPU 1 is its thread's and the game's has room for the sound */
    if (snd_enabled() && (t != NULL ? atoi(t) != 0 : !mister_gl_ordered()) &&
        pthread_create(&maker, NULL, make_thread, NULL) == 0) {
        threaded = 1;
    }
    host_log("audio: %s, made %s", dev >= 0 ? "to /dev/MrAudio" : "not played",
             threaded ? "on a thread of its own" : "on the game's thread");
}

static int by_size(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return x < y ? -1 : x > y;
}

/* the game's frames a second: paced by the vblank, the refresh the driver's vsync follows (HDMI's, unless MiSTer.ini's
   vsync_adjust makes it the analog output's, cvs2.cfg's rate), measured as the middle half of 64 frames' lengths;
   else the rate. A test run's is the board's, as the PC's (the frames' lengths time the opening, naomi_board.c) */
static double frame_rate(uint64_t gap) {
    static uint32_t gaps[64], shown_us;
    static int n;
    if (mister_test_run() && getenv("CVS2_FPS") == NULL) {
        return 0;
    }
    if (!mister_gl_vsynced() || wav != NULL) {
        return mister_rate();
    }
    if (gap > 0 && gap < 100000) {
        gaps[n++] = (uint32_t)gap;
    }
    if (n == 64) {
        uint32_t sum = 0, mid;
        int i;
        qsort(gaps, 64, sizeof *gaps, by_size);
        for (i = 16; i < 48; i++) {
            sum += gaps[i];
        }
        mid = sum / 32;
        shown_us = mid > 1000000 / 70 && mid < 1000000 / 50 ? mid : shown_us;
        n = 0;
    }
    return shown_us != 0 ? 1e6 / shown_us : mister_rate();
}

/* a frame's sound as long as the frame took, up to two, while the game runs under its rate: the music keeps its time
   and the queue doesn't run dry (as on the 3DS and the PSP) */
static void frame_length(void) {
    static uint64_t last;
    static int64_t owed;
    static uint32_t more;
    uint64_t now = mister_us();
    int64_t base, room;
    snd_set_rate(frame_rate(last != 0 ? now - last : 0));   /* each frame: a restart puts the sound's statics back */
    base = snd_base_us();
    room = base;
    if (wav != NULL) {
        return;     /* a saved run's sound is the same every run (as on the PSP) */
    }
    if (last != 0) {
        /* no more than the sound's thread makes in 70% of the frame's time: more would hold the game up */
        double cost = (double)mister_audio_make_us / (base + more);
        if (cost > 0) {
            room = (int64_t)(0.7 * (double)(now - last) / cost) - base;
        }
        owed += (int64_t)(now - last) - (base + more);
        owed = owed < -(int64_t)base ? -(int64_t)base : owed > 4 * base ? 4 * base : owed;
        if (level > TARGET + 1.5 && owed > 0) {
            owed = 0;
        }
    }
    last = now;
    room = room < 0 ? 0 : room < base ? room : base;
    more = owed <= 0 ? 0 : owed < room ? (uint32_t)owed : (uint32_t)room;
    snd_set_frame_us(base + more);
}

void mister_audio_frame(void) {
    settle();
    frame_length();
    snd_prepare();
    snd_set_sync(settle);
    snd_set_defer(defer);
    if (!threaded) {
        make();
        return;
    }
    pthread_mutex_lock(&lock);
    busy = go = 1;
    pthread_cond_broadcast(&changed);
    pthread_mutex_unlock(&lock);
}

void mister_audio_idle(void) {
    settle();
}

void mister_audio_close(void) {
    settle();
    snd_set_sync(NULL);
    snd_set_defer(NULL);
    if (threaded) {
        pthread_mutex_lock(&lock);
        quit = 1;
        pthread_cond_broadcast(&changed);
        pthread_mutex_unlock(&lock);
        pthread_join(maker, NULL);
        threaded = 0;
    }
    if (wav != NULL) {
        wav_header();
        fclose(wav);
        wav = NULL;
    }
    if (guarded) {
        pthread_mutex_lock(&out_lock);
        guard_quit = 1;
        pthread_cond_broadcast(&out_changed);
        pthread_mutex_unlock(&out_lock);
        pthread_join(guard, NULL);
        guarded = 0;
    }
    if (dev >= 0) {
        host_log("audio: %d frames played, %d ran dry, %d dropped", played, dry, dropped);
        close(dev);
        dev = -1;
    }
}

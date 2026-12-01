/*
 * osc.c  The fight's state sent over UDP as OSC (OSC.md), for scoreboards, lights and visuals.
 * Built with -DCVS2_OSC=ON, off until cvs2.cfg's osc (or CVS2_OSC) names where to send it.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"
#include "osc.h"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET osc_sock_t;
#define OSC_BAD INVALID_SOCKET
#define osc_closesock(s) closesocket(s)
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <pthread.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int osc_sock_t;
#define OSC_BAD (-1)
#define osc_closesock(s) close(s)
#endif

/* the characters' names by pl_type (include/fighter.h) */
static const char* const pl_name[48] = {
    "Ryu", "Ken", "Chun-Li", "Guile", "Zangief", "Dhalsim", "E. Honda",
    "Blanka", "Vega", "Sagat", "M. Bison", "Sakura", "Cammy", "Akuma",
    "Morrigan", "Evil Ryu", "Kyo", "Iori", "Terry", "Ryo", "Mai", "Kim",
    "Geese", "Yamazaki", "Raiden", "Rugal", "Vice", "Benimaru", "Yuri",
    "King", "Nakoruru", "Orochi Iori", "Balrog", "Dan", "Joe", "Eagle",
    "Maki", "Kyosuke", "Athena", "Chang", "Todoh", "Rock", "Hibiki",
    "Haohmaru", "Yun", "Shin Gouki", "God Rugal", "Rolento"
};

static osc_sock_t sock = OSC_BAD;
#ifdef _WIN32
static int wsa_up;
#endif
static struct sockaddr_in dst;

/* the last state sent, and the frames since */
static HOST_FIGHT last;
static const char* last_mode;
static int last_active = -1, quiet;
static uint32_t frame;

/* one bundle a frame: 8-byte "#bundle", the time tag, then each message after its size */
static char buf[1472];    /* one Ethernet frame's */
static int pos, msg_at;

#ifndef _WIN32
/* sent by a thread of its own: a send takes up to a millisecond of the MiSTer's ARM */
static pthread_t sender;
static pthread_mutex_t box_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t box_full = PTHREAD_COND_INITIALIZER;
static char box[sizeof buf];
static int box_len, sender_on, stopping;

static void* send_thread(void* arg) {
    char out[sizeof buf];
    int n;
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&box_lock);
        while (box_len == 0 && !stopping) {
            pthread_cond_wait(&box_full, &box_lock);
        }
        if (stopping) {
            pthread_mutex_unlock(&box_lock);
            return NULL;
        }
        n = box_len;
        memcpy(out, box, n);
        box_len = 0;
        pthread_mutex_unlock(&box_lock);
        sendto(sock, out, n, 0, (struct sockaddr*)&dst, sizeof dst);
    }
}
#endif

static void send_bundle(void) {
    if (pos > (int)sizeof buf) {
        return;     /* too big for one frame: never, with the messages there are */
    }
#ifndef _WIN32
    if (sender_on) {
        /* a bundle not yet sent is replaced by the newer one */
        pthread_mutex_lock(&box_lock);
        memcpy(box, buf, pos);
        box_len = pos;
        pthread_cond_signal(&box_full);
        pthread_mutex_unlock(&box_lock);
        return;
    }
#endif
    sendto(sock, buf, pos, 0, (struct sockaddr*)&dst, sizeof dst);
}

static void o_pad(void) {
    while (pos & 3) {
        buf[pos++] = 0;
    }
}
static void o_raw(const void* p, int n) {
    if (pos + n <= (int)sizeof buf) {
        memcpy(buf + pos, p, n);
    }
    pos += n;
}
static void o_str(const char* s) {
    o_raw(s, (int)strlen(s) + 1);
    o_pad();
}
static void o_u32(uint32_t v) {
    v = htonl(v);
    o_raw(&v, 4);
}
static void o_f32(float v) {
    uint32_t u;
    memcpy(&u, &v, 4);
    o_u32(u);
}

static void msg_begin(const char* path, const char* tag) {
    char tags[3] = { ',', tag[0], 0 };
    msg_at = pos;
    pos += 4;
    o_str(path);
    o_str(tags);
}
static void msg_end(void) {
    uint32_t n = htonl((uint32_t)(pos - msg_at - 4));
    memcpy(buf + msg_at, &n, 4);
}
static void send_i(const char* path, int32_t v) {
    msg_begin(path, "i");
    o_u32((uint32_t)v);
    msg_end();
}
static void send_f(const char* path, float v) {
    msg_begin(path, "f");
    o_f32(v);
    msg_end();
}
static void send_s(const char* path, const char* s) {
    msg_begin(path, "s");
    o_str(s);
    msg_end();
}

static float part(int v, int max) {
    float f = max > 0 ? (float)v / (float)max : 0.f;
    return f < 0.f ? 0.f : f > 1.f ? 1.f : f;
}

/* each groove's power gauge as the game draws it (src/gauge.c): C, A, P, S, N, K */
static const int16_t gauge_max[6] = { 168, 144, 192, 100, 216, 72 };
static const int16_t gauge_level[6] = { 56, 0, 0, 0, 72, 0 };   /* a level's or a stock's; 0, one bar */

/* a draining timer's frames at its start, so its part left can be sent as the gauge draws it */
static int16_t max_start[2], combo_start[2];

static float left(int16_t* start, int now) {
    if (now <= 0) {
        *start = 0;
        return 0.f;
    }
    if (now > *start) {
        *start = (int16_t)now;
    }
    return (float)now / (float)*start;
}

static void add_player(int side, const HOST_FIGHTER* w) {
    char path[24];
    int g = w->groove_type >= 0 && w->groove_type < 6 ? w->groove_type : 0;
    int level = gauge_level[g] ? w->gauge / gauge_level[g] : w->gauge >= gauge_max[g];
#define P(name) (snprintf(path, sizeof path, "/cvs2/p%d/%s", side + 1, name), path)
    send_f(P("health"), part(w->vitality, w->vital_max));
    send_i(P("vital"), w->vitality);
    send_i(P("char"), w->pl_type);
    send_s(P("name"), w->pl_type >= 0 && w->pl_type < 48 ? pl_name[w->pl_type] : "?");
    send_i(P("groove"), w->groove_no);
    send_i(P("super"), w->gauge);
    send_i(P("super/max"), gauge_max[g]);
    send_i(P("super/level"), level);
    send_f(P("stun"), part(w->stun_point, w->stun_max));
    send_i(P("guard"), w->guard_point);
    send_i(P("rounds"), w->round_win_cnt);
    send_i(P("ko"), w->ko_flag);
    send_i(P("cpu"), w->cpu_flag);
    send_i(P("active"), w->be_flag);
    /* MAX (S, N; K's rage, always 1080 frames) and the Original Combo, drawn draining in the gauge */
    send_i(P("max"), w->max_timer);
    send_f(P("max/part"), w->groove_type == 5 ? part(w->max_timer, 1080) : left(&max_start[side], w->max_timer));
    send_i(P("combo"), w->orig_combo_timer);
    send_f(P("combo/part"), left(&combo_start[side], w->orig_combo_timer));
#undef P
}

/* which program runs: the test program, the Dreamcast's (the one with teams), the US disc's or the arcade's */
static const char* mode_of(const HOST_PROGRAM* p) {
    if (p == NULL) {
        return "none";
    }
    if (p->test) {
        return "test";
    }
    if (p->team != NULL) {
        return "dc";
    }
    if (host_arcade.us != NULL && p == host_arcade.us) {
        return "us";
    }
    return "arcade";
}

/* where to send: CVS2_OSC, else cvs2.cfg's osc, as HOST or HOST:PORT (9000); CVS2_OSC_HOST and CVS2_OSC_PORT too */
static int where(char* host, int size, int* port) {
    const char* v = getenv("CVS2_OSC");
    const char* colon;
    if (v == NULL) {
        v = config_get("osc");
    }
    if (getenv("CVS2_OSC_HOST") != NULL || getenv("CVS2_OSC_PORT") != NULL) {
        v = getenv("CVS2_OSC_HOST") != NULL ? getenv("CVS2_OSC_HOST") : "127.0.0.1";
    }
    if (v == NULL || *v == 0 || strcmp(v, "off") == 0 || strcmp(v, "0") == 0) {
        return 0;
    }
    colon = strrchr(v, ':');
    *port = colon != NULL ? atoi(colon + 1) : 9000;
    if (getenv("CVS2_OSC_PORT") != NULL) {
        *port = atoi(getenv("CVS2_OSC_PORT"));
    }
    snprintf(host, size, "%.*s", colon != NULL ? (int)(colon - v) : (int)strlen(v), v);
    return *port > 0 && *port < 65536;
}

void osc_init(void) {
    char host[256];
    int port;
    struct addrinfo hints, *ai = NULL;
    if (!where(host, sizeof host, &port)) {
        return;
    }
#ifdef _WIN32
    {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
            host_log("osc: no sockets");
            return;
        }
        wsa_up = 1;
    }
#endif
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    if (getaddrinfo(host, NULL, &hints, &ai) != 0 || ai == NULL) {
        host_log("osc: %s not found", host);
        osc_close();
        return;
    }
    memcpy(&dst, ai->ai_addr, sizeof dst);
    dst.sin_port = htons((unsigned short)port);
    freeaddrinfo(ai);
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == OSC_BAD) {
        host_log("osc: no socket");
        osc_close();
        return;
    }
    /* never wait to send: a frame's state is dropped rather than the frame held */
#ifdef _WIN32
    {
        u_long on = 1;
        ioctlsocket(sock, FIONBIO, &on);
    }
#else
    fcntl(sock, F_SETFL, fcntl(sock, F_GETFL) | O_NONBLOCK);
#endif
#ifndef _WIN32
    /* the game thread's scheduling and CPU taken on: on the MiSTer, SCHED_FIFO at its level, so it sends while the
       game waits for its next frame */
    sender_on = pthread_create(&sender, NULL, send_thread, NULL) == 0;
#endif
    host_log("osc: sending to %s:%d", host, port);
}

int osc_on(void) {
    return sock != OSC_BAD;
}

void osc_update(void) {
    const HOST_PROGRAM* p;
    const char* mode;
    HOST_FIGHT f;
    int active;
    if (sock == OSC_BAD) {
        return;
    }
    frame++;
    p = naomi_program();
    mode = mode_of(p);
    active = p != NULL && p->fight != NULL;
    memset(&f, 0, sizeof f);    /* its padding too, for the memcmp */
    if (active) {
        p->fight(&f);
    }
    /* only when something changed, and once a second so a receiver started late catches up */
    if (mode == last_mode && active == last_active && memcmp(&f, &last, sizeof f) == 0 && ++quiet < 60) {
        return;
    }
    last = f;
    last_mode = mode;
    last_active = active;
    quiet = 0;

    pos = 0;
    o_str("#bundle");
    o_u32(0);
    o_u32(1);   /* the time tag "immediately" */
    send_i("/cvs2/frame", (int32_t)frame);
    send_s("/cvs2/mode", mode);
    send_i("/cvs2/active", active);
    if (active) {
        add_player(0, &f.pl[0]);
        add_player(1, &f.pl[1]);
        send_i("/cvs2/time", f.round_time);
        send_i("/cvs2/round/no", f.round_no);
        send_i("/cvs2/round/over", f.round_over);
        send_i("/cvs2/round/timeover", f.time_over);
        send_i("/cvs2/round/winner", f.winner);
        send_i("/cvs2/round/result", f.round_result);
        send_i("/cvs2/match/type", f.battle_type);
    }
    send_bundle();
}

void osc_close(void) {
#ifndef _WIN32
    if (sender_on) {
        pthread_mutex_lock(&box_lock);
        stopping = 1;
        pthread_cond_signal(&box_full);
        pthread_mutex_unlock(&box_lock);
        pthread_join(sender, NULL);
        sender_on = 0;
    }
#endif
    if (sock != OSC_BAD) {
        osc_closesock(sock);
        sock = OSC_BAD;
    }
#ifdef _WIN32
    if (wsa_up) {
        WSACleanup();
        wsa_up = 0;
    }
#endif
}

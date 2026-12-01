/*
 * osc.c  Live fight state over UDP OSC (SDL front end, -DCVS2_OSC=ON).
 *
 * A host-side reader: it does not change the game. Once a frame it reads the
 * two fighters (PLAYER_WORK pl_work[2]) and the round clock and result
 * (SYSTEM_WORK sys_work) and sends them as OSC. src/ is never touched, so each
 * program still builds byte for byte.
 *
 * How the state is reached:
 *   This is a static recompilation: the game's C globals are host-native
 *   objects in cvs2's own BSS, NOT in the mapped game RAM at the SH-4 address
 *   the symbol maps list. (A fixed HOST_RAM(0x0C...) read lands in an unused
 *   hole and is always zero -- that was the first version's bug.) Each program
 *   has its own sys_work/pl_work, so program.c hands their host addresses to the
 *   port in HOST_PROGRAM.sys_work / .pl_work, and we read fields straight from
 *   those pointers. The field offsets (include/pl_work.h, include/system.h) are
 *   the same host-side; we use them by byte offset rather than including the
 *   game's headers, to stay out of its include chain (host toolchain, -std=gnu17).
 *
 * Which program is running is asked at run time (naomi_program()), so a switch
 * between the game, the US disc's game and the Dreamcast version (F9) is
 * followed. The test program has sys_work but no pl_work (and no fight), so
 * nothing is sent then.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"
#include "osc.h"

#ifdef _WIN32
#  include <winsock2.h>
#  include <ws2tcpip.h>
   typedef SOCKET osc_sock_t;
#  define OSC_BAD    INVALID_SOCKET
#  define osc_closesock(s) closesocket(s)
#else
#  include <sys/socket.h>
#  include <netinet/in.h>
#  include <arpa/inet.h>
#  include <unistd.h>
   typedef int osc_sock_t;
#  define OSC_BAD    (-1)
#  define osc_closesock(s) close(s)
#endif

/* ---- PLAYER_WORK offsets (include/pl_work.h; struct size 0x5CC) ---- */
#define PW_STRIDE       0x5CCu
#define PW_PL_TYPE      0x001   /* s8  character id 0..47 */
#define PW_BE_FLAG      0x000   /* s8  1 while in the fight */
#define PW_VITALITY     0x148   /* s16 current vitality (negative once beaten) */
#define PW_VITAL_MAX    0x14C   /* s16 full vitality */
#define PW_GROOVE_NO    0x1DB   /* u8  0 C .. 5 K */
#define PW_STUN_POINT   0x1A2   /* u8  */
#define PW_STUN_MAX     0x1A3   /* u8  */
#define PW_GUARD_POINT  0x1AD   /* s8  */
#define PW_GAUGE        0x1E6   /* s16 super meter */
#define PW_KO_FLAG      0x1FB   /* u8  1 beaten, 2 KO, 3 slowdown, 4 voice */
#define PW_WIN_FLAG     0x184   /* s8  1 winner, 2 loser, -1 draw */
#define PW_ROUND_WINS   0x540   /* s8  rounds won */
#define PW_CPU_FLAG     0x54D   /* s8  the computer plays this side */

/* ---- SYSTEM_WORK offsets (include/system.h; the object Sys points at) ---- */
#define SW_ROUND_TIME   0x10C   /* s16 clock seconds left */
#define SW_ROUND_NO     0x101   /* s8  round index from 0 */
#define SW_ROUND_OVER   0x107   /* s8  round over */
#define SW_TIME_OVER    0x13B   /* s8  the clock ran out */
#define SW_WINNER       0x111   /* s8  round winner 0/1, -1 none */
#define SW_ROUND_RESULT 0x143   /* s8  0 KO, 1 both beaten, 2 draw, 3 on time */
#define SW_BATTLE_TYPE  0x04E   /* s8  0 ratio, 1 single, 2 3-on-3 */

/* character id -> display name (include/fighter.h; PL_MAX = 48) */
static const char* const pl_name[48] = {
    "Ryu", "Ken", "Chun-Li", "Guile", "Zangief", "Dhalsim", "E. Honda",
    "Blanka", "Vega", "Sagat", "M. Bison", "Sakura", "Cammy", "Akuma",
    "Morrigan", "Evil Ryu", "Kyo", "Iori", "Terry", "Ryo", "Mai", "Kim",
    "Geese", "Yamazaki", "Raiden", "Rugal", "Vice", "Benimaru", "Yuri",
    "King", "Nakoruru", "Orochi Iori", "Balrog", "Dan", "Joe", "Eagle",
    "Maki", "Kyosuke", "Athena", "Chang", "Todoh", "Rock", "Hibiki",
    "Haohmaru", "Yun", "Shin Gouki", "God Rugal", "Rolento"
};

static osc_sock_t    sock = OSC_BAD;
static struct sockaddr_in dst;
static int           osc_on = 0;

/* host pointers to the running program's objects (NULL if none) */
static const uint8_t* sw_base;
static const uint8_t* pl_base;
static const char* mode_name;
static int target_valid;

/* ---- reads straight from the host-native game objects (little-endian build) ---- */
static int8_t   r8 (const uint8_t* b, uint32_t o) { return (int8_t)b[o]; }
static uint8_t  ru8(const uint8_t* b, uint32_t o) { return b[o]; }
static int16_t  r16(const uint8_t* b, uint32_t o) { int16_t v; memcpy(&v, b + o, 2); return v; }

/* ---- a tiny OSC writer: one message per datagram ---- */
static char osc_buf[512];
static int  osc_pos;

static void o_pad(void)              { while (osc_pos & 3) osc_buf[osc_pos++] = 0; }
static void o_raw(const void* p, int n) { memcpy(osc_buf + osc_pos, p, n); osc_pos += n; }
static void o_str(const char* s)     { o_raw(s, (int)strlen(s)); osc_buf[osc_pos++] = 0; o_pad(); }
static void o_i32(int32_t v)         { uint32_t b = htonl((uint32_t)v); o_raw(&b, 4); }
static void o_f32(float v)           { uint32_t u; memcpy(&u, &v, 4); u = htonl(u); o_raw(&u, 4); }

static void msg_begin(const char* path, const char* tags)
{
    char t[8];
    osc_pos = 0;
    o_str(path);
    t[0] = ',';
    strncpy(t + 1, tags, sizeof t - 2);
    t[sizeof t - 1] = 0;
    o_str(t);
}
static void msg_send(void)
{
    if (sock != OSC_BAD) {
        sendto(sock, osc_buf, osc_pos, 0, (struct sockaddr*)&dst, sizeof dst);
    }
}
static void send_i(const char* path, int32_t v)      { msg_begin(path, "i"); o_i32(v); msg_send(); }
static void send_f(const char* path, float v)        { msg_begin(path, "f"); o_f32(v); msg_send(); }
static void send_s(const char* path, const char* s)  { msg_begin(path, "s"); o_str(s); msg_send(); }

/* which program is running, and so where its fight state lives */
static void pick_target(void)
{
    const HOST_PROGRAM* p = naomi_program();
    /* the objects are host-native; the program carries their addresses */
    sw_base = p ? (const uint8_t*)p->sys_work : NULL;
    pl_base = p ? (const uint8_t*)p->pl_work  : NULL;
    target_valid = (p != NULL && !p->test && sw_base != NULL && pl_base != NULL);
    /* the mode label: ->test is the arcade test menu, ->team is set only on the
       Dreamcast program, host_arcade.us is the US disc, else the JP arcade. We
       read these fields rather than compare &arc_program/&test_program, which the
       Dreamcast-only executable (cvs2dc) does not link. */
    if (p == NULL)                                  mode_name = "none";
    else if (p->test)                               mode_name = "test";
    else if (p->team)                               mode_name = "dc";
    else if (host_arcade.us && p == host_arcade.us) mode_name = "us";
    else                                            mode_name = "arcade";
}

static void send_player(int side)
{
    const uint8_t* w = pl_base + (uint32_t)side * PW_STRIDE;
    const char* pre = side ? "/cvs2/p2" : "/cvs2/p1";
    char path[48];
    int16_t vit  = r16(w, PW_VITALITY);
    int16_t vmax = r16(w, PW_VITAL_MAX);
    uint8_t ch   = ru8(w, PW_PL_TYPE);
    uint8_t sp   = ru8(w, PW_STUN_POINT);
    uint8_t smax = ru8(w, PW_STUN_MAX);
    float   hp   = (vmax > 0) ? (float)vit / (float)vmax : 0.f;
    float   stun = (smax > 0) ? (float)sp  / (float)smax : 0.f;
    if (hp < 0.f) hp = 0.f; else if (hp > 1.f) hp = 1.f;
    if (stun < 0.f) stun = 0.f; else if (stun > 1.f) stun = 1.f;

#define P(sfx) (strcpy(path, pre), strcat(path, sfx), path)
    send_f(P("/health"), hp);
    send_i(P("/vital"),  vit);
    send_i(P("/char"),   ch);
    send_s(P("/name"),   ch < 48 ? pl_name[ch] : "?");
    send_i(P("/groove"), ru8(w, PW_GROOVE_NO));
    send_i(P("/super"),  r16(w, PW_GAUGE));
    send_f(P("/stun"),   stun);
    send_i(P("/guard"),  r8(w, PW_GUARD_POINT));
    send_i(P("/rounds"), r8(w, PW_ROUND_WINS));
    send_i(P("/ko"),     ru8(w, PW_KO_FLAG));
    send_i(P("/cpu"),    r8(w, PW_CPU_FLAG));
    send_i(P("/active"), r8(w, PW_BE_FLAG));
#undef P
}

/* ---- optional diagnostics (CVS2_OSC_DEBUG=1), never on in normal use ---- */
static int osc_dbg;

static void dbg_hexline(const char* tag, const uint8_t* b)
{
    int i;
    fprintf(stderr, "osc-dbg: %s %p:", tag, (const void*)b);
    if (b) for (i = 0; i < 32; i++) fprintf(stderr, " %02X", b[i]);
    fprintf(stderr, "\n");
}

static void osc_debug(void)
{
    static int tick = 0;
    if ((tick++ % 120) != 0) return;            /* ~ every 2 s at 60 fps */
    fprintf(stderr, "osc-dbg: mode=%s valid=%d sys_work=%p pl_work=%p\n",
            mode_name ? mode_name : "?", target_valid,
            (const void*)sw_base, (const void*)pl_base);
    if (sw_base) dbg_hexline("sys_work", sw_base);
    if (pl_base) dbg_hexline("pl_work ", pl_base);
}

void osc_init(void)
{
    const char* host = getenv("CVS2_OSC_HOST");
    const char* port = getenv("CVS2_OSC_PORT");
    int portno = port ? atoi(port) : 9000;

    osc_dbg = getenv("CVS2_OSC_DEBUG") != NULL;

    if (portno == 0) {           /* CVS2_OSC_PORT=0 turns it off at run time */
        return;
    }
#ifdef _WIN32
    {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
            fprintf(stderr, "osc: WSAStartup failed\n");
            return;
        }
    }
#endif
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == OSC_BAD) {
        fprintf(stderr, "osc: no socket\n");
        return;
    }
    memset(&dst, 0, sizeof dst);
    dst.sin_family = AF_INET;
    dst.sin_port   = htons((unsigned short)portno);
    dst.sin_addr.s_addr = inet_addr(host ? host : "127.0.0.1");
    if (dst.sin_addr.s_addr == INADDR_NONE) {
        dst.sin_addr.s_addr = inet_addr("127.0.0.1");
    }
    osc_on = 1;
    fprintf(stderr, "osc: sending to %s:%d\n", host ? host : "127.0.0.1", portno);
}

void osc_update(void)
{
    if (!osc_on) {
        return;
    }
    pick_target();
    send_s("/cvs2/mode", mode_name);
    if (!target_valid) {
        send_i("/cvs2/active", 0);
        return;
    }
    send_i("/cvs2/active", 1);
    send_player(0);
    send_player(1);
    send_i("/cvs2/time",         r16(sw_base, SW_ROUND_TIME));
    send_i("/cvs2/round/no",     r8 (sw_base, SW_ROUND_NO));
    send_i("/cvs2/round/over",   r8 (sw_base, SW_ROUND_OVER));
    send_i("/cvs2/round/timeover", r8(sw_base, SW_TIME_OVER));
    send_i("/cvs2/round/winner", r8 (sw_base, SW_WINNER));
    send_i("/cvs2/round/result", r8 (sw_base, SW_ROUND_RESULT));
    send_i("/cvs2/match/type",   r8 (sw_base, SW_BATTLE_TYPE));

    if (osc_dbg) osc_debug();
}

void osc_close(void)
{
    if (sock != OSC_BAD) {
        osc_closesock(sock);
        sock = OSC_BAD;
    }
#ifdef _WIN32
    WSACleanup();
#endif
    osc_on = 0;
}

/*
 * net_udp.c  GekkoNet's packets over one UDP socket, without blocking; addresses are "a.b.c.d:port" (IPv4)
 */

#define _CRT_RAND_S     /* rand_s: the system's random numbers */
#ifdef __linux__
#define _GNU_SOURCE     /* CPU_SET */
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mswsock.h>
#include <iphlpapi.h>
typedef int socklen_t;
#define CLOSE closesocket
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#ifdef __linux__
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <sys/eventfd.h>
#endif
typedef int SOCKET;
#define INVALID_SOCKET (-1)
#define CLOSE close
#endif

#include "net_udp.h"

#define PACKET_MOST 1400    /* larger ones are dropped: GekkoNet's are far smaller */

static SOCKET s = INVALID_SOCKET;
static GekkoNetResult* got[NET_UDP_READS_MOST];
static int full;            /* the last read stopped at its cap: more are waiting */

#ifdef __linux__
/* CVS2_NET_SOCK_THREAD=1: the socket's sends and reads on a thread of their own (on CVS2_NET_SOCK_CPU), so that their
   system calls (a send took about 0.17 ms on the MiSTer) are off the game's. A send queues a copy of the datagram,
   sealed already, and the thread sends the queue in order; it reads each datagram as it comes, into a queue a read
   takes from. A queue full drops, as the system's would. */
#define QUEUE_MOST NET_UDP_READS_MOST

typedef struct {
    struct sockaddr_in a;
    int n;
    char data[PACKET_MOST + 1];
} DGRAM;

typedef struct {
    DGRAM d[QUEUE_MOST];
    int head, n;
} QUEUE;

static QUEUE *inq, *outq;
static pthread_mutex_t qlock = PTHREAD_MUTEX_INITIALIZER;
static pthread_t sock_thread;
static int threaded, wake_fd = -1;
static unsigned long dropped;

static int put(QUEUE* q, const struct sockaddr_in* a, const char* data, int n) {
    DGRAM* d;
    if (q->n == QUEUE_MOST) {
        dropped++;
        return 0;
    }
    d = &q->d[(q->head + q->n++) % QUEUE_MOST];
    d->a = *a;
    d->n = n;
    memcpy(d->data, data, (size_t)n);
    return 1;
}

static int take(QUEUE* q, DGRAM* out) {
    DGRAM* d;
    if (q->n == 0) {
        return 0;
    }
    d = &q->d[q->head];
    out->a = d->a;
    out->n = d->n;
    memcpy(out->data, d->data, (size_t)d->n);
    q->head = (q->head + 1) % QUEUE_MOST;
    q->n--;
    return 1;
}

static void* sock_main(void* arg) {
    static DGRAM d;
    struct pollfd p[2];
    const char* e = getenv("CVS2_NET_SOCK_CPU");
    (void)arg;
    if (e != NULL && atoi(e) >= 0 && atoi(e) < CPU_SETSIZE) {
        cpu_set_t set;
        CPU_ZERO(&set);
        CPU_SET(atoi(e), &set);
        sched_setaffinity(0, sizeof set, &set);
    }
    p[0].fd = s, p[0].events = POLLIN;
    p[1].fd = wake_fd, p[1].events = POLLIN;
    for (;;) {
        uint64_t v;
        int got;
        for (;;) {
            pthread_mutex_lock(&qlock);
            got = take(outq, &d);
            pthread_mutex_unlock(&qlock);
            if (!got) {
                break;
            }
            sendto(s, d.data, (size_t)d.n, 0, (struct sockaddr*)&d.a, sizeof d.a);
        }
        for (;;) {
            socklen_t al = sizeof d.a;
            int n = (int)recvfrom(s, d.data, sizeof d.data, 0, (struct sockaddr*)&d.a, &al);
            if (n < 0) {
                break;
            }
            if (n == 0 || n > PACKET_MOST || d.a.sin_family != AF_INET) {
                continue;
            }
            pthread_mutex_lock(&qlock);
            put(inq, &d.a, d.data, n);
            pthread_mutex_unlock(&qlock);
        }
        if (poll(p, 2, -1) > 0 && (p[1].revents & POLLIN)) {
            if (read(wake_fd, &v, sizeof v) < 0) {
                v = 0;
            }
        }
    }
    return NULL;
}

static void thread_start(void) {
    const char* e = getenv("CVS2_NET_SOCK_THREAD");
    if (e == NULL || atoi(e) == 0) {
        return;
    }
    inq = calloc(1, sizeof *inq);
    outq = calloc(1, sizeof *outq);
    wake_fd = eventfd(0, EFD_NONBLOCK);
    if (inq == NULL || outq == NULL || wake_fd < 0 || pthread_create(&sock_thread, NULL, sock_main, NULL) != 0) {
        free(inq);
        free(outq);
        if (wake_fd >= 0) {
            close(wake_fd);
        }
        inq = outq = NULL, wake_fd = -1;
        return;
    }
    threaded = 1;
}
#endif

static int parse(const char* text, unsigned size, struct sockaddr_in* a) {
    char host[32], digits[8];
    const char* colon;
    unsigned port;
    size_t n;
    if (size == 0 || size >= sizeof host + 6) {
        return 0;
    }
    colon = memchr(text, ':', size);
    if (colon == NULL || colon == text || (size_t)(colon - text) >= sizeof host) {
        return 0;
    }
    memcpy(host, text, (size_t)(colon - text));
    host[colon - text] = 0;
    /* the address isn't ended with a zero: the port's digits are copied out */
    n = size - (size_t)(colon + 1 - text);
    if (n == 0 || n >= sizeof digits) {
        return 0;
    }
    memcpy(digits, colon + 1, n);
    digits[n] = 0;
    if (sscanf(digits, "%5u", &port) != 1 || port == 0 || port > 65535) {
        return 0;
    }
    memset(a, 0, sizeof *a);
    a->sin_family = AF_INET;
    a->sin_port = htons((unsigned short)port);
    return inet_pton(AF_INET, host, &a->sin_addr) == 1;
}

static void udp_send(GekkoNetAddress* to, const char* data, int n) {
    struct sockaddr_in a;
    if (s == INVALID_SOCKET || n <= 0 || n > PACKET_MOST || !parse(to->data, to->size, &a)) {
        return;
    }
#ifdef __linux__
    if (threaded) {
        uint64_t one = 1;
        pthread_mutex_lock(&qlock);
        put(outq, &a, data, n);
        pthread_mutex_unlock(&qlock);
        if (write(wake_fd, &one, sizeof one) < 0) {
            one = 0;
        }
        return;
    }
#endif
    sendto(s, data, n, 0, (struct sockaddr*)&a, sizeof a);
}

/* the next datagram: from the thread's queue, else the socket; its size, -1 when none is waiting (0: skip it) */
static int next_datagram(char* buf, int size, struct sockaddr_in* a) {
    socklen_t al = sizeof *a;
#ifdef __linux__
    if (threaded) {
        static DGRAM d;
        int got;
        pthread_mutex_lock(&qlock);
        got = take(inq, &d);
        pthread_mutex_unlock(&qlock);
        if (!got) {
            return -1;
        }
        *a = d.a;
        memcpy(buf, d.data, (size_t)d.n);
        return d.n;
    }
#endif
    return (int)recvfrom(s, buf, size, 0, (struct sockaddr*)a, &al);
}

static GekkoNetResult** udp_receive(int* length) {
    char buf[PACKET_MOST + 1];
    int k = 0;
    int reads = 0;
    full = 0;
    /* each datagram counts, those dropped too: a flood of them can't hold the game in here */
    while (s != INVALID_SOCKET && reads++ < NET_UDP_READS_MOST) {
        struct sockaddr_in a;
        char text[24], ip[16];
        GekkoNetResult* r;
        int n = next_datagram(buf, (int)sizeof buf, &a);
        if (n < 0) {
#ifdef _WIN32
            int e = WSAGetLastError();
            if (e == WSAEMSGSIZE || e == WSAECONNRESET) {
                continue;
            }
#endif
            break;
        }
        if (n == 0 || n > PACKET_MOST || a.sin_family != AF_INET ||
            inet_ntop(AF_INET, &a.sin_addr, ip, sizeof ip) == NULL) {
            continue;
        }
        snprintf(text, sizeof text, "%s:%u", ip, ntohs(a.sin_port));
        r = malloc(sizeof *r);
        if (r == NULL) {
            break;
        }
        r->addr.size = (unsigned)strlen(text);
        r->addr.data = malloc(r->addr.size + 1);
        r->data = malloc((size_t)n);
        if (r->addr.data == NULL || r->data == NULL) {
            free(r->addr.data);
            free(r->data);
            free(r);
            break;
        }
        memcpy(r->addr.data, text, r->addr.size + 1);
        memcpy(r->data, buf, (size_t)n);
        r->data_len = (unsigned)n;
        got[k++] = r;
    }
    full = reads > NET_UDP_READS_MOST;
    *length = k;
    return got;
}

static void udp_free(void* p) {
    free(p);
}

static GekkoNetAdapter adapter = { udp_send, udp_receive, udp_free };

GekkoNetAdapter* net_udp_open(unsigned short port) {
    struct sockaddr_in a;
#ifdef _WIN32
    WSADATA wsa;
    u_long on = 1;
    BOOL off = FALSE;
    DWORD got_bytes;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        return NULL;
    }
#endif
    s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET) {
        return NULL;
    }
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_port = htons(port);
    a.sin_addr.s_addr = htonl(INADDR_ANY);
#ifdef _WIN32
    /* no other program may bind this port too and send as the game */
    setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char*)&on, sizeof on);
#endif
    if (bind(s, (struct sockaddr*)&a, sizeof a) != 0) {
        net_udp_close();
        return NULL;
    }
#ifdef _WIN32
    ioctlsocket(s, FIONBIO, &on);
    /* an unreachable peer's ICMP reply would otherwise fail the next read */
    WSAIoctl(s, SIO_UDP_CONNRESET, &off, sizeof off, NULL, 0, &got_bytes, NULL, NULL);
#else
    fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK);
#endif
#ifdef __linux__
    thread_start();
#endif
    return &adapter;
}

void net_udp_close(void) {
#ifdef __linux__
    if (threaded) {
        return;     /* the socket's thread has it until the program ends */
    }
#endif
    if (s != INVALID_SOCKET) {
        CLOSE(s);
        s = INVALID_SOCKET;
    }
}

int net_udp_broadcast(void) {
#ifdef _WIN32
    BOOL on = TRUE;
#else
    int on = 1;
#endif
    return s != INVALID_SOCKET && setsockopt(s, SOL_SOCKET, SO_BROADCAST, (const char*)&on, sizeof on) == 0;
}

static void send_raw(uint32_t ip, unsigned short port, const void* p, int n) {
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_port = htons(port);
    a.sin_addr.s_addr = htonl(ip);
    sendto(s, (const char*)p, n, 0, (struct sockaddr*)&a, sizeof a);
}

/* 255.255.255.255 leaves by one network alone (a PC's first, which may be a virtual machine's or a VPN's): each
   network's own broadcast address too */
/* each network this host is on (up, not loopback), as its address and mask; with all, those of one or two
   addresses too (a VPN's /32), which have no broadcast address */
static int networks(uint32_t* ips, uint32_t* masks, int most, int all) {
    int n = 0;
#ifdef _WIN32
    ULONG size = 16384;
    IP_ADAPTER_ADDRESSES* list = malloc(size);
    IP_ADAPTER_ADDRESSES* ad;
    if (list != NULL && GetAdaptersAddresses(AF_INET, GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST |
                                             GAA_FLAG_SKIP_DNS_SERVER, NULL, list, &size) == NO_ERROR) {
        for (ad = list; ad != NULL; ad = ad->Next) {
            IP_ADAPTER_UNICAST_ADDRESS* u;
            if (ad->OperStatus != IfOperStatusUp || ad->IfType == IF_TYPE_SOFTWARE_LOOPBACK) {
                continue;
            }
            for (u = ad->FirstUnicastAddress; u != NULL && n < most; u = u->Next) {
                unsigned bits = u->OnLinkPrefixLength;
                if (u->Address.lpSockaddr->sa_family == AF_INET && bits > 0 && bits <= 32 && (all || bits < 31)) {
                    ips[n] = ntohl(((struct sockaddr_in*)u->Address.lpSockaddr)->sin_addr.s_addr);
                    masks[n++] = bits == 32 ? 0xFFFFFFFFu : ~(0xFFFFFFFFu >> bits);
                }
            }
        }
    }
    free(list);
#else
    struct ifaddrs *list, *i;
    if (getifaddrs(&list) == 0) {
        for (i = list; i != NULL && n < most; i = i->ifa_next) {
            if (i->ifa_addr != NULL && i->ifa_addr->sa_family == AF_INET && i->ifa_netmask != NULL &&
                (i->ifa_flags & IFF_UP) && !(i->ifa_flags & IFF_LOOPBACK)) {
                uint32_t mask = ntohl(((struct sockaddr_in*)i->ifa_netmask)->sin_addr.s_addr);
                if (mask != 0 && (all || mask != 0xFFFFFFFFu)) {
                    ips[n] = ntohl(((struct sockaddr_in*)i->ifa_addr)->sin_addr.s_addr);
                    masks[n++] = mask;
                }
            }
        }
        freeifaddrs(list);
    }
#endif
    return n;
}

void net_udp_broadcast_all(const void* p, int n, unsigned short port) {
    uint32_t ips[16], masks[16];
    int i, k;
    if (s == INVALID_SOCKET || n <= 0 || n > PACKET_MOST) {
        return;
    }
    send_raw(0xFFFFFFFFu, port, p, n);
    k = networks(ips, masks, 16, 0);
    for (i = 0; i < k; i++) {
        send_raw(ips[i] | ~masks[i], port, p, n);
    }
}

/* whether ip is on one of this host's networks: the list read again every few seconds, not for each packet. A VPN
   that gives this host an address of 100.64/10 (Tailscale's, often a /32) counts as all of 100.64/10. */
int net_udp_on_link(uint32_t ip) {
    static uint32_t ips[16], masks[16];
    static int k;
    static time_t read_at;
    int i;
    if (time(NULL) - read_at >= 5) {
        k = networks(ips, masks, 16, 1);
        for (i = 0; i < k; i++) {
            if ((ips[i] & 0xFFC00000u) == 0x64400000u) {
                masks[i] = 0xFFC00000u;
            }
        }
        read_at = time(NULL);
    }
    for (i = 0; i < k; i++) {
        if (((ip ^ ips[i]) & masks[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* a name or address and a port, as "a.b.c.d:port"; 0 when it is neither */
int net_udp_resolve(const char* in, char* out, size_t out_size) {
    char host[256];
    const char* colon = strrchr(in, ':');
    struct addrinfo hints, *res = NULL;
    unsigned port;
    if (colon == NULL || colon == in || (size_t)(colon - in) >= sizeof host ||
        sscanf(colon + 1, "%5u", &port) != 1 || port == 0 || port > 65535) {
        return 0;
    }
    memcpy(host, in, (size_t)(colon - in));
    host[colon - in] = 0;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    if (getaddrinfo(host, NULL, &hints, &res) != 0 || res == NULL) {
        return 0;
    }
    inet_ntop(AF_INET, &((struct sockaddr_in*)res->ai_addr)->sin_addr, host, sizeof host);
    freeaddrinfo(res);
    snprintf(out, out_size, "%s:%u", host, port);
    return 1;
}

/* n bytes from the system's random numbers: 1, or 0 when it has none */
int net_udp_random(unsigned char* p, int n) {
#ifdef _WIN32
    int i;
    for (i = 0; i < n; i += 4) {
        unsigned v, k;
        if (rand_s(&v) != 0) {
            return 0;
        }
        for (k = 0; k < 4 && i + (int)k < n; k++) {
            p[i + k] = (unsigned char)(v >> 8 * k);
        }
    }
    return 1;
#else
    FILE* f = fopen("/dev/urandom", "rb");
    int ok = f != NULL && fread(p, 1, (size_t)n, f) == (size_t)n;
    if (f != NULL) {
        fclose(f);
    }
    return ok;
#endif
}

int net_udp_read_full(void) {
    return full;
}

long net_udp_threaded(void) {
#ifdef __linux__
    if (threaded) {
        unsigned long n;
        pthread_mutex_lock(&qlock);
        n = dropped;
        pthread_mutex_unlock(&qlock);
        return (long)n;
    }
#endif
    return -1;
}

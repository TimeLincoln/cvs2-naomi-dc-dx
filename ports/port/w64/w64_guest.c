/*
 * w64_guest.c  The front end's way out of the machine: what w64_host.c and w64_sdl.c do for it, and what this build
 * leaves out
 */

#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "sdl_front.h"
#include "naomi_host.h"
#include "naomi_state.h"
#include "rd.h"
#include "rd_list.h"
#include "rd_gpu.h"
#include "rd_gl1.h"
#include "gl_sdl.h"
#include "net_udp.h"
#include "lobby_link.h"
#include "update_check.h"
#include "guest.h"

#define EXPORT(name) __attribute__((export_name(#name), visibility("default")))

/* ---- called from outside ---- */
int front_main(int argc, char** argv);
W64_HOST(args) int w64_args(char* to, int most);

EXPORT(w64_call) int w64_call(int (*fn)(uint32_t), uint32_t arg) { return fn(arg); }
EXPORT(w64_enter) void w64_enter(void (*fn)(void*)) { fn(NULL); }
EXPORT(w64_alloc) void* w64_alloc(uint32_t n) { return malloc(n); }

EXPORT(w64_main) int w64_main(void) {
    static char text[8192];
    static char* argv[65];
    int n = w64_args(text, sizeof text), argc = 0, i;
    for (i = 0; i < n && argc < 64; i += (int)strlen(text + i) + 1) {
        argv[argc++] = text + i;
    }
    return front_main(argc, argv);
}

/* ---- the picture: drawn outside, from the frame's lists in here ---- */
W64_HOST(draw) void w64_draw(const uint32_t* lists, uint32_t* to, int pitch);
W64_HOST(quality) void w64_quality(const char* v);
W64_HOST(said) int w64_said(char* to, int most);
W64_HOST(gpu_init) int w64_gpu_init(SDL_GPUDevice* d);
W64_HOST(gpu_quit) void w64_gpu_quit(void);
W64_HOST(gpu_view) void w64_gpu_view(float r, int aa, int w, int h, int s, int hud);
W64_HOST(gpu_size) void w64_gpu_size(int view, float r, int aa, int h, int* to);
W64_HOST(gpu_frame) SDL_GPUTexture* w64_gpu_frame(SDL_GPUCommandBuffer* c, const uint32_t* lists);
W64_HOST(gpu_submit) void w64_gpu_submit(SDL_GPUCommandBuffer* c);
W64_HOST(gpu_read) int w64_gpu_read(uint32_t* to, int view);

/* as draw_lists takes them (w64_draw.c) */
static uint32_t* lists(void) {
    static uint32_t w[12];
    int i;
    for (i = 0; i < RD_LISTS; i++) {
        w[i] = (uint32_t)rd_frame->tris[i];
        w[3 + i] = (uint32_t)rd_frame->ntris[i];
    }
    w[6] = (uint32_t)rd_frame->nstates;
    w[7] = (uint32_t)rd_frame->states;
    w[8] = (uint32_t)rd_frame->background;
    w[9] = (uint32_t)rd_palette;
    w[10] = (uint32_t)&rd_fog;
    w[11] = rd_palette_serial;
    return w;
}

void rd_end_frame(uint32_t* frame, int pitch) { w64_draw(lists(), frame, pitch); }
void rd_soft_quit(void) {}
void __real_rd_quality(const char* v);
void __wrap_rd_quality(const char* v) {
    __real_rd_quality(v);
    w64_quality(v);
}

/* what was logged outside, into this side's log */
static void hear(void) {
    char t[600];
    while (w64_said(t, sizeof t)) {
        host_log("%s", t);
    }
}

static struct {
    float r;
    int aa, w, h, s, hud;
} view;
bool rd_gpu_init(SDL_GPUDevice* d) {
    bool ok = w64_gpu_init(d);
    hear();
    return ok;
}
void rd_gpu_quit(void) { w64_gpu_quit(); }
void rd_gpu_view(float r, int aa, int w, int h, int s) { view.r = r, view.aa = aa, view.w = w, view.h = h, view.s = s; }
void rd_gpu_hud(int m) { view.hud = m; }
void rd_gpu_view_size(float r, int aa, int h, int* w, int* fh) {
    int to[2];
    w64_gpu_size(1, r, aa, h, to);
    *w = to[0], *fh = to[1];
}
void rd_gpu_frame_size(int* w, int* h) {
    int to[2];
    w64_gpu_size(0, 0, 0, 0, to);
    *w = to[0], *h = to[1];
}
void rd_gpu_submit(SDL_GPUCommandBuffer* c) {
    w64_gpu_submit(c);
    hear();
}
bool rd_gpu_read(uint32_t* to) { return w64_gpu_read(to, 0); }
bool rd_gpu_read_view(uint32_t* to) { return w64_gpu_read(to, 1); }

SDL_GPUTexture* rd_gpu_end_frame(SDL_GPUCommandBuffer* c) {
    w64_gpu_view(view.r, view.aa, view.w, view.h, view.s, view.hud);
    return w64_gpu_frame(c, lists());
}

/* ---- the saves ---- */
W64_HOST(save_later) int w64_save_later(const char* name, const void* p, int n);
W64_HOST(save_flush) void w64_save_flush(void);
int sdl_save_later(const char* name, const void* p, int n) { return w64_save_later(name, p, n); }
void sdl_save_flush(void) { w64_save_flush(); }

/* ---- the network: net_udp.c and lobby_link.c run outside ---- */
#define DATAGRAM 1400
W64_HOST(udp_open) int w64_udp_open(int port);
W64_HOST(udp_why) const char* w64_udp_why(void);
W64_HOST(udp_close) void w64_udp_close(void);
W64_HOST(udp_send) void w64_udp_send(const char* to, uint32_t to_n, const char* p, int n);
/* the next datagram read, its size, or -1 past the last; first: read what has come */
W64_HOST(udp_take) int w64_udp_take(int first, char* from, char* p);
W64_HOST(udp_full) int w64_udp_full(void);
W64_HOST(udp_resolve) int w64_udp_resolve(const char* in, char* out, uint32_t size);
W64_HOST(udp_broadcast) int w64_udp_broadcast(const void* p, int n, int port);
W64_HOST(udp_on_link) int w64_udp_on_link(uint32_t ip);
W64_HOST(udp_counts) void w64_udp_counts(double* to);
W64_HOST(random) int w64_random(unsigned char* p, int n);

static void udp_send(GekkoNetAddress* to, const char* data, int n) { w64_udp_send(to->data, to->size, data, n); }
static void udp_free(void* p) { free(p); }

static GekkoNetResult** udp_receive(int* length) {
    static GekkoNetResult* got[NET_UDP_READS_MOST];
    char from[24], data[DATAGRAM];
    int k = 0, n;
    for (n = w64_udp_take(1, from, data); n >= 0; n = w64_udp_take(0, from, data)) {
        GekkoNetResult* r = k < NET_UDP_READS_MOST ? malloc(sizeof *r) : NULL;
        if (r == NULL) {
            continue;
        }
        r->addr.size = (unsigned)strlen(from);
        r->addr.data = malloc(r->addr.size + 1);
        r->data_len = (unsigned)n;
        r->data = malloc((size_t)n);
        if (r->addr.data == NULL || r->data == NULL) {
            free(r->addr.data);
            free(r->data);
            free(r);
            continue;
        }
        memcpy(r->addr.data, from, r->addr.size + 1);
        memcpy(r->data, data, (size_t)n);
        got[k++] = r;
    }
    *length = k;
    return got;
}

static GekkoNetAdapter adapter = { udp_send, udp_receive, udp_free };
GekkoNetAdapter* net_udp_open(unsigned short port) { return w64_udp_open(port) ? &adapter : NULL; }
const char* net_udp_why(void) { return w64_udp_why(); }
void net_udp_close(void) { w64_udp_close(); }
int net_udp_resolve(const char* in, char* out, size_t size) { return w64_udp_resolve(in, out, size); }
int net_udp_broadcast(void) { return w64_udp_broadcast(NULL, 0, 0); }
void net_udp_broadcast_all(const void* p, int n, unsigned short port) { w64_udp_broadcast(p, n, port); }
int net_udp_on_link(uint32_t ip) { return w64_udp_on_link(ip); }
int net_udp_random(unsigned char* p, int n) { return w64_random(p, n); }
int net_udp_read_full(void) { return w64_udp_full(); }
long net_udp_threaded(void) { return -1; }

void net_udp_counts(NET_UDP_COUNTS* c) {
    double t[4];
    w64_udp_counts(t);
    c->sends = (unsigned long)t[0], c->reads = (unsigned long)t[1], c->polls = (unsigned long)t[2], c->ms = t[3];
}

W64_HOST(link_open) LINK* w64_link_open(const char* server, const char* path, const char* token);
W64_HOST(link_state) int w64_link_state(LINK* l);
W64_HOST(link_status) int w64_link_status(LINK* l);
W64_HOST(link_why) void w64_link_why(LINK* l, char* to);
W64_HOST(link_read) int w64_link_read(LINK* l, char* line);
W64_HOST(link_say) void w64_link_say(LINK* l, const char* line);
W64_HOST(link_close) void w64_link_close(LINK* l);
W64_HOST(secret_file) int w64_secret_file(const char* path);
LINK* link_open(const char* server, const char* path, const char* token) { return w64_link_open(server, path, token); }
int link_state(LINK* l) { return w64_link_state(l); }
int link_status(LINK* l) { return w64_link_status(l); }
const char* link_why(LINK* l) {
    static char why[LINK_LINE];
    w64_link_why(l, why);
    return why;
}
int link_read(LINK* l, char line[LINK_LINE]) { return w64_link_read(l, line); }
void link_say(LINK* l, const char* line) { w64_link_say(l, line); }
void link_close(LINK* l) {
    if (l != NULL) {
        w64_link_close(l);
    }
}
void link_wipe(void* p, size_t n) {
    volatile unsigned char* at = p;
    while (n-- > 0) {
        *at++ = 0;
    }
}
/* made outside for this user only, then written here */
FILE* link_secret_file(const char* path) { return w64_secret_file(path) ? fopen(path, "w") : NULL; }

/* ---- SDL's calls that need no system, or hold pointers of the machine's own ---- */
W64_HOST(set_error) void w64_set_error(const char* s);
W64_HOST(japanese) int w64_japanese(void);
W64_HOST(read_window) int w64_read_window(SDL_Renderer* r, int* w, int* h, uint32_t* to, uint32_t most);

void SDL_free(void* p) { free(p); }
const char* SDL_GetBasePath(void) { return "/"; }

bool SDL_SetError(const char* f, ...) {
    char t[512];
    va_list v;
    va_start(v, f);
    vsnprintf(t, sizeof t, f, v);
    va_end(v);
    w64_set_error(t);
    return false;
}

int SDL_strncasecmp(const char* a, const char* b, size_t n) {
    for (; n > 0; a++, b++, n--) {
        int x = *a >= 'A' && *a <= 'Z' ? *a + 32 : *a, y = *b >= 'A' && *b <= 'Z' ? *b + 32 : *b;
        if (x != y || x == 0) {
            return (unsigned char)x - (unsigned char)y;
        }
    }
    return 0;
}
int SDL_strcasecmp(const char* a, const char* b) { return SDL_strncasecmp(a, b, (size_t)-1); }

/* one thread: no other to keep out, and none started */
SDL_Mutex* SDL_CreateMutex(void) {
    static int one;
    return (SDL_Mutex*)&one;
}
void SDL_LockMutex(SDL_Mutex* m) {}
void SDL_UnlockMutex(SDL_Mutex* m) {}
void SDL_DetachThread(SDL_Thread* t) {}
SDL_Thread* SDL_CreateThreadRuntime(SDL_ThreadFunction f, const char* name, void* data, SDL_FunctionPointer begin,
                                    SDL_FunctionPointer end) {
    SDL_SetError("no threads in this build");
    return NULL;
}
int pthread_create(pthread_t* t, const pthread_attr_t* a, void* (*f)(void*), void* data) { return 11; }
int pthread_join(pthread_t t, void** r) { return 0; }

void SDL_SetLogOutputFunction(SDL_LogOutputFunction f, void* data) {}
bool SDL_SetAudioPostmixCallback(SDL_AudioDeviceID d, SDL_AudioPostmixCallback f, void* data) { return false; }

SDL_Locale** SDL_GetPreferredLocales(int* n) {
    struct {
        SDL_Locale* at[2];
        SDL_Locale one;
    }* p = calloc(1, sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    p->one.language = w64_japanese() ? "ja" : "en";
    p->at[0] = &p->one;
    if (n != NULL) {
        *n = 1;
    }
    return p->at;
}

/* the window read back, ARGB8888 always */
SDL_Surface* SDL_RenderReadPixels(SDL_Renderer* r, const SDL_Rect* rect) {
    int w = 0, h = 0;
    SDL_Surface* s;
    if (!w64_read_window(r, &w, &h, NULL, 0) || (s = calloc(1, sizeof *s)) == NULL) {
        return NULL;
    }
    s->pixels = malloc((size_t)w * h * 4);
    if (s->pixels == NULL || !w64_read_window(r, &w, &h, s->pixels, (uint32_t)w * h * 4)) {
        free(s->pixels);
        free(s);
        return NULL;
    }
    s->format = SDL_PIXELFORMAT_ARGB8888;
    s->w = w, s->h = h, s->pitch = w * 4, s->refcount = 1;
    return s;
}
SDL_Surface* SDL_ConvertSurface(SDL_Surface* s, SDL_PixelFormat f) {
    s->refcount++;
    return s;
}
void SDL_DestroySurface(SDL_Surface* s) {
    if (s != NULL && --s->refcount == 0) {
        free(s->pixels);
        free(s);
    }
}

/* ---- the C library's routines that zig leaves out ---- */
size_t strlen(const char* s) {
    const char* p = s;
    while (*p != 0) {
        p++;
    }
    return (size_t)(p - s);
}
int strcmp(const char* a, const char* b) {
    while (*a != 0 && *a == *b) {
        a++, b++;
    }
    return (unsigned char)*a - (unsigned char)*b;
}
int strncmp(const char* a, const char* b, size_t n) {
    while (n > 0 && *a != 0 && *a == *b) {
        a++, b++, n--;
    }
    return n > 0 ? (unsigned char)*a - (unsigned char)*b : 0;
}

/* ---- the parts of the C++ library GekkoNet uses, by their names to the linker ---- */
void* _Znwm(size_t n) {
    void* p = malloc(n > 0 ? n : 1);
    if (p == NULL) {
        abort();
    }
    return p;
}
void _ZdlPvm(void* p, size_t n) { free(p); }
void _ZdaPv(void* p) { free(p); }
void* _Znam(size_t n) { return _Znwm(n); }
void _ZdaPvm(void* p, size_t n) { free(p); }
void _ZNSt3__122__libcpp_verbose_abortEPKcz(const char* f, ...) { abort(); }
int64_t _ZNSt3__16chrono12steady_clock3nowEv(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000000000 + t.tv_nsec;
}
void* _ZNSt3__113random_deviceC2ERKNS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEE(void* d, const void* s) {
    return d;
}
void* _ZNSt3__113random_deviceD1Ev(void* d) { return d; }
unsigned _ZNSt3__113random_deviceclEv(void* d) {
    unsigned r = 0;
    net_udp_random((unsigned char*)&r, sizeof r);
    return r;
}

/* ---- not in this build: OpenGL, the OSC sender, an update from inside the game ---- */
SDL_Renderer* gl_open(SDL_Window* w) {
    SDL_SetError("OpenGL isn't in this build");
    return NULL;
}
SDL_Texture* gl_frame(SDL_Renderer* r, int w, int h) { return NULL; }
void gl_read(SDL_Renderer* r, uint32_t* to) {}
void gl_close(SDL_Renderer* r) {}
const char* gl_name(void) { return ""; }
void osc_init(void) {}
void osc_update(void) {}
void osc_close(void) {}
void update_tidy(void) {}
int update_can_install(void) { return 0; }
const char* update_cannot(void) { return "This version can't update itself."; }
void update_install(void) {}
int update_status(int* percent, const char** what) { return UPDATE_IDLE; }
void update_stop(void) {}
void update_relaunch(char** argv) {}
void host_divzero_install(void) {} /* the machine's own division gives 0 (tools/mac/build.py) */

/*
 * w64_host.c  The 64-bit host around the machine the game and its front end run in (include/guest.h): the game's
 * coroutine, the undo log's pages, files, the network and the start. macOS and Linux
 */

#include <dirent.h>
#include <execinfo.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "w64_host.h"
#include "naomi_host.h"
#include "net_udp.h"
#include "lobby_link.h"

w2c_guest w64;
static struct w2c_env env_env;
static struct w2c_w64 w64_env;
static struct w2c_wasi__snapshot__preview1 wasi_env;

u32 rd32(u32 a) {
    u32 v;
    memcpy(&v, MEM + a, 4);
    return v;
}
void wr32(u32 a, u32 v) { memcpy(MEM + a, &v, 4); }
static void wr64(u32 a, u64 v) { memcpy(MEM + a, &v, 8); }
void* at(u32 p) { return p ? MEM + p : NULL; }
u32 alloc(u32 n) { return w2c_guest_w64_alloc(&w64, n); }

/* the machine stopped on an error: the routines it was in, to the log */
void w64_trap(wasm_rt_trap_t code) {
    void* calls[40];
    fprintf(stderr, "the machine stopped: %s\n", wasm_rt_strerror(code));
    backtrace_symbols_fd(calls, backtrace(calls, 40), 2);
    fflush(NULL);
    _Exit(3);
}

/* ---- the coroutine: the game on a stack of its own. The switch leaves the registers a call keeps on the stack it
   leaves, so a saved state is that stack and its pointer, and the machine's own stack ---- */
#define GAME_STACK (2u << 20)
#define GAME_SP 0x0BF00000u /* the machine's stack while the game runs, below its RAM */
#define CLEAR_BELOW (128u << 10)
#define SP (*w2c_guest_0x5F_stack_pointer(&w64))
static void *host_ctx, *game_ctx;
static char *game_stack, *top;
static u32 entry_fn, game_sp, host_sp, low_sp;
static int waited;

void w64_swap(void** save, void* load) __attribute__((visibility("hidden")));
#ifdef __APPLE__
#define SYM "_w64_swap"
#else
#define SYM "w64_swap"
#endif
#if defined(__x86_64__)
#define SAVED 8 /* words: 6 registers, where it returns to, and one more to line it up */
#define RETURN_AT 6
__asm__(".text\n.globl " SYM "\n" SYM ":\n"
        "pushq %rbp\npushq %rbx\npushq %r12\npushq %r13\npushq %r14\npushq %r15\n"
        "movq %rsp, (%rdi)\nmovq %rsi, %rsp\n"
        "popq %r15\npopq %r14\npopq %r13\npopq %r12\npopq %rbx\npopq %rbp\nret\n");
#elif defined(__aarch64__)
#define SAVED 20
#define RETURN_AT 11
__asm__(".text\n.p2align 2\n.globl " SYM "\n" SYM ":\n"
        "sub sp, sp, #160\n"
        "stp x19, x20, [sp, #0]\nstp x21, x22, [sp, #16]\nstp x23, x24, [sp, #32]\nstp x25, x26, [sp, #48]\n"
        "stp x27, x28, [sp, #64]\nstp x29, x30, [sp, #80]\n"
        "stp d8, d9, [sp, #96]\nstp d10, d11, [sp, #112]\nstp d12, d13, [sp, #128]\nstp d14, d15, [sp, #144]\n"
        "mov x9, sp\nstr x9, [x0]\nmov sp, x1\n"
        "ldp x19, x20, [sp, #0]\nldp x21, x22, [sp, #16]\nldp x23, x24, [sp, #32]\nldp x25, x26, [sp, #48]\n"
        "ldp x27, x28, [sp, #64]\nldp x29, x30, [sp, #80]\n"
        "ldp d8, d9, [sp, #96]\nldp d10, d11, [sp, #112]\nldp d12, d13, [sp, #128]\nldp d14, d15, [sp, #144]\n"
        "add sp, sp, #160\nret\n");
#else
#error "no coroutine for this CPU"
#endif

static void game_main(void) {
    w2c_guest_w64_enter(&w64, entry_fn);
    for (;;) {
        w64_swap(&game_ctx, host_ctx);
    }
}

void w2c_w64_coro_drop(struct w2c_w64* e) {
    if (game_stack != NULL) {
        munmap(game_stack, GAME_STACK);
    }
    game_stack = NULL;
    waited = 0;
}

void w2c_w64_coro_make(struct w2c_w64* e, u32 fn, u32 stack) {
    void** p;
    w2c_w64_coro_drop(e);
    game_stack = mmap(NULL, GAME_STACK, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (game_stack == MAP_FAILED) {
        perror("the game's stack");
        exit(1);
    }
    entry_fn = fn;
    game_sp = GAME_SP;
    top = game_stack + GAME_STACK;
    p = (void**)top - SAVED;
    memset(p, 0, SAVED * sizeof *p);
    p[RETURN_AT] = (void*)game_main;
    game_ctx = p;
}

void w2c_w64_coro_run(struct w2c_w64* e) {
    host_sp = SP;
    SP = game_sp;
    w64_swap(&host_ctx, game_ctx);
    game_sp = SP;
    SP = host_sp;
}

void __attribute__((noinline)) w2c_w64_coro_wait(struct w2c_w64* e, u32 keep) {
    if (keep) {
        waited = 1;
        low_sp = SP;
    }
    w64_swap(&game_ctx, host_ctx);
    /* what a routine never set reads the same each time the frame runs */
    if (keep) {
        memset(MEM + SP - CLEAR_BELOW, 0, CLEAR_BELOW);
    }
}

u32 w2c_w64_coro_waited(struct w2c_w64* e) { return (u32)waited; }

/* a saved stack: both lengths, the CPU's, the machine's */
u32 w2c_w64_stack_used(struct w2c_w64* e) { return (u32)(8 + (top - (char*)game_ctx) + (GAME_SP - low_sp)); }

u32 w2c_w64_stack_save(struct w2c_w64* e, u32 to) {
    u8* p = MEM + to;
    u32 n[2] = { (u32)(top - (char*)game_ctx), GAME_SP - low_sp };
    memcpy(p, n, 8);
    memcpy(p + 8, game_ctx, n[0]);
    memcpy(p + 8 + n[0], MEM + low_sp, n[1]);
    return w2c_w64_stack_used(e);
}

void w2c_w64_stack_load(struct w2c_w64* e, u32 from, u32 size) {
    const u8* p = MEM + from;
    u32 n[2];
    memcpy(n, p, 8);
    game_ctx = top - n[0];
    game_sp = low_sp = GAME_SP - n[1];
    memcpy(game_ctx, p + 8, n[0]);
    memcpy(MEM + low_sp, p + 8 + n[0], n[1]);
}

/* ---- the undo log's pages: a first write to one is told to the machine, and goes on. macOS reports it as SIGBUS,
   Linux as SIGSEGV ---- */
static struct sigaction was_segv, was_bus;

static void on_fault(int sig, siginfo_t* i, void* ctx) {
    struct sigaction* was = sig == SIGBUS ? &was_bus : &was_segv;
    u64 where = (u64)((u8*)i->si_addr - MEM);
    if (where < MEM_SIZE) {
        /* below the machine's stack: a routine that calls nothing may keep its own under the pointer */
        u32 sp = SP;
        int ok;
        SP = (sp - 65536) & ~15u;
        ok = (int)w2c_guest_w64_written(&w64, (u32)where);
        SP = sp;
        if (ok) {
            return;
        }
    }
    if ((was->sa_flags & SA_SIGINFO) && was->sa_sigaction != NULL) {
        was->sa_sigaction(sig, i, ctx);
    } else {
        signal(sig, SIG_DFL);
        raise(sig);
    }
}

u32 w2c_w64_protect(struct w2c_w64* e, u32 p, u32 n, u32 read_only) {
    static int on;
    if (!on) {
        struct sigaction a;
        on = 1;
        memset(&a, 0, sizeof a);
        a.sa_sigaction = on_fault;
        a.sa_flags = SA_SIGINFO | SA_NODEFER;
        sigaction(SIGSEGV, &a, &was_segv);
        sigaction(SIGBUS, &a, &was_bus);
    }
    return mprotect(MEM + p, n, read_only ? PROT_READ : PROT_READ | PROT_WRITE) == 0;
}

u32 w2c_w64_page(struct w2c_w64* e) { return (u32)sysconf(_SC_PAGESIZE); }

/* fn(arg), left early by throw */
static struct {
    jmp_buf jb;
    u32 sp;
} tries[8];
static int ntries;

u32 w2c_w64_try(struct w2c_w64* e, u32 fn, u32 arg, u32 thrown) {
    volatile int me = ntries++;
    volatile u32 r = 0;
    tries[me].sp = SP;
    if (_setjmp(tries[me].jb) == 0) {
        r = w2c_guest_w64_call(&w64, fn, arg);
        wr32(thrown, 0);
    } else {
        SP = tries[me].sp;
        wr32(thrown, 1);
    }
    ntries = me;
    return r;
}

void w2c_w64_throw(struct w2c_w64* e) { _longjmp(tries[ntries - 1].jb, 1); }

/* the game's floats as the SH-4 runs them, the same on every CPU: to nearest, denormals taken as 0 */
static void float_mode(void) {
#if defined(__x86_64__)
    u32 m;
    __asm__ volatile("stmxcsr %0" : "=m"(m));
    m = (m & ~0x6000u) | 0x8040u;
    __asm__ volatile("ldmxcsr %0" : : "m"(m));
#elif defined(__aarch64__)
    u64 m;
    __asm__ volatile("mrs %0, fpcr" : "=r"(m));
    m = (m & ~0x00C00000ull) | 0x03000000ull;
    __asm__ volatile("msr fpcr, %0" : : "r"(m));
#endif
}

/* ---- the machine's C library: its environment, clock and files (WASI's calls and error numbers) ---- */
#define W(n) w2c_wasi__snapshot__preview1_##n
#define WASI struct w2c_wasi__snapshot__preview1* e
enum {
    BAD_FD = 8,
    EXISTS = 20,
    INVALID = 28,
    IO = 29,
    IS_DIR = 31,
    TOO_MANY = 33,
    NOT_FOUND = 44,
    NO_SPACE = 51,
    NOT_DIR = 54,
    NOT_ALLOWED = 63,
    NO_ACCESS = 2
};
#define FILES 64
static struct {
    FILE* f;
    DIR* d;
    char name[1200];
} file[FILES];
extern char** environ;

u32 W(environ_sizes_get)(WASI, u32 count, u32 bytes) {
    u32 n = 0, size = 0;
    char** p;
    for (p = environ; *p != NULL; p++) {
        if (strncmp(*p, "CVS2_", 5) == 0) {
            n++;
            size += (u32)strlen(*p) + 1;
        }
    }
    wr32(count, n);
    wr32(bytes, size);
    return 0;
}

u32 W(environ_get)(WASI, u32 list, u32 to) {
    char** p;
    for (p = environ; *p != NULL; p++) {
        if (strncmp(*p, "CVS2_", 5) == 0) {
            wr32(list, to);
            list += 4;
            strcpy((char*)MEM + to, *p);
            to += (u32)strlen(*p) + 1;
        }
    }
    return 0;
}

u32 W(clock_time_get)(WASI, u32 id, u64 precision, u32 to) {
    struct timespec t;
    clock_gettime(id == 0 ? CLOCK_REALTIME : CLOCK_MONOTONIC, &t);
    wr64(to, (u64)t.tv_sec * 1000000000ull + (u64)t.tv_nsec);
    return 0;
}

/* one folder is open from the start, as 3: "/", the game's own */
u32 W(fd_prestat_get)(WASI, u32 fd, u32 to) {
    if (fd != 3) {
        return BAD_FD;
    }
    wr32(to, 0);
    wr32(to + 4, 1);
    return 0;
}

u32 W(fd_prestat_dir_name)(WASI, u32 fd, u32 p, u32 n) {
    if (fd != 3) {
        return BAD_FD;
    }
    MEM[p] = '/';
    return 0;
}

/* The machine writes in the game's own folder and nowhere else. The C library in there takes a full path's first /
   off, so a name that isn't in the folder is tried as a full path, to read */
int path_of(char* out, size_t size, u32 p, u32 n) {
    struct stat s;
    char t[1100];
    if (n >= sizeof t || memchr(MEM + p, 0, n) != NULL) {
        return 0;
    }
    memcpy(t, MEM + p, n);
    t[n] = 0;
    snprintf(out, size, "%s", n > 0 ? t : ".");
    if (stat(out, &s) != 0) {
        char full[1200];
        snprintf(full, sizeof full, "/%s", t);
        if (stat(full, &s) == 0) {
            snprintf(out, size, "%s", full);
            return 1;
        }
    }
    return out[0] == '/' || strncmp(out, "../", 3) == 0 || strstr(out, "/../") != NULL ? 1 : 2;
}

/* a name of its own in the machine, for path_of */
static int own_path(char* out, size_t size, u32 name) {
    while (MEM[name] == '/') {
        name++;
    }
    return path_of(out, size, name, (u32)strlen((char*)MEM + name));
}

u32 W(path_open)(WASI, u32 dir, u32 look, u32 p, u32 n, u32 oflags, u64 rights, u64 inherit, u32 fdflags, u32 to) {
    int create = oflags & 1, folder = oflags & 2, only_new = oflags & 4, empty = oflags & 8;
    int writes = (rights & 64) != 0, there, may, i;
    char name[1200];
    struct stat s;
    may = path_of(name, sizeof name, p, n);
    if (may == 0 || ((writes || create || empty) && may != 2)) {
        return NO_ACCESS;
    }
    for (i = 4; i < FILES && (file[i].f != NULL || file[i].d != NULL); i++) {
    }
    if (i == FILES) {
        return TOO_MANY;
    }
    there = stat(name, &s) == 0;
    if (only_new && there) {
        return EXISTS;
    }
    if (!there && !create) {
        return NOT_FOUND;
    }
    if (there && S_ISDIR(s.st_mode)) {
        if (writes) {
            return IS_DIR;
        }
        file[i].d = opendir(name);
    } else if (folder) {
        return NOT_DIR;
    } else {
        file[i].f = fopen(name, !writes ? "rb" : empty || !there ? "w+b" : (fdflags & 1) ? "a+b" : "r+b");
    }
    if (file[i].f == NULL && file[i].d == NULL) {
        return NOT_FOUND;
    }
    snprintf(file[i].name, sizeof file[i].name, "%s", name);
    wr32(to, (u32)i);
    return 0;
}

static FILE* file_of(u32 fd) { return fd == 1 ? stdout : fd == 2 ? stderr : fd > 3 && fd < FILES ? file[fd].f : NULL; }
static DIR* dir_of(u32 fd) { return fd > 3 && fd < FILES ? file[fd].d : NULL; }

u32 W(fd_close)(WASI, u32 fd) {
    int bad = 0;
    if (fd > 3 && file_of(fd) != NULL) {
        bad = fclose(file[fd].f) != 0;
    } else if (dir_of(fd) != NULL) {
        closedir(file[fd].d);
    } else {
        return BAD_FD;
    }
    file[fd].f = NULL;
    file[fd].d = NULL;
    return bad ? IO : 0;
}

/* through a buffer: the system can't write to a page the undo log watches */
u32 W(fd_read)(WASI, u32 fd, u32 list, u32 n, u32 done) {
    static u8 room[65536];
    FILE* f = file_of(fd);
    u32 k = 0;
    if (f == NULL) {
        return BAD_FD;
    }
    for (; n > 0; n--, list += 8) {
        u32 to = rd32(list), left = rd32(list + 4);
        while (left > 0) {
            u32 want = left < sizeof room ? left : (u32)sizeof room, got = (u32)fread(room, 1, want, f);
            memcpy(MEM + to, room, got);
            to += got, left -= got, k += got;
            if (got < want) {
                wr32(done, k);
                return 0;
            }
        }
    }
    wr32(done, k);
    return 0;
}

u32 W(fd_write)(WASI, u32 fd, u32 list, u32 n, u32 done) {
    FILE* f = file_of(fd);
    u32 k = 0, all = 0;
    if (f == NULL) {
        return BAD_FD;
    }
    for (; n > 0; n--, list += 8) {
        u32 size = rd32(list + 4);
        all += size;
        k += (u32)fwrite(MEM + rd32(list), 1, size, f);
    }
    if ((fd > 3 && fflush(f) != 0) || (k == 0 && all > 0)) {
        return NO_SPACE;
    }
    wr32(done, k);
    return 0;
}

u32 W(fd_seek)(WASI, u32 fd, u64 off, u32 from, u32 to) {
    FILE* f = file_of(fd);
    if (f == NULL) {
        return BAD_FD;
    }
    if (fseeko(f, (off_t)off, (int)from) != 0) {
        return INVALID;
    }
    wr64(to, (u64)ftello(f));
    return 0;
}

u32 W(fd_fdstat_get)(WASI, u32 fd, u32 to) {
    if (fd > 3 && file_of(fd) == NULL && dir_of(fd) == NULL) {
        return BAD_FD;
    }
    memset(MEM + to, 0, 8);
    MEM[to] = fd == 3 || dir_of(fd) != NULL ? 3 : fd < 3 ? 2 : 4; /* a folder, a console, a file */
    wr64(to + 8, ~0ull);
    wr64(to + 16, ~0ull);
    return 0;
}

u32 W(fd_fdstat_set_flags)(WASI, u32 fd, u32 flags) { return 0; }

u32 W(path_filestat_get)(WASI, u32 dir, u32 flags, u32 p, u32 n, u32 to) {
    char name[1200];
    struct stat s;
    if (!path_of(name, sizeof name, p, n) || stat(name, &s) != 0) {
        return NOT_FOUND;
    }
    memset(MEM + to, 0, 64);
    MEM[to + 16] = S_ISDIR(s.st_mode) ? 3 : 4;
    wr64(to + 32, (u64)s.st_size);
    wr64(to + 40, (u64)s.st_atime * 1000000000ull);
    wr64(to + 48, (u64)s.st_mtime * 1000000000ull);
    wr64(to + 56, (u64)s.st_ctime * 1000000000ull);
    return 0;
}

u32 W(path_unlink_file)(WASI, u32 dir, u32 p, u32 n) {
    char name[1200];
    if (path_of(name, sizeof name, p, n) != 2) {
        return NO_ACCESS;
    }
    return unlink(name) != 0 ? NOT_FOUND : 0;
}

u32 W(path_remove_directory)(WASI, u32 dir, u32 p, u32 n) { return NOT_ALLOWED; }

u32 W(path_create_directory)(WASI, u32 dir, u32 p, u32 n) {
    char name[1200];
    struct stat s;
    if (path_of(name, sizeof name, p, n) != 2) {
        return NO_ACCESS;
    }
    return stat(name, &s) == 0 ? EXISTS : mkdir(name, 0755) != 0 ? NOT_FOUND : 0;
}

u32 W(path_rename)(WASI, u32 dir, u32 p, u32 n, u32 dir2, u32 p2, u32 n2) {
    char from[1200], to[1200];
    if (path_of(from, sizeof from, p, n) != 2 || path_of(to, sizeof to, p2, n2) != 2) {
        return NO_ACCESS;
    }
    return rename(from, to) != 0 ? NOT_FOUND : 0;
}

/* the entries from the cookie'th on; a full buffer asks for more */
u32 W(fd_readdir)(WASI, u32 fd, u32 to, u32 size, u64 cookie, u32 done) {
    DIR* d = dir_of(fd);
    struct dirent* f;
    u64 i = 0;
    u32 k = 0;
    if (d == NULL) {
        return BAD_FD;
    }
    rewinddir(d);
    while (k < size && (f = readdir(d)) != NULL) {
        struct {
            u64 next, inode;
            u32 length, type;
        } h = { ++i, i, (u32)strlen(f->d_name), 4 };
        char whole[2300];
        struct stat s;
        u32 m;
        if (i <= cookie) {
            continue;
        }
        snprintf(whole, sizeof whole, "%s/%s", file[fd].name, f->d_name);
        if (stat(whole, &s) == 0 && S_ISDIR(s.st_mode)) {
            h.type = 3;
        }
        m = size - k < sizeof h ? size - k : (u32)sizeof h;
        memcpy(MEM + to + k, &h, m);
        k += m;
        m = size - k < h.length ? size - k : h.length;
        memcpy(MEM + to + k, f->d_name, m);
        k += m;
    }
    wr32(done, k);
    return 0;
}

/* a sleep, all it is used for */
u32 W(poll_oneoff)(WASI, u32 in, u32 out, u32 n, u32 done) {
    u64 ns = 0;
    if (n >= 1 && MEM[in + 8] == 0) {
        memcpy(&ns, MEM + in + 24, 8);
    }
    SDL_DelayNS(ns < 1000000000ull ? ns : 1000000000ull);
    memset(MEM + out, 0, 32);
    memcpy(MEM + out, MEM + in, 8);
    wr32(done, 1);
    return 0;
}

void W(proc_exit)(WASI, u32 code) {
    sdl_save_flush();
    fflush(NULL);
    exit((int)code);
}

/* the saves, written by sdl_save.c's thread */
void host_save_file(const char* name, const void* p, int size) {
    char tmp[1200];
    FILE* f;
    int whole;
    snprintf(tmp, sizeof tmp, "%s.tmp", name);
    if ((f = fopen(tmp, "wb")) == NULL) {
        return;
    }
    whole = fwrite(p, 1, (size_t)size, f) == (size_t)size;
    if (fclose(f) == 0 && whole) {
        rename(tmp, name);
    } else {
        unlink(tmp);
    }
}

u32 w2c_w64_save_later(struct w2c_w64* e, u32 name, u32 p, u32 n) {
    char t[1200];
    return n <= 4096 && own_path(t, sizeof t, name) == 2 && sdl_save_later(t, MEM + p, (int)n);
}

void w2c_w64_save_flush(struct w2c_w64* e) { sdl_save_flush(); }

/* ---- the network (net_udp.c, lobby_link.c): datagrams and lines copied in and out, each size checked ---- */
#define DATAGRAM 1400
#define ADDRESS 24
static GekkoNetAdapter* udp;

static int in_mem(u32 p, u64 n) { return p != 0 && (u64)p + n <= MEM_SIZE; }

u32 w2c_w64_udp_open(struct w2c_w64* e, u32 port) {
    udp = net_udp_open((unsigned short)port);
    return udp != NULL;
}
u32 w2c_w64_udp_why(struct w2c_w64* e) { return text_in(net_udp_why()); }
void w2c_w64_udp_close(struct w2c_w64* e) { net_udp_close(); }

void w2c_w64_udp_send(struct w2c_w64* e, u32 to, u32 to_n, u32 p, u32 n) {
    GekkoNetAddress a;
    if (udp == NULL || n > DATAGRAM || !in_mem(to, to_n) || !in_mem(p, n)) {
        return;
    }
    a.data = MEM + to;
    a.size = to_n;
    udp->send_data(&a, (const char*)MEM + p, (int)n);
}

/* the next datagram's size, 0 for one that doesn't fit, -1 past the last */
u32 w2c_w64_udp_take(struct w2c_w64* e, u32 first, u32 from, u32 to) {
    static GekkoNetResult** list;
    static int n, k;
    GekkoNetResult* r;
    u32 size = 0;
    if (udp == NULL) {
        return ~0u;
    }
    if (first) {
        list = udp->receive_data(&n);
        k = 0;
    }
    if (k >= n) {
        return ~0u;
    }
    r = list[k++];
    MEM[from] = 0;
    if (r->addr.size < ADDRESS && r->data_len <= DATAGRAM) {
        memcpy(MEM + from, r->addr.data, r->addr.size);
        MEM[from + r->addr.size] = 0;
        memcpy(MEM + to, r->data, r->data_len);
        size = r->data_len;
    }
    udp->free_data(r->addr.data);
    udp->free_data(r->data);
    udp->free_data(r);
    return size;
}

u32 w2c_w64_udp_full(struct w2c_w64* e) { return (u32)net_udp_read_full(); }

u32 w2c_w64_udp_resolve(struct w2c_w64* e, u32 in, u32 out, u32 size) {
    return in_mem(out, size) && net_udp_resolve(at(in), at(out), size);
}

u32 w2c_w64_udp_broadcast(struct w2c_w64* e, u32 p, u32 n, u32 port) {
    if (p == 0) {
        return (u32)net_udp_broadcast();
    }
    if (n <= DATAGRAM && in_mem(p, n)) {
        net_udp_broadcast_all(MEM + p, (int)n, (unsigned short)port);
    }
    return 1;
}

u32 w2c_w64_udp_on_link(struct w2c_w64* e, u32 ip) { return (u32)net_udp_on_link(ip); }
u32 w2c_w64_random(struct w2c_w64* e, u32 p, u32 n) { return in_mem(p, n) && net_udp_random(MEM + p, (int)n); }

void w2c_w64_udp_counts(struct w2c_w64* e, u32 to) {
    NET_UDP_COUNTS c;
    double t[4];
    net_udp_counts(&c);
    t[0] = c.sends, t[1] = c.reads, t[2] = c.polls, t[3] = c.ms;
    memcpy(MEM + to, t, sizeof t);
}

u32 w2c_w64_link_open(struct w2c_w64* e, u32 server, u32 path, u32 token) {
    return hand(link_open(at(server), at(path), at(token)));
}

u32 w2c_w64_link_state(struct w2c_w64* e, u32 l) { return obj(l) != NULL ? (u32)link_state(obj(l)) : LINK_OVER; }
u32 w2c_w64_link_status(struct w2c_w64* e, u32 l) { return obj(l) != NULL ? (u32)link_status(obj(l)) : 0; }

void w2c_w64_link_why(struct w2c_w64* e, u32 l, u32 to) {
    if (in_mem(to, LINK_LINE)) {
        snprintf(at(to), LINK_LINE, "%s", obj(l) != NULL ? link_why(obj(l)) : "");
    }
}

u32 w2c_w64_link_read(struct w2c_w64* e, u32 l, u32 to) {
    return obj(l) != NULL && in_mem(to, LINK_LINE) ? (u32)link_read(obj(l), at(to)) : 0;
}

void w2c_w64_link_say(struct w2c_w64* e, u32 l, u32 s) {
    if (obj(l) != NULL && in_mem(s, LINK_LINE) && memchr(MEM + s, 0, LINK_LINE) != NULL) {
        link_say(obj(l), at(s));
    }
}

void w2c_w64_link_close(struct w2c_w64* e, u32 l) {
    LINK* k = obj(l);
    drop(l);
    if (k != NULL) {
        link_close(k);
    }
}

/* made for this user only; the machine writes it */
u32 w2c_w64_secret_file(struct w2c_w64* e, u32 path) {
    char t[1200];
    FILE* f;
    if (own_path(t, sizeof t, path) != 2 || (f = link_secret_file(t)) == NULL) {
        return 0;
    }
    fclose(f);
    return 1;
}

/* ---- the start ---- */
static int nargs;
static char** args;

/* the command line: each word and a 0 after it */
u32 w2c_w64_args(struct w2c_w64* e, u32 to, u32 most) {
    u32 k = 0;
    int i;
    for (i = 0; i < nargs && k + strlen(args[i]) + 1 <= most; i++) {
        strcpy((char*)MEM + to + k, args[i]);
        k += (u32)strlen(args[i]) + 1;
    }
    return k;
}

#ifdef __APPLE__
int pthread_set_qos_class_self_np(unsigned qos, int relative);
#endif

int main(int argc, char** argv) {
    const char* home = getenv("CVS2_HOME") != NULL ? getenv("CVS2_HOME") : SDL_GetBasePath();
    int r;
#ifdef __APPLE__
    pthread_set_qos_class_self_np(0x21, 0); /* "user interactive": the fast cores */
#endif
    nargs = argc;
    args = argv;
    if (home != NULL && chdir(home) != 0) {
        fprintf(stderr, "can't go to %s\n", home);
    }
    wasm_rt_init();
    wasm2c_guest_instantiate(&w64, &env_env, &w64_env, &wasi_env);
    log_open();
    float_mode();
    w2c_guest_0x5F_wasm_call_ctors(&w64);
    r = (int)w2c_guest_w64_main(&w64);
    sdl_save_flush();
    fflush(NULL);
    SDL_Quit();
    return r;
}

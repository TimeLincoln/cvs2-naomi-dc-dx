/*
 * w64_host.h  The 64-bit host's own parts: w64_host.c (the machine, files, network), w64_sdl.c (SDL, the GPU),
 * w64_draw.c (the machine's frame drawn). front_c.h is the machine's C, made by wasm2c (tools/mac/build.py)
 */

#ifndef W64_HOST_H
#define W64_HOST_H

#include <SDL3/SDL.h>
#include "front_c.h"

struct w2c_env {
    int unused;
};
struct w2c_w64 {
    int unused;
};
struct w2c_wasi__snapshot__preview1 {
    int unused;
};

extern w2c_guest w64;
#define MEM (w64.w2c_memory.data)
#define MEM_SIZE (w64.w2c_memory.size)

u32 rd32(u32 a);
void wr32(u32 a, u32 v);
void* at(u32 p);            /* a place in the machine, NULL for 0 */
u32 alloc(u32 n);           /* the machine's malloc */

/* the host's objects, known in the machine by a number */
u32 hand(const void* p);
void* obj(u32 h);
void drop(u32 h);
u32 text_in(const char* s); /* a text put in the machine, kept there */

/* the machine's file name as the host's: 0 not a name, 1 to read, 2 to write too */
int path_of(char* out, size_t size, u32 p, u32 n);

void log_open(void);
int draw_lists(const u8* mem, u64 size, const u32* w);
void draw_frame(const u8* mem, u64 size, const u32* w, u32* out);

#endif

/*
 * guest.h  The 64-bit builds: the game and its board run as a 32-bit machine (WebAssembly made C again), and the
 * host outside it does what C in there can't: stacks, and jumps out of a routine (port/w64/w64_host.c)
 */

#ifndef GUEST_H
#define GUEST_H

#ifdef __wasm__
#include <stddef.h>
#include <stdint.h>

#define W64_HOST(name) __attribute__((import_module("w64"), import_name(#name))) extern

/* the game's coroutine: made with entry, run until it waits, and dropped */
W64_HOST(coro_make) void w64_coro_make(void (*entry)(void*), uint32_t stack);
W64_HOST(coro_drop) void w64_coro_drop(void);
W64_HOST(coro_run) void w64_coro_run(void);
/* from the game: back to the frame's caller. keep: where a load can put it back */
W64_HOST(coro_wait) void w64_coro_wait(int keep);
W64_HOST(coro_waited) int w64_coro_waited(void);
/* the game's stacks, the CPU's own and the machine's, as they are at the wait */
W64_HOST(stack_used) uint32_t w64_stack_used(void);
W64_HOST(stack_save) uint32_t w64_stack_save(void* to);
W64_HOST(stack_load) void w64_stack_load(const void* from, uint32_t n);

/* the machine's pages made read-only or not; a first write there is reported to state_undo_written */
W64_HOST(protect) int w64_protect(void* p, size_t n, int read_only);

W64_HOST(page) uint32_t w64_page(void);        /* the host's page: 4 KB, 16 on an Apple CPU */

/* the sound's stream running dry: outside, as the device's thread can't run code in here, the last sample of last (2
   channels) is brought down to silence in n steps, and *faded set */
W64_HOST(audio_fade) void w64_audio_fade(void* stream, const int16_t* last, int* faded, int n);

/* fn(arg), and 1 in *thrown if it left by w64_throw */
W64_HOST(try) int w64_try(int (*fn)(uint32_t), uint32_t arg, int* thrown);
W64_HOST(throw) __attribute__((noreturn)) void w64_throw(void);
#endif

#endif

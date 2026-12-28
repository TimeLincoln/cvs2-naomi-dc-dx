/*
 * w64_calls.c  The machine's calls through tables: to the routine itself, or to the adapter for one that takes more or
 * fewer arguments (adapters.h, made by tools/mac/build.py)
 */

#include <string.h>

#include "front_c.h"

#define TYPE_SIZE 32

typedef struct {
    const char *wanted, *is;
    wasm_rt_function_ptr_t f;
} ADAPTER;

void w64_trap(wasm_rt_trap_t code);

/* the routine the adapter calls */
static wasm_rt_function_ptr_t to;
#include "adapters.h"

wasm_rt_function_ptr_t w64_routine(const wasm_rt_funcref_t* r, const char* type) {
    static struct {
        wasm_rt_function_ptr_t f, adapter;
        const char* type;
    } seen[1024];
    unsigned at = (unsigned)(((size_t)r->func >> 4 ^ (size_t)type) & 1023);
    size_t i;
    if (r->func == NULL) {
        w64_trap(WASM_RT_TRAP_CALL_INDIRECT);
    }
    if (r->func_type == type || memcmp(r->func_type, type, TYPE_SIZE) == 0) {
        return r->func;
    }
    to = r->func;
    if (seen[at].f == r->func && seen[at].type == type) {
        return seen[at].adapter;
    }
    for (i = 0; i < sizeof adapters / sizeof adapters[0]; i++) {
        if (memcmp(adapters[i].wanted, type, TYPE_SIZE) == 0 && memcmp(adapters[i].is, r->func_type, TYPE_SIZE) == 0) {
            seen[at].f = r->func, seen[at].type = type;
            return seen[at].adapter = adapters[i].f;
        }
    }
    w64_trap(WASM_RT_TRAP_CALL_INDIRECT);
    return NULL;
}

/*
 * game_thread.c  The game on a thread of its own (game_thread.h).
 */

#include "game_thread.h"

#ifdef CVS2_GAME_THREAD
#include <SDL3/SDL.h>

#include "diag.h"
#include "naomi_host.h"

static SDL_Thread* thread;
static SDL_Mutex* lock;
static SDL_Condition* moved;        /* a call, a main_call, one done, or work for the serve */
static SDL_ThreadID game_id;
static int quitting;
static void (*call_fn)(void*);      /* the call for the game thread, NULL none */
static void* call_arg;
static int call_done;
static void (*main_fn)(void*);      /* the game thread's for the main thread, NULL none */
static void* main_arg;
static int main_done;
static int woken;
static int (*serve)(int jobs_only);

static int game_main(void* arg) {
    (void)arg;
    diag_game_thread();
    SDL_LockMutex(lock);
    game_id = SDL_GetCurrentThreadID();     /* by the thread itself: SDL_GetThreadID may not have it yet */
    SDL_BroadcastCondition(moved);
    for (;;) {
        while (call_fn == NULL && !quitting) {
            SDL_WaitCondition(moved, lock);
        }
        if (quitting) {
            break;
        }
        {
            void (*fn)(void*) = call_fn;
            void* a = call_arg;
            SDL_UnlockMutex(lock);
            fn(a);
            SDL_LockMutex(lock);
        }
        call_fn = NULL;
        call_done = 1;
        SDL_BroadcastCondition(moved);
    }
    SDL_UnlockMutex(lock);
    return 0;
}

int game_thread_start(void) {
    SDL_PropertiesID p;
    if (thread != NULL) {
        return 1;
    }
    lock = SDL_CreateMutex();
    moved = SDL_CreateCondition();
    if (lock == NULL || moved == NULL) {
        host_log("game thread: not made (%s)", SDL_GetError());
        return 0;
    }
    p = SDL_CreateProperties();
    SDL_SetPointerProperty(p, SDL_PROP_THREAD_CREATE_ENTRY_FUNCTION_POINTER, (void*)game_main);
    SDL_SetStringProperty(p, SDL_PROP_THREAD_CREATE_NAME_STRING, "game");
    SDL_SetNumberProperty(p, SDL_PROP_THREAD_CREATE_STACKSIZE_NUMBER, 16 << 20);    /* the host's side: loading, menus' */
    thread = SDL_CreateThreadWithProperties(p);
    SDL_DestroyProperties(p);
    if (thread == NULL) {
        host_log("game thread: not made (%s)", SDL_GetError());
        return 0;
    }
    SDL_LockMutex(lock);
    while (game_id == 0) {
        SDL_WaitCondition(moved, lock);
    }
    SDL_UnlockMutex(lock);
    host_log("game thread: the game runs on a thread of its own, the main thread shows its pictures");
    return 1;
}

void game_thread_stop(void) {
    if (thread == NULL) {
        return;
    }
    SDL_LockMutex(lock);
    quitting = 1;
    SDL_BroadcastCondition(moved);
    SDL_UnlockMutex(lock);
    SDL_WaitThread(thread, NULL);
    thread = NULL;
}

int game_thread_on(void) {
    return thread != NULL;
}

int on_game_thread(void) {
    return thread != NULL && SDL_GetCurrentThreadID() == game_id;
}

void game_thread_serve(int (*fn)(int jobs_only)) {
    serve = fn;
}

void game_thread_wake(void) {
    if (thread == NULL) {
        return;
    }
    SDL_LockMutex(lock);
    woken = 1;
    SDL_BroadcastCondition(moved);
    SDL_UnlockMutex(lock);
}

void game_call(void (*fn)(void*), void* arg) {
    if (thread == NULL || on_game_thread()) {
        fn(arg);
        return;
    }
    SDL_LockMutex(lock);
    call_fn = fn;
    call_arg = arg;
    call_done = 0;
    SDL_BroadcastCondition(moved);
    for (;;) {
        if (main_fn != NULL) {
            void (*m)(void*) = main_fn;
            void* a = main_arg;
            main_fn = NULL;
            SDL_UnlockMutex(lock);
            m(a);
            SDL_LockMutex(lock);
            main_done = 1;
            SDL_BroadcastCondition(moved);
            continue;
        }
        if (call_done) {
            /* over: what it handed over and wasn't yet seen to, then back */
            while (serve != NULL) {
                int did;
                SDL_UnlockMutex(lock);
                did = serve(1);
                SDL_LockMutex(lock);
                if (did != 1) {
                    break;
                }
            }
            break;
        }
        if (serve != NULL) {
            int did;
            woken = 0;
            SDL_UnlockMutex(lock);
            did = serve(0);
            SDL_LockMutex(lock);
            if (did) {
                continue;
            }
        }
        if (!woken && main_fn == NULL) {
            /* a millisecond at most: the events are pumped meanwhile, for EARLY FRAME's look at them */
            SDL_WaitConditionTimeout(moved, lock, 1);
            if (!call_done && main_fn == NULL && !woken) {
                SDL_UnlockMutex(lock);
                SDL_PumpEvents();
                SDL_LockMutex(lock);
            }
        }
    }
    SDL_UnlockMutex(lock);
}

void main_call(void (*fn)(void*), void* arg) {
    if (thread == NULL || !on_game_thread()) {
        fn(arg);
        return;
    }
    SDL_LockMutex(lock);
    main_fn = fn;
    main_arg = arg;
    main_done = 0;
    SDL_BroadcastCondition(moved);
    while (!main_done) {
        SDL_WaitCondition(moved, lock);
    }
    SDL_UnlockMutex(lock);
}

#else
/* no game thread here: each call where it is asked for */
int game_thread_start(void) {
    return 0;
}

void game_thread_stop(void) {
}

int game_thread_on(void) {
    return 0;
}

int on_game_thread(void) {
    return 0;
}

void game_call(void (*fn)(void*), void* arg) {
    fn(arg);
}

void main_call(void (*fn)(void*), void* arg) {
    fn(arg);
}

void game_thread_serve(int (*fn)(int jobs_only)) {
    (void)fn;
}

void game_thread_wake(void) {
}
#endif

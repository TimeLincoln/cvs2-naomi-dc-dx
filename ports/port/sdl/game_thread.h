/*
 * game_thread.h  The game on a thread of its own (PC, SDL3): the main thread keeps the window, its events and every
 * picture shown, as SDL has it, and the game runs beside it. They take turns at the game's state: the main thread
 * hands the game thread a call (a frame, a start, a restart) and serves its own work until the call is over, so
 * the game is never run on two threads at once, and its coroutine (a fiber on Windows) always on the one that made
 * it. While a call runs, the main thread does what the game thread asks of it (main_call) and the shown picture's
 * own work (game_thread_serve's): Cathode's beam, a refresh at a time.
 *
 * Without a game thread (none made, or another front end) each call is made where it is asked for.
 */

#ifndef GAME_THREAD_H
#define GAME_THREAD_H

int game_thread_start(void);    /* 1 made; from the main thread, before the game's first call */
void game_thread_stop(void);
int game_thread_on(void);       /* there is one */
int on_game_thread(void);       /* the caller is it */

/* fn(arg) on the game thread, the main thread serving till it returns; where there is none, at once */
void game_call(void (*fn)(void*), void* arg);
/* fn(arg) on the main thread, the game thread waiting for it; on the main thread, at once */
void main_call(void (*fn)(void*), void* arg);
/* the main thread's own work while a call runs: 1 when it did some (a picture shown), 0 when there was none to do */
void game_thread_serve(int (*fn)(void));
/* from the game thread: the main thread has work for its serve (a picture to show) */
void game_thread_wake(void);

#endif

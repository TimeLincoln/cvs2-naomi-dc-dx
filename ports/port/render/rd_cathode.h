/*
 * rd_cathode.h  Cathode, nativeshvc's slot-mask television (render/cathode), on the SDL GPU renderer's finished frame.
 * rd_gpu.c runs it in place of the retro filters when it is asked for.
 */

#ifndef RD_CATHODE_H
#define RD_CATHODE_H

#include <SDL3/SDL_gpu.h>

typedef struct {
    int lines;          /* the set's scanlines: 240 (a television at 15 kHz, two of the game's rows each) or 480 (the
                           arcade's monitor at 31 kHz); 0 off */
    int w, h;           /* the picture in the window, in its pixels: what Cathode draws */
    float seconds;      /* the game's time from the picture before to this one */
    int hdr;            /* 1: the picture as light (scRGB: 1 the window's white, more above it), into a texture of halves */
    float above;        /* the brightest the window can show, of its white (1 without HDR) */
    int refreshes;      /* the display's refreshes the beam takes to cross the screen; under 2 it doesn't cross it */
} RD_CATHODE;

#ifdef CVS2_CATHODE
bool rd_cathode_init(SDL_GPUDevice* device);
void rd_cathode_quit(void);
/* the frame (frame_w by frame_h, R8G8B8A8, the game's picture; frame_h a multiple of c->lines) through the set: the
   texture to show at c->w by c->h, or NULL when it can't be made. With c->refreshes 2 or more, the first refresh of the
   beam's crossing */
SDL_GPUTexture* rd_cathode_picture(SDL_GPUCommandBuffer* cmd, SDL_GPUTexture* frame, int frame_w, int frame_h,
                                   const RD_CATHODE* c);
/* the next refresh of the crossing rd_cathode_picture began, of the same picture: NULL when it has none left */
SDL_GPUTexture* rd_cathode_refresh(SDL_GPUCommandBuffer* cmd);
/* the picture the beam crossed last, all of the crossing's light at once and steady (rr_scan.h's last refresh), for a
   window that shows it on: NULL when there's none, or it has been drawn already */
SDL_GPUTexture* rd_cathode_still(SDL_GPUCommandBuffer* cmd);
/* the picture after the next one has nothing on the phosphor (the set was off, or showed something else) */
void rd_cathode_forget(void);
#else
/* the PC's alone (Windows, x86 Linux: CVS2_CATHODE); elsewhere none, and the menu's row is off */
static inline bool rd_cathode_init(SDL_GPUDevice* device) {
    (void)device;
    return false;
}
static inline void rd_cathode_quit(void) {
}
static inline SDL_GPUTexture* rd_cathode_picture(SDL_GPUCommandBuffer* cmd, SDL_GPUTexture* frame, int frame_w, int frame_h,
                                                 const RD_CATHODE* c) {
    (void)cmd, (void)frame, (void)frame_w, (void)frame_h, (void)c;
    return NULL;
}
static inline SDL_GPUTexture* rd_cathode_refresh(SDL_GPUCommandBuffer* cmd) {
    (void)cmd;
    return NULL;
}
static inline SDL_GPUTexture* rd_cathode_still(SDL_GPUCommandBuffer* cmd) {
    (void)cmd;
    return NULL;
}
static inline void rd_cathode_forget(void) {
}
#endif

#endif

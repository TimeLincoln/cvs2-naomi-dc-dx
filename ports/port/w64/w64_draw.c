/*
 * w64_draw.c  The game's frame drawn outside its machine: its lists read where they are, its textures' addresses made
 * the host's, each checked to be inside the machine's memory first
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "rd.h"
#include "rd_list.h"

/* as the machine lays them out, its pointers 4 bytes */
typedef struct {
    int32_t width, height, format;
    uint32_t texels, serial;
    int32_t levels;
    uint32_t mip[11], twiddled, unpack, unpacked;
    int32_t corner;
} G_TEXTURE;
typedef struct {
    uint8_t b[16];
    uint32_t tex;
    uint16_t palette, pad;
} G_STATE;
_Static_assert(sizeof(G_TEXTURE) == 84 && sizeof(G_STATE) == 24, "the machine's layouts");

/* each of the machine's textures in a place of its own, the same from frame to frame, as the GPU's renderer knows a
   texture by its address */
#define PLACES 16384
static RD_TEXTURE texs[PLACES];
static uint32_t tex_at[PLACES], tex_frame[PLACES], frame_no;
static int used;
static RD_FRAME f;

static int inside(uint64_t at, uint64_t n, uint64_t size) { return at < size && n <= size - at; }

static const RD_TEXTURE* texture(const uint8_t* mem, uint64_t size, uint32_t at) {
    G_TEXTURE g;
    RD_TEXTURE* t;
    int k, bytes;
    unsigned h = (at >> 2) * 2654435761u >> 18;
    if (at == 0 || !inside(at, sizeof g, size)) {
        return NULL;
    }
    while (tex_at[h] != 0 && tex_at[h] != at) {
        h = (h + 1) & (PLACES - 1);
    }
    if (tex_at[h] == at && tex_frame[h] == frame_no) {
        return texs[h].texels != NULL ? &texs[h] : NULL;
    }
    if (tex_at[h] == 0) {
        used++;
    }
    tex_at[h] = at;
    tex_frame[h] = frame_no;
    t = &texs[h];
    memset(t, 0, sizeof *t);
    memcpy(&g, mem + at, sizeof g);
    if (g.width < 1 || g.height < 1 || g.width > 2048 || g.height > 2048 || g.levels < 0 || g.levels > 10) {
        return NULL;
    }
    bytes = g.format == RD_PAL4 || g.format == RD_PAL8 ? 1 : 2;
    if (!inside(g.texels, (uint64_t)g.width * g.height * bytes, size)) {
        return NULL;
    }
    t->width = g.width, t->height = g.height, t->format = g.format, t->serial = g.serial, t->levels = g.levels,
    t->corner = g.corner;
    t->texels = (void*)(mem + g.texels);
    for (k = 1; k <= g.levels; k++) {
        uint64_t w = g.width >> k, hh = g.height >> k;
        if (!inside(g.mip[k], (w ? w : 1) * (hh ? hh : 1) * bytes, size)) {
            t->levels = k - 1;
            break;
        }
        t->mip[k] = mem + g.mip[k];
    }
    return t;
}

/* w: the addresses the guest gives (w64_guest.c's w64_lists) */
int draw_lists(const uint8_t* mem, uint64_t size, const uint32_t* w) {
    int i, k;
    if (used > PLACES * 3 / 4) {
        memset(tex_at, 0, sizeof tex_at);
        used = 0;
    } /* those of long ago */
    frame_no++;
    if (w[6] > RD_MAX_STATES || !inside(w[7], (uint64_t)w[6] * sizeof(G_STATE), size)) {
        return 0;
    }
    for (i = 0; i < RD_LISTS; i++) {
        const RD_TRI* t = (const RD_TRI*)(mem + w[i]);
        if (w[3 + i] > RD_MAX_TRIS || !inside(w[i], (uint64_t)w[3 + i] * sizeof(RD_TRI), size)) {
            return 0;
        }
        for (k = 0; k < (int)w[3 + i]; k++) {
            if (t[k].state >= w[6]) {
                return 0;
            }
        }
        f.tris[i] = (RD_TRI*)t;
        f.ntris[i] = f.room[i] = (int)w[3 + i];
    }
    for (i = 0; i < (int)w[6]; i++) {
        G_STATE g;
        memcpy(&g, mem + w[7] + i * sizeof g, sizeof g);
        memset(&f.states[i], 0, sizeof f.states[i]);
        memcpy(&f.states[i], g.b, 16);
        f.states[i].tex = texture(mem, size, g.tex);
        f.states[i].palette = g.palette;
    }
    f.nstates = (int)w[6];
    memcpy(f.background, mem + w[8], sizeof f.background);
    memcpy(rd_palette, mem + w[9], sizeof rd_palette);
    memcpy(&rd_fog, mem + w[10], sizeof rd_fog);
    rd_palette_serial = w[11];
    f.nputs = f.ngroups = 0;
    rd_frame = &f;
    return 1;
}
void draw_frame(const uint8_t* mem, uint64_t size, const uint32_t* w, uint32_t* out) {
    if (draw_lists(mem, size, w)) {
        rd_end_frame(out, RD_WIDTH);
    }
}

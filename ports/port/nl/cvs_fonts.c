#include <stdio.h>
/*
 * cvs_fonts.c  Text in the game's own lettering (cvs_fonts.h). Each style's letters are cut out of the screens'
 * textures into one of its own: a letter's body is the light, dark or gold pixels in its rectangle, and with it
 * comes what lies within a few pixels round them (its outline and shadow). A style whose letters each have a tile
 * of their own (body 3) is cut as what is drawn in its rectangle, which then holds the whole letter with its outline
 * and shadow (its radius there is only the space left after it).
 */
#include <stdlib.h>
#include <string.h>

#include "cvs_fonts.h"
#include "nl_port.h"
#include "rd.h"

#define KM_RECTANGLE 9      /* nl_tex.c: a texture stored row by row */

typedef struct {
    unsigned char scene, texture;
} Sheet;

typedef struct {
    char c;
    unsigned char sheet, x, y, w, h;    /* the body's rectangle */
    signed char dy;                     /* its top, from the line's baseline */
    unsigned char cap;                  /* a capital's height on that line */
} Glyph;

typedef struct {
    const Glyph* glyph;
    int count, body, radius;
} Style;

#include "cvs_fonts_table.h"

#define ATLAS_W 512
#define GLYPHS_MOST 128
#define SHEET_SLOT 3099     /* the screen's texture being cut from */
#define FIRST_SLOT 3100     /* a slot a style */
#define BOX 80              /* a letter with its margin */

typedef struct {            /* NLsprarg (nl_sprite.c) */
    int32_t sprno;
    float x, y, z;
    float zm_x, zm_y;
    float u0, v0, u1, v1;
    int32_t ang;
    float trnsl;
    int32_t listType;
    int32_t attr;
    int32_t base_color;
    int32_t offset_color;
    int32_t reserved[4];
} Sprite;

typedef struct {
    short x, y, w, h;
} Place;

int nlSprPut(void* arg);

static struct {
    uint16_t* pixels;
    int height;
    Place place[GLYPHS_MOST];
} atlas[CVS_FONT_COUNT];

/* the sheet's texel at (x, y), y down, as ARGB8888; 0 where there is none */
static uint32_t texel(const RD_TEXTURE* t, int x, int y) {
    uint32_t v;
    if (x < 0 || y < 0 || x >= t->width || y >= t->height) {
        return 0;
    }
    v = ((const uint16_t*)t->texels)[(t->height - 1 - y) * t->width + x];
    if (t->format == RD_ARGB4444) {
        return (v >> 12) * 17u << 24 | (v >> 8 & 15) * 17u << 16 | (v >> 4 & 15) * 17u << 8 | (v & 15) * 17u;
    }
    if (t->format == RD_RGB565) {
        return 0xff000000u | (v >> 11) << 19 | (v >> 5 & 63) << 10 | (v & 31) << 3;
    }
    return (v & 0x8000u ? 0xff000000u : 0) | (v >> 10 & 31) << 19 | (v >> 5 & 31) << 11 | (v & 31) << 3;
}

static int is_body(int kind, uint32_t c) {
    int r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
    if (kind == 3) {
        return c >> 24 != 0;    /* a tile's letter: whatever is drawn there, outline and shadow with it */
    }
    if (kind >= 4) {
        kind &= 3;              /* a word's letters: their bodies of this kind, the rest shared out by the nearest */
    }
    if (c >> 24 < 128) {
        return 0;
    }
    return kind == 0 ? r > 160 && g > 160 && b > 160 : kind == 1 ? r < 90 && g < 90 && b < 90 : r > 90 && g > 70 && b < 110;
}

/* the letter's body in own (the rectangle's pixels, margin in), without the corners of the letters beside it */
static void body_of(const RD_TEXTURE* t, const Style* st, const Glyph* g, uint8_t own[BOX][BOX], int margin) {
    static short stack[BOX * BOX][2], found[BOX * BOX][2];
    static uint8_t seen[BOX][BOX];
    int pass, largest = 0, x, y;
    memset(own, 0, BOX * BOX);
    for (pass = 0; pass < 2; pass++) {
        memset(seen, 0, sizeof seen);
        for (y = 0; y < g->h; y++) {
            for (x = 0; x < g->w; x++) {
                int n = 0, count = 0, edge = 0, i;
                if (seen[y][x] || !is_body(st->body, texel(t, g->x + x, g->y + y))) {
                    continue;
                }
                seen[y][x] = 1;
                stack[n][0] = (short)x, stack[n][1] = (short)y, n++;
                while (n > 0) {
                    int px = stack[n - 1][0], py = stack[n - 1][1], dx, dy;
                    n--;
                    found[count][0] = (short)px, found[count][1] = (short)py, count++;
                    edge |= px == 0 || px == g->w - 1;
                    for (dy = -1; dy <= 1; dy++) {
                        for (dx = -1; dx <= 1; dx++) {
                            int qx = px + dx, qy = py + dy;
                            if (qx >= 0 && qy >= 0 && qx < g->w && qy < g->h && !seen[qy][qx] &&
                                is_body(st->body, texel(t, g->x + qx, g->y + qy))) {
                                seen[qy][qx] = 1;
                                stack[n][0] = (short)qx, stack[n][1] = (short)qy, n++;
                            }
                        }
                    }
                }
                if (pass == 0) {
                    largest = count > largest ? count : largest;
                } else if (!edge || count * 4 >= largest) {
                    for (i = 0; i < count; i++) {
                        own[found[i][1] + margin][found[i][0] + margin] = 1;
                    }
                }
            }
        }
    }
    if (st->body >= 4) {
        /* what is drawn round and inside the body (the region is the rectangle and the margin round it) goes to the
           letter whose body is nearest (a body of another letter in the region claims its own), so letters printed into
           one word share no pixel */
        static uint8_t label[BOX][BOX], depth[BOX][BOX];
        static short queue[BOX * BOX][2];
        const int rw = g->w + 2 * margin, rh = g->h + 2 * margin;
        int head = 0, tail = 0;
        if (rw > BOX || rh > BOX) {
            return;
        }
        memset(label, 0, sizeof label);
        memset(depth, 0, sizeof depth);
        for (y = 0; y < rh; y++) {
            for (x = 0; x < rw; x++) {
                if (own[y][x]) {
                    label[y][x] = 1;
                } else if (is_body(st->body, texel(t, g->x + x - margin, g->y + y - margin))) {
                    label[y][x] = 2;
                } else {
                    continue;
                }
                queue[tail][0] = (short)x, queue[tail][1] = (short)y, tail++;
            }
        }
        while (head < tail) {
            int px = queue[head][0], py = queue[head][1], dx, dy;
            head++;
            if ((st->body & 16) && depth[py][px] >= margin) {
                continue;       /* a style whose sheet is a plain page: only the outline's width */
            }
            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    int qx = px + dx, qy = py + dy;
                    if (qx >= 0 && qy >= 0 && qx < rw && qy < rh && !label[qy][qx] &&
                        texel(t, g->x + qx - margin, g->y + qy - margin) >> 24 != 0) {
                        label[qy][qx] = label[py][px];
                        depth[qy][qx] = (uint8_t)(depth[py][px] + 1);
                        queue[tail][0] = (short)qx, queue[tail][1] = (short)qy, tail++;
                    }
                }
            }
        }
        for (y = 0; y < rh; y++) {
            for (x = 0; x < rw; x++) {
                own[y][x] = label[y][x] == 1;
            }
        }
    }
}

static int build(int style, void (*read)(int, int, int)) {
    const Style* st = &STYLES[style];
    const int r = st->body == 3 ? 0 : st->radius, count = st->count < GLYPHS_MOST ? st->count : GLYPHS_MOST;
    static uint8_t own[BOX][BOX];
    int i, x = 0, y = 0, row = 0, height = 8, s;
    uint16_t* out;
    /* shelves */
    for (i = 0; i < count; i++) {
        Place* p = &atlas[style].place[i];
        p->w = (short)(st->glyph[i].w + 2 * r);
        p->h = (short)(st->glyph[i].h + 2 * r);
        if (p->w > BOX || p->h > BOX) {
            p->w = p->h = 0;
            continue;
        }
        if (x + p->w > ATLAS_W) {
            x = 0, y += row, row = 0;
        }
        p->x = (short)x, p->y = (short)y;
        x += p->w + 1;
        row = p->h + 1 > row ? p->h + 1 : row;
    }
    while (height < y + row) {
        height *= 2;
    }
    if ((out = calloc((size_t)ATLAS_W * height, 2)) == NULL) {
        return 0;
    }
    for (s = 0; s < (int)(sizeof SHEETS / sizeof SHEETS[0]); s++) {
        const NL_TEX* sheet = &nl_tex[SHEET_SLOT];
        for (i = 0; i < count && st->glyph[i].sheet != s; i++) {
        }
        if (i == count) {
            continue;
        }
        nl_tex_free(&nl_tex[SHEET_SLOT]);
        read(SHEETS[s].scene, SHEETS[s].texture, SHEET_SLOT);
        if (!sheet->loaded || sheet->later != 0 || sheet->tex.unpack != NULL || sheet->tex.format > RD_ARGB4444) {
            free(out);
            return 0;
        }
        for (; i < count; i++) {
            const Glyph* g = &st->glyph[i];
            const Place* p = &atlas[style].place[i];
            int px, py;
            if (g->sheet != s || p->w == 0) {
                continue;
            }
            body_of(&sheet->tex, st, g, own, r);
            for (py = 0; py < p->h; py++) {
                for (px = 0; px < p->w; px++) {
                    uint32_t c = texel(&sheet->tex, g->x + px - r, g->y + py - r);
                    int dx, dy, near = own[py][px];
                    if (near && (st->body & 8) && st->body >= 4) {
                        /* a dithered sheet: each colour the weighted mean of its 3 by 3 round it (a checkerboard's
                           drops out of it), its own coverage kept */
                        static const int wt[3] = { 1, 2, 1 };
                        int sr = 0, sg = 0, sb = 0, sw = 0;
                        for (dy = -1; dy <= 1; dy++) {
                            for (dx = -1; dx <= 1; dx++) {
                                uint32_t q = texel(&sheet->tex, g->x + px - r + dx, g->y + py - r + dy);
                                int w2 = wt[dx + 1] * wt[dy + 1];
                                if (q >> 24) {
                                    sr += (int)(q >> 16 & 255) * w2, sg += (int)(q >> 8 & 255) * w2, sb += (int)(q & 255) * w2;
                                    sw += w2;
                                }
                            }
                        }
                        if (sw) {
                            c = (c & 0xff000000u) | (uint32_t)(sr / sw) << 16 | (uint32_t)(sg / sw) << 8 | (uint32_t)(sb / sw);
                        }
                    }
                    if (!near && is_body(st->body, c)) {
                        continue;       /* another letter's */
                    }
                    for (dy = -r; dy <= r && !near && st->body < 4; dy++) {
                        for (dx = -r; dx <= r && !near; dx++) {
                            near = px + dx >= 0 && py + dy >= 0 && px + dx < p->w && py + dy < p->h &&
                                   dx * dx + dy * dy <= r * r + 1 && own[py + dy][px + dx];
                        }
                    }
                    if (near) {
                        out[(height - 1 - (p->y + py)) * ATLAS_W + p->x + px] =
                            (uint16_t)((c >> 28) << 12 | (c >> 20 & 15) << 8 | (c >> 12 & 15) << 4 | (c >> 4 & 15));
                    }
                }
            }
        }
    }
    nl_tex_free(&nl_tex[SHEET_SLOT]);
    atlas[style].pixels = out;
    atlas[style].height = height;
    return 1;
}

/* the style's texture, uploaded if the game has freed it */
static int upload(int style) {
    int slot = FIRST_SLOT + style;
    NLthd thd;
    if (atlas[style].pixels == NULL) {
        return -1;
    }
    if (nl_tex[slot].loaded) {
        return slot;
    }
    memset(&thd, 0, sizeof thd);
    thd.width = ATLAS_W;
    thd.height = (int16_t)atlas[style].height;
    thd.type = KM_RECTANGLE << 8 | RD_ARGB4444;
    thd.address = atlas[style].pixels;
    return nl_tex_load(&nl_tex[slot], &thd) ? slot : -1;
}

void host_style_build(int style, void (*read)(int scene, int texture, int slot)) {
    if (style >= 0 && style < CVS_FONT_COUNT && atlas[style].pixels == NULL) {
        build(style, read);
    }
}

static int find(const Style* st, char c) {
    char other = c >= 'a' && c <= 'z' ? (char)(c - 32) : c >= 'A' && c <= 'Z' ? (char)(c + 32) : 0;
    int i, second = -1;
    for (i = 0; i < st->count; i++) {
        if (st->glyph[i].c == c) {
            return i;
        }
        if (other && st->glyph[i].c == other) {
            second = i;
        }
    }
    return second;
}

static float line(int style, float x, float y, float z, const char* str, float height, unsigned argb, int draw) {
    const float at = x;
    const Style* st;
    int slot;
    if (style < 0 || style >= CVS_FONT_COUNT) {
        return 0.0f;
    }
    st = &STYLES[style];
    slot = draw ? upload(style) : -1;
    for (; *str; str++) {
        int i = *str == ' ' ? -1 : find(st, *str);
        const Glyph* g;
        const Place* p;
        float k;
        if (i < 0 || i >= GLYPHS_MOST) {
            x += 0.45f * height;
            continue;
        }
        g = &st->glyph[i];
        p = &atlas[style].place[i];
        k = height / g->cap;
        if (slot >= 0 && p->w != 0) {
            Sprite a;
            memset(&a, 0, sizeof a);
            a.sprno = slot;
            a.x = x - ( st->body == 3 ? 0 : st->radius ) * k;
            a.y = y + height + (g->dy - ( st->body == 3 ? 0 : st->radius )) * k;
            a.z = z;
            a.u0 = (float)p->x / ATLAS_W;
            a.v0 = (float)p->y / atlas[style].height;
            a.u1 = (float)(p->x + p->w) / ATLAS_W;
            a.v1 = (float)(p->y + p->h) / atlas[style].height;
            a.zm_x = (float)p->w / ATLAS_W * k;
            a.zm_y = (float)p->h / atlas[style].height * k;
            a.trnsl = 1.0f;
            a.listType = -1;
            a.attr = 0x0005 | 0x1000 | 0x20000;    /* left and top, bilinear, coloured */
            a.base_color = (int32_t)argb;
            nlSprPut(&a);
        }
        x += (g->w + st->radius + 0.5f) * k;
    }
    return x - at;
}

float host_style_text(int style, float x, float y, float z, const char* str, float height, unsigned argb) {
    return line(style, x, y, z, str, height, argb, 1);
}

float host_style_width(int style, const char* str, float height) {
    return line(style, 0.0f, 0.0f, 0.0f, str, height, 0, 0);
}

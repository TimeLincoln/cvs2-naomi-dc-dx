/*
 * cvs_fonts.c  Text in the game's own lettering (cvs_fonts.h). Each style's letters are cut out of the screens'
 * textures into one of its own. What is read from a sheet is each texel's ink, how much of it the letter covers: its
 * edges are smooth there. The letter takes the ink in and round its rectangle that is nearer its own strokes than
 * another letter's. It is then drawn at the atlas's size, a capital about CAP texels, in the style's colour, with the
 * style's outline or shadow drawn round it here: the ones printed on a sheet run into the letters beside them.
 * Only HOLLOW, whose letters each have a tile of their own and glow, is copied as it is.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cvs_fonts.h"
#include "nl_port.h"
#include "rd.h"

#define KM_RECTANGLE 9      /* nl_tex.c: a texture stored row by row */

typedef struct {
    unsigned char scene, texture, ink;
    short full;
    unsigned char stroke;   /* ink this strong is a stroke, which tells one letter from the next */
} Sheet;

typedef struct {
    char c;
    unsigned char sheet, x, y, w, h;    /* its rectangle, the edges' faint texels in it */
    signed char dy;                     /* its top, from the line's baseline */
    unsigned char cap;                  /* a capital's height on that line */
    unsigned char more;                 /* percent its ink is read stronger by, and only in its rectangle: a thin stroke
                                           printed across two texels is faint in both */
    unsigned char times, step, bar, out;    /* a numeral of I's (0: a letter): how many, the texels from one to the next, the
                                           rows at the top and foot that are bars joining them, and how far those stick
                                           out each side. x and y are its one I's, w all of it */
} Glyph;

/* what of a texel is the letter's */
enum {
    INK_TILE,       /* the rectangle copied as it is */
    INK_ALPHA,      /* its alpha, full where the letter is solid */
    INK_LIGHT,      /* its white: the shadow is black */
    INK_DARK,       /* its dark, on a white page, in a white outline, or on yellow (which is keyed out: the yellow left
                       in an edge texel is how much of it the letter doesn't cover) */
    INK_KEY         /* its light over the key it is printed on */
};

typedef struct {
    const Glyph* glyph;
    int count;
    uint16_t body, edge;    /* 0xRGB */
    int round, right, down; /* hundredths of a capital's height: the edge's width all round (0 and no shadow: none),
                               and how far it is drawn out to the right and down */
    int gap;                /* hundredths too: the space after a letter */
    const signed char (*kern)[26];  /* the space between two capitals, or NULL: gap */
    int spread;             /* and what this style adds to it */
} Style;

#include "cvs_fonts_table.h"

#define ATLAS_W 512
#define GLYPHS_MOST 128
#define SHEET_SLOT 3099     /* the screen's texture being cut from */
#define FIRST_SLOT 3100     /* a slot a style */
#define MARGIN 4            /* looked at round a rectangle: enough of the letters beside it to tell them */
#define BOX 80              /* a letter's rectangle with that */
#define CAP 36              /* a small letter is drawn this high in the atlas; a larger one is kept as it is */
#define CELL 112            /* a letter in the atlas */
#define SHARP 1.3f          /* how steep an edge enlarged is made */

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
    short x, y, w, h;       /* in the atlas */
    short left, top;        /* the atlas's texels before the rectangle */
    float size;             /* the atlas's texels to one of the sheet's */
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

static int clamped(int v) {
    return v < 0 ? 0 : v > 255 ? 255 : v;
}

/* how much of the texel at (x, y) is the letter's, 0 to 255 */
static int ink_of(const RD_TEXTURE* t, const Sheet* sh, int x, int y) {
    const uint32_t c = texel(t, x, y);
    const int a = c >> 24, r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
    int key;
    switch (sh->ink) {
    case INK_ALPHA:
        return clamped(a * 255 / sh->full);
    case INK_LIGHT:
        return (r < g ? r < b ? r : b : g < b ? g : b) * a / 255;
    case INK_DARK:
        /* a clear texel is an edge's faintest, yellow, or nothing */
        return a == 0 && (b > 60 || r < 100) ? 0 : clamped((248 - r) * 255 / 240 * 255 / sh->full);
    case INK_KEY:
        key = 108 - 5 * (y & 15);       /* a key is 16 texels, darker down */
        return clamped((r - key) * 255 / (248 - key));
    default:
        return a;
    }
}

/* the one I of a numeral's */
static int one_wide(const Glyph* g) {
    return g->times ? g->w - (g->times - 1) * g->step - 2 * g->out : g->w;
}

/* the letter's ink (its rectangle and MARGIN round it): the strokes mostly in the rectangle are its own, and each
   fainter texel goes to the strokes it runs down from, so that letters printed touching share none */
static void cut(const RD_TEXTURE* t, const Glyph* g, uint8_t ink[BOX][BOX]) {
    const Sheet* sh = &SHEETS[g->sheet];
    static uint8_t mine[BOX][BOX];      /* 1 the letter's, 2 another's */
    static short stack[BOX * BOX][2], found[BOX * BOX][2];
    const int w = one_wide(g) + 2 * MARGIN, h = g->h + 2 * MARGIN;
    int x, y, dx, dy, level, i;
    memset(ink, 0, BOX * BOX);
    memset(mine, 0, sizeof mine);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const int in = x >= MARGIN && y >= MARGIN && x < w - MARGIN && y < h - MARGIN;
            const int v = g->more && !in ? 0 : ink_of(t, sh, g->x + x - MARGIN, g->y + y - MARGIN);
            ink[y][x] = (uint8_t)clamped(v * (100 + g->more) / 100);
        }
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            int n = 0, count = 0, inside = 0;
            if (mine[y][x] || ink[y][x] < sh->stroke) {
                continue;
            }
            mine[y][x] = 2;
            stack[n][0] = (short)x, stack[n][1] = (short)y, n++;
            while (n > 0) {
                const int px = stack[n - 1][0], py = stack[n - 1][1];
                n--;
                found[count][0] = (short)px, found[count][1] = (short)py, count++;
                inside += px >= MARGIN && py >= MARGIN && px < w - MARGIN && py < h - MARGIN;
                for (dy = -1; dy <= 1; dy++) {
                    for (dx = -1; dx <= 1; dx++) {
                        const int qx = px + dx, qy = py + dy;
                        if (qx >= 0 && qy >= 0 && qx < w && qy < h && !mine[qy][qx] && ink[qy][qx] >= sh->stroke) {
                            mine[qy][qx] = 2;
                            stack[n][0] = (short)qx, stack[n][1] = (short)qy, n++;
                        }
                    }
                }
            }
            for (i = 0; i < count && inside * 2 > count; i++) {
                mine[found[i][1]][found[i][0]] = 1;
            }
        }
    }
    for (level = sh->stroke; level > 0; level -= 16) {
        int more = 1;
        while (more) {
            more = 0;
            for (y = 0; y < h; y++) {
                for (x = 0; x < w; x++) {
                    int best = 0, whose = 0;
                    if (mine[y][x] || ink[y][x] < level) {
                        continue;
                    }
                    for (dy = -1; dy <= 1; dy++) {
                        for (dx = -1; dx <= 1; dx++) {
                            const int qx = x + dx, qy = y + dy;
                            if (qx >= 0 && qy >= 0 && qx < w && qy < h && mine[qy][qx] && ink[qy][qx] > best) {
                                best = ink[qy][qx], whose = mine[qy][qx];
                            }
                        }
                    }
                    if (whose) {
                        mine[y][x] = (uint8_t)whose;
                        more = 1;
                    }
                }
            }
        }
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            /* its rectangle holds it but for a faint texel beyond */
            if (mine[y][x] != 1 || x < MARGIN - 1 || y < MARGIN - 1 || x > w - MARGIN || y > h - MARGIN) {
                ink[y][x] = 0;
            }
        }
    }
}

/* a numeral out of its one I: as many as it has, side by side, and the bars across their serifs */
static void join(const Glyph* g, uint8_t ink[BOX][BOX]) {
    const int w = one_wide(g) + 2 * MARGIN;
    int x, y, i;
    for (y = 0; y < g->h + 2 * MARGIN; y++) {
        const int row = y - MARGIN, barred = (row >= 0 && row < g->bar) || (row >= g->h - g->bar && row < g->h);
        uint8_t one[BOX];
        int first = -1, last = -1;
        memcpy(one, ink[y], sizeof one);
        memset(ink[y], 0, sizeof one);
        for (x = 0; x < w; x++) {
            for (i = 0; i < g->times; i++) {
                uint8_t* to = &ink[y][x + g->out + i * g->step];
                *to = one[x] > *to ? one[x] : *to;
            }
            if (one[x] >= 192) {
                first = first < 0 ? x : first;
                last = x;
            }
        }
        for (x = first; barred && first >= 0 && x <= last + (g->times - 1) * g->step + 2 * g->out; x++) {
            ink[y][x] = 255;
        }
    }
}

/* a cubic between a smoothing and an exact one (Mitchell's, B 0.6 and C 0.2): corners stay square, and slants don't
   show the sheet's steps */
static float cubic(float x) {
    x = fabsf(x);
    return x < 1.0f ? (0.9000f * x - 1.6000f) * x * x + 0.8000f
         : x < 2.0f ? ((1.6000f - 0.3000f * x) * x - 2.8000f) * x + 1.6000f : 0.0f;
}

/* the weights of the four texels round a place f past the second */
static void weights(float f, float k[4]) {
    k[0] = cubic(f + 1.0f), k[1] = cubic(f), k[2] = cubic(1.0f - f), k[3] = cubic(2.0f - f);
}

/* the ink at the atlas's size, 0 to 1: a letter kept as it is copied, a smaller one drawn larger without the steps of
   its slants, its edge then brought back to about a texel's width */
static void enlarge(uint8_t ink[BOX][BOX], const Place* p, float big[CELL][CELL]) {
    int x, y, i, j;
    for (y = 0; y < p->h; y++) {
        const float fy = ((float)(y - p->top) + 0.5f) / p->size - 0.5f + MARGIN;
        const int iy = (int)floorf(fy);
        float ky[4];
        weights(fy - (float)iy, ky);
        for (x = 0; x < p->w; x++) {
            const float fx = ((float)(x - p->left) + 0.5f) / p->size - 0.5f + MARGIN;
            const int ix = (int)floorf(fx);
            float kx[4], v = 0.0f;
            if (p->size == 1.0f) {
                big[y][x] = ix >= 0 && iy >= 0 && ix < BOX && iy < BOX ? (float)ink[iy][ix] / 255.0f : 0.0f;
                continue;
            }
            weights(fx - (float)ix, kx);
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 4; i++) {
                    const int qx = ix + i - 1, qy = iy + j - 1;
                    if (qx >= 0 && qy >= 0 && qx < BOX && qy < BOX) {
                        v += kx[i] * ky[j] * (float)ink[qy][qx];
                    }
                }
            }
            v = (v / 255.0f - 0.5f) * SHARP * p->size + 0.5f;
            big[y][x] = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
        }
    }
}

/* the style's edge, in the atlas's texels for a letter whose capitals are cap high there */
static float edge_of(int hundredths, float cap) {
    return (float)hundredths * cap / 100.0f;
}

/* the letter's shape spread by the edge's width all round, and drawn out to the right and down */
static void spread(const Style* st, const Glyph* g, const Place* p, float big[CELL][CELL], float out[CELL][CELL]) {
    static float swept[CELL][CELL];
    const float cap = (float)g->cap * p->size, r = edge_of(st->round, cap);
    const float right = edge_of(st->right, cap), down = edge_of(st->down, cap);
    const int steps = (int)ceilf(right > down ? right : down), reach = (int)ceilf(r);
    int x, y, i, dx, dy;
    memset(swept, 0, sizeof swept);
    memset(out, 0, sizeof swept);
    for (i = 0; i <= steps; i++) {
        const int sx = steps ? (int)(right * (float)i / (float)steps + 0.5f) : 0;
        const int sy = steps ? (int)(down * (float)i / (float)steps + 0.5f) : 0;
        for (y = sy; y < p->h; y++) {
            for (x = sx; x < p->w; x++) {
                swept[y][x] = big[y - sy][x - sx] > swept[y][x] ? big[y - sy][x - sx] : swept[y][x];
            }
        }
    }
    for (dy = -reach; dy <= reach; dy++) {
        for (dx = -reach; dx <= reach; dx++) {
            float k = r + 1.0f - sqrtf((float)(dx * dx + dy * dy));
            if (k <= 0.0f) {
                continue;
            }
            k = k > 1.0f ? 1.0f : k;
            for (y = dy > 0 ? dy : 0; y < p->h && y - dy < p->h; y++) {
                for (x = dx > 0 ? dx : 0; x < p->w && x - dx < p->w; x++) {
                    const float v = k * swept[y - dy][x - dx];
                    out[y][x] = v > out[y][x] ? v : out[y][x];
                }
            }
        }
    }
}

/* the letter's cell: its place in the atlas is given, its size and edge made here */
static void measure(const Style* st, const Glyph* g, Place* p) {
    float cap, r;
    memset(p, 0, sizeof *p);
    p->size = SHEETS[g->sheet].ink == INK_TILE || g->cap >= CAP ? 1.0f : (float)CAP / (float)g->cap;
    if (SHEETS[g->sheet].ink == INK_TILE) {
        p->w = g->w, p->h = g->h;
    } else {
        cap = (float)g->cap * p->size;
        r = edge_of(st->round, cap);
        p->left = p->top = (short)(ceilf(p->size) + ceilf(r) + 1.0f);
        p->w = (short)(2.0f * p->left + ceilf((float)g->w * p->size + edge_of(st->right, cap)));
        p->h = (short)(2.0f * p->top + ceilf((float)g->h * p->size + edge_of(st->down, cap)));
    }
    if (p->w > CELL || p->h > CELL || g->w + 2 * MARGIN > BOX || g->h + 2 * MARGIN > BOX) {
        p->w = p->h = 0;
    }
}

/* the letter into its cell. A clear texel has the colour beside it too, for the filter to blend with */
static void draw(const RD_TEXTURE* t, const Style* st, const Glyph* g, const Place* p, uint16_t* out, int height) {
    static uint8_t ink[BOX][BOX];
    static float big[CELL][CELL], edge[CELL][CELL];
    const int edged = st->round || st->right || st->down;
    int x, y, i;
    if (SHEETS[g->sheet].ink != INK_TILE) {
        cut(t, g, ink);
        if (g->times) {
            join(g, ink);
        }
        enlarge(ink, p, big);
        if (edged) {
            spread(st, g, p, big, edge);
        }
    }
    for (y = 0; y < p->h; y++) {
        for (x = 0; x < p->w; x++) {
            uint16_t* to = &out[(height - 1 - (p->y + y)) * ATLAS_W + p->x + x];
            if (SHEETS[g->sheet].ink == INK_TILE) {
                const uint32_t c = texel(t, g->x + x, g->y + y);
                *to = (uint16_t)((c >> 28) << 12 | (c >> 20 & 15) << 8 | (c >> 12 & 15) << 4 | (c >> 4 & 15));
            } else if (!edged) {
                *to = (uint16_t)((int)(big[y][x] * 15.0f + 0.5f) << 12 | st->body);
            } else {
                const float in = big[y][x], a = edge[y][x] > in ? edge[y][x] : in;
                int c = (int)(a * 15.0f + 0.5f) << 12;
                for (i = 0; i < 12; i += 4) {
                    c |= (int)((float)(st->body >> i & 15) * in + (float)(st->edge >> i & 15) * (1.0f - in) + 0.5f) << i;
                }
                *to = (uint16_t)c;
            }
        }
    }
}

static int build(int style, void (*read)(int, int, int)) {
    const Style* st = &STYLES[style];
    const int count = st->count < GLYPHS_MOST ? st->count : GLYPHS_MOST;
    int i, x = 0, y = 0, row = 0, height = 8, s;
    uint16_t* out;
    /* shelves */
    for (i = 0; i < count; i++) {
        Place* p = &atlas[style].place[i];
        measure(st, &st->glyph[i], p);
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
            if (st->glyph[i].sheet == s && atlas[style].place[i].w != 0) {
                draw(&sheet->tex, st, &st->glyph[i], &atlas[style].place[i], out, height);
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

/* the space after letter c, next the letter that follows as the style has it (0 none) */
static int space(const Style* st, char c, char next) {
    if (st->kern != NULL && c >= 'A' && c <= 'Z' && next >= 'A' && next <= 'Z') {
        return st->kern[c - 'A'][next - 'A'] + st->spread;
    }
    return st->gap;
}

float host_turn_at, host_turn_k = 1.0f;

static float line(int style, float x, float y, float z, const char* str, float height, unsigned argb, int draw) {
    const float at = x;
    float after = 0.0f;     /* the space after the last letter, which is not the text's */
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
            after = 0.0f;
            continue;
        }
        g = &st->glyph[i];
        p = &atlas[style].place[i];
        k = height / g->cap;
        if (slot >= 0 && p->w != 0) {
            Sprite a;
            memset(&a, 0, sizeof a);
            a.sprno = slot;
            a.x = host_turn_at + (x - (float)p->left / p->size * k - host_turn_at) * host_turn_k;
            a.y = y + height + ((float)g->dy - (float)p->top / p->size) * k;
            a.z = z;
            a.u0 = (float)p->x / ATLAS_W;
            a.v0 = (float)p->y / atlas[style].height;
            a.u1 = (float)(p->x + p->w) / ATLAS_W;
            a.v1 = (float)(p->y + p->h) / atlas[style].height;
            a.zm_x = (float)p->w / ATLAS_W * k / p->size * host_turn_k;
            a.zm_y = (float)p->h / atlas[style].height * k / p->size;
            a.trnsl = 1.0f;
            a.listType = -1;
            a.attr = 0x0005 | 0x1000 | 0x20000;    /* left and top, bilinear, coloured */
            a.base_color = (int32_t)argb;
            nlSprPut(&a);
        }
        i = str[1] == ' ' || str[1] == 0 ? -1 : find(st, str[1]);
        after = (float)space(st, g->c, i < 0 ? 0 : st->glyph[i].c) * height / 100.0f;
        x += (float)g->w * k + after;
    }
    return x - at - after;
}

float host_style_text(int style, float x, float y, float z, const char* str, float height, unsigned argb) {
    return line(style, x, y, z, str, height, argb, 1);
}

float host_style_width(int style, const char* str, float height) {
    return line(style, 0.0f, 0.0f, 0.0f, str, height, 0, 0);
}

/* ---- the numbers for the fight's "EXn-GROOVE", 1 to 8, as its own EX1's and EX2's are: 8 texels high, greys in a solid
   black edge. PLAIN's digits, the same shapes, averaged down and widened to the EX2's ---- */
#define SMALL_SLOT (FIRST_SLOT + CVS_FONT_COUNT)
#define SMALL_W 16
#define SMALL_H 16
#define SMALL_CAP 8
#define SMALL_TOP 2         /* the capitals' top in the cell */
#define SMALL_WIDE 1.16f
static uint16_t small_pixels[SMALL_H][SMALL_W * 8];
static int small_made;

static void small_make(int n) {
    const Style* st = &STYLES[CVS_FONT_PLAIN];
    const int i = find(st, (char)('1' + n));
    const Glyph* g = &st->glyph[i < 0 ? 0 : i];
    const Place* p = &atlas[CVS_FONT_PLAIN].place[i < 0 ? 0 : i];
    const float down = (float)g->cap * p->size / SMALL_CAP, over = down / SMALL_WIDE;    /* the atlas's texels to one here */
    const float mid = (float)p->left + (float)g->w * p->size / 2.0f;
    float ink[SMALL_H][SMALL_W];
    int x, y, sx, sy, k;
    if (i < 0 || p->w == 0) {
        return;
    }
    for (y = 0; y < SMALL_H; y++) {
        for (x = 0; x < SMALL_W; x++) {
            float sum = 0.0f;
            for (k = 0; k < 64; k++) {      /* 8 by 8 places in the texel */
                sx = (int)floorf(mid + ((float)(x - SMALL_W / 2) + ((float)(k & 7) + 0.5f) / 8.0f) * over);
                sy = (int)floorf((float)p->top + ((float)(y - SMALL_TOP) + ((float)(k >> 3) + 0.5f) / 8.0f) * down);
                if (sx >= 0 && sy >= 0 && sx < p->w && sy < p->h) {
                    sum += (float)(atlas[CVS_FONT_PLAIN].pixels[(atlas[CVS_FONT_PLAIN].height - 1 - (p->y + sy)) * ATLAS_W + p->x + sx] >> 12);
                }
            }
            ink[y][x] = sum / 64.0f;        /* 0 to 15 */
        }
    }
    for (y = 0; y < SMALL_H; y++) {
        for (x = 0; x < SMALL_W; x++) {
            const int v = (int)(ink[y][x] + 0.5f);
            int edge = 0;
            for (k = 0; k < 9; k++) {
                sx = x + k % 3 - 1, sy = y + k / 3 - 1;
                edge |= sx >= 0 && sy >= 0 && sx < SMALL_W && sy < SMALL_H && ink[sy][sx] >= 3.0f;
            }
            small_pixels[SMALL_H - 1 - y][n * SMALL_W + x] = (uint16_t)((edge ? 0xf000 : 0) | v << 8 | v << 4 | v);
        }
    }
}

void host_ex_number(int n, float cx, float y, float z, float wide, float high) {
    Sprite a;
    if (n < 0 || n > 7 || atlas[CVS_FONT_PLAIN].pixels == NULL) {
        return;
    }
    if (!small_made) {
        int i;
        for (i = 0; i < 8; i++) {
            small_make(i);
        }
        small_made = 1;
    }
    if (!nl_tex[SMALL_SLOT].loaded) {       /* not yet, or the game has freed it */
        NLthd thd;
        memset(&thd, 0, sizeof thd);
        thd.width = SMALL_W * 8;
        thd.height = SMALL_H;
        thd.type = KM_RECTANGLE << 8 | RD_ARGB4444;
        thd.address = small_pixels;
        if (!nl_tex_load(&nl_tex[SMALL_SLOT], &thd)) {
            return;
        }
    }
    memset(&a, 0, sizeof a);
    a.sprno = SMALL_SLOT;
    a.x = cx - (float)SMALL_W / 2.0f * wide;
    a.y = y - (float)SMALL_TOP * high;
    a.z = z;
    a.u0 = (float)n / 8.0f;
    a.u1 = (float)(n + 1) / 8.0f;
    a.v1 = 1.0f;
    a.zm_x = wide / 8.0f;
    a.zm_y = high;
    a.trnsl = 1.0f;
    a.listType = -1;
    a.attr = 0x0005 | 0x1000;       /* left and top, bilinear */
    nlSprPut(&a);
}

/* ---- the fight's assist types, I to III, drawn dot for dot at the two sizes shown there: on a waiting teammate's bar, and
   beside the groove's name, where it is no more than two dots taller than the name. White for the caller's colour, in a black
   edge ---- */
#define MARK_SLOT (SMALL_SLOT + 1)
#define MARK_TEX_W 128
#define MARK_TEX_H 64
#define MARK_W 32           /* a cell: a numeral across, a size down */
#define MARK_H 32
#define MARK_EDGE 2         /* the room left for the edge */
typedef struct {
    int rows, stem, gap, bar, lean, edge;     /* the height, a stroke, the space to the next, the rows joining them at the top and foot
                                           (a dot further out each side), the dots it leans right by its top, and its black
                                           edge's */
} Mark;
static const Mark MARKS[2] = { { 9, 2, 2, 1, 2, 2 }, { 9, 3, 2, 2, 2, 2 } };
/* the fourth cell, at the small size only: the word for a type that can be called again */
#define MARK_OK 3
#define OK_WIDE 14
static const char OK_ART[9][OK_WIDE + 1] = {
    ".####...##..##",
    "######..##..##",
    "##..##..##.##.",
    "##..##..####..",
    "##..##..###...",
    "##..##..####..",
    "##..##..##.##.",
    "######..##..##",
    ".####...##..##",
};
static uint16_t mark_pixels[MARK_TEX_H][MARK_TEX_W];
static int marks_made;

int host_assist_mark_width(int big, int type) {
    const Mark* m = &MARKS[big != 0];
    if (type == MARK_OK) {
        return OK_WIDE + m->lean;
    }
    return 2 + (type + 1) * m->stem + type * m->gap + m->lean;
}

static int mark_dot(const Mark* m, int type, int x, int y) {
    const int lean = y < 0 || y >= m->rows ? 0 : m->lean - y * (m->lean + 1) / m->rows;     /* in even steps */
    const int wide = (type + 1) * m->stem + type * m->gap;
    x -= lean;
    if (type == MARK_OK) {
        return y >= 0 && y < 9 && x >= 0 && x < OK_WIDE && OK_ART[y][x] == '#';
    }
    if (y < 0 || y >= m->rows || x < 0 || x >= wide + 2) {
        return 0;
    }
    if (y < m->bar || y >= m->rows - m->bar) {
        return 1;
    }
    return x >= 1 && x <= wide && (x - 1) % (m->stem + m->gap) < m->stem;
}

static void marks_make(void) {
    int big, type, x, y, dx, dy;
    for (big = 0; big < 2; big++) {
        const int e = MARKS[big].edge;
        for (type = 0; type < (big ? 3 : 4); type++) {
            for (y = 0; y < MARKS[big].rows + 2 * MARK_EDGE; y++) {
                for (x = 0; x < host_assist_mark_width(big, type) + 2 * MARK_EDGE; x++) {
                    int edge = 0;
                    for (dy = -e; dy <= e; dy++) {
                        for (dx = -e; dx <= e; dx++) {
                            edge |= dx * dx + dy * dy <= e * e + 1 &&
                                    mark_dot(&MARKS[big], type, x - MARK_EDGE + dx, y - MARK_EDGE + dy);
                        }
                    }
                    mark_pixels[MARK_TEX_H - 1 - (big * MARK_H + y)][type * MARK_W + x] =
                        mark_dot(&MARKS[big], type, x - MARK_EDGE, y - MARK_EDGE) ? 0xffff : edge ? 0xf000 : 0;
                }
            }
        }
    }
    marks_made = 1;
}

void host_assist_mark(int big, int type, int x, int y, float z, unsigned argb) {
    Sprite a;
    big = big != 0;
    if (type < 0 || type > (big ? 2 : MARK_OK)) {
        return;
    }
    if (!marks_made) {
        marks_make();
    }
    if (!nl_tex[MARK_SLOT].loaded) {        /* not yet, or the game has freed it */
        NLthd thd;
        memset(&thd, 0, sizeof thd);
        thd.width = MARK_TEX_W;
        thd.height = MARK_TEX_H;
        thd.type = KM_RECTANGLE << 8 | RD_ARGB4444;
        thd.address = mark_pixels;
        if (!nl_tex_load(&nl_tex[MARK_SLOT], &thd)) {
            return;
        }
    }
    memset(&a, 0, sizeof a);
    a.sprno = MARK_SLOT;
    a.x = (float)(x - MARK_EDGE);
    a.y = (float)(y - MARK_EDGE);
    a.z = z;
    a.u0 = (float)(type * MARK_W) / MARK_TEX_W;
    a.u1 = (float)((type + 1) * MARK_W) / MARK_TEX_W;
    a.v0 = (float)(big * MARK_H) / MARK_TEX_H;
    a.v1 = (float)((big + 1) * MARK_H) / MARK_TEX_H;
    a.zm_x = (float)MARK_W / MARK_TEX_W;
    a.zm_y = (float)MARK_H / MARK_TEX_H;
    a.trnsl = 1.0f;
    a.listType = -1;
    a.attr = 0x0005 | 0x20000;      /* left and top, coloured, a texel a dot */
    a.base_color = (int32_t)argb;
    nlSprPut(&a);
}

/* ---- the fist of the final stage's command list ---- */
#define FIST_SLOT (MARK_SLOT + 1)
#define FIST_TEX 32
#define FIST_SCENE 23
#define FIST_SHEET 1
#define FIST_X 72           /* a square of the sheet with the fist alone in it, a clear texel or more round it */
#define FIST_Y 231
#define FIST_LOOK 24
static uint16_t fist_pixels[FIST_TEX][FIST_TEX];
static int fist_made;

void host_fist_build(void (*read)(int scene, int texture, int slot)) {
    static uint8_t out[FIST_LOOK][FIST_LOOK], core[FIST_LOOK][FIST_LOOK];    /* clear and joined to the outside; the fist's */
    const RD_TEXTURE* t = &nl_tex[SHEET_SLOT].tex;
    int x, y, dx, dy, more = 1, left = FIST_LOOK, top = FIST_LOOK;
    if (fist_made) {
        return;
    }
    nl_tex_free(&nl_tex[SHEET_SLOT]);
    read(FIST_SCENE, FIST_SHEET, SHEET_SLOT);
    if (!nl_tex[SHEET_SLOT].loaded || nl_tex[SHEET_SLOT].later != 0 || nl_tex[SHEET_SLOT].tex.unpack != NULL ||
        nl_tex[SHEET_SLOT].tex.format > RD_ARGB4444) {
        return;
    }
    memset(out, 0, sizeof out);
    while (more) {
        more = 0;
        for (y = 0; y < FIST_LOOK; y++) {
            for (x = 0; x < FIST_LOOK; x++) {
                if (!out[y][x] && texel(t, FIST_X + x, FIST_Y + y) >> 24 < 128 &&
                    (x == 0 || y == 0 || x == FIST_LOOK - 1 || y == FIST_LOOK - 1 || out[y][x - 1] || out[y][x + 1] ||
                     out[y - 1][x] || out[y + 1][x])) {
                    out[y][x] = 1;
                    more = 1;
                }
            }
        }
    }
    for (y = 0; y < FIST_LOOK; y++) {
        for (x = 0; x < FIST_LOOK; x++) {
            const int rim = x == 0 || y == 0 || x == FIST_LOOK - 1 || y == FIST_LOOK - 1 || out[y][x - 1] || out[y][x + 1] ||
                            out[y - 1][x] || out[y + 1][x];
            core[y][x] = !out[y][x] && !(rim && (texel(t, FIST_X + x, FIST_Y + y) >> 16 & 255) < 110);    /* less its outline */
            if (core[y][x]) {
                left = x < left ? x : left;
                top = y < top ? y : top;
            }
        }
    }
    for (y = 0; y < FIST_SIZE + 2 * MARK_EDGE; y++) {
        for (x = 0; x < FIST_SIZE + 2 * MARK_EDGE; x++) {
            uint16_t v = 0;
            for (dy = -MARK_EDGE; dy <= MARK_EDGE; dy++) {
                for (dx = -MARK_EDGE; dx <= MARK_EDGE; dx++) {
                    const int sx = left + x - MARK_EDGE + dx, sy = top + y - MARK_EDGE + dy;
                    if (dx * dx + dy * dy <= MARK_EDGE * MARK_EDGE + 1 && sx >= 0 && sy >= 0 && sx < FIST_LOOK &&
                        sy < FIST_LOOK && core[sy][sx]) {
                        v = 0xf000;
                    }
                }
            }
            dx = left + x - MARK_EDGE;
            dy = top + y - MARK_EDGE;
            if (dx >= 0 && dy >= 0 && dx < FIST_LOOK && dy < FIST_LOOK && core[dy][dx]) {
                const int g = (int)(texel(t, FIST_X + dx, FIST_Y + dy) >> 20 & 15);
                v = (uint16_t)(0xf000 | g << 8 | g << 4 | g);
            }
            fist_pixels[FIST_TEX - 1 - y][x] = v;
        }
    }
    nl_tex_free(&nl_tex[SHEET_SLOT]);
    fist_made = 1;
}

void host_fist(int x, int y, float z, unsigned argb) {
    Sprite a;
    if (!fist_made) {
        return;
    }
    if (!nl_tex[FIST_SLOT].loaded) {        /* not yet, or the game has freed it */
        NLthd thd;
        memset(&thd, 0, sizeof thd);
        thd.width = FIST_TEX;
        thd.height = FIST_TEX;
        thd.type = KM_RECTANGLE << 8 | RD_ARGB4444;
        thd.address = fist_pixels;
        if (!nl_tex_load(&nl_tex[FIST_SLOT], &thd)) {
            return;
        }
    }
    memset(&a, 0, sizeof a);
    a.sprno = FIST_SLOT;
    a.x = (float)(x - MARK_EDGE);
    a.y = (float)(y - MARK_EDGE);
    a.z = z;
    a.u1 = a.v1 = 1.0f;
    a.zm_x = a.zm_y = 1.0f;
    a.trnsl = 1.0f;
    a.listType = -1;
    a.attr = 0x0005 | 0x20000;      /* left and top, coloured */
    a.base_color = (int32_t)argb;
    nlSprPut(&a);
}

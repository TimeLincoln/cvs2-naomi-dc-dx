/*
 * rd_cathode.c  Cathode (render/cathode: nativeshvc's, by Jeffrey Wilbur, AGPL-3.0) on the SDL GPU renderer's finished
 * frame. Its passes as nativeshvc's src/engine/cathode.c gives them to its scene, for a picture that is already whole:
 *
 *   lines    the frame as the set's scanlines, light from voltage: a texel for each of the raster's samples along a line
 *   glass    the light of each of the picture's 640 dots, then the faceplate's spread along the lines and down them
 *   gun      what the beam lands along each line, and the phosphor's glow from the picture before
 *   glass    all the glass gives back, and the supply's state for the picture's swell
 *   beam     each line's light for each of the window's columns
 *   screen   the lines, the slot mask and the glass at the window's own pixels; or, while the beam crosses the screen
 *            over several refreshes, tube (the same, kept) and scan (one refresh's part of it)
 *
 * Its programs that find dithers in a Super Nintendo's layers have nothing to look at here and are left out.
 */

#include "rd_cathode.h"

#include <string.h>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_mutex.h>

#include "rd_cathode_shaders.h"

enum { TEXTURES = 5 };      /* each program's: nativeshvc's 2, 3, 4, 11 and 12 (cathode_shaders.sh) */
enum { BEYOND = 9 };        /* the rows beam.frag has past the lines, at either end (cathode/mask.glsl) */
enum { SAMPLES = 1920, SAMPLES_LEAST = 1344 };      /* along a line, to a picture height (cathode.c samples_of) */
enum { DOTS = 640 };        /* the game's dots along a line */

typedef struct { float f[8][4]; int32_t i[8][4]; } UNIFORMS;    /* cathode.glsl's D */

enum { P_LINES, P_GLASS, P_GUN, P_BEAM, P_SCREEN, P_SCREEN_HDR, P_TUBE, P_SCAN, P_SCAN_HDR, PIPES };

static SDL_GPUDevice* dev;
static SDL_GPUShader *vert, *frag[7];
static SDL_GPUGraphicsPipeline* pipe[PIPES];
static SDL_GPUSampler* filtered;
static SDL_GPUTexture* none;        /* a black texel, for what a program is given nothing in */

/* the targets: the lines; the dots' light, the glass along the lines and down them; the phosphor, two each (gun.frag's
   two) for this picture and the one before; the glass's sum, this picture's and the one before's; beam.frag's three; and
   the window's picture */
static SDL_GPUTexture *lines_t, *near_t, *across_t, *spread_t, *phosphor_t[2][2], *glass_t[2], *beam_t[3], *out_t;
static int wide, lines, dots, out_w, out_h, out_hdr;     /* the sizes they were made at */
static int turn;                    /* which of the two phosphor and glass targets is this picture's */
static int kept;                    /* the picture before is on them, at these sizes */
static UNIFORMS base;               /* what every pass of this picture is given */

/* The beam (rr_scan.h's, on a front end where the picture is drawn on one thread and shown on another): each picture's
   tube light (tube.frag, in halves) is kept in one of KEEPS sets, and the thread that shows the pictures crosses the
   screen with the newest one, a refresh at a time (scan.frag), into scan_t. A crossing reads two sets, its picture's
   and the one before's, so a third is always free to draw into; one drawn and not yet shown may be drawn over by a
   newer. The sets' states are under `held`; the crossing is the showing thread's alone, and the rest the drawing one's */
enum { KEEPS = 3 };
enum { K_FREE, K_DRAWING, K_DRAWN, K_SHOWN };
static struct {
    SDL_GPUTexture* tube[2];
    int state, w, h, hdr, tube_h, refreshes;
    unsigned no;                    /* in the order drawn */
    UNIFORMS base;
} keeps[KEEPS];
static SDL_Mutex* held;
static unsigned drawn_no;
static int drawing = -1;            /* the set this picture's tube went into, published as it is submitted */
static int beamed;                  /* the last picture made a set */
static struct { int now, was, over, at; } cross = { -1, -1, 0, 0 };
static SDL_GPUTexture* scan_t;
static int scan_w, scan_h, scan_hdr;

static SDL_GPUShader* make_shader(const unsigned char* code, size_t size, SDL_GPUShaderStage stage, int samplers,
                                  int uniforms) {
    SDL_GPUShaderCreateInfo ci;
    memset(&ci, 0, sizeof ci);
    ci.code = code;
    ci.code_size = size;
    ci.entrypoint = "main";
    ci.format = SDL_GPU_SHADERFORMAT_SPIRV;
    ci.stage = stage;
    ci.num_samplers = (Uint32)samplers;
    ci.num_uniform_buffers = (Uint32)uniforms;
    return SDL_CreateGPUShader(dev, &ci);
}

static SDL_GPUGraphicsPipeline* make_pipe(SDL_GPUShader* fragment, SDL_GPUTextureFormat format, int targets) {
    SDL_GPUGraphicsPipelineCreateInfo ci;
    SDL_GPUColorTargetDescription ct[3];
    int i;
    memset(&ci, 0, sizeof ci);
    memset(ct, 0, sizeof ct);
    ci.vertex_shader = vert;
    ci.fragment_shader = fragment;
    ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    for (i = 0; i < targets; i++) {
        ct[i].format = format;
    }
    ci.target_info.color_target_descriptions = ct;
    ci.target_info.num_color_targets = (Uint32)targets;
    return SDL_CreateGPUGraphicsPipeline(dev, &ci);
}

static SDL_GPUTexture* make_target(SDL_GPUTextureFormat format, int w, int h) {
    SDL_GPUTextureCreateInfo ci;
    memset(&ci, 0, sizeof ci);
    ci.type = SDL_GPU_TEXTURETYPE_2D;
    ci.format = format;
    ci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    ci.width = (Uint32)(w < 1 ? 1 : w);
    ci.height = (Uint32)(h < 1 ? 1 : h);
    ci.layer_count_or_depth = 1;
    ci.num_levels = 1;
    ci.sample_count = SDL_GPU_SAMPLECOUNT_1;
    return SDL_CreateGPUTexture(dev, &ci);
}

static void release(SDL_GPUTexture** t) {
    if (*t != NULL) {
        SDL_ReleaseGPUTexture(dev, *t);
        *t = NULL;
    }
}

static void release_targets(void) {
    int i, j;
    release(&lines_t), release(&near_t), release(&across_t), release(&spread_t), release(&out_t);
    for (i = 0; i < 2; i++) {
        release(&glass_t[i]);
        for (j = 0; j < 2; j++) {
            release(&phosphor_t[i][j]);
        }
    }
    for (i = 0; i < 3; i++) {
        release(&beam_t[i]);
    }
    wide = lines = dots = out_w = out_h = 0;
    kept = 0;
}

/* the beam's sets and its picture: at the end, both threads done with them */
static void release_keeps(void) {
    int i;
    for (i = 0; i < KEEPS; i++) {
        release(&keeps[i].tube[0]), release(&keeps[i].tube[1]);
        keeps[i].state = K_FREE, keeps[i].tube_h = 0;
    }
    release(&scan_t);
    scan_w = scan_h = 0;
    cross.now = cross.was = -1, cross.over = cross.at = 0;
    drawing = -1, beamed = 0;
}

bool rd_cathode_init(SDL_GPUDevice* device) {
    static const struct { const unsigned char* code; size_t size; } progs[7] = {
        { rd_cathode_lines_spirv, sizeof rd_cathode_lines_spirv },   { rd_cathode_glass_spirv, sizeof rd_cathode_glass_spirv },
        { rd_cathode_gun_spirv, sizeof rd_cathode_gun_spirv },       { rd_cathode_beam_spirv, sizeof rd_cathode_beam_spirv },
        { rd_cathode_screen_spirv, sizeof rd_cathode_screen_spirv }, { rd_cathode_tube_spirv, sizeof rd_cathode_tube_spirv },
        { rd_cathode_scan_spirv, sizeof rd_cathode_scan_spirv },
    };
    SDL_GPUSamplerCreateInfo si;
    const SDL_GPUTextureFormat light = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
    int i;
    dev = device;
    if (!(SDL_GetGPUShaderFormats(dev) & SDL_GPU_SHADERFORMAT_SPIRV)) {
        return false;
    }
    vert = make_shader(rd_cathode_vert_spirv, sizeof rd_cathode_vert_spirv, SDL_GPU_SHADERSTAGE_VERTEX, 0, 0);
    for (i = 0; i < 7; i++) {
        frag[i] = make_shader(progs[i].code, progs[i].size, SDL_GPU_SHADERSTAGE_FRAGMENT, TEXTURES, 1);
        if (frag[i] == NULL) {
            SDL_Log("rd_cathode: program %d: %s", i, SDL_GetError());
        }
    }
    if (vert == NULL || frag[0] == NULL || frag[1] == NULL || frag[2] == NULL || frag[3] == NULL || frag[4] == NULL) {
        rd_cathode_quit();
        return false;
    }
    pipe[P_LINES] = make_pipe(frag[0], light, 1);
    pipe[P_GLASS] = make_pipe(frag[1], light, 1);
    pipe[P_GUN] = make_pipe(frag[2], light, 2);
    pipe[P_BEAM] = make_pipe(frag[3], light, 3);
    pipe[P_SCREEN] = make_pipe(frag[4], SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 1);
    pipe[P_SCREEN_HDR] = make_pipe(frag[4], light, 1);
    if (frag[5] != NULL && frag[6] != NULL) {
        pipe[P_TUBE] = make_pipe(frag[5], SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM, 1);
        pipe[P_SCAN] = make_pipe(frag[6], SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 1);
        pipe[P_SCAN_HDR] = make_pipe(frag[6], light, 1);
    }
    memset(&si, 0, sizeof si);
    si.min_filter = si.mag_filter = SDL_GPU_FILTER_LINEAR;
    si.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    si.address_mode_u = si.address_mode_v = si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    filtered = SDL_CreateGPUSampler(dev, &si);
    none = make_target(light, 1, 1);
    held = SDL_CreateMutex();
    for (i = 0; i <= P_SCREEN_HDR; i++) {
        if (pipe[i] == NULL) {
            SDL_Log("rd_cathode: pipeline %d: %s", i, SDL_GetError());
            rd_cathode_quit();
            return false;
        }
    }
    if (filtered == NULL || none == NULL || held == NULL) {
        rd_cathode_quit();
        return false;
    }
    return true;
}

void rd_cathode_quit(void) {
    int i;
    if (dev == NULL) {
        return;
    }
    release_targets();
    release_keeps();
    release(&none);
    if (held != NULL) {
        SDL_DestroyMutex(held);
        held = NULL;
    }
    for (i = 0; i < PIPES; i++) {
        if (pipe[i] != NULL) {
            SDL_ReleaseGPUGraphicsPipeline(dev, pipe[i]);
            pipe[i] = NULL;
        }
    }
    for (i = 0; i < 7; i++) {
        if (frag[i] != NULL) {
            SDL_ReleaseGPUShader(dev, frag[i]);
            frag[i] = NULL;
        }
    }
    if (vert != NULL) {
        SDL_ReleaseGPUShader(dev, vert);
        vert = NULL;
    }
    if (filtered != NULL) {
        SDL_ReleaseGPUSampler(dev, filtered);
        filtered = NULL;
    }
    dev = NULL;
}

void rd_cathode_forget(void) {
    kept = 0;
    beamed = 0;
}

/* one pass: program `p` into `n` targets (all one size), reading tex (nativeshvc's 2, 3, 4, 11 and 12; NULL nothing),
   with u; rows: the scissor's rows, from and to (to 0: all) */
static int pass(SDL_GPUCommandBuffer* cmd, int p, SDL_GPUTexture* const* to, int n, int w, int h,
                SDL_GPUTexture* const tex[TEXTURES], const UNIFORMS* u, int from, int till) {
    SDL_GPUColorTargetInfo ct[3];
    SDL_GPUTextureSamplerBinding tb[TEXTURES];
    SDL_GPURenderPass* rp;
    int i;
    memset(ct, 0, sizeof ct);
    for (i = 0; i < n; i++) {
        ct[i].texture = to[i];
        ct[i].load_op = till > 0 ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_DONT_CARE;
        ct[i].store_op = SDL_GPU_STOREOP_STORE;
    }
    rp = SDL_BeginGPURenderPass(cmd, ct, (Uint32)n, NULL);
    if (rp == NULL) {
        return 0;
    }
    for (i = 0; i < TEXTURES; i++) {
        tb[i].texture = tex[i] != NULL ? tex[i] : none;
        tb[i].sampler = filtered;
    }
    if (till > 0) {
        SDL_Rect r = { 0, from, w, till - from };
        SDL_SetGPUScissor(rp, &r);
    }
    SDL_BindGPUGraphicsPipeline(rp, pipe[p]);
    SDL_BindGPUFragmentSamplers(rp, 0, tb, TEXTURES);
    SDL_PushGPUFragmentUniformData(cmd, 0, u, sizeof *u);
    SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
    SDL_EndGPURenderPass(rp);
    return 1;
}

/* base with the target's size */
static UNIFORMS sized(int w, int h) {
    UNIFORMS u = base;
    u.f[0][0] = (float)w, u.f[0][1] = (float)h;
    return u;
}

/* the targets for this picture's sizes; 0 when one can't be made */
static int targets(int w, int l, int d, int ow, int oh, int hdr) {
    const SDL_GPUTextureFormat light = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
    int i, j;
    if (w == wide && l == lines && d == dots && ow == out_w && oh == out_h && hdr == out_hdr && lines_t != NULL) {
        return 1;
    }
    release_targets();
    lines_t = make_target(light, w, l);
    near_t = make_target(light, d, l), across_t = make_target(light, d, l), spread_t = make_target(light, d, l);
    for (i = 0; i < 2; i++) {
        glass_t[i] = make_target(light, d, l);
        for (j = 0; j < 2; j++) {
            phosphor_t[i][j] = make_target(light, w, l);
        }
    }
    for (i = 0; i < 3; i++) {
        beam_t[i] = make_target(light, ow, l + 2 * BEYOND);
    }
    out_t = make_target(hdr ? light : SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, ow, oh);
    if (lines_t == NULL || near_t == NULL || across_t == NULL || spread_t == NULL || glass_t[0] == NULL ||
        glass_t[1] == NULL || phosphor_t[0][0] == NULL || phosphor_t[0][1] == NULL || phosphor_t[1][0] == NULL ||
        phosphor_t[1][1] == NULL || beam_t[0] == NULL || beam_t[1] == NULL || beam_t[2] == NULL || out_t == NULL) {
        SDL_Log("rd_cathode: targets %dx%d, %d dots, %dx%d: %s", w, l, d, ow, oh, SDL_GetError());
        release_targets();
        return 0;
    }
    wide = w, lines = l, dots = d, out_w = ow, out_h = oh, out_hdr = hdr;
    return 1;
}

/* a set for this picture's tube light, w by h: one free, or drawn and not yet shown (a newer takes its place); its
   halves made at that size; -1 none */
static int keep_take(int w, int h) {
    int i, k = -1, th = (h + 1) / 2;
    SDL_LockMutex(held);
    for (i = 0; i < KEEPS; i++) {
        if (keeps[i].state == K_FREE && (k < 0 || keeps[k].state != K_FREE)) {
            k = i;
        } else if (keeps[i].state == K_DRAWN && k < 0) {
            k = i;
        }
    }
    if (k >= 0) {
        keeps[k].state = K_DRAWING;
    }
    SDL_UnlockMutex(held);
    if (k < 0) {
        return -1;
    }
    if (keeps[k].tube[0] == NULL || keeps[k].w != w || keeps[k].tube_h != th) {
        release(&keeps[k].tube[0]), release(&keeps[k].tube[1]);
        keeps[k].tube[0] = make_target(SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM, w, th);
        keeps[k].tube[1] = make_target(SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM, w, th);
        keeps[k].tube_h = keeps[k].tube[0] != NULL && keeps[k].tube[1] != NULL ? th : 0;
    }
    if (keeps[k].tube_h == 0) {
        SDL_LockMutex(held);
        keeps[k].state = K_FREE;
        SDL_UnlockMutex(held);
        return -1;
    }
    keeps[k].w = w, keeps[k].h = h;
    return k;
}

/* The samples along a line: as many as the window has pixels in a picture height, as no more of them are seen, between
   seven to a dot and ten (cathode.c tube_size); a multiple of 64 */
static int samples_along(int h) {
    float tall = (float)(h < SAMPLES_LEAST ? SAMPLES_LEAST : h > SAMPLES ? SAMPLES : h);
    int w = (int)(4.0f / 3.0f * tall / 64.0f + 0.5f) * 64;
    return w < 512 ? 512 : w > 4096 ? 4096 : w;
}

/* scan.frag for the part of the crossing from..till, of set now with set was before it, into scan_t, a half at a
   time */
static int scan_part(SDL_GPUCommandBuffer* cmd, int now, int was, float from, float till) {
    const int w = keeps[now].w, h = keeps[now].h, middle = (h + 1) / 2;
    UNIFORMS u = keeps[now].base;
    SDL_GPUTexture* tex[TEXTURES] = { NULL, NULL, NULL, NULL, NULL };
    int k;
    if (scan_t == NULL || scan_w != w || scan_h != h || scan_hdr != keeps[now].hdr) {
        release(&scan_t);
        scan_t = make_target(keeps[now].hdr ? SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT : SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, w, h);
        if (scan_t == NULL) {
            return 0;
        }
        scan_w = w, scan_h = h, scan_hdr = keeps[now].hdr;
    }
    if (keeps[was].w != w || keeps[was].h != h) {
        was = now;      /* the window's size is new: the light before was of the old */
    }
    u.f[0][0] = (float)w, u.f[0][1] = (float)h;
    u.f[5][0] = from;
    u.f[5][1] = till;
    for (k = 0; k < 2; k++) {
        u.f[3][0] = (float)(k + 1);
        tex[3] = keeps[was].tube[k];
        tex[4] = keeps[now].tube[k];
        if (!pass(cmd, keeps[now].hdr ? P_SCAN_HDR : P_SCAN, &scan_t, 1, w, h, tex, &u, k ? middle : 0, k ? h : middle)) {
            return 0;
        }
    }
    return 1;
}

SDL_GPUTexture* rd_cathode_picture(SDL_GPUCommandBuffer* cmd, SDL_GPUTexture* frame, int frame_w, int frame_h,
                                   const RD_CATHODE* c) {
    const int l = c->lines > 300 ? 480 : 240;
    const int w = samples_along(c->h), d = DOTS < w ? DOTS : w;
    const int now = !turn, before = turn;
    const int beaming = c->refreshes >= 2 && pipe[P_TUBE] != NULL && pipe[P_SCAN] != NULL;
    SDL_GPUTexture* tex[TEXTURES];
    SDL_GPUTexture* two[2];
    UNIFORMS u;
    float seconds = c->seconds > 1.0f / 240.0f ? c->seconds : 1.0f / 240.0f;
    int k;
    if (dev == NULL || c->w < 1 || c->h < 1 || frame_h % l != 0 || !targets(w, l, d, c->w, c->h, c->hdr != 0)) {
        return NULL;
    }
    turn = now;
    /* cathode.glsl's uniforms: the picture's units (its dots, and its lines) and its scanlines; the time since the
       picture before and whether it is on the phosphor; the picture's place in the window (all of the target) and what
       the window can show */
    memset(&base, 0, sizeof base);
    base.f[1][0] = (float)DOTS, base.f[1][1] = (float)l, base.f[1][2] = (float)l;
    base.f[2][0] = seconds, base.f[2][1] = (float)kept;
    base.f[6][0] = c->above > 1.0f ? c->above : 1.0f;
    base.f[6][1] = 1.0f;
    base.f[6][2] = c->hdr ? 1.0f : 0.0f;
    base.f[7][2] = (float)c->w, base.f[7][3] = (float)c->h;
    base.i[6][0] = c->w, base.i[6][1] = c->h;
    /* lines.frag: the frame's rows under each line, weighted to its middle */
    memset(tex, 0, sizeof tex);
    tex[0] = frame;
    u = sized(w, l);
    if (!pass(cmd, P_LINES, &lines_t, 1, w, l, tex, &u, 0, 0)) {
        return NULL;
    }
    /* glass.frag: each dot's light, then the spread along the lines and down them */
    memset(tex, 0, sizeof tex);
    tex[0] = tex[1] = lines_t;
    u = sized(d, l);
    u.f[3][2] = 2.0f;
    if (!pass(cmd, P_GLASS, &near_t, 1, d, l, tex, &u, 0, 0)) {
        return NULL;
    }
    tex[0] = tex[1] = near_t;
    u.f[3][0] = 0.0095f, u.f[3][1] = 0.0f, u.f[3][2] = 0.0f;
    if (!pass(cmd, P_GLASS, &across_t, 1, d, l, tex, &u, 0, 0)) {
        return NULL;
    }
    tex[0] = tex[1] = across_t;
    u.f[3][1] = 1.0f;
    if (!pass(cmd, P_GLASS, &spread_t, 1, d, l, tex, &u, 0, 0)) {
        return NULL;
    }
    /* gun.frag: what the beam lands, and what is left of the picture before's glow */
    memset(tex, 0, sizeof tex);
    tex[0] = tex[1] = lines_t;
    if (kept) {
        tex[3] = phosphor_t[before][0], tex[4] = phosphor_t[before][1];
    }
    two[0] = phosphor_t[now][0], two[1] = phosphor_t[now][1];
    u = sized(w, l);
    if (!pass(cmd, P_GUN, two, 2, w, l, tex, &u, 0, 0)) {
        return NULL;
    }
    /* glass.frag: all of it added up, and the supply */
    memset(tex, 0, sizeof tex);
    tex[0] = tex[1] = spread_t;
    tex[2] = kept ? glass_t[before] : NULL;
    tex[3] = near_t;
    u = sized(d, l);
    u.f[3][2] = 1.0f;
    if (!pass(cmd, P_GLASS, &glass_t[now], 1, d, l, tex, &u, 0, 0)) {
        return NULL;
    }
    /* beam.frag: each line's light across it, for each of the window's columns */
    memset(tex, 0, sizeof tex);
    tex[0] = glass_t[now], tex[1] = phosphor_t[now][0], tex[2] = glass_t[now], tex[3] = phosphor_t[now][1];
    u = sized(c->w, l + 2 * BEYOND);
    if (!pass(cmd, P_BEAM, beam_t, 3, c->w, l + 2 * BEYOND, tex, &u, 0, 0)) {
        return NULL;
    }
    kept = 1;
    memset(tex, 0, sizeof tex);
    tex[1] = beam_t[0], tex[2] = beam_t[1], tex[3] = phosphor_t[now][0], tex[4] = beam_t[2];
    /* tube.frag: the light kept for the beam's crossing, in two halves, in a set of its own */
    beamed = 0;
    if (beaming && (k = keep_take(c->w, c->h)) >= 0) {
        int j;
        for (j = 0; j < 2; j++) {
            u = sized(c->w, keeps[k].tube_h);
            u.f[3][0] = (float)j;
            if (!pass(cmd, P_TUBE, &keeps[k].tube[j], 1, c->w, keeps[k].tube_h, tex, &u, 0, 0)) {
                break;
            }
        }
        keeps[k].base = base;
        keeps[k].hdr = c->hdr != 0;
        keeps[k].refreshes = c->refreshes;
        drawing = k;
        beamed = 1;
    }
    /* screen.frag: the tube at the window's pixels, all of its light at once: the picture shown without the beam, and
       under a menu or a pause */
    u = sized(c->w, c->h);
    return pass(cmd, c->hdr ? P_SCREEN_HDR : P_SCREEN, &out_t, 1, c->w, c->h, tex, &u, 0, 0) ? out_t : NULL;
}

void rd_cathode_submitted(void) {
    if (drawing < 0 || held == NULL) {
        return;
    }
    SDL_LockMutex(held);
    keeps[drawing].state = K_DRAWN;
    keeps[drawing].no = ++drawn_no;
    SDL_UnlockMutex(held);
    drawing = -1;
}

int rd_cathode_beaming(void) {
    return beamed;
}

int rd_cathode_scan(SDL_GPUCommandBuffer* cmd, int again, int* w, int* h, int* hdr) {
    int i, newest = -1, f, t;
    if (dev == NULL || held == NULL) {
        return 0;
    }
    if (cross.now < 0 || cross.at >= cross.over) {
        /* a crossing begins: with the newest picture drawn, or the one shown again */
        SDL_LockMutex(held);
        for (i = 0; i < KEEPS; i++) {
            if (keeps[i].state == K_DRAWN && (cross.now < 0 || keeps[i].no > keeps[cross.now].no) &&
                (newest < 0 || keeps[i].no > keeps[newest].no)) {
                newest = i;
            }
        }
        if (newest >= 0) {
            if (cross.was >= 0 && cross.was != cross.now && cross.was != newest) {
                keeps[cross.was].state = K_FREE;
            }
            cross.was = cross.now >= 0 ? cross.now : newest;
            cross.now = newest;
            keeps[newest].state = K_SHOWN;
            for (i = 0; i < KEEPS; i++) {   /* one older, drawn and never shown, is past its time */
                if (keeps[i].state == K_DRAWN && keeps[i].no < keeps[newest].no) {
                    keeps[i].state = K_FREE;
                }
            }
        }
        SDL_UnlockMutex(held);
        if (newest < 0 && (!again || cross.now < 0)) {
            return 0;
        }
        if (newest < 0) {
            cross.was = cross.now;      /* the same picture: what it left on the screen is its own */
        }
        cross.over = keeps[cross.now].refreshes >= 2 ? keeps[cross.now].refreshes : 2;
        cross.at = 0;
    }
    cross.at++;
    f = cross.at - 1, t = cross.at;
    if (!scan_part(cmd, cross.now, cross.was, (float)f / (float)cross.over, (float)t / (float)cross.over)) {
        return 0;
    }
    *w = scan_w, *h = scan_h, *hdr = scan_hdr;
    return 1;
}

SDL_GPUTexture* rd_cathode_scan_texture(void) {
    return scan_t;
}

void rd_cathode_scan_end(void) {
    int i;
    if (held == NULL) {
        return;
    }
    SDL_LockMutex(held);
    for (i = 0; i < KEEPS; i++) {
        if (keeps[i].state == K_SHOWN) {
            keeps[i].state = K_FREE;
        }
    }
    SDL_UnlockMutex(held);
    cross.now = cross.was = -1, cross.over = cross.at = 0;
}

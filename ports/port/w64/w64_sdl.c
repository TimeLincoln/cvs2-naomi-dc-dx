/*
 * w64_sdl.c  SDL and the GPU's renderer for the machine: SDL's objects known in there by a number, its structures
 * with pointers made the machine's
 */

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "w64_host.h"
#include "naomi_host.h"
#include "rd.h"
#include "rd_gpu.h"

#define ENV struct w2c_env* e
#define HOST struct w2c_w64* e

#define OBJECTS 512
static void* object[OBJECTS];

u32 hand(const void* p) {
    u32 i, free_at = 0;
    if (p == NULL) {
        return 0;
    }
    for (i = OBJECTS - 1; i > 0; i--) {
        if (object[i] == p) {
            return i;
        }
        if (object[i] == NULL) {
            free_at = i;
        }
    }
    if (free_at == 0) {
        fprintf(stderr, "too many SDL objects\n");
        _Exit(3);
    }
    object[free_at] = (void*)p;
    return free_at;
}

void* obj(u32 h) { return h < OBJECTS ? object[h] : NULL; }
void drop(u32 h) {
    if (h < OBJECTS) {
        object[h] = NULL;
    }
}

/* each text once */
u32 text_in(const char* s) {
    static u32 known[4096];
    static u32 n;
    u32 i;
    if (s == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (strcmp(at(known[i]), s) == 0) {
            return known[i];
        }
    }
    if (n == 4096 || (known[n] = alloc((u32)strlen(s) + 1)) == 0) {
        return 0;
    }
    return (u32)((u8*)strcpy(at(known[n++]), s) - MEM);
}

/* ---- the picture ---- */
void w2c_w64_draw(HOST, u32 lists, u32 to, u32 pitch) {
    static u32 picture[RD_WIDTH * RD_HEIGHT];
    u32 w[12];
    int y;
    memcpy(w, MEM + lists, sizeof w);
    draw_frame(MEM, MEM_SIZE, w, picture);
    for (y = 0; y < RD_HEIGHT; y++) {
        memcpy(MEM + to + (size_t)y * pitch * 4, picture + y * RD_WIDTH, RD_WIDTH * 4);
    }
}

void w2c_w64_quality(HOST, u32 v) { rd_quality(at(v)); }

u32 w2c_w64_gpu_init(HOST, u32 d) { return rd_gpu_init(obj(d)); }
void w2c_w64_gpu_quit(HOST) { rd_gpu_quit(); }

void w2c_w64_gpu_view(HOST, f32 r, u32 aa, u32 w, u32 h, u32 s, u32 hud) {
    rd_gpu_view(r, (int)aa, (int)w, (int)h, (int)s);
    rd_gpu_hud((int)hud);
}

void w2c_w64_gpu_size(HOST, u32 view, f32 r, u32 aa, u32 h, u32 to) {
    int w, k;
    if (view) {
        rd_gpu_view_size(r, (int)aa, (int)h, &w, &k);
    } else {
        rd_gpu_frame_size(&w, &k);
    }
    wr32(to, (u32)w);
    wr32(to + 4, (u32)k);
}

/* the picture's texture; lists that are no good leave the frame before */
u32 w2c_w64_gpu_frame(HOST, u32 cmd, u32 lists) {
    static SDL_GPUTexture* t;
    static u32 of;
    u32 w[12];
    memcpy(w, MEM + lists, sizeof w);
    if (draw_lists(MEM, MEM_SIZE, w)) {
        SDL_GPUTexture* n = rd_gpu_end_frame(obj(cmd));
        if (n != t) {
            drop(of);
        }
        t = n;
        of = hand(t);
    }
    return of;
}

void w2c_w64_gpu_submit(HOST, u32 cmd) {
    rd_gpu_submit(obj(cmd));
    drop(cmd);
}

u32 w2c_w64_gpu_read(HOST, u32 to, u32 view) {
    int w = RD_WIDTH, h = RD_HEIGHT;
    if (view) {
        rd_gpu_frame_size(&w, &h);
    }
    if ((u64)to + (u64)w * h * 4 > MEM_SIZE) {
        return 0;
    }
    return view ? rd_gpu_read_view(at(to)) : rd_gpu_read(at(to));
}

/* ---- the log: what the host says, kept for the game's own log to take ---- */
static char said[16384];
static u32 nsaid;
static SDL_Mutex* said_lock;

static void say(const char* t) {
    u32 n = (u32)strlen(t) + 1;
    fprintf(stderr, "%s\n", t);
    SDL_LockMutex(said_lock);
    if (nsaid + n <= sizeof said) {
        memcpy(said + nsaid, t, n);
        nsaid += n;
    }
    SDL_UnlockMutex(said_lock);
}

void host_log(const char* f, ...) {
    char t[600];
    va_list v;
    va_start(v, f);
    vsnprintf(t, sizeof t, f, v);
    va_end(v);
    say(t);
}

static void SDLCALL on_log(void* user, int category, SDL_LogPriority priority, const char* t) { say(t); }
void log_open(void) {
    said_lock = SDL_CreateMutex();
    SDL_SetLogOutputFunction(on_log, NULL);
}

u32 w2c_w64_said(HOST, u32 to, u32 most) {
    u32 n;
    SDL_LockMutex(said_lock);
    n = nsaid > 0 ? (u32)strlen(said) + 1 : 0;
    if (n > 0) {
        snprintf(at(to), most, "%s", said);
        memmove(said, said + n, nsaid -= n);
    }
    SDL_UnlockMutex(said_lock);
    return n > 0;
}

/* ---- SDL's calls with structures of their own ---- */
void w2c_w64_set_error(HOST, u32 s) { SDL_SetError("%s", (char*)at(s)); }

u32 w2c_w64_japanese(HOST) {
    SDL_Locale** l = SDL_GetPreferredLocales(NULL);
    u32 ja = l != NULL && l[0] != NULL && strcmp(l[0]->language, "ja") == 0;
    SDL_free(l);
    return ja;
}

u32 w2c_env_SDL_GetKeyboardState(ENV, u32 n) {
    static u32 keys;
    int count;
    const bool* k = SDL_GetKeyboardState(&count);
    if (keys == 0) {
        keys = alloc((u32)count);
    }
    if (keys != 0) {
        memcpy(MEM + keys, k, (size_t)count);
    }
    if (n != 0) {
        wr32(n, (u32)count);
    }
    return keys;
}

/* an event is laid out alike on both sides, but for those with a pointer: what they point at isn't passed in */
static void event_in(u32 to, const SDL_Event* v) {
    SDL_Event t = *v;
    if ((v->type >= SDL_EVENT_TEXT_EDITING && v->type <= SDL_EVENT_TEXT_EDITING_CANDIDATES) ||
        (v->type >= SDL_EVENT_DROP_FILE && v->type <= SDL_EVENT_DROP_POSITION) || v->type >= SDL_EVENT_USER ||
        v->type == SDL_EVENT_CLIPBOARD_UPDATE) {
        memset(&t, 0, sizeof t);
        t.common = v->common;
    }
    memcpy(MEM + to, &t, sizeof t);
}

u32 w2c_env_SDL_PollEvent(ENV, u32 to) {
    SDL_Event v;
    if (!SDL_PollEvent(&v)) {
        return 0;
    }
    if (to != 0) {
        event_in(to, &v);
    }
    return 1;
}

/* the front end pushes no other */
u32 w2c_env_SDL_PushEvent(ENV, u32 p) {
    SDL_Event v;
    memcpy(&v, MEM + p, sizeof v);
    return v.type == SDL_EVENT_QUIT && SDL_PushEvent(&v);
}

u32 w2c_env_SDL_ConvertEventToRenderCoordinates(ENV, u32 r, u32 p) {
    SDL_Event v;
    bool ok;
    memcpy(&v, MEM + p, sizeof v);
    ok = SDL_ConvertEventToRenderCoordinates(obj(r), &v);
    event_in(p, &v);
    return ok;
}

/* a display's mode: SDL's own pointer, at its end, is a number in there */
#define MODES 256
#define MODE_SIZE 36
#define MODE_OF 32
static SDL_DisplayMode mode_of[MODES];
static u32 modes;

static u32 mode_in(const SDL_DisplayMode* m) {
    static u32 kept[MODES];
    u32 i;
    if (m == NULL) {
        return 0;
    }
    for (i = 0; i < modes && memcmp(&mode_of[i], m, sizeof *m) != 0; i++) {
    }
    if (i == modes) {
        if (modes == MODES || (kept[i] = alloc(MODE_SIZE)) == 0) {
            return 0;
        }
        mode_of[modes++] = *m;
    }
    memcpy(MEM + kept[i], m, MODE_OF);
    wr32(kept[i] + MODE_OF, i + 1);
    return kept[i];
}

u32 w2c_env_SDL_GetDesktopDisplayMode(ENV, u32 d) { return mode_in(SDL_GetDesktopDisplayMode(d)); }
u32 w2c_env_SDL_GetCurrentDisplayMode(ENV, u32 d) { return mode_in(SDL_GetCurrentDisplayMode(d)); }
u32 w2c_env_SDL_GetWindowFullscreenMode(ENV, u32 w) { return mode_in(SDL_GetWindowFullscreenMode(obj(w))); }

u32 w2c_env_SDL_SetWindowFullscreenMode(ENV, u32 w, u32 m) {
    u32 i = m != 0 ? rd32(m + MODE_OF) : 0;
    if (m != 0 && (i < 1 || i > modes)) {
        return 0;
    }
    return SDL_SetWindowFullscreenMode(obj(w), m != 0 ? &mode_of[i - 1] : NULL);
}

u32 w2c_env_SDL_GetFullscreenDisplayModes(ENV, u32 d, u32 n) {
    int count = 0, i;
    SDL_DisplayMode** l = SDL_GetFullscreenDisplayModes(d, &count);
    u32 list = l != NULL ? alloc((u32)(count + 1) * 4) : 0;
    for (i = 0; list != 0 && i < count; i++) {
        u32 m = mode_in(l[i]);
        if (m == 0) {
            break;
        }
        wr32(list + (u32)i * 4, m);
    }
    if (list != 0) {
        wr32(list + (u32)i * 4, 0);
    }
    if (n != 0) {
        wr32(n, (u32)i);
    }
    SDL_free(l);
    return list;
}

u32 w2c_env_SDL_GetAudioPlaybackDevices(ENV, u32 n) {
    int count = 0;
    SDL_AudioDeviceID* l = SDL_GetAudioPlaybackDevices(&count);
    u32 to = l != NULL ? alloc((u32)(count + 1) * 4) : 0;
    if (to != 0) {
        memcpy(MEM + to, l, (size_t)count * 4);
        wr32(to + (u32)count * 4, 0);
    }
    if (n != 0) {
        wr32(n, to != 0 ? (u32)count : 0);
    }
    SDL_free(l);
    return to;
}

/* no callback runs in there: the front end fills the stream itself */
u32 w2c_env_SDL_OpenAudioDeviceStream(ENV, u32 d, u32 spec, u32 callback, u32 user) {
    return hand(SDL_OpenAudioDeviceStream(d, at(spec), NULL, NULL));
}

static struct {
    u32 last, faded;
    int n;
} fade;

static void SDLCALL on_dry(void* user, SDL_AudioStream* s, int more, int total) {
    int16_t tail[2 * 1024], last[2];
    int i;
    if (more <= 0 || rd32(fade.faded) != 0) {
        return;
    }
    memcpy(last, MEM + fade.last, sizeof last);
    for (i = 0; i < fade.n * 2; i++) {
        tail[i] = (int16_t)(last[i & 1] * (fade.n - 1 - i / 2) / fade.n);
    }
    SDL_PutAudioStreamData(s, tail, fade.n * 4);
    wr32(fade.faded, 1);
}

void w2c_w64_audio_fade(HOST, u32 s, u32 last, u32 faded, u32 n) {
    fade.last = last, fade.faded = faded, fade.n = n < 1024 ? (int)n : 1024;
    SDL_SetAudioStreamGetCallback(obj(s), on_dry, NULL);
}

/* the window read back, ARGB8888; its size alone where it doesn't fit */
u32 w2c_w64_read_window(HOST, u32 r, u32 w, u32 h, u32 to, u32 most) {
    SDL_Surface* s = SDL_RenderReadPixels(obj(r), NULL);
    SDL_Surface* c = s != NULL ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_ARGB8888) : NULL;
    int y;
    SDL_DestroySurface(s);
    if (c == NULL) {
        return 0;
    }
    wr32(w, (u32)c->w);
    wr32(h, (u32)c->h);
    for (y = 0; y < c->h && to != 0 && (u64)c->w * c->h * 4 <= most; y++) {
        memcpy(MEM + to + (size_t)y * c->w * 4, (u8*)c->pixels + (size_t)y * c->pitch, (size_t)c->w * 4);
    }
    SDL_DestroySurface(c);
    return 1;
}

u32 w2c_env_SDL_GetClipboardText(ENV) {
    char* t = SDL_GetClipboardText();
    u32 n = t != NULL ? (u32)strnlen(t, 4095) : 0, to = alloc(n + 1);
    if (to != 0) {
        memcpy(MEM + to, t, n);
        MEM[to + n] = 0;
    }
    SDL_free(t);
    return to;
}

u32 w2c_env_SDL_OpenURL(ENV, u32 s) { return strncmp(at(s), "https://", 8) == 0 && SDL_OpenURL(at(s)); }

u32 w2c_env_SDL_AddGamepadMappingsFromFile(ENV, u32 name) {
    char t[1200];
    while (MEM[name] == '/') {
        name++;
    }
    if (!path_of(t, sizeof t, name, (u32)strlen(at(name)))) {
        return ~0u;
    }
    return (u32)SDL_AddGamepadMappingsFromFile(t);
}

void w2c_env_SDL_DestroyAudioStream(ENV, u32 h) {
    SDL_DestroyAudioStream(obj(h));
    drop(h);
}
void w2c_env_SDL_DestroyTexture(ENV, u32 h) {
    SDL_DestroyTexture(obj(h));
    drop(h);
}
void w2c_env_SDL_DestroyRenderer(ENV, u32 h) {
    SDL_DestroyRenderer(obj(h));
    drop(h);
}
void w2c_env_SDL_DestroyGPUDevice(ENV, u32 h) {
    SDL_DestroyGPUDevice(obj(h));
    drop(h);
}
void w2c_env_SDL_CloseGamepad(ENV, u32 h) {
    SDL_CloseGamepad(obj(h));
    drop(h);
}
u32 w2c_env_SDL_SetPointerProperty(ENV, u32 p, u32 n, u32 v) { return SDL_SetPointerProperty(p, at(n), obj(v)); }
u32 w2c_env_SDL_RenderPresent(ENV, u32 r) { return SDL_RenderPresent(obj(r)); }

/* ---- the calls passed on as they are ---- */
u32 w2c_env_SDL_AcquireGPUCommandBuffer(ENV, u32 a) { return hand(SDL_AcquireGPUCommandBuffer(obj(a))); }
u32 w2c_env_SDL_CreateGPUDevice(ENV, u32 a, u32 b, u32 c) { return hand(SDL_CreateGPUDevice(a, b, at(c))); }
u32 w2c_env_SDL_CreateGPURenderer(ENV, u32 a, u32 b) { return hand(SDL_CreateGPURenderer(obj(a), obj(b))); }
u32 w2c_env_SDL_CreateProperties(ENV) { return SDL_CreateProperties(); }
u32 w2c_env_SDL_CreateRenderer(ENV, u32 a, u32 b) { return hand(SDL_CreateRenderer(obj(a), at(b))); }
u32 w2c_env_SDL_CreateTexture(ENV, u32 a, u32 b, u32 c, u32 d, u32 f) {
    return hand(SDL_CreateTexture(obj(a), b, c, d, f));
}
u32 w2c_env_SDL_CreateTextureWithProperties(ENV, u32 a, u32 b) {
    return hand(SDL_CreateTextureWithProperties(obj(a), b));
}
u32 w2c_env_SDL_CreateWindow(ENV, u32 a, u32 b, u32 c, u64 d) { return hand(SDL_CreateWindow(at(a), b, c, d)); }
void w2c_env_SDL_Delay(ENV, u32 a) { SDL_Delay(a); }
void w2c_env_SDL_DestroyProperties(ENV, u32 a) { SDL_DestroyProperties(a); }
u32 w2c_env_SDL_GetAudioDeviceFormat(ENV, u32 a, u32 b, u32 c) { return SDL_GetAudioDeviceFormat(a, at(b), at(c)); }
u32 w2c_env_SDL_GetAudioDeviceName(ENV, u32 a) { return text_in(SDL_GetAudioDeviceName(a)); }
u32 w2c_env_SDL_GetAudioStreamDevice(ENV, u32 a) { return SDL_GetAudioStreamDevice(obj(a)); }
u32 w2c_env_SDL_GetAudioStreamQueued(ENV, u32 a) { return SDL_GetAudioStreamQueued(obj(a)); }
u32 w2c_env_SDL_GetCurrentAudioDriver(ENV) { return text_in(SDL_GetCurrentAudioDriver()); }
u64 w2c_env_SDL_GetCurrentThreadID(ENV) { return SDL_GetCurrentThreadID(); }
u32 w2c_env_SDL_GetCurrentVideoDriver(ENV) { return text_in(SDL_GetCurrentVideoDriver()); }
u32 w2c_env_SDL_GetDisplayForWindow(ENV, u32 a) { return SDL_GetDisplayForWindow(obj(a)); }
u32 w2c_env_SDL_GetDisplayUsableBounds(ENV, u32 a, u32 b) { return SDL_GetDisplayUsableBounds(a, at(b)); }
u32 w2c_env_SDL_GetError(ENV) { return text_in(SDL_GetError()); }
u32 w2c_env_SDL_GetGPUDeviceDriver(ENV, u32 a) { return text_in(SDL_GetGPUDeviceDriver(obj(a))); }
u32 w2c_env_SDL_GetGamepadAxis(ENV, u32 a, u32 b) { return SDL_GetGamepadAxis(obj(a), b); }
u32 w2c_env_SDL_GetGamepadAxisFromString(ENV, u32 a) { return SDL_GetGamepadAxisFromString(at(a)); }
u32 w2c_env_SDL_GetGamepadButton(ENV, u32 a, u32 b) { return SDL_GetGamepadButton(obj(a), b); }
u32 w2c_env_SDL_GetGamepadButtonFromString(ENV, u32 a) { return SDL_GetGamepadButtonFromString(at(a)); }
u32 w2c_env_SDL_GetGamepadConnectionState(ENV, u32 a) { return SDL_GetGamepadConnectionState(obj(a)); }
u32 w2c_env_SDL_GetGamepadID(ENV, u32 a) { return SDL_GetGamepadID(obj(a)); }
u32 w2c_env_SDL_GetGamepadName(ENV, u32 a) { return text_in(SDL_GetGamepadName(obj(a))); }
u32 w2c_env_SDL_GetGamepadProduct(ENV, u32 a) { return SDL_GetGamepadProduct(obj(a)); }
u32 w2c_env_SDL_GetGamepadStringForAxis(ENV, u32 a) { return text_in(SDL_GetGamepadStringForAxis(a)); }
u32 w2c_env_SDL_GetGamepadStringForButton(ENV, u32 a) { return text_in(SDL_GetGamepadStringForButton(a)); }
u32 w2c_env_SDL_GetGamepadVendor(ENV, u32 a) { return SDL_GetGamepadVendor(obj(a)); }
u32 w2c_env_SDL_GetKeyboardFocus(ENV) { return hand(SDL_GetKeyboardFocus()); }
u64 w2c_env_SDL_GetPerformanceCounter(ENV) { return SDL_GetPerformanceCounter(); }
u64 w2c_env_SDL_GetPerformanceFrequency(ENV) { return SDL_GetPerformanceFrequency(); }
u32 w2c_env_SDL_GetPrimaryDisplay(ENV) { return SDL_GetPrimaryDisplay(); }
u32 w2c_env_SDL_GetRenderLogicalPresentationRect(ENV, u32 a, u32 b) {
    return SDL_GetRenderLogicalPresentationRect(obj(a), at(b));
}
u32 w2c_env_SDL_GetRenderOutputSize(ENV, u32 a, u32 b, u32 c) { return SDL_GetRenderOutputSize(obj(a), at(b), at(c)); }
u32 w2c_env_SDL_GetScancodeFromName(ENV, u32 a) { return SDL_GetScancodeFromName(at(a)); }
u32 w2c_env_SDL_GetScancodeName(ENV, u32 a) { return text_in(SDL_GetScancodeName(a)); }
u64 w2c_env_SDL_GetTicks(ENV) { return SDL_GetTicks(); }
u64 w2c_env_SDL_GetWindowFlags(ENV, u32 a) { return SDL_GetWindowFlags(obj(a)); }
u32 w2c_env_SDL_GetWindowSize(ENV, u32 a, u32 b, u32 c) { return SDL_GetWindowSize(obj(a), at(b), at(c)); }
u32 w2c_env_SDL_HasClipboardText(ENV) { return SDL_HasClipboardText(); }
u32 w2c_env_SDL_Init(ENV, u32 a) { return SDL_Init(a); }
u32 w2c_env_SDL_InitSubSystem(ENV, u32 a) { return SDL_InitSubSystem(a); }
u32 w2c_env_SDL_LockAudioStream(ENV, u32 a) { return SDL_LockAudioStream(obj(a)); }
u32 w2c_env_SDL_OpenGamepad(ENV, u32 a) { return hand(SDL_OpenGamepad(a)); }
u32 w2c_env_SDL_PutAudioStreamData(ENV, u32 a, u32 b, u32 c) { return SDL_PutAudioStreamData(obj(a), at(b), c); }
void w2c_env_SDL_Quit(ENV) { SDL_Quit(); }
u32 w2c_env_SDL_RenderClear(ENV, u32 a) { return SDL_RenderClear(obj(a)); }
u32 w2c_env_SDL_RenderTexture(ENV, u32 a, u32 b, u32 c, u32 d) {
    return SDL_RenderTexture(obj(a), obj(b), at(c), at(d));
}
u32 w2c_env_SDL_ResumeAudioStreamDevice(ENV, u32 a) { return SDL_ResumeAudioStreamDevice(obj(a)); }
u32 w2c_env_SDL_SetClipboardText(ENV, u32 a) { return SDL_SetClipboardText(at(a)); }
u32 w2c_env_SDL_SetHint(ENV, u32 a, u32 b) { return SDL_SetHint(at(a), at(b)); }
u32 w2c_env_SDL_SetNumberProperty(ENV, u32 a, u32 b, u64 c) { return SDL_SetNumberProperty(a, at(b), c); }
u32 w2c_env_SDL_SetRenderLogicalPresentation(ENV, u32 a, u32 b, u32 c, u32 d) {
    return SDL_SetRenderLogicalPresentation(obj(a), b, c, d);
}
u32 w2c_env_SDL_SetRenderVSync(ENV, u32 a, u32 b) { return SDL_SetRenderVSync(obj(a), b); }
u32 w2c_env_SDL_SetTextureBlendMode(ENV, u32 a, u32 b) { return SDL_SetTextureBlendMode(obj(a), b); }
u32 w2c_env_SDL_SetTextureScaleMode(ENV, u32 a, u32 b) { return SDL_SetTextureScaleMode(obj(a), b); }
u32 w2c_env_SDL_SetWindowFullscreen(ENV, u32 a, u32 b) { return SDL_SetWindowFullscreen(obj(a), b); }
u32 w2c_env_SDL_SetWindowMinimumSize(ENV, u32 a, u32 b, u32 c) { return SDL_SetWindowMinimumSize(obj(a), b, c); }
u32 w2c_env_SDL_SetWindowTitle(ENV, u32 a, u32 b) { return SDL_SetWindowTitle(obj(a), at(b)); }
u32 w2c_env_SDL_ShowSimpleMessageBox(ENV, u32 a, u32 b, u32 c, u32 d) {
    return SDL_ShowSimpleMessageBox(a, at(b), at(c), obj(d));
}
u32 w2c_env_SDL_ShowWindow(ENV, u32 a) { return SDL_ShowWindow(obj(a)); }
u32 w2c_env_SDL_SyncWindow(ENV, u32 a) { return SDL_SyncWindow(obj(a)); }
u32 w2c_env_SDL_UnlockAudioStream(ENV, u32 a) { return SDL_UnlockAudioStream(obj(a)); }
u32 w2c_env_SDL_UpdateTexture(ENV, u32 a, u32 b, u32 c, u32 d) { return SDL_UpdateTexture(obj(a), at(b), at(c), d); }
u32 w2c_env_SDL_WasInit(ENV, u32 a) { return SDL_WasInit(a); }
f32 w2c_env_SDL_ceilf(ENV, f32 a) { return SDL_ceilf(a); }

/*
 * restart.c  Starting a program again, or the other one: each layer's .data (between span_begin.c and
 * span_end.c) is copied before it first runs and put back, and its .bss cleared (a program's also before it first
 * runs: on the 3DS the programs' .bss share their memory, port/ctr/programs_bss.ld)
 */

#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"

extern char host_span_data_begin[], host_span_data_end[], host_span_bss_begin[], host_span_bss_end[];

HOST_ARCADE host_arcade;
/* the front end's settings, here so that the switch to the test program and back keeps them */
int host_freeplay;
int host_framedata;  /* the frame data readout, from cvs2.cfg and F1's VIDEO */
int host_inputs;     /* the input history, from cvs2.cfg and F1's VIDEO */
int host_hitboxes;  /* the hitbox overlay, from cvs2.cfg and F1's VIDEO */
void state_add_kept(void* p, size_t n, const char* name);     /* naomi_state.h */
void gr_state(void (*add)(void* p, size_t n, const char* name));  /* groove_run.c */

static unsigned char tag_ram[4][0x180000] __attribute__((aligned(32)));

/* a fighter bank past the sides' own two (game_file.c) */
void* host_tag_bank(int i) {
    return tag_ram[i & 3];
}

/* a test run's own settings for the assists (environment, for the test runs only; the game's own play reads none): CVS2_ASSIST_SWEEP=1
   has P1 call each character's three assists one after another, with both sides' vitality kept full (what 0);
   CVS2_ASSIST_TYPE=n forces every assist's type (1) and CVS2_ASSIST_CHAR=n its character (2), CVS2_ASSIST_HP=n the vitality
   it comes with in thousandths (3), CVS2_ASSIST_RED=1 red health on */
extern int host_red;
int host_assist_test(int what) {
    static int got, vals[5] = { 0, -1, -1, -1, -1 };
    if (!got) {
        const char* s;
        got = 1;
        if (getenv("CVS2_FRAMES") == NULL) {
            return what == 0 ? 0 : -1;
        }
        if ((s = getenv("CVS2_ASSIST_SWEEP")) != NULL) {
            vals[0] = atoi(s);
        }
        if ((s = getenv("CVS2_ASSIST_TYPE")) != NULL) {
            vals[1] = atoi(s);
        }
        if ((s = getenv("CVS2_ASSIST_CHAR")) != NULL) {
            vals[2] = atoi(s);
        }
        if ((s = getenv("CVS2_ASSIST_HP")) != NULL) {
            vals[3] = atoi(s);      /* the member's vitality when called, in thousandths (3) */
        }
        if ((s = getenv("CVS2_ASSIST_POKE")) != NULL) {
            vals[4] = atoi(s);      /* the other side acts against the assist: 1 strikes, 2 tags, 3 low vitality, 4 jumps (4) */
        }
        if (getenv("CVS2_ASSIST_OFF") != NULL) {
            host_assist = 0;        /* the tag assists off, as the setup screen's row has them */
        }
        if (getenv("CVS2_ASSIST_RED") != NULL) {
            host_red = atoi(getenv("CVS2_ASSIST_RED"));
        }
        if (vals[0] != 0) {
            host_cheats = 3 | 16;   /* vitality of both, and the clock */
            if (vals[4] == 3) {
                host_cheats = 1 | 16;   /* the other side can go down */
            }
            if (vals[4] == 5) {
                host_cheats = 2 | 16;   /* the first side can go down */
            }
        }
    }
    return vals[what];
}

int host_tag;       /* the match is a tag one, chosen in the mode menu (or a replay's) */
int host_pair;      /* each team has two members and no more, chosen in the mode menu */
int host_assist = 1;    /* tag assists on: HP+MK and MP+HK call a waiting member to do a move (pl_main.c); with 0 a tag match is as it was */
int host_red;       /* red health on, from the setup screen's RED HEALTH row (or a replay's) */
int host_red_cap[2]; /* each side's fighter's red health ceiling: the most it can heal back to, in vitality */
int host_dmg = 4;   /* the match's damage, in quarters (4 is as the game has it), chosen on the setup screen (or a replay's) */
int host_meter = 4; /* what the fighters earn of their gauges, in quarters, chosen on the setup screen (or a replay's) */
short host_meter_rest[2];   /* each side's quarters left over, carried to its next gain */
unsigned int host_seed_salt;   /* the clock at the start, for the game's own draws; 0 in netplay, both sides alike */
int host_netplay;   /* a netplay match: both sides alike, so none of this player's own files */
int host_cheats;    /* HOST_CHEAT_* bits, from cvs2.cfg and F1's CHEATS; never in netplay or a test run */
int host_unlock;    /* the Dreamcast's bosses and hidden stages open for each game (o_sub1.c), never saved */
int host_match_type = -1;   /* the arcade's match: 0 ratio, 1 3 on 3, 2 single; -1 the test menu's */
int host_boss_rush;         /* one player's games against the bosses */
int host_loads_now;
int host_mixed_text;        /* netplay: the two sides' languages differ */
int host_net_menu;
int host_net_ask;           /* the Dreamcast's NETWORK MODE chosen */
uint32_t host_tex_serials;
/* the log's file and the front end's hooks: here, a restart doesn't clear them */
FILE* host_log_file;    /* a copy of the log, written as it goes (the PC's cvs2.log) */
void (*host_crumb)(const char* what);
void (*nl_palette_show)(uint16_t* lines);   /* the players' own colours (custom_color.c) */

static const HOST_SPAN host_span = { host_span_data_begin, host_span_data_end, host_span_bss_begin, host_span_bss_end };

static struct {
    const HOST_SPAN* span;
    char* data;
} kept[5];          /* the host, the arcade's two games and test program, and the Dreamcast's */
static int nkept;

/* 0 if s was kept already */
static int keep(const HOST_SPAN* s) {
    size_t n = (size_t)(s->data_end - s->data);
    char* p;
    int i;
    for (i = 0; i < nkept; i++) {
        if (kept[i].span == s) {
            return 0;
        }
    }
    p = host_try_malloc(n);
    if (p == NULL || nkept == sizeof kept / sizeof kept[0]) {
        host_log("could not keep a program's data: it cannot be restarted");
        free(p);
        return 1;
    }
    memcpy(p, s->data, n);
    kept[nkept].span = s;
    kept[nkept].data = p;
    nkept++;
    return 1;
}

void host_keep_start(void) {
    (void)keep(&host_span);
}

void host_keep_program(const HOST_PROGRAM* program) {
    const HOST_SPAN* s = &program->span;
    if (keep(s)) {
        memset(s->bss, 0, (size_t)(s->bss_end - s->bss));
    }
}

/* a block that outlives the restarts, so that the same program's next start finds its memory whole: the one held if
   it is that size, else a new one */
void* host_keep_block(size_t size) {
    static void* block;
    static size_t held;
    if (block == NULL || held != size) {
        free(block);
        block = malloc(size);
        held = block != NULL ? size : 0;
    }
    return block;
}

void (*host_restart_hook)(int after);
void (*host_stop_hook)(void);

/* the switch between the game and its test program keeps what the board's backup memory holds: the
   credits and the coin book-keeping */
void host_restart(void) {
    static char board[4096];
    size_t size;
    void* backup = host_board_backup(&size);
    int i;
    if (size > sizeof board) {
        host_log("the board's backup memory is larger than restart.c keeps");
        size = 0;
    }
    memcpy(board, backup, size);
    if (host_stop_hook != NULL) {
        host_stop_hook();
    }
    board_stop();
    if (host_restart_hook != NULL) {
        host_restart_hook(0);
    }
    for (i = 0; i < nkept; i++) {
        const HOST_SPAN* s = kept[i].span;
        memcpy(s->data, kept[i].data, (size_t)(s->data_end - s->data));
        memset(s->bss, 0, (size_t)(s->bss_end - s->bss));
    }
    memcpy(host_board_backup(&size), board, size);
    if (host_restart_hook != NULL) {
        host_restart_hook(1);
    }
}

/* the port's memory the game's frames change, for rollback to keep: tag's, and Groove Endless's cards */
void host_game_state(void (*add)(void* p, size_t n, const char* name)) {
    state_add_kept(tag_ram, sizeof tag_ram, "tag fighters");
    add(&host_tag, sizeof host_tag, "tag match");
    add(&host_pair, sizeof host_pair, "teams of two");
    add(&host_assist, sizeof host_assist, "tag assists");
    add(&host_dmg, sizeof host_dmg, "damage");
    add(&host_meter, sizeof host_meter, "meter gain");
    add(host_meter_rest, sizeof host_meter_rest, "meter gain left over");
    add(&host_red, sizeof host_red, "red health");
    add(host_red_cap, sizeof host_red_cap, "red health ceiling");
    gr_state(add);
}

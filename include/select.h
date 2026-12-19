/* The character select's work (SEL_WORK): the arcade's select, and the Dreamcast's own. */
#ifndef SELECT_H
#define SELECT_H

#include "types.h"
#include "pl_work.h"

/* the grid's cells past the characters (0 to PL_MAX - 1): the Capcom side's and the SNK side's */
#define SEL_RANDOM_C	48	/* a random character */
#define SEL_END_C		49	/* the team ends with the members chosen (not in single battles, or where the mode sets the members) */
#define SEL_RANDOM_S	50
#define SEL_END_S		51
/* and the Dreamcast grid's (sel_grid) */
#define SEL_DC_END		48	/* the team ends with the members chosen */
#define SEL_DC_RANDOM_C	49	/* the Capcom side's random cell */
#define SEL_DC_RANDOM_S	50
#define SEL_DC_NONE		52	/* no cell */

/* a cell of the select's grid */
typedef struct SEL_CELL {
	Uint8	x;		/* 000: its column */
	Uint8	y;		/* 001: and its row */
} SEL_CELL;

/* a picture's place in its texture */
typedef struct {
	Float	u, v ;
} SEL_UV ;

typedef struct SEL_WORK {
	Uint8	r_no[4];	/* 000: the select's step, and the steps within it */
	Uint8	pl_r_no[2];	/* 004: each side's step (on the Dreamcast, by the select's type) */
	Uint8	now_sel_no[2];	/* 006: in the arcade, the member each side is choosing; on the Dreamcast, the character
				   its cursor is on (as SEL_DC_END ...; the handicap, in esel_handi) */
	Uint8	end_sel_pl;		/* 008: the sides done, a bit each; in a network game, the side that chooses the stage */
	Uint8	sel_status;		/* 009: the sides whose team is chosen, a bit each */
	Uint16	sel_timer;		/* 00a: the frames the select has run; in a network game, the frames left to choose */
	Uint16	free_timer0;		/* 00c: the frames a step waits */
	Sint8	cursor_pos[2][2];	/* 00e: each side's cursor on the grid: [0] its column, [1] its row */
	Uint8	groove_cur[2];	/* 012: the groove each side's cursor is on, in its list */
	Uint8	sel_wait_flag[2];	/* 014: each side's cursor's look: 1 chosen, 2 and 3 as the choice is made (on the Dreamcast, 1 done) */
	Sint8	ratio_ratio[2];	/* 016: each side's choice of how its ratio is shared (sel_ratio_tbl); on the Dreamcast also of its order (sel_order) */
	Sint8	end_ratio;	/* 018: at the select's end, the sides whose order and ratios are chosen, a bit each, and 48
				   once it is over; on the Dreamcast, the members of a team when the mode sets them, 0 any */
	Uint8	free_timer1[2];	/* 019: each side's timer: the frames till the random cells' next character; at the select's end, a
				   frame's wait after a side moves its choice */
	Uint8	sel_end_status;	/* 01b: in the arcade, 1 once the grooves are chosen and 0xff once the select is over (at 1 a side
				   choosing again keeps its groove); in a Dreamcast network game, the stage a random choice gives */
	Uint8	keep_sanka_flag;	/* 01c: the sides choosing, a bit each */
	Sint8	rnd_pl_type[2];	/* 01d: each side's random cells' character, in sel_random_tbl */
	Uint8	freeDT;		/* 01f: the select's type, by the mode (sel_type_tbl): 4 the training's */
} SEL_WORK;

/* a select model's turn as it moves into place */
typedef struct {
	VEC3	rot_spd ;	/* 000: the turn each frame */
	VEC3	rot_add ;	/* 00c: added to rot_spd each frame */
} SEL_LOCAL ;

/* a scene's work keeps its own data over a fighter's fields from 0a0 */
#define SEL_WK( w )	( ( SEL_LOCAL * )&( w )->table_bin )

/* the character no is set in the bits of mask */
#define SEL_BIT( mask, no )	( ( mask )[( no ) / 32] & ( 1 << ( ( no ) % 32 ) ) )

extern Sint8 sel_ratio_tbl[3][3][3] ;	/* sel_end.c: each member's ratio less one, by the members and the choice */
extern Sint8 ratio_sel_pl_check( PLAYER_WORK *w ) ;	/* sel_end.c: set if the side started the game */
extern Sint8 ratio_sel_team_check( PLAYER_WORK *w ) ;	/* sel_end.c: set if the side's team has more than one member */
extern void dm02_00_set( void ) ;	/* sel_ratio.c: the ratio screen's models */
extern void dm02_00_set2( void ) ;	/* sel_ratio.c: each side's members' faces and ratios */
extern void dm02_00_set4( PLAYER_WORK *w ) ;	/* sel_ratio.c: a side's OK */
extern void sel_spark_set( PLAYER_WORK *w ) ;	/* sel_ratio.c: four sparks off a side's band */
extern void sel_item00_set( void ) ;	/* sel_model.c: the select's back */

/* the members are a set number, so END can't be chosen; and that number, 0 when it is not */
#ifdef HOST_PORT
#define TEAM_SET	( Sys->fix_mode || host_pair )
#define TEAM_PICKS	( host_pair ? 2 : Sys->fix_mode )
#else
#define TEAM_SET	Sys->fix_mode
#define TEAM_PICKS	Sys->fix_mode
#endif

#endif

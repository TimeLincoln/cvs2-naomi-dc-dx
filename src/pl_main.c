/* The fighters' frame: who faces where, their stick and buttons read, the order they move in, a
   fighter's start, its move by routine, its guard, and the commands' works cleared. */
#include "work.h"
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_com.h"
#include "se_req.h"
#include "hit.h"
#include "pl_main.h"
#include "pl_nml.h"
#include "pl_sub.h"
#include "cpu.h"
#include "cpu_level.h"
#include "chrmove.h"
#include "pl2d_def.h"
#include "pl1e_def.h"	/* Nakoruru's hawk, which an assist of hers brings */
#ifdef HOST_PORT
#include "groove_run.h"	/* Groove Endless's cards (port/sys/groove_run.c): each hook below is inert until a run starts */
#endif

extern void *memset( void *s, int c, unsigned long n ) ;

#define KEY_LR	( KEY_LEFT | KEY_RIGHT )	/* the stick's two sides, swapped for a fighter facing right */

Uint8 reversal_timer[2] ;	/* the frames each side's REVERSAL! is shown */
static Sint16 vital_rec_timer[2] ;	/* the frames before each side's life comes back, on the Dreamcast */
static Sint8 vital_rec_flag[2] ;	/* and set while it does */
Sint16 catch_rl, catch_x, catch_em_x ;	/* a throw's way, and the two places, kept for an escape */
Sint8 pl_action_flag[2] ;	/* set as each side attacks or throws */
Sint8 gp_penalty[2], gp_hp_max[2], gp_hp_min[2] ;	/* the groove's penalty and life limits */
static Sint16 gp_penalty_timer[2], gp_hp_max_timer[2], gp_hp_min_timer[2], gp_jmark_timer[2] ;	/* the groove's timers: the round's time as it starts, read by nothing */
Sint8 gp_guard_timer[2] ;	/* the frames each side has held back, up to 40 */
extern const Sint8 *pl_guard_rec_tbl[] ;	/* each character's guard levels */
extern void ( *pl_sp_clr_jmp[] )( PLAYER_WORK *w ) ;	/* each character's commands cleared */

static void player_move_main( void ) ;
static void pl_lever_set( PLAYER_WORK *w ) ;
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em ) ;
static void player_move( PLAYER_WORK *w ) ;
static void pl_init( PLAYER_WORK *w ) ;
static void pl_move( PLAYER_WORK *w ) ;
static void vit_rcv_sub( PLAYER_WORK *w ) ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
extern void host_log( const char *, ... ) ;
int tag_jumping_in( PLAYER_WORK *w ) ;
static void tag_check( PLAYER_WORK *w ) ;
static void tag_to( PLAYER_WORK *w, int j, int how ) ;
static void snap_move( void ) ;
static void snap_clear( int side ) ;
static Sint16 snap_lock[2][3] ;	/* the frames before a member snapped out may come in, or be called, again */
extern int tag_ko_recovery( void ) ;	/* s_play.c */
extern void hibiki_mp_off( PLAYER_WORK *w ) ;	/* pl_char.c */
extern void surv_team_fight_end( PLAYER_WORK *w, int match_won ) ;	/* dc/surv.c, these three */
extern int surv_member_hp( int slot ) ;
extern void surv_member_fell( PLAYER_WORK *w ) ;
static void tag_vital( PLAYER_WORK *w ) ;
static void assist_move( void ) ;
static void assist_sweep( void ) ;
static void assist_poke( void ) ;
static int assist_call( PLAYER_WORK *p, int j ) ;
static void assist_draw( int side ) ;
static int assist_computer( PLAYER_WORK *w ) ;
static int assist_bench( int side, int m ) ;
static int assist_cooling( int side ) ;
static Uint8 assist_lit[2][3] ;	/* frames since each member could be called as an assist again, up to 255 */
static Uint8 assist_drawn[2] ;	/* whether a computer side has drawn its checks for the match */
static void assist_clear( int side ) ;
static void assist_partners_off( PLAYER_WORK *a ) ;
extern void tag_faces_send( PLAYER_WORK *pl ) ;	/* tex_load.c */
int assist_is( PLAYER_WORK *w ) ;
void assist_cancel( int side, int member ) ;
static int assist_isout( int side, int member ) ;
#endif

/****************************************************************/
/*			The two fighters' frame: their facing, their		*/
/*			switches, their moves and which is drawn in front	*/
/****************************************************************/
void move_player_work( void )
{
	chr_dir_sub( &player_work[0], &player_work[1] ) ;
	chr_dir_sub( &player_work[1], &player_work[0] ) ;
	player_work[0].jump_flag_old = player_work[0].jump_flag ;
	player_work[1].jump_flag_old = player_work[1].jump_flag ;
	player_work[1].reversal_flag = player_work[0].reversal_flag = 0 ;
	if( Sys->slow_busy_flag == 0 ){
#if defined( HOST_PORT ) && defined( TARGET_DC )
		assist_poke() ;
#endif
		pl_lever_set( &player_work[0] ) ;
		pl_lever_set( &player_work[1] ) ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
		snap_move() ;
		tag_check( &player_work[0] ) ;
		tag_check( &player_work[1] ) ;
#endif
		player_move_main() ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
		assist_sweep() ;
		assist_move() ;
#endif
	}
	if( player_work[0].yusen_flag != 0 || player_work[1].yusen_flag != 0 ){
		player_work[0].pl_chr_prio = 0 ;
		player_work[1].pl_chr_prio = 0 ;
		if( player_work[0].yusen_flag != 0 ){
			if( player_work[0].yusen_flag < 0 ){
				if( player_work[1].yusen_flag < 0 ) player_work[1].pl_chr_prio += 8 ;
				else player_work[0].pl_chr_prio += 8 ;
			}
			else player_work[1].pl_chr_prio += 8 ;
		} else if( player_work[1].yusen_flag < 0 ) player_work[1].pl_chr_prio += 8 ;
		else player_work[0].pl_chr_prio += 8 ;
		if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
			player_work[0].obj_prio = 3 ;
			player_work[1].obj_prio = 4 ;
		} else {
			player_work[0].obj_prio = 4 ;
			player_work[1].obj_prio = 3 ;
		}
	} else {
		pl_yusen_set( &player_work[0] ) ;
		pl_yusen_set( &player_work[1] ) ;
		if( player_work[0].catch_flag == 0 && player_work[1].catch_flag == 0 ){
			if( player_work[0].pl_chr_prio < player_work[1].pl_chr_prio ){
				player_work[0].obj_prio = 3 ;
				player_work[1].obj_prio = 4 ;
			} else {
				player_work[0].obj_prio = 4 ;
				player_work[1].obj_prio = 3 ;
			}
		} else {
			if( player_work[0].catch_flag == 1 ){
				if( player_work[1].pl_catch_prio == 0 ){
					player_work[0].obj_prio = 4 ;
					player_work[1].obj_prio = 3 ;
				} else {
					player_work[0].obj_prio = 3 ;
					player_work[1].obj_prio = 4 ;
				}
			} else if( player_work[0].pl_catch_prio == 0 ){
				player_work[1].obj_prio = 4 ;
				player_work[0].obj_prio = 3 ;
			} else {
				player_work[1].obj_prio = 3 ;
				player_work[0].obj_prio = 4 ;
			}
		}
	}
}

/*==============================================================*/
/*	The two fighters moved: the one whose catch_flag is above 0	*/
/*	first, else in an order at random; one below 0 moves twice	*/
/*==============================================================*/
static void player_move_main( void )
{
	if( player_work[0].catch_flag != 0 || player_work[1].catch_flag != 0 ){
		if( player_work[0].catch_flag > 0 ){
			player_move( &player_work[0] ) ;
			player_move( &player_work[1] ) ;
		} else {
			player_move( &player_work[1] ) ;
			player_move( &player_work[0] ) ;
		}
	} else if( !( Rnd() & 1 ) ){
		player_move( &player_work[0] ) ;
		player_move( &player_work[1] ) ;
		if( player_work[0].catch_flag < 0 ) player_move( &player_work[0] ) ;
	} else {
		player_move( &player_work[1] ) ;
		player_move( &player_work[0] ) ;
		if( player_work[1].catch_flag < 0 ) player_move( &player_work[1] ) ;
	}
}

/*==============================================================*/
/*	The stick and buttons read for this frame: as they are,		*/
/*	back and forward by the facing, and by pl_chr_dir			*/
/*==============================================================*/
static void pl_lever_set( PLAYER_WORK *w )
{
	Uint16 sw ;

	if( !w->pl_enemy_flag ){
		w->pl_io_buff.old = w->pl_io_buff.new ;
		w->pl_io_buff.on1 = w->pl_io_buff.on ;
		w->pl_io_buff.new = w->sw_buff->new ;
		w->pl_io_buff.on = ~w->pl_io_buff.old & w->pl_io_buff.new ;
		w->pl_io_buff.off = ~w->pl_io_buff.new & w->pl_io_buff.old ;
		w->pl_io_buff.trg = w->pl_io_buff.new ^ w->pl_io_buff.old ;
		w->pl_sw_buff.old = w->pl_sw_buff.new ;
		w->pl_sw_buff.on1 = w->pl_sw_buff.on ;
		w->pl_sw_buff.new = w->pl_io_buff.new ;
		w->pl_sw_buff.on = w->pl_io_buff.on ;
		w->pl_sw_buff.off = w->pl_io_buff.off ;
		if( w->chr_dir ){
			if( ( sw = w->pl_sw_buff.new & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.new ^= KEY_LR ;
			if( ( sw = w->pl_sw_buff.on & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.on ^= KEY_LR ;
			if( ( sw = w->pl_sw_buff.off & KEY_LR ) && sw != KEY_LR ) w->pl_sw_buff.off ^= KEY_LR ;
		}
		w->pl_sw_buff.trg = w->pl_sw_buff.new ^ w->pl_sw_buff.old ;
		w->atck_lever = w->pl_sw_buff.new ;
		w->pl_sp_buff.old = w->pl_sp_buff.new ;
		w->pl_sp_buff.on1 = w->pl_sp_buff.on ;
		w->pl_sp_buff.new = w->pl_io_buff.new ;
		w->pl_sp_buff.on = w->pl_io_buff.on ;
		w->pl_sp_buff.off = w->pl_io_buff.off ;
		if( w->pl_chr_dir ){
			if( ( sw = w->pl_sp_buff.new & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.new ^= KEY_LR ;
			if( ( sw = w->pl_sp_buff.on & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.on ^= KEY_LR ;
			if( ( sw = w->pl_sp_buff.off & KEY_LR ) && sw != KEY_LR ) w->pl_sp_buff.off ^= KEY_LR ;
		}
		w->pl_sp_buff.trg = w->pl_sp_buff.new ^ w->pl_sp_buff.old ;
		if( pl_win_ck( w ) != 1 ) return ;
		w->atck_lever = 0 ;
		if( w->routine_1 == 4 && w->routine_1 == 6 ) return ;	/* never both: the switches are always cleared */
	}
	memset( &w->pl_sw_buff, 0, sizeof( PL_SW ) * 3 ) ;
}

/*==============================================================*/
/*	pl_chr_dir: 1 when em is on w's left, kept while they are		*/
/*	within 8 of each other										*/
/*==============================================================*/
static void chr_dir_sub( PLAYER_WORK *w, PLAYER_WORK *em )
{
	Sint16 dx ;
	Uint8 rl ;

	dx = w->xyz.x.w.h - em->xyz.x.w.h ;
	if( dx < 0 ){
		rl = 1 ;
		dx = -dx ;
	} else {
		rl = 0 ;
	}
	dx += 8 ;
	if( dx > 16 ) w->pl_chr_dir = rl ;
}

/*==============================================================*/
/*	A fighter's move for the frame: its start the first time	*/
/*==============================================================*/
static void player_move( PLAYER_WORK *w )
{
	if( w->routine_0 == 0 ){
		pl_init( w ) ;
		w->in_screen = 1 ;
		w->chr_dir = w->pl_id ^ 1 ;
	} else {
		pl_move( w ) ;
	}
}

/*==============================================================*/
/*	A fighter's start: on the floor at its side's place, with	*/
/*	its vitality, standing										*/
/*==============================================================*/
static void pl_init( PLAYER_WORK *w )
{
	land_pos_set( w ) ;
	pl_to_clr( w ) ;
	w->be_flag = 1 ;
	w->routine_0 ++ ;
	w->routine_1 = 7 ;
	w->routine_2 = 0 ;
	w->routine_3 = 0 ;
	pl_type_set( w ) ;
	oni_tbl_set() ;
#ifdef CVS2_REV2
	w->xyz = pl_init_pos_tbl[w->pl_id] ;
#else
	w->xyz.x.l = pl_init_pos_tbl[w->pl_id].x.l ;
	w->xyz.y.l = pl_init_pos_tbl[w->pl_id].y.l ;
	w->xyz.z.l = pl_init_pos_tbl[w->pl_id].z.l ;
#endif
	w->land_pos = w->xyz.y.w.h ;
	pl_action_flag[w->pl_id] = 0 ;
	gp_guard_timer[w->pl_id] = 0 ;
	gp_penalty[w->pl_id] = 0 ;
	gp_hp_max[w->pl_id] = 0 ;
	gp_hp_min[w->pl_id] = 0 ;
	gp_jmark_timer[w->pl_id] = Sys->round_timer0 ;
	gp_penalty_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_max_timer[w->pl_id] = Sys->round_timer0 ;
	gp_hp_min_timer[w->pl_id] = Sys->round_timer0 ;
	w->pl_piyo_flag = 0 ;
	w->dm_dm_cnt = 0 ;
	w->win_flag = 0 ;
	if( Sys->win_player == w->pl_id ){
		w->damage_new = w->keep_damage_new ;
		w->damage_old = w->keep_damage_new ;
	} else {
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef CVS2_REV2
	if( Sys->battle_type == BATTLE_SINGLE ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#ifdef TARGET_DC
	if( surv_team && !w->pl_enemy_flag ){	/* the ratio run: each member's own vitality, what is left */
		w->damage_new = w->damage_old = w->damage_max * surv_hp[w->team_order[w->team_no]] / 1000 ;
	}
	else if( Sys->cs_mode_flag == HOME_SURVIVAL && !surv_team ){	/* survival */
		if( w->pl_demo_bit & 16 ){
			w->damage_new = w->keep_damage_new ;
			w->damage_old = w->keep_damage_new ;
		} else {
			w->damage_new = w->damage_max ;
			w->damage_old = w->damage_max ;
		}
	}
	if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){	/* versus and replays: the vitality by the handicap */
		if( Sys->win_player != w->pl_id || Sys->round_mode ){
			w->damage_old = w->damage_new = w->damage_max / 8 * Sys->handicap[w->pl_id] ;
			w->vs_damage_max = w->damage_new ;
		}
	}
#endif
#else
	if( Sys->round_mode ){
		w->damage_new = w->damage_max ;
		w->damage_old = w->damage_max ;
	}
#endif
#if defined( HOST_PORT ) && defined( TARGET_DC )
	tag_vital( w ) ;
#endif
#ifdef HOST_PORT
	if( host_dmg > 20 && !host_tag ) w->damage_new = w->damage_old = w->damage_max ;	/* 1 HIT and 2 HIT, not tag: the one moving on starts each round whole, not with what it had left */
#endif
#ifdef HOST_PORT
	host_red_cap[w->pl_id] = w->damage_new ;	/* red health: nothing to come back as a fighter starts */
#endif
	pl_char_set( w, 0, 0 ) ;
	if( Sys->appear_skip ) pl_to_normal( w ) ;
}

#if defined( HOST_PORT ) && defined( TARGET_DC )
/* ---- tag ---- */
extern void pl_data_load( PLAYER_WORK *pl ) ;	/* game_file.c */
extern void pl_sound_load( void ) ;				/* sound.c */
extern void edit_player_set( PLAYER_WORK *w ) ;

static Sint16 tag_hp[2][3] ;	/* a member's vitality as it left, thousandths, plus one; 0 it has not */
static Sint16 tag_red[2][3] ;	/* and its red health's ceiling as it left, the same way */
static Sint16 tag_wait[2][3] ;	/* the frames before a benched member's red health starts to come back */
static Sint16 tag_beat[2][3] ;	/* and the frames since it last gained */
static Sint8 tag_now ;		/* set while a tag starts the incoming fighter */
static Sint32 tag_point[2] ;	/* frames the fighter has been in, for the computer's tags */
#define TAG_POSE	18	/* a tag's frames from the buttons to the next one's coming in: the one leaving taunts, as Marvel vs. Capcom 2's poses for as long */
static Uint8 tag_pose[2] ;	/* frames left of the first, 0 when no tag is on its way */
static Uint8 tag_posed[2] ;	/* the place in the order of the one to come in */
Uint8 tag_cue[2] ;				/* the computer has just picked an attack script (cpu.c): it may tag instead */
static Uint8 tag_entry[2] ;	/* frames since the incoming fighter jumped in, 0 when none has */

#define TAG_KICK	1	/* the entry's attack: a jumping heavy kick, this many frames in (at once, as in Marvel vs. Capcom 2) */
static Uint8 tag_air[2] ;		/* the incoming fighter has not landed yet */
static Uint8 tag_ko[2] ;		/* frames a fallen member has lain */
#define TAG_OUT	80	/* how far outside the screen's edge behind the leaving fighter it starts, as in Marvel vs. Capcom 2's */
#define TAG_HIGH	64	/* and how far above the floor */
#define TAG_SPEED	0x120000	/* its speed across the screen, 18 a frame: Marvel vs. Capcom 2's 30 of its units, of 1.667 to a dot */

/* the ghost is an effect's work, smaller than a fighter's: every field it is given must be inside it */
_Static_assert( __builtin_offsetof( PLAYER_WORK, master_add ) + sizeof( ((PLAYER_WORK *)0)->master_add ) <= WORK_SIZE, "master_add is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, table_bin ) + sizeof( ((PLAYER_WORK *)0)->table_bin ) <= WORK_SIZE, "table_bin is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, pl_type ) + sizeof( ((PLAYER_WORK *)0)->pl_type ) <= WORK_SIZE, "pl_type is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, pl_no ) + sizeof( ((PLAYER_WORK *)0)->pl_no ) <= WORK_SIZE, "pl_no is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, obj_color ) + sizeof( ((PLAYER_WORK *)0)->obj_color ) <= WORK_SIZE, "obj_color is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, obj_prio ) + sizeof( ((PLAYER_WORK *)0)->obj_prio ) <= WORK_SIZE, "obj_prio is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, prio_level ) + sizeof( ((PLAYER_WORK *)0)->prio_level ) <= WORK_SIZE, "prio_level is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, draw_type ) + sizeof( ((PLAYER_WORK *)0)->draw_type ) <= WORK_SIZE, "draw_type is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, col ) + sizeof( ((PLAYER_WORK *)0)->col ) <= WORK_SIZE, "col is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, scale ) + sizeof( ((PLAYER_WORK *)0)->scale ) <= WORK_SIZE, "scale is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, src_mode ) + sizeof( ((PLAYER_WORK *)0)->src_mode ) <= WORK_SIZE, "src_mode is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, dst_mode ) + sizeof( ((PLAYER_WORK *)0)->dst_mode ) <= WORK_SIZE, "dst_mode is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, xyz ) + sizeof( ((PLAYER_WORK *)0)->xyz ) <= WORK_SIZE, "xyz is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, chr_dir ) + sizeof( ((PLAYER_WORK *)0)->chr_dir ) <= WORK_SIZE, "chr_dir is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_x ) + sizeof( ((PLAYER_WORK *)0)->rate_x ) <= WORK_SIZE, "rate_x is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_y ) + sizeof( ((PLAYER_WORK *)0)->rate_y ) <= WORK_SIZE, "rate_y is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_gx ) + sizeof( ((PLAYER_WORK *)0)->rate_gx ) <= WORK_SIZE, "rate_gx is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, rate_gy ) + sizeof( ((PLAYER_WORK *)0)->rate_gy ) <= WORK_SIZE, "rate_gy is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, code_ptr ) + sizeof( ((PLAYER_WORK *)0)->code_ptr ) <= WORK_SIZE, "code_ptr is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, cg_ctr ) + sizeof( ((PLAYER_WORK *)0)->cg_ctr ) <= WORK_SIZE, "cg_ctr is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, cg_end_flag ) + sizeof( ((PLAYER_WORK *)0)->cg_end_flag ) <= WORK_SIZE, "cg_end_flag is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, spr_no ) + sizeof( ((PLAYER_WORK *)0)->spr_no ) <= WORK_SIZE, "spr_no is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, jmp_addr ) + sizeof( ((PLAYER_WORK *)0)->jmp_addr ) <= WORK_SIZE, "jmp_addr is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, be_flag ) + sizeof( ((PLAYER_WORK *)0)->be_flag ) <= WORK_SIZE, "be_flag is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, in_screen ) + sizeof( ((PLAYER_WORK *)0)->in_screen ) <= WORK_SIZE, "in_screen is past an effect's slot" ) ;
_Static_assert( __builtin_offsetof( PLAYER_WORK, routine_1 ) + sizeof( ((PLAYER_WORK *)0)->routine_1 ) <= WORK_SIZE, "routine_1 is past an effect's slot" ) ;

static PLAYER_WORK tag_left[2][3] ;	/* each member as it last left, for its shots still flying */

/* whether x is on a shots' list (a shot itself, kept by tag_keep_shots as the others are), not an effect */
static int tag_on_hitck( PLAYER_WORK *x )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < SHOT_LIST_MAX ; i ++ )
		for( ew = Hitck_chain_top[i] ; ew ; ew = ew->work_next ) if( ew == x ) return 1 ;
	return 0 ;
}

/* a shot goes away once its thrower's character changes, so those still flying are given the thrower as it left:
   they fly on, and hit with its data */
static void tag_keep_shots( PLAYER_WORK *w, int m )
{
	PLAYER_WORK *ew, *nx ;
	int i ;

	tag_left[w->pl_id][m] = *w ;
	for( i = 0 ; i < SHOT_LIST_MAX ; i ++ )
		for( ew = Hitck_chain_top[i] ; ew ; ew = nx ){
			nx = ew->work_next ;
			if( ew->master_add != w ) continue ;
			if( w->pl_type == 39 && ew == w->pl_shl_adrs ){	/* Chang's companion Choi (kept out from his start, hit like a fighter) is no shot: it goes with him, tagged out or fallen */
				Push_hitck( ew ) ;
				continue ;
			}
			/* a shot that goes with an effect of the fighter's (Mamahaha's attacks, Rolento's from the effect that set
			   it): the effect leaves with the fighter (its character changes), so the shot goes too, not left following
			   a work given back */
			if( ew->ef_w && ew->ef_w != w && ew->ef_w->master_add == w && !tag_on_hitck( ew->ef_w ) ){
				if( w->pl_shl_cnt > 0 ) w->pl_shl_cnt -- ;	/* as its own end does */
				if( w->pl_shl_adrs == ew ) w->pl_shl_adrs = 0 ;
				Push_hitck( ew ) ;
				continue ;
			}
			ew->master_add = &tag_left[w->pl_id][m] ;
		}
}

/* one picture of an animation, shown */
static void tag_frame( PLAYER_WORK *ew )
{
	ew->cg_ctr = ew->code_ptr->head.b.chr_cnt ;
	ew->cg_end_flag = ew->code_ptr->head.b.seq_type ;
	ew->spr_no = ew->code_ptr->pno ;
}

static Uint8 tag_leaving[2][3] ;	/* frames each member has been on its way out, 0 when it isn't: it counts as out meanwhile (assist_bench) */
static Uint8 tag_seen[2][3] ;	/* set by its picture each frame: without it the member is gone (assist_move) */

/* its own back jump (animation 20 of table 0); the effects' routines want fields a fighter's frames do not use */
static void tag_exit_hop( PLAYER_WORK *ew )
{
	ew->code_ptr = ( FRAME_DATA * )( ew->rate_gx + ew->table_bin->bin_tbl ) ;	/* (where tag_exit_set keeps it till it moves) */
	ew->rate_gx = 0 ;
	ew->routine_1 = 1 ;
	tag_frame( ew ) ;
}

static void tag_exit_rate( PLAYER_WORK *ew )
{
	ew->rate_x = -0x60000 ;	/* backwards */
	ew->rate_y = 0x90000 ;
	ew->rate_gy = -0x5000 ;
	rate_x_dir( ew ) ;
}

/* the leaving fighter, drawn on its way out: a back jump off the screen. Its own bank is still loaded */
static void tag_exit_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	int side = ew->pl_no, m = ew->id, d ;

	tag_seen[side][m] = 2 ;
	ew->in_screen = !fighters_dark() ;
	if( tag_leaving[side][m] < 255 ) tag_leaving[side][m] ++ ;
	if( !ew->routine_1 ){	/* still at its taunt, till that is over or the one that came in has landed */
		if( !w->jump_flag || ( ew->code_ptr->head.b.seq_type & FRAME_END ) == FRAME_END ) tag_exit_hop( ew ) ;
	} else {	/* as Marvel vs. Capcom 2's: hops till it is off the screen */
		pl_rate_add( ew ) ;
		if( ew->rate_y < 0 && ew->xyz.y.w.h <= w->land_pos ){
			ew->xyz.y.w.h = w->land_pos ;
			tag_exit_rate( ew ) ;
		}
		d = ew->xyz.x.w.h - scroll_work.center_x.w.h ;
		if( d < -( 192 + TAG_OUT ) || d > 192 + TAG_OUT ){
			tag_leaving[side][m] = 0 ;
			Push_work( ew ) ;
			return ;
		}
	}
	if( ( ew->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END && -- ew->cg_ctr == 0 ){
		ew->code_ptr ++ ;
		if( ew->cg_end_flag & FRAME_LOOP ) ew->code_ptr = ( FRAME_DATA * )( ew->table_bin->bin_tbl + ew->code_ptr->head.loop_ofs ) ;
		tag_frame( ew ) ;
	}
}

static void tag_exit_set( PLAYER_WORK *w, int m, int pose )
{
	PLAYER_WORK *ew ;
	Sint32 *top ;

	if( !( ew = Pull_work( NULL, 0, 0 ) ) ) return ;
	tag_leaving[w->pl_id][m] = 1 ;
	tag_seen[w->pl_id][m] = 2 ;
	ew->id = m ;
	ew->be_flag = 1 ;
	ew->in_screen = 1 ;
	ew->jmp_addr = tag_exit_move ;
	ew->master_add = w ;
	ew->table_bin = w->table_bin ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->obj_color = w->obj_color ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->square_flag = w->square_flag ;	/* whether its pictures are drawn at their own width */
	ew->src_mode = 4 ;	/* see through where the picture is empty */
	ew->dst_mode = 5 ;
	ew->xyz = w->xyz ;
	ew->chr_dir = w->chr_dir ;
	tag_exit_rate( ew ) ;
	top = ( Sint32 * )( w->char_tbl[0] + w->table_bin->bin_tbl ) ;
	ew->rate_gx = top[20] ;
	ew->routine_1 = 0 ;
	if( !pose ) tag_exit_hop( ew ) ;
	else {	/* the rest of its taunt first */
		ew->code_ptr = w->code_ptr ;
		ew->cg_ctr = w->cg_ctr ;
		ew->cg_end_flag = w->cg_end_flag ;
		ew->spr_no = w->spr_no ;
	}
}

/* a fighter in the air, on its way in from x (tagged in, or an assist) */
static void tag_jump_in( PLAYER_WORK *w, int x, Sint32 vx, Sint32 vy, Sint32 gy )
{
	w->xyz.x.w.h = x ;
	w->xyz.y.w.h = w->land_pos + TAG_HIGH ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 1 ;
	w->pl_stand_flag = 0 ;
	w->jump_flag = 1 ;
	w->sjump_flag = w->small_jump_flag = 0 ;
	w->dir = 1 ;
	w->rate_x = vx ;	/* forwards */
	w->rate_y = vy ;
	w->rate_gx = 0 ;
	w->rate_gy = gy ;
	rate_x_dir( w ) ;
	pl_char_set( w, 0, 19 ) ;
	pl_jump_sd( w ) ;
}

/* the incoming fighter in the air behind the place, on its way in: no rise, it comes down across the screen, at
   Marvel vs. Capcom 2's fall, 0.375 a frame a frame */
static void tag_enter( PLAYER_WORK *w )
{
	tag_jump_in( w, scroll_work.center_x.w.h + ( w->chr_dir ? -( 192 + TAG_OUT ) : 192 + TAG_OUT ), TAG_SPEED, 0, -0x6000 ) ;
	tag_entry[w->pl_id] = 1 ;
	tag_air[w->pl_id] = 1 ;
}

/* whether w is still on its way in. The computer's scripts wait for it to land (cpu.c): one starting stands the fighter,
   and in the air that left it standing there, its jump dropped */
int tag_jumping_in( PLAYER_WORK *w )
{
	if( !w->jump_flag ) tag_air[w->pl_id] = 0 ;
	return host_tag && ( tag_air[w->pl_id] || w->damage_new < 0 ) ;	/* or down, waiting for the next */
}

/* red health, each frame: the ceiling never under the vitality, and in a tag match the waiting members heal. As MvC2's
   does: a member out of play gets, after 300 frames, a 144th of its bar every 50 until it is back to its ceiling; coming
   in forfeits what is left */
void red_move( void )
{
	int side, j, m ;

	if( !host_red || Sys->cs_mode_flag == HOME_TRAINING ) return ;
	for( side = 0 ; side < 2 ; side ++ ){
		PLAYER_WORK *w = &player_work[side] ;

		if( w->damage_new > host_red_cap[side] ) host_red_cap[side] = w->damage_new ;
		if( w->damage_new <= 0 && host_red_cap[side] > 0 ) host_red_cap[side] = 0 ;	/* a fighter defeated, the last of its team or not: no red health left on its bar */
		if( !host_tag || Sys->battle_type == BATTLE_SINGLE ) continue ;
		for( j = w->team_no + 1 ; j < w->team_cnt && j < 3 ; j ++ ){
			m = w->team_order[j] ;
			if( m < 0 || m > 2 || tag_hp[side][m] <= 1 || tag_hp[side][m] >= tag_red[side][m] ) continue ;
			if( assist_isout( side, m ) ) continue ;	/* out as an assist: it heals when it leaves */
			if( tag_wait[side][m] > 0 ){
				tag_wait[side][m] -- ;
				continue ;
			}
			if( ++ tag_beat[side][m] < 50 ) continue ;
			tag_beat[side][m] = 0 ;
			tag_hp[side][m] += 7 ;	/* a 144th of the bar, in thousandths */
			if( tag_hp[side][m] > tag_red[side][m] ) tag_hp[side][m] = tag_red[side][m] ;
			{	/* and its picture in the top bar */
				extern void tag_faces_send( PLAYER_WORK *pl ) ;	/* tex_load.c */

				tag_faces_send( w ) ;
			}
		}
	}
}

/* red health, not tag: what the fighter would heal back to the ceiling as a round is won, ahead of the round's bonus */
int red_gap( PLAYER_WORK *w )
{
	int gap ;

	if( !host_red || host_tag || Sys->cs_mode_flag == HOME_TRAINING || w->damage_new <= 0 ) return 0 ;
	gap = host_red_cap[w->pl_id] - w->damage_new ;
	return gap > 0 ? gap : 0 ;
}

/* a tagged-out member's vitality in thousandths, -1 if it never left */
int tag_left_vital( int side, int member )
{
	return host_tag ? tag_hp[side][member] - 1 : -1 ;
}

/* and its red health's ceiling, -1 if it has none */
int tag_left_red( int side, int member )
{
	return host_tag && host_red && tag_red[side][member] ? tag_red[side][member] - 1 : -1 ;
}

/* a member who was tagged out comes back with what it left with; a new match forgets */
static void tag_vital( PLAYER_WORK *w )
{
	int side = w->pl_id, m = w->team_order[w->team_no] ;

	if( !tag_now ){
		tag_pose[side] = tag_point[side] = tag_cue[side] = tag_air[side] = tag_ko[side] = 0 ;
		assist_clear( side ) ;
		snap_clear( side ) ;
	}
	if( !host_tag || m < 0 || m > 2 ) return ;
	if( !tag_now && !Sys->round && !w->team_no ){
		tag_hp[side][0] = tag_hp[side][1] = tag_hp[side][2] = 0 ;
		tag_red[side][0] = tag_red[side][1] = tag_red[side][2] = 0 ;
		assist_drawn[side] = 0 ;	/* a computer draws its checks again */
		tag_wait[side][0] = tag_wait[side][1] = tag_wait[side][2] = 0 ;
		tag_leaving[side][0] = tag_leaving[side][1] = tag_leaving[side][2] = 0 ;
		memset( assist_lit[side], 255, sizeof assist_lit[side] ) ;	/* all ready, and no news */
		if( w->pl_enemy_flag && host_assist ) assist_draw( side ) ;
	}
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;	/* training fills everyone up */
	if( Sys->win_player != side && tag_hp[side][m] ) w->damage_new = w->damage_old = w->damage_max * ( tag_hp[side][m] - 1 ) / 1000 ;
}

enum { TAG_SWAP, TAG_FALLEN, TAG_SNAPPED } ;	/* how the one leaving does: by itself, knocked out, or snapped out */

/* the member at team place j takes over where this one stands; the two trade places in the order, so the one
   leaving waits among those still to fight */
static void tag_to( PLAYER_WORK *w, int j, int how )
{
	int fallen = how == TAG_FALLEN ;
	int side = w->pl_id, out = w->team_order[w->team_no], in = w->team_order[j] ;
	__typeof__( w->xyz ) at = w->xyz ;
	int face = w->chr_dir, gauge = w->sp_gauge, vital ;
	Uint8 level = w->pl_nando, rank = w->em_level ;	/* the computer's, which the clearing below would lose */
	int floor_was ;

	if( out < 0 || out > 2 || in < 0 || in > 2 ) return ;
	host_log( "tag: side %d, %s, %d game frames after its last tag", side, how == TAG_SWAP ? "a swap" : fallen ? "one knocked out" : "one snapped out", tag_point[side] ) ;
	pl_kiai_off_sd( w ) ;	/* the charge's sound loops till it is stopped, and is the shared pack's: the next one's load doesn't end it */
	assist_cancel( side, in ) ;	/* the one coming in is out as an assist */
	floor_was = w->land_pos ;
	if( how == TAG_SWAP ) tag_exit_set( w, out, 1 ) ;	/* a fallen one is just gone, and one snapped out off the screen already */
	snap_lock[side][in] = 0 ;
	tag_keep_shots( w, out ) ;
	tag_hp[side][out] = fallen ? 0 : w->damage_new * 1000 / w->damage_max + 1 ;
	tag_red[side][out] = fallen || !host_red ? 0 : host_red_cap[side] * 1000 / w->damage_max + 1 ;	/* red health: it heals while it waits, after a while */
	tag_wait[side][out] = 300 ;
	tag_beat[side][out] = 0 ;
	vital = tag_hp[side][in] ;
	if( fallen ) w->team_no = j ;	/* the order as it was: those before the one fighting are out */
	else {
		w->team_order[w->team_no] = in ;
		w->team_order[j] = out ;
	}
	w->load_dm_rate = w->team_ratio[in] ;
	w->load_pl_type = w->team_pl_type[in] ;
	w->load_color = w->team_color[in] ;
	Player_work_init( side ) ;
	hit_type_forget( w, 1 ) ;
	w->pl_nando = level ;
	w->em_level = rank ;
	tag_point[side] = 0 ;
	tag_pose[side] = 0 ;
	w->keep_sp_gauge = gauge ;
	pl_data_load( w ) ;
	pl_sound_load() ;
	edit_player_set( w ) ;
	tag_now = 1 ;
	pl_init( w ) ;
	tag_now = 0 ;
	/* as it left, or full; a survival team's one not yet out this match keeps what pl_init gave it, the last match's */
	if( vital ) w->damage_new = w->damage_old = w->damage_max * ( vital - 1 ) / 1000 ;
	else if( !( surv_team && !w->pl_enemy_flag ) ) w->damage_new = w->damage_old = w->damage_max ;
	host_red_cap[side] = w->damage_new ;	/* red health: what it had not healed back is gone as it comes in */
	host_log( "tag: side %d, member %d for %d, character %d, at y %d, floor %d (was %d), stage %d", side, in, out, w->pl_type,
		( int )at.y.w.h, ( int )w->land_pos, floor_was, stage_type ) ;
	w->xyz = at ;
	/* facing the opponent: the way the leaving one faced may be away from it (hit from behind, the opponent crossed over),
	   and the way in is from behind the new facing */
	face = w->vs_player->xyz.x.w.h > at.x.w.h ? 1 : w->vs_player->xyz.x.w.h < at.x.w.h ? 0 : face ;
	w->chr_dir = w->pl_chr_dir = face ;
	w->in_screen = 1 ;
	pl_to_normal( w ) ;
	{	/* the gauge on screen: the incoming fighter's groove's */
		extern void gauge_rebuild( PLAYER_WORK *pl_w ) ;
		gauge_rebuild( w ) ;
	}
	{	/* and the top bar's pictures */
		extern void tag_faces_send( PLAYER_WORK *pl ) ;	/* tex_load.c */

		tag_faces_send( w ) ;
	}
	tag_enter( w ) ;
}

/* free to leave: standing or crouching on the floor */
static int tag_free( PLAYER_WORK *w )
{
	return w->routine_0 == 1 && w->routine_1 == 0 && !w->jump_flag && w->damage_new > 0 && !w->catch_flag && !w->vs_player->catch_flag
		&& !w->win_flag && !Sys->no_attend_flag && !Sys->game_demo_flag && !Sys->here_busy_flag && !Sys->time_over_flag ;
}

/* each character's taunt, the number its own command gives it (cmd_provoke_ck) */
static const Uint8 tag_taunt[PL_MAX] = {
	6, 7, 1, 4, 0, 4, 2, 2, 0, 4, 2, 3, 4, 12, 10, 6,
	0, 2, 4, 6, 1, 5, 6, 1, 2, 10, 2, 5, 6, 10, 0, 2,
	6, 6, 5, 7, 8, 8, 9, 8, 6, 10, 8, 6, 7, 18, 10, 9,
} ;

/* a tag by the buttons, or the computer's: the one leaving taunts, then the swap (tag_pose_move) */
static void tag_start( PLAYER_WORK *w, int j )
{
	int side = w->pl_id ;

	tag_pose[side] = TAG_POSE ;
	tag_posed[side] = j ;
	pl_special_set( w ) ;	/* as the taunt's own command */
	w->pl_sp_kind = tag_taunt[w->pl_type] ;
	w->pl_atck_flag = 0 ;
	w->chr_dir = w->pl_chr_dir ;
}

/* whether w is taunting for a tag: no gauge from it for the opponent, and no voice, its sounds going as the next one's come in */
int tag_posing( PLAYER_WORK *w )
{
	return !assist_is( w ) && tag_pose[w->pl_id] ;
}

/* 1 while a tag is on its way. Hit or thrown, it is off */
static int tag_pose_move( PLAYER_WORK *w )
{
	int side = w->pl_id, jump, ok ;

	if( !tag_pose[side] ) return 0 ;
	jump = w->jump_flag ;
	if( w->routine_2 == 7 ) w->jump_flag = 0 ;	/* Dhalsim's taunt floats */
	ok = tag_free( w ) ;
	w->jump_flag = jump ;
	if( !ok ){
		host_log( "tag: side %d's tag was stopped, %d frames before the swap", side, tag_pose[side] ) ;
		tag_pose[side] = 0 ;
		return 1 ;
	}
	if( w->vs_player->pl_special_req ) return 1 ;	/* the opponent's super combo's start stops the fight */
	if( -- tag_pose[side] == 0 ) tag_to( w, tag_posed[side], TAG_SWAP ) ;
	return 1 ;
}

/* a member's vitality as it would come in, in thousandths */
static int tag_health( PLAYER_WORK *w, int j )
{
	int m = w->team_order[j] ;

	return m >= 0 && m < 3 && tag_hp[w->pl_id][m] ? tag_hp[w->pl_id][m] - 1 : 1000 ;
}

/* The computer's tags, after Marvel vs. Capcom 2's computer. There the tag is a step in its attack scripts, so
   here it is looked at as the computer picks an attack script, which comes at no set time: hurt and behind the
   opponent (its scripts' 8 in 32), long in, or else seldom, less so at the higher levels. None in the first
   four seconds. */
static void tag_computer( PLAYER_WORK *w )
{
	/* the chance, of 32 less one, that the partner with more vitality is the one: by the level */
	static const Uint8 healthier[32] = {
		16, 16, 16, 16, 18, 18, 20, 20, 20, 20, 22, 22, 22, 24, 24, 24,
		24, 24, 24, 24, 26, 26, 26, 26, 26, 26, 28, 28, 28, 30, 30, 30,
	} ;
	int side = w->pl_id, level = w->pl_nando > 31 ? 31 : w->pl_nando ;
	int mine, theirs, j, k, best, other, chance ;

	k = tag_cue[side] ;
	tag_cue[side] = 0 ;
	if( ++ tag_point[side] < 240 || !k || !tag_free( w ) || assist_cooling( side ) ) return ;
	j = w->team_no + 1 ;
	if( j >= w->team_cnt ) return ;
	best = other = j ;
	k = j + 1 ;
	if( k < w->team_cnt ){
		if( tag_health( w, k ) > tag_health( w, j ) ) best = k ;
		else other = k ;
	}
	mine = w->damage_new * 1000 / w->damage_max ;
	theirs = w->vs_player->damage_new * 1000 / w->vs_player->damage_max ;
	if( snap_lock[side][w->team_order[best]] ) best = other ;	/* one snapped out waits */
	if( snap_lock[side][w->team_order[other]] ) other = best ;
	if( snap_lock[side][w->team_order[best]] ) return ;
	chance = level >= 24 ? 3 : level >= 16 ? 2 : 1 ;
	if( tag_point[side] >= 20 * 60 ) chance = 4 ;
	if( mine <= 400 && theirs > mine && tag_health( w, best ) > mine ) chance = 8 ;
	if( ( int )( Rnd() & 31 ) >= chance ) return ;
	tag_start( w, ( int )( Rnd() & 31 ) > healthier[level] ? other : best ) ;
}

/* A tag team's member falling doesn't end the round: after a moment on the floor the next one comes in, and the one who
   won that gets back what a round's winner would. Returns 1 while that is so (s_play.c), 0 when the round is to end: nobody
   down, or a team with nobody left */
#define TAG_KO_WAIT	120

static void tag_ko_reward( PLAYER_WORK *w )
{
	int n = tag_ko_recovery() ;

	if( surv_team && !w->pl_enemy_flag ){	/* survival's: the whole team's, the waiting ones too */
		int i, hp ;

		w->recover_damage = n ;
		surv_team_fight_end( w, 1 ) ;
		w->recover_damage = 0 ;
		for( i = 0 ; i < 3 ; i ++ ){
			if( i != w->team_order[w->team_no] && tag_hp[w->pl_id][i] && ( hp = surv_member_hp( i ) ) >= 0 ) tag_hp[w->pl_id][i] = hp + 1 ;
		}
	}
	w->damage_new = w->damage_new + n > w->damage_max ? w->damage_max : w->damage_new + n ;
	w->damage_old = w->damage_new ;
}

static int tag_next_waits( PLAYER_WORK *w )
{
	return host_tag && Sys->battle_type != BATTLE_SINGLE && Sys->cs_mode_flag != HOME_TRAINING && w->team_no < w->team_cnt - 1 ;
}

int pl_has_next( PLAYER_WORK *em )
{
	return assist_is( em ) || tag_next_waits( em ) ;
}

int pl_finishes( PLAYER_WORK *em )
{
	return em->damage_new < 0 && !tag_next_waits( em ) && !assist_is( em ) ;
}

/* A fighter back to standing or falling lets go of the opponent it holds, or is let go of, and with two fighters the
   opponent's hold can only be with it. With assists it may be another's: an assist landing, or done with its move, would
   break the hold its side's point fighter is in, and that fighter one of its assist's */
int hold_elsewhere( PLAYER_WORK *w )
{
	int no ;

	if( assist_is( w ) ) return 1 ;
	for( no = w->pl_id & 1 ; no < ASSIST_MAX ; no += 2 ) if( assist_out( no ) && assist_work[no].catch_flag ) return 1 ;
	return 0 ;
}

int fighters_dark( void )
{
	return Sys->akebono_timer <= -1 && !player_work[0].in_screen && !player_work[1].in_screen ;
}

int tag_ko_hold( void )
{
	int i, down = 0 ;

	if( !host_tag || Sys->battle_type == BATTLE_SINGLE || Sys->cs_mode_flag == HOME_TRAINING ) return 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
		PLAYER_WORK *w = &player_work[i] ;

		if( w->damage_new >= 0 ) continue ;
		if( w->team_no >= w->team_cnt - 1 ) return 0 ;
		down |= 1 << i ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		PLAYER_WORK *w = &player_work[i] ;

		if( !( down & 1 << i ) ){
			tag_ko[i] = 0 ;
			continue ;
		}
		if( ++ tag_ko[i] < TAG_KO_WAIT ) continue ;
		/* the next one waits for the move that did it to end, so as not to knock its user out of it halfway (a
		   finishing move's blackout would stay); not for ever */
		{
			PLAYER_WORK *a = w->vs_player ;

			if( tag_ko[i] < 250 && ( Sys->akebono_timer <= -1 || ( a->routine_0 == 1 && a->routine_1 >= 2 && a->routine_1 != 4 ) ) ) continue ;
		}
		if( Sys->akebono_timer <= -1 ){	/* still dark: the stage back */
			host_log( "tag: side %d's blackout forced off, after %d frames", 1 - i, tag_ko[i] ) ;
			hibiki_mp_off( w ) ;
		}
		tag_ko[i] = 0 ;
		host_log( "tag: side %d, member %d of %d is down, the next comes in (vitality %d and %d)", i, w->team_no + 1, w->team_cnt,
			w->damage_new, w->vs_player->damage_new ) ;
		if( surv_team && !w->pl_enemy_flag ) surv_member_fell( w ) ;
		if( w->vs_player->damage_new >= 0 ) tag_ko_reward( w->vs_player ) ;
		tag_to( w, w->team_no + 1, TAG_FALLEN ) ;
	}
	/* a finishing move can go straight to its win pose, invincible, expecting the round to end (Akuma's raging demon):
	   with the next one in, back to the fight */
	for( i = 0 ; !down && i < 2 ; i ++ ){
		PLAYER_WORK *w = &player_work[i] ;

		if( w->win_flag || w->routine_0 != 1 || ( w->routine_1 != 4 && w->routine_1 != 5 ) ) continue ;
		host_log( "tag: side %d, character %d let out of a round-end pose, at y %d, floor %d, state %d %d", i, w->pl_type,
			( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_2, w->routine_3 ) ;
		if( ( int )w->xyz.y.w.h > ( int )w->land_pos ) pl_to_ochi( w ) ;	/* one finished in the air falls */
		else pl_to_normal( w ) ;
	}
	return down != 0 ;
}

/* what w's team has left, for the clock running out: each member still in, in thousandths, by its ratio where they differ */
int tag_team_left( PLAYER_WORK *w )
{
	int j, m, hp, sum = 0 ;

	for( j = w->team_no ; j < w->team_cnt && j < 3 ; j ++ ){
		m = w->team_order[j] ;
		if( m < 0 || m > 2 ) continue ;
		if( j == w->team_no ) hp = w->damage_new > 0 ? w->damage_new * 1000 / w->damage_max : 0 ;
		else if( tag_hp[w->pl_id][m] ) hp = tag_hp[w->pl_id][m] - 1 ;
		else if( surv_team && !w->pl_enemy_flag ) hp = surv_member_hp( m ) ;
		else hp = 1000 ;
		if( hp > 0 ) sum += hp * ( Sys->battle_type == BATTLE_RATIO ? w->team_ratio[m] + 1 : 1 ) ;
	}
	return sum ;
}

/* the next member's buttons, and the one's after: to tag, and to call as an assist or, after a quarter circle, snap the opponent out */
static const Uint32 tag_pair[2] = { KEY_LK | KEY_HP, KEY_LP | KEY_HK } ;
static const Uint32 assist_pair[2] = { KEY_HP | KEY_MK, KEY_MP | KEY_HK } ;

/* these buttons are taken: no attack comes out with them */
static void tag_unpress( PLAYER_WORK *w, Uint32 keys )
{
	w->pl_sw_buff.new &= ~keys ;
	w->pl_sw_buff.on &= ~keys ;
	w->pl_sw_buff.trg &= ~keys ;
	w->pl_sp_buff.new &= ~keys ;
	w->pl_sp_buff.on &= ~keys ;
	w->pl_sp_buff.trg &= ~keys ;
	w->atck_lever &= ~keys ;
}

/* a pair of buttons held together: 1, or 2 as it is pressed. The tag, the assists and the snapback all read theirs here */
static int pair_held( PLAYER_WORK *w, Uint32 pair )
{
	if( ( w->pl_sw_buff.new & pair ) != pair ) return 0 ;
	return w->pl_sw_buff.on & pair ? 2 : 1 ;
}

/* ---- the snapback ----
   After Marvel vs. Capcom 2's: a quarter circle forward with an assist's two buttons, for a level of the gauge. The fighter takes the S
   groove's charge pose while the fight stands still, as for a super combo, then does one heavy attack of its own. The opponent it hits
   flies back, slides off the screen along the floor, and the teammate the buttons say comes in. The attack is the fighter's normal one,
   done by its own routine; what differs is its hit's data, and that nothing cancels it */
extern HIT_DATA *hit_keeper[2] ;	/* hit.c */

#define SNAP_POSE	18	/* frames the pose is held */
#define SNAP_VEC	67	/* how the hit throws it back (dm_spd_no_tbl): 8 a frame, 36 high */
#define SNAP_SLIDE	0x60000	/* its speed along the floor: Marvel vs. Capcom 2's 10 of its units */
#define SNAP_POW	5	/* the hit's damage, a light attack's: it is not for that */
#define SNAP_LOCK	300	/* frames the one snapped out stays out, as Marvel vs. Capcom 2's */

enum { SN_FAR, SN_NEAR, SN_FWD } ;	/* the attack as from far, from near, or with the stick forward */
enum { SNAP_NONE, SNAP_HIT, SNAP_AWAY, SNAP_GONE } ;	/* the one hit: in the air and down, sliding, off the screen */
static const struct { Uint16 btn ; Uint8 way ; Uint8 slow ; Uint8 anim ; } snap_tbl[48] = {	/* slow: frames more its first picture is held, for the fast ones; anim: the attack's animation */
	[PL_RYU] = { KEY_HP, SN_FWD, 0, 33 },
	[PL_KEN] = { KEY_HK, SN_FWD, 0, 31 },
	[PL_CHUN_LI] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_GUILE] = { KEY_HK, SN_FWD, 0, 32 },
	[PL_ZANGIEF] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_DHALSIM] = { KEY_HK, SN_NEAR, 4, 10 },
	[PL_HONDA] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_BLANKA] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_VEGA] = { KEY_HK, SN_FWD, 0, 30 },
	[PL_SAGAT] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_BISON] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_SAKURA] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_CAMMY] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_AKUMA] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_MORRIGAN] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_EVIL_RYU] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_KYO] = { KEY_HP, SN_FWD, 0, 33 },
	[PL_IORI] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_TERRY] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_RYO] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_MAI] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_KIM] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_GEESE] = { KEY_HP, SN_FWD, 0, 30 },
	[PL_YAMAZAKI] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_RAIDEN] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_RUGAL] = { KEY_HP, SN_FAR, 0, 5 },
	[PL_VICE] = { KEY_HP, SN_FAR, 0, 5 },
	[PL_BENIMARU] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_YURI] = { KEY_HP, SN_FAR, 0, 5 },
	[PL_KING] = { KEY_HK, SN_NEAR, 4, 10 },
	[PL_NAKORURU] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_OROCHI_IORI] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_BALROG] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_DAN] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_JOE] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_EAGLE] = { KEY_HK, SN_FAR, 4, 11 },
	[PL_MAKI] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_KYOSUKE] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_ATHENA] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_CHANG] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_TODOH] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_ROCK] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_HIBIKI] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_HAOHMARU] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_YUN] = { KEY_HK, SN_FAR, 0, 11 },
	[PL_SHIN_GOUKI] = { KEY_HP, SN_FAR, 4, 5 },
	[PL_GOD_RUGAL] = { KEY_HP, SN_FAR, 0, 5 },
	[PL_ROLENTO] = { KEY_HP, SN_FAR, 4, 5 },
} ;

static COM_WORK snap_com[2] ;	/* each side's quarter circle */
static Uint8 snap_ok[2] ;	/* frames left for both its buttons, once one has been pressed with it */
static Uint8 snap_free[2] ;	/* whether the fighter was doing nothing as that one was: a move it began is then dropped */
static Uint8 snap_step[2] ;	/* 1 the pose, 2 the attack */
static Uint8 snap_want[2] ;	/* which of the opponents it asked for, 0 or 1 */
static Uint8 snap_out[2] ;	/* SNAP_...: the side's fighter was hit by one */
static Uint8 snap_in[2] ;	/* and the one who comes in for it, 0 or 1 */
static HIT_DATA snap_data[2] ;	/* each side's hit */

static void snap_off( PLAYER_WORK *w )
{
	if( snap_out[w->pl_id] >= SNAP_AWAY ){
		w->out_range_flag = 0 ;
		w->scr_stop_req = 0 ;
	}
	snap_out[w->pl_id] = SNAP_NONE ;
}

/* a new round or match */
static void snap_clear( int side )
{
	int m ;

	memset( &snap_com[side], 0, sizeof snap_com[side] ) ;
	snap_ok[side] = snap_free[side] = snap_step[side] = snap_want[side] = snap_out[side] = snap_in[side] = 0 ;
	for( m = 0 ; m < 3 ; m ++ ) snap_lock[side][m] = 0 ;
}

static int snap_gauge( PLAYER_WORK *w )
{
	return super_ck( w ) && !( w->gauge_type == 3 && !w->power_up_flag ) ;	/* the S groove's only powered up, not for being weak */
}

/* the quarter circle and one button are in, the other may still come: no throw starts with the first (pl_nage_on) */
int snap_due( PLAYER_WORK *w )
{
	return w == &player_work[w->pl_id & 1] && snap_ok[w->pl_id] && w->team_cnt > 1 && snap_gauge( w ) ;
}

int snap_charging( PLAYER_WORK *w )
{
	return w == &player_work[w->pl_id & 1] && snap_step[w->pl_id] == 1 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 17 && w->routine_3 == 3 ;
}

int snap_on( PLAYER_WORK *w )
{
	return w == &player_work[w->pl_id & 1] && snap_step[w->pl_id] == 2 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 5 ;
}

static void snap_start( PLAYER_WORK *w, int want )
{
	int side = w->pl_id ;

	pl_to_normal( w ) ;
	w->hs_timer = w->hs_timer2 = 0 ;
	w->reversal_ok = 0 ;
	w->chr_dir = w->pl_chr_dir ;
	w->pl_atck_flag = 1 ;
	w->atck_level = 0 ;
	combo_calc( w ) ;	/* a super combo's price, of the first level */
	w->routine_2 = 17 ;	/* the max mode's, whose last step this is: what may not be done in it may not here */
	w->routine_3 = 3 ;
	w->timer0 = SNAP_POSE ;
	w->pl_special_req = 1 ;	/* the fight stops and darkens */
	snap_step[side] = 1 ;
	snap_want[side] = want ;
	snap_ok[side] = 0 ;
	pl_kiai_sd( w ) ;
	pl_kiai_vc( w ) ;
	pl_char_set( w, 0, 39 ) ;
	ef_tame_set( w ) ;
	host_log( "snapback: side %d, character %d, for member %d after, gauge %d left", side, w->pl_type, want + 1, w->sp_gauge ) ;
}

/* the pose's frame, then the attack, as if its button had been pressed */
void snap_charge( PLAYER_WORK *w )
{
	int side = w->pl_id ;

	if( -- w->timer0 > 0 ){
		pl_char_move( w ) ;
		return ;
	}
	w->pl_special_req = 0 ;
	pl_kiai_off_sd( w ) ;	/* as the charge's own end */
	snap_step[side] = 2 ;
	w->chain_sw = snap_tbl[w->pl_type].btn ;
	w->chain_flag = 0 ;
	w->pl_sw_buff.new &= ~KEY_DOWN ;	/* standing */
	/* near is by the distance, or with the stick back (Dhalsim's); Guile's forward one wants the opponent near too */
	w->atck_lever = snap_tbl[w->pl_type].btn | ( snap_tbl[w->pl_type].way == SN_FWD ? KEY_FORWARD : snap_tbl[w->pl_type].way == SN_NEAR ? KEY_BACK : 0 ) ;
	w->em_target_dist = snap_tbl[w->pl_type].way == SN_FAR ? 320 : 0 ;
	pl_atck_set( w ) ;
	w->cancel_flag = w->sp_cancel_flag = w->esc_cancel_cnt = 0 ;
	w->cg_ctr += snap_tbl[w->pl_type].slow ;
	if( w->chrno != 3 || w->char_index != snap_tbl[w->pl_type].anim )
		host_log( "snapback: character %d's attack is %d %d, not %d", w->pl_type, w->chrno, w->char_index, snap_tbl[w->pl_type].anim ) ;
}

/* the hit's data: the attack's, but for what it does */
HIT_DATA *snap_data_get( PLAYER_WORK *a, PLAYER_WORK *w, HIT_DATA *hd )
{
	HIT_DATA *sd ;

	if( !snap_on( a ) || w != &player_work[1 - a->pl_id] ) return hd ;	/* (an assist is hit by the attack as it is) */
	sd = &snap_data[a->pl_id] ;
	*sd = *hd ;
	sd->atck_pow = SNAP_POW ;
	sd->dmg_kind = 13 ;	/* knocked down */
	sd->atck_vec = SNAP_VEC ;
	sd->down_esc = 1 ;
	sd->sp_point = -1 ;
	sd->quake_kind = 1 ;
	return sd ;
}

static int snap_next( PLAYER_WORK *w )
{
	return host_tag && Sys->battle_type != BATTLE_SINGLE && w->team_no < w->team_cnt - 1 ;
}

/* w is hit, not guarding: the spark, and it is on its way out if a teammate can come in */
void snap_hit( PLAYER_WORK *w )
{
	PLAYER_WORK *a = &player_work[1 - w->pl_id] ;

	if( w->hit_adrs_buff != &snap_data[a->pl_id] || w->hit_pl_buff != a ) return ;
	ef_bomb_set( w, w->chr_dir ? w->xyz.x.w.h - w->hit_mark_x : w->hit_mark_x - w->xyz.x.w.h, w->hit_mark_y - w->xyz.y.w.h ) ;
	a->no_hit_flag = 1 ;	/* once */
	host_log( "snapback: side %d hit, character %d, vitality %d, %s", w->pl_id, w->pl_type, w->damage_new, w->damage_new < 0 ? "knocked out" : snap_next( w ) ? "goes out" : "the last one" ) ;
	if( w->damage_new < 0 || !snap_next( w ) ) return ;
	snap_out[w->pl_id] = SNAP_HIT ;
	snap_in[w->pl_id] = snap_want[a->pl_id] ;
}

/* down on the floor after it: 1 while the snapback moves it */
int snap_slide( PLAYER_WORK *w )
{
	int side = w->pl_id, d ;

	if( w != &player_work[side] || snap_out[side] == SNAP_NONE ) return 0 ;
	if( w->damage_new < 0 || Sys->time_over_flag || !snap_next( w ) ){
		snap_off( w ) ;
		return 0 ;
	}
	pl_char_move( w ) ;
	if( snap_out[side] == SNAP_HIT ){
		if( -- w->timer0 > 0 ) return 1 ;
		snap_out[side] = SNAP_AWAY ;
		w->timer0 = 1 ;
		w->out_range_flag = 1 ;	/* past the screen's edge, and the screen stays */
		w->scr_stop_req = 1 ;
		w->muteki_flag = 1 ;
		w->rate_x = w->shock ? SNAP_SLIDE : -SNAP_SLIDE ;
		w->rate_gx = 0 ;
		pl_char_set( w, 1, 22 ) ;
	}
	pl_rate_add_x( w ) ;
	if( ( ++ w->timer1 & 3 ) == 0 ) ef_back_dust_set( w ) ;
	d = w->xyz.x.w.h - scroll_work.center_x.w.h ;
	if( d < -( 192 + TAG_OUT ) || d > 192 + TAG_OUT ) snap_out[side] = SNAP_GONE ;
	return 1 ;
}

/* each frame, before the fighters move: the waits, and the teammate of one that is off the screen */
static void snap_move( void )
{
	int side, m, j ;

	for( side = 0 ; side < 2 ; side ++ ){
		PLAYER_WORK *w = &player_work[side] ;

		for( m = 0 ; m < 3 ; m ++ ) if( snap_lock[side][m] ) snap_lock[side][m] -- ;
		if( snap_step[side] && !snap_charging( w ) && !snap_on( w ) ) snap_step[side] = 0 ;
		if( snap_out[side] == SNAP_NONE ) continue ;
		if( w->routine_0 != 1 || w->routine_1 != 1 ){	/* out of it some other way: caught as it fell */
			snap_off( w ) ;
			continue ;
		}
		if( snap_out[side] != SNAP_GONE ) continue ;
		j = w->team_no + 1 + snap_in[side] ;
		if( j >= w->team_cnt || j > 2 ) j = w->team_no + 1 ;	/* the other one, with the one asked for out of the team */
		m = w->team_order[w->team_no] ;
		snap_off( w ) ;
		host_log( "snapback: side %d, member %d out, the one at place %d in", side, m, j ) ;
		tag_to( w, j, TAG_SNAPPED ) ;
		snap_lock[side][m] = SNAP_LOCK ;
	}
}

/* the command read: 1 once it starts one */
static int snap_check( PLAYER_WORK *w )
{
	int side = w->pl_id, k ;

	if( cmd_236pk_check( w, &snap_com[side] ) == 1 ){
		if( !snap_ok[side] ) snap_free[side] = tag_free( w ) && w->routine_2 <= 2 ;
		snap_ok[side] = 4 ;
	}
	else if( snap_ok[side] ) snap_ok[side] -- ;
	if( !snap_ok[side] || w->team_cnt < 2 ) return 0 ;
	for( k = 0 ; k < 2 ; k ++ ){
		if( pair_held( w, assist_pair[k] ) != 2 ) continue ;
		if( w->damage_new <= 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->jump_flag || w->catch_flag || w->vs_player->catch_flag ) return 0 ;
		if( special_req_ck() || snap_step[side] || snap_out[1 - side] || Sys->no_attend_flag ) return 0 ;
		if( Sys->time_over_flag || Sys->game_demo_flag || Sys->here_busy_flag || w->win_flag ) return 0 ;
		if( !snap_gauge( w ) ) return 0 ;
		/* a move the first of the two buttons began, pressed a moment before the other, is dropped for it */
		if( !( snap_free[side] && ( w->routine_2 == 5 || w->routine_2 == 7 ) && !w->hit_flag && !w->shl_hit_flag ) && !super_ok_ck( w ) ) return 0 ;
		tag_unpress( w, assist_pair[k] ) ;
		snap_start( w, k ) ;
		return 1 ;
	}
	return 0 ;
}

/* a test's: each character in turn does one to the other side, whose fighter is stood in front of it */
static void snap_sweep( void )
{
	static Sint16 n, t ;
	PLAYER_WORK *p = &player_work[0], *o = &player_work[1] ;
	static Sint8 begun ;

	if( Sys->stage_timer < 300 || Sys->here_busy_flag ) return ;
	if( !begun ){
		begun = 1 ;
		n = host_assist_test( 2 ) > 0 ? host_assist_test( 2 ) : 0 ;
	}
	if( n >= 48 ) return ;
	o->pl_enemy_flag = p->pl_enemy_flag = 0 ;
	t ++ ;
	if( t == 1 ){
		p->team_pl_type[p->team_order[p->team_no + 1]] = n ;
		tag_hp[0][p->team_order[p->team_no + 1]] = tag_hp[1][o->team_order[o->team_no]] = 0 ;
		tag_to( p, p->team_no + 1, TAG_SWAP ) ;
	}
	if( t == 120 ){
		int sgn = p->xyz.x.w.h <= scroll_work.center_x.w.h ? 1 : -1 ;

		o->damage_new = o->damage_max ;
		o->xyz.x.w.h = p->xyz.x.w.h + sgn * 60 ;
	}
	if( t == 125 ){
		host_log( "sweep: character %d, state %d %d, apart %d", n, p->routine_1, p->routine_2, p->em_target_dist ) ;
		p->sp_gauge = 216 ;
		snap_start( p, n & 1 ) ;
	}
	if( t >= 400 ){
		host_log( "sweep: character %d done, opponent state %d %d at y %d floor %d, member %d, locks %d %d %d", n, o->routine_1, o->routine_2, ( int )o->xyz.y.w.h, ( int )o->land_pos,
			o->team_order[o->team_no], snap_lock[1][0], snap_lock[1][1], snap_lock[1][2] ) ;
		t = 0 ;
		n ++ ;
	}
}

/* LK+HP swaps to the next member in the order, LP+HK to the one after, as they are pressed. The pair is taken from
   the buttons while it is held, so that no attack comes out with it */
static void tag_check( PLAYER_WORK *w )
{
	int k, j ;

	if( !host_tag || Sys->battle_type == BATTLE_SINGLE ) return ;
	if( !w->pl_enemy_flag ) tag_point[w->pl_id] ++ ;	/* (tag_computer counts the computer's) */
	{	/* standing, and not on the floor: said once each time it happens */
		static Uint8 above[2] ;
		int off = w->routine_0 == 1 && w->routine_1 == 0 && !w->jump_flag && !w->catch_flag && ( int )w->xyz.y.w.h != ( int )w->land_pos ;

		if( off && !above[w->pl_id] ) host_log( "tag: side %d, character %d stands at y %d, floor %d, state %d %d", w->pl_id, w->pl_type,
			( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_2, w->routine_3 ) ;
		above[w->pl_id] = off ;
	}
	{
		static Uint16 aloft[2] ;

		if( ( int )w->xyz.y.w.h <= ( int )w->land_pos + 16 ) aloft[w->pl_id] = 0 ;
		else if( ++ aloft[w->pl_id] % 90 == 0 ) host_log( "tag: side %d, character %d aloft %d frames: y %d, floor %d, state %d %d %d %d, jump %d, speed %d, fall %d, entry %d",
			w->pl_id, w->pl_type, aloft[w->pl_id], ( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_0, w->routine_1, w->routine_2, w->routine_3,
			w->jump_flag, ( int )w->rate_y, ( int )w->rate_gy, tag_entry[w->pl_id] ) ;
	}
	/* the jump-in stood up before it landed: the jump goes on, and the log says from what */
	if( tag_jumping_in( w ) && w->damage_new >= 0 && w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 <= 2 ){
		host_log( "tag: side %d, character %d's jump-in was cut short: y %d, floor %d, state %d %d, held %x", w->pl_id, w->pl_type,
			( int )w->xyz.y.w.h, ( int )w->land_pos, w->routine_2, w->routine_3, ( int )w->pl_sw_buff.on ) ;
		w->routine_2 = 3 ;
		w->routine_3 = 1 ;
		w->pl_stand_flag = 0 ;
		pl_char_set( w, 0, 19 ) ;
	}
	if( tag_pose_move( w ) ) return ;
	if( tag_entry[w->pl_id] ){
		if( !w->jump_flag ) tag_entry[w->pl_id] = 0 ;	/* down, or knocked out of it */
		else if( tag_entry[w->pl_id] ++ == TAG_KICK ){
			tag_entry[w->pl_id] = 0 ;
			w->pl_sw_buff.new |= KEY_HK ;
			w->pl_sw_buff.on |= KEY_HK ;
			w->pl_sw_buff.trg |= KEY_HK ;
			w->pl_sp_buff.new |= KEY_HK ;
			w->pl_sp_buff.on |= KEY_HK ;
			w->pl_sp_buff.trg |= KEY_HK ;
			w->atck_lever |= KEY_HK ;
		}
		return ;
	}
	if( w->pl_enemy_flag ){
		if( assist_computer( w ) ) return ;
		tag_computer( w ) ;
		return ;
	}
	if( snap_check( w ) ) return ;
	for( k = 0 ; host_assist && k < 2 ; k ++ ){	/* HP+MK calls the next member as an assist, MP+HK the one after, the same way */
		int held = pair_held( w, assist_pair[k] ) ;

		j = w->team_no + 1 + k ;
		if( j >= w->team_cnt || !held ) continue ;
		tag_unpress( w, assist_pair[k] ) ;
		if( held == 2 && assist_call( w, j ) ) return ;
	}
	for( k = 0 ; k < 2 ; k ++ ){
		int held = pair_held( w, tag_pair[k] ) ;

		j = w->team_no + 1 + k ;
		if( j >= w->team_cnt || !held ) continue ;
		if( k == 0 && btn_aa6cd_due( w ) && super3_ck( w ) == 1 ) continue ;	/* the heavy punch ends a super's command, its light kick still down */
		tag_unpress( w, tag_pair[k] ) ;
		if( held == 2 && tag_free( w ) && !snap_lock[w->pl_id][w->team_order[j]] ){
			if( assist_cooling( w->pl_id ) ){	/* a teammate is still on the screen: no tag, as Marvel vs. Capcom 2 (be_cnt) */
				host_log( "tag: side %d refused, %d frames after its last", w->pl_id, tag_point[w->pl_id] ) ;
				return ;
			}
			tag_start( w, j ) ;
			return ;
		}
	}
}

/* ---- tag assists ----
   A member called from the bench is a fighter of its own, its assist_work, in the member's bank: it enters, does
   one move, waits and leaves, played by a script of stick and buttons through the same command checks a person's play
   goes through. It is hit by the other side's fighters and shots (hit.c) and takes its vitality from, and gives it back
   to, the member's tag_hp. Its work has its side's pl_id, so what the game keeps for a side is shared with the fighter.
   Each member has a place of its own among them (AS_NO), so that the other one can be called while one is out, with EX's card for it. */
extern Sint8 tag_assist[2][3] ;	/* dc/sel_side.c: each member's assist type, 0 to 2 for I to III */
extern HIT_DATA *hit_keeper[2] ;	/* hit.c */

#define AS_NO( side, m )	( ( side ) + ( m ) * 2 )
PLAYER_WORK assist_work[ASSIST_MAX] ;
static SW_WORK assist_sw[ASSIST_MAX] ;	/* the stick and buttons its script presses */

#define AS_END	40	/* frames an assist stays after its move before it leaves, as Marvel vs. Capcom 2's */
#define AS_MAX	128	/* the steps of a script: the longest is Vega's, a punch every other frame from the leap to the dive */
#define AS_WAIT	300	/* frames before the red health of a member that was hit as an assist starts to come back, as one tagged out's */
/* the way in is Marvel vs. Capcom 2's (pl_assist_in_set): from a screen's width behind where the point fighter stands as it is
   called, up and down again, landing right there the same number of frames later wherever on the screen that is */
#define AS_FAR	384
#define AS_FLY	20	/* the frames it takes */
#define AS_FALL	0xc000	/* its fall, 0.75 a frame a frame */
#define AS_RISE	( AS_FALL * AS_FLY / 2 - ( TAG_HIGH << 16 ) / AS_FLY )	/* its rise, for the floor at the end of them */


enum { AS_OFF, AS_IN, AS_ENTER, AS_ACT, AS_WAITING, AS_STAY, AS_HURT, AS_KO, AS_THEN } ;
enum { EN_G, EN_JP, EN_DR, EN_JA, EN_RIDE, EN_AT } ;	/* what it does once it has landed: the move at once; a forward jump and a jump attack; a run to the opponent first; a forward jump and a move from its top; the hawk's ride; a forward jump and an air throw */
enum { MO_NONE, MO_QCF, MO_QCB, MO_DP, MO_HCF, MO_HCB, MO_CHB, MO_CHD, MO_CH16, MO_RAPID, MO_BTN, MO_C360, MO_AIRD, MO_421, MO_412, MO_COMBO, MO_CH43, MO_22, MO_632146, MO_AIRT, MO_BARC, MO_THROW } ;
typedef struct { Uint8 entry, motion ; Uint16 btn ; Uint8 then ; Uint16 tbtn ; } ASSIST_MOVE ;	/* then: a second command once the first is made (a second press, or from the ride); with none, tbtn is an air throw's number, 0 for the normal one's */

typedef struct {
	Sint8 phase ;	/* AS_ENTER ... */
	Sint8 member ;	/* the team member out */
	Sint8 type ;	/* I, II or III as 0, 1, 2 */
	Sint8 chr ;	/* its character */
	Uint8 entry, motion, then ;
	Uint16 tbtn ;
	Uint8 moved, normal, eair, hit, hurt, landed, jumped ;	/* what happened to it */
	Sint16 kind, atck ;	/* the special move (pl_sp_kind) and attack it made last, -1 if none */
	int em0, dm0 ;	/* the other side's vitality, and its own, when it was called */
	Uint8 tries ;	/* the times its command was made again for a move that did not come */
	Sint16 lastx ;	/* where its jump in starts */
	Uint8 n, step, left ;	/* its script: the steps, the one it is at, the frames it has */
	Sint16 timer ;	/* frames in the phase */
	Sint16 age ;	/* frames since it was called */
	Sint16 tx ;	/* where it stops, x */
	Sint16 hp0, red0 ;	/* its vitality when called, in thousandths, and its red health's ceiling */
	Uint16 btn ;
	Uint16 keys[AS_MAX] ;
	Uint8 frames[AS_MAX] ;
} ASSIST_ST ;
static ASSIST_ST assist_st[ASSIST_MAX] ;
static Uint8 assist_again[2] ;	/* a member called again as it stood waiting, + 1: it comes once what came with it is gone */
static Sint16 assist_gap[2] ;	/* the sweep's wait */

/* each character's three assists, I to III, in the order of notes/cvs2-tag-assist-set.md: what it does as it lands (the move, a jump
   with the move in the air, on foot or with a dash to within a throw's reach), the command and the button. The commands are the character's own checks (plXX.c) */
#define AG( m, b )	{ EN_G, m, b }
#define AP( m, b )	{ EN_JP, m, b }
#define AR( m, b )	{ EN_DR, m, b }	/* dashes in to the opponent first */
#define AA( m, b )	{ EN_JA, m, b }	/* a forward jump, the move at its top */
#define A2( e, m, b, t, tb )	{ e, m, b, t, tb }
#define K3P	( KEY_LP | KEY_MP | KEY_HP )
static const ASSIST_MOVE assist_tbl[48][3] = {
	[PL_RYU] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_KEN] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_CHUN_LI] = { AG( MO_HCF, KEY_MP ), AG( MO_RAPID, KEY_LK ), AG( MO_CHD, KEY_MK ) },
	[PL_GUILE] = { AG( MO_CHB, KEY_MP ), AG( MO_CHD, KEY_MK ), A2( EN_AT, MO_AIRT, KEY_HP, 0, 0 ) },
	[PL_ZANGIEF] = { AG( MO_BTN, K3P ), AG( MO_C360, KEY_HP ), AG( MO_DP, KEY_MP ) },
	[PL_DHALSIM] = { AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MP ), AG( MO_HCB, KEY_MK ) },
	[PL_HONDA] = { AG( MO_RAPID, KEY_MP ), AG( MO_CHB, KEY_MP ), AG( MO_C360, KEY_HP ) },
	[PL_BLANKA] = { AG( MO_CHD, KEY_MK ), AG( MO_CHB, KEY_MP ), AG( MO_RAPID, KEY_LP ) },
	[PL_VEGA] = { AG( MO_CH16, KEY_MK ), AG( MO_CHB, KEY_MP ), AG( MO_BARC, KEY_MP ) },
	[PL_SAGAT] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AG( MO_DP, KEY_MK ) },
	[PL_BISON] = { AG( MO_CHB, KEY_MP ), AG( MO_DP, KEY_MP ), AG( MO_CHB, KEY_MK ) },
	[PL_SAKURA] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_CAMMY] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MK ), AG( MO_HCB, KEY_MP ) },
	[PL_AKUMA] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_MORRIGAN] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MP ) },
	[PL_EVIL_RYU] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_KYO] = { AG( MO_DP, KEY_MP ), AG( MO_HCB, KEY_MK ), AG( MO_421, KEY_MK ) },
	[PL_IORI] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_632146, KEY_MP ) },
	[PL_TERRY] = { AG( MO_CHD, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MP ) },
	[PL_RYO] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_CH16, KEY_MK ) },
	[PL_MAI] = { AG( MO_QCB, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_HCF, KEY_MK ) },
	[PL_KIM] = { AG( MO_CHD, KEY_MK ), AG( MO_22, KEY_MK ), AG( MO_QCB, KEY_MK ) },
	[PL_GEESE] = { AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MK ), AP( MO_BTN, KEY_HK ) },
	[PL_YAMAZAKI] = { AG( MO_QCB, KEY_MP ), AR( MO_DP, KEY_MP ), AR( MO_THROW, KEY_HP ) },
	[PL_RAIDEN] = { AG( MO_HCB, KEY_MP ), AG( MO_CHB, KEY_MP ), AG( MO_DP, KEY_MP ) },
	[PL_RUGAL] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MP ) },
	[PL_VICE] = { AG( MO_QCB, KEY_MK ), AG( MO_QCB, KEY_MP ), AG( MO_HCF, KEY_MP ) },
	[PL_BENIMARU] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MK ), AG( MO_632146, KEY_MP ) },
	[PL_YURI] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MK ) },
	[PL_KING] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MK ), AG( MO_HCB, KEY_MK ) },
	[PL_NAKORURU] = { AG( MO_HCB, KEY_MP ), AG( MO_412, KEY_MP ), A2( EN_RIDE, MO_QCB, KEY_MK, MO_QCF, KEY_MP ) },
	[PL_OROCHI_IORI] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MK ) },
	[PL_BALROG] = { AG( MO_CHB, KEY_MP ), AG( MO_CHD, KEY_MP ), AG( MO_CH43, KEY_MP ) },
	[PL_DAN] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_JOE] = { AG( MO_DP, KEY_MK ), AG( MO_HCF, KEY_MP ), AG( MO_CH16, KEY_MK ) },
	[PL_EAGLE] = { AG( MO_QCF, KEY_MP ), AG( MO_HCF, KEY_MK ), AG( MO_QCB, KEY_MK ) },
	[PL_MAKI] = { AG( MO_QCF, KEY_MP ), AA( MO_AIRD, KEY_MP ), A2( EN_AT, MO_HCF, KEY_MP, 0, 78 ) },
	[PL_KYOSUKE] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MK ) },
	[PL_ATHENA] = { AG( MO_DP, KEY_MP ), AG( MO_QCB, KEY_MP ), AG( MO_HCF, KEY_MP ) },
	[PL_CHANG] = { AG( MO_RAPID, KEY_MP ), AG( MO_CHB, KEY_MP ), AG( MO_632146, KEY_MP ) },
	[PL_TODOH] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MP ) },
	[PL_ROCK] = { AG( MO_CHD, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MP ) },
	[PL_HIBIKI] = { AR( MO_DP, KEY_MK ), AG( MO_QCB, KEY_MP ), AG( MO_QCF, KEY_MP ) },
	[PL_HAOHMARU] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MP ) },
	[PL_YUN] = { AG( MO_QCF, KEY_MK ), AG( MO_DP, KEY_MP ), AG( MO_HCB, KEY_MK ) },
	[PL_SHIN_GOUKI] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AG( MO_QCB, KEY_MK ) },
	[PL_GOD_RUGAL] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MP ) },
	[PL_ROLENTO] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MK ), A2( EN_G, MO_QCB, KEY_MP, MO_BTN, KEY_MP ) },
} ;

int assist_is( PLAYER_WORK *w )
{
	return w >= &assist_work[0] && w < &assist_work[ASSIST_MAX] ;
}

/* the assist of this place, if it is out: the even places are side 0's */
PLAYER_WORK *assist_out( int no )
{
	return assist_st[no].phase != AS_OFF ? &assist_work[no] : NULL ;
}

static void as_step( ASSIST_ST *s, int frames, Uint16 keys )
{
	if( s->n >= AS_MAX ) return ;
	s->frames[s->n] = frames ;
	s->keys[s->n ++] = keys ;
}

/* a command's script, its stick toward the opponent as forward */
static void as_script( ASSIST_ST *s, int motion, Uint16 b )
{
	int i ;

	s->n = s->step = s->left = 0 ;
	if( motion != MO_CHB && motion != MO_CHD && motion != MO_CH16 && motion != MO_CH43 && motion != MO_BARC && motion != MO_AIRD && motion != MO_THROW && s->entry != EN_JP && s->entry != EN_AT && ( s->entry != EN_G || s->tries ) ) as_step( s, 12, 0 ) ;	/* after a walk the stick let go first: its forward is no part of the command (a quarter circle forward would read as a 623 with it) */
	switch( motion ){
	case MO_QCF :
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		break ;
	case MO_QCB :
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_BACK ) ;
		as_step( s, 3, KEY_BACK | b ) ;
		break ;
	case MO_DP :
		as_step( s, 3, KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD | b ) ;
		break ;
	case MO_HCF :
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 3, KEY_DOWN | KEY_BACK ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		break ;
	case MO_HCB :
		as_step( s, 3, KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_BACK ) ;
		as_step( s, 3, KEY_BACK | b ) ;
		break ;
	case MO_CHB :	/* back, then forward and the button: an assist's charge is full at once (pl_com.c's chg_ck_init) */
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		break ;
	case MO_CHD :	/* down, then up and the button */
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_UP | b ) ;
		break ;
	case MO_CH16 :	/* down and back, then forward */
		as_step( s, 3, KEY_DOWN | KEY_BACK ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		break ;
	case MO_421 :
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_BACK | b ) ;
		break ;
	case MO_412 :
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 3, KEY_DOWN | KEY_BACK ) ;
		as_step( s, 3, KEY_DOWN | b ) ;
		break ;
	case MO_COMBO :	/* a quarter circle forward and the button, then a forward, down, down-forward and the button once it is done */
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		as_step( s, 40, 0 ) ;
		as_step( s, 3, KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD | b ) ;
		break ;
	case MO_RAPID :
		for( i = 0 ; i < 12 ; i ++ ){
			as_step( s, 2, b ) ;
			as_step( s, 2, 0 ) ;
		}
		break ;
	case MO_C360 :	/* a full turn of the stick by the four ways, ending on up for the one frame with the button, which the command takes before the jump does */
		as_step( s, 3, KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 1, KEY_UP | b ) ;
		break ;
	case MO_CH43 :	/* back, then down-forward and the button */
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD | b ) ;
		break ;
	case MO_22 :	/* down, let go, down and the button */
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, 0 ) ;
		as_step( s, 3, KEY_DOWN | b ) ;
		break ;
	case MO_632146 :
		as_step( s, 3, KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN | KEY_FORWARD ) ;
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_DOWN | KEY_BACK ) ;
		as_step( s, 3, KEY_BACK ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		break ;
	case MO_AIRT :	/* the throw in the air: forward and a heavy punch, tried every other frame while it is up */
		for( i = 0 ; i < 20 ; i ++ ){
			as_step( s, 1, KEY_FORWARD | b ) ;
			as_step( s, 1, KEY_FORWARD ) ;
		}
		break ;
	case MO_THROW :	/* a normal throw: forward and the heavy button, again if its dash was still ending */
		for( i = 0 ; i < 6 ; i ++ ){
			as_step( s, 1, KEY_FORWARD | b ) ;
			as_step( s, 2, KEY_FORWARD ) ;
		}
		break ;
	case MO_BARC :	/* Vega's Flying Barcelona Attack, then down-forward and a punch as it falls on the opponent */
		as_step( s, 3, KEY_DOWN ) ;
		as_step( s, 3, KEY_UP | b ) ;
		for( i = 0 ; i < 60 ; i ++ ){
			as_step( s, 1, KEY_DOWN | KEY_FORWARD | KEY_HP ) ;
			as_step( s, 1, KEY_DOWN | KEY_FORWARD ) ;
		}
		break ;
	case MO_AIRD :
		as_step( s, 3, KEY_DOWN | b ) ;
		break ;
	default :
		as_step( s, 3, b ) ;
		break ;
	}
	as_step( s, 4, 0 ) ;
	/* as it lands, a command's ways one a frame, for the move to start at once */
	if( ( s->entry == EN_G || s->entry == EN_AT ) && !s->tries && s->phase == AS_ENTER && motion != MO_RAPID && motion != MO_COMBO && motion != MO_BARC && motion != MO_C360 )
		for( i = 0 ; i < s->n ; i ++ ) s->frames[i] = 1 ;
}

/* a key word turned to the raw switches: forward and back by the side the opponent is on */
static Uint16 as_raw( PLAYER_WORK *a, Uint16 rel )
{
	if( a->pl_chr_dir && ( rel & KEY_LR ) ){
		Uint16 k = rel & ~KEY_LR ;

		if( rel & KEY_FORWARD ) k |= KEY_RIGHT ;
		if( rel & KEY_BACK ) k |= KEY_LEFT ;
		return k ;
	}
	return rel ;
}

static int as_neutral( PLAYER_WORK *a )
{
	return a->routine_0 == 1 && a->routine_1 == 0 && !a->jump_flag && a->routine_2 == 0 ;
}

static void as_phase( ASSIST_ST *s, int phase )
{
	s->phase = phase ;
	s->timer = 0 ;
}

/* a teammate knocked out while it did the move: out of the team from that moment, the same as one knocked out on point
   (tag_ko_hold), so that the point's fall in the meantime finds it gone. Its work falls on, and is cleared after */
static void assist_fell( int no )
{
	int side = no & 1 ;
	PLAYER_WORK *a = &assist_work[no], *p = &player_work[side] ;
	int m = assist_st[no].member, j, k, n = 0 ;
	Sint8 rest[3] ;

	host_log( "tag: side %d, member %d is down (an assist's move), vitality %d and %d", side, m, a->damage_new, p->vs_player->damage_new ) ;
	a->team_order[a->team_no] = m ;	/* (the order may have changed since it was called) */
	if( surv_team && !p->pl_enemy_flag ) surv_member_fell( a ) ;	/* a's place in the order is the member's */
	if( p->vs_player->damage_new >= 0 ) tag_ko_reward( p->vs_player ) ;
	/* its place goes among those before the one fighting, as the fallen's: the point and those waiting still follow it, in their order */
	for( j = p->team_no + 1 ; j < p->team_cnt && j < 3 ; j ++ ) if( p->team_order[j] == m ) break ;
	if( j < p->team_cnt && j < 3 ){
		for( k = p->team_no ; k < p->team_cnt && k < 3 ; k ++ ) if( p->team_order[k] != m ) rest[n ++] = p->team_order[k] ;
		p->team_order[p->team_no] = m ;
		for( k = 0 ; k < n ; k ++ ) p->team_order[p->team_no + 1 + k] = rest[k] ;
		p->team_no ++ ;
	}
	tag_hp[side][m] = 1 ;
	tag_red[side][m] = 0 ;
	tag_faces_send( p ) ;
}

/* its member has the vitality it has, however its stay ends; one that was hit has its red health to heal back */
static void assist_give( int no )
{
	ASSIST_ST *s = &assist_st[no] ;
	PLAYER_WORK *a = &assist_work[no] ;
	int side = no & 1, m = s->member, now ;

	if( s->phase == AS_OFF || s->phase == AS_KO || a->damage_new < 0 || !a->damage_max ) return ;	/* (a fallen one's is assist_fell's) */
	now = a->damage_new * 1000 / a->damage_max ;
	if( s->hurt || now < s->hp0 - 1 ) tag_hp[side][m] = now + 1 ;	/* what it came with, if nothing touched it (the sum rounds down) */
	if( s->hurt ){
		tag_red[side][m] = host_red ? s->red0 + 1 : 0 ;
		if( tag_red[side][m] < tag_hp[side][m] ) tag_red[side][m] = tag_hp[side][m] ;
		tag_wait[side][m] = AS_WAIT ;
		tag_beat[side][m] = 0 ;
	}
}

/* it goes: how 0 jumping back off the screen, 1 knocked out, 2 cut off where it is */
static void assist_end( int no, int how, const char *why )
{
	int side = no & 1 ;
	ASSIST_ST *s = &assist_st[no] ;
	PLAYER_WORK *a = &assist_work[no], *p = &player_work[side] ;
	int m = s->member ;

	host_log( "assist: side %d, member %d (character %d, type %d), entry %d: special move %d, attack %d, %s, move %s, hit %s, hurt %s, %s after %d frames, vitality %d from %d, opponent up %d, opponent lost %d",
		side, m, s->chr, s->type + 1, s->entry, s->kind, s->atck, s->motion ? "set" : "none", s->moved ? "done" : s->normal ? "a normal attack only" : "NOT DONE", s->hit ? "yes" : "no",
		s->hurt ? "yes" : "no", why, s->age, a->damage_max ? a->damage_new * 1000 / a->damage_max : 0, s->hp0, s->eair, s->em0 - a->vs_player->damage_new ) ;
	tag_keep_shots( a, m ) ;
	assist_give( no ) ;
	if( how == 0 ) tag_exit_set( a, m, 0 ) ;	/* its back jump off the screen (not a cancelled one's) */
	host_log( "assist: its member's vitality %d, red %d, wait %d, team place %d of %d, order %d %d %d", tag_hp[side][m], tag_red[side][m], tag_wait[side][m],
		p->team_no, p->team_cnt, p->team_order[0], p->team_order[1], p->team_order[2] ) ;
	tag_faces_send( p ) ;	/* and its picture in the top bar */
	assist_partners_off( a ) ;
	a->be_flag = 0 ;
	a->in_screen = 0 ;
	s->phase = AS_OFF ;
}

/* whether the member is out as an assist */
static int assist_isout( int side, int member )
{
	return assist_st[AS_NO( side, member )].phase != AS_OFF ;
}

/* it is cut off: the point changing places with it (member -1 for any), or the round over */
void assist_cancel( int side, int member )
{
	int m ;

	for( m = 0 ; m < 3 ; m ++ ) if( assist_isout( side, m ) && ( member < 0 || m == member ) ) assist_end( AS_NO( side, m ), 2, "cancelled" ) ;
}

/* what came in with it for its whole stay (Nakoruru's hawk, a fighter's loose parts) goes: each such work leaves by itself
   once its fighter is another character, as when a side's fighter is tagged out, so the work is made another's */
static void assist_partners_off( PLAYER_WORK *a )
{
	a->pl_type = a->pl_type ? 0 : 1 ;
	a->ef_w = 0 ;
}

/* a new round or match: nobody is out */
static void assist_clear_no( int no )
{
	if( assist_st[no].phase == AS_OFF ) return ;
	assist_partners_off( &assist_work[no] ) ;
	assist_work[no].be_flag = 0 ;
	assist_work[no].in_screen = 0 ;
	assist_st[no].phase = AS_OFF ;
}

static void assist_clear( int side )
{
	int m ;

	assist_again[side] = 0 ;
	for( m = 0 ; m < 3 ; m ++ ) assist_clear_no( AS_NO( side, m ) ) ;
}

/* the member at team place j called as an assist of type `type`, as character `chr` and in the bank of its member */
static void assist_start( PLAYER_WORK *p, int j, int type, int chr )
{
	int side = p->pl_id, m = p->team_order[j], no = AS_NO( side, m ), sgn ;
	PLAYER_WORK *a = &assist_work[no] ;
	ASSIST_ST *s = &assist_st[no] ;
	const ASSIST_MOVE *mv ;
	HIT_DATA *keeper = hit_keeper[side] ;
	int red_cap = host_red_cap[side] ;
	int hp ;

	*a = *p ;	/* its team, groove and what the side keeps */
	memset( a, 0, ( Uint32 )&( ( PLAYER_WORK * )0 )->pl_r_no_0 ) ;
	memset( s, 0, sizeof *s ) ;
	a->pl_id = side ;
	a->team_no = j ;
	a->pl_enemy_flag = 0 ;
	a->sw_buff = &assist_sw[no] ;
	a->load_pl_type = chr ;
	a->load_color = a->team_color[m] ;
	a->load_dm_rate = a->team_ratio[m] ;
	if( chr != a->team_pl_type[m] ) a->load_color = 0 ;	/* a test's: not its member's own colours */
	a->pl_type = a->load_pl_type ;
	a->pl_color = a->load_color ;
	a->chain_no = W_PL ;
	hit_type_forget( a, 1 ) ;
	a->vs_player = &player_work[1 - side] ;
	pl_bank_set( a ) ;
	assist_sw[no].new = 0 ;
	assist_sw[no].old = 0 ;
	edit_player_set( a ) ;	/* its edited colours, if it has them, for its palette */
	pl_data_load( a ) ;
	edit_player_set( p ) ;
	a->land_pos = p->land_pos ;
	a->be_flag = 1 ;
	pl_type_set( a ) ;
	{	/* what pl_type_set put there is the side's fighter's: its EX groove, */
		extern void groove_mix_apply( PLAYER_WORK *w ) ;
		groove_mix_apply( p ) ;
	}
	hit_keeper[side] = keeper ;	/* its attacks and its red health */
	host_red_cap[side] = red_cap ;
	a->pl_no = side ;
	a->master_id = side ;
	hp = tag_hp[side][m] ? tag_hp[side][m] - 1 : 1000 ;
	s->hp0 = hp ;
	s->red0 = tag_red[side][m] > hp + 1 ? tag_red[side][m] - 1 : hp ;
	a->damage_new = a->damage_old = a->damage_max * hp / 1000 ;
	if( a->damage_new <= 0 ) a->damage_new = a->damage_old = 1 ;
	s->member = m ;
	s->type = type ;
	s->chr = chr ;
	mv = &assist_tbl[chr][type] ;
	s->entry = mv->entry ;
	s->motion = mv->motion ;
	s->btn = mv->btn ;
	s->then = mv->then ;
	s->tbtn = mv->tbtn ;
	if( !mv->motion ){	/* nothing set for it yet: a jump attack */
		s->entry = EN_JP ;
		s->motion = MO_BTN ;
		s->btn = KEY_HK ;
	}
	a->chr_dir = a->pl_chr_dir = p->pl_chr_dir ;
	sgn = a->pl_chr_dir ? 1 : -1 ;
	a->xyz = p->xyz ;
	a->xyz.x.w.l = 0 ;
	a->xyz.y.w.l = 0 ;
	s->tx = p->xyz.x.w.h ;	/* to where the point fighter stands */
	s->lastx = s->tx - sgn * AS_FAR ;
	a->routine_0 = 1 ;
	a->routine_1 = 0 ;
	a->in_screen = 1 ;
	a->obj_prio = 3 ;
	a->prio_level = 0 ;
	pl_to_normal( a ) ;
	tag_jump_in( a, s->lastx, AS_FAR * 0x10000 / AS_FLY, AS_RISE, -AS_FALL ) ;
	s->kind = -1 ;
	s->em0 = a->vs_player->damage_new ;
	s->dm0 = a->damage_new ;
	if( chr == PL_NAKORURU ) PL1E_LW( a )->hawk_flag = 1 ;	/* her moves want Mamahaha with her (pl_type_set brought it in) */
	s->phase = AS_IN ;
	host_log( "assist: side %d, member %d (character %d, type %d) called: entry %d, motion %d, button %x, at x %d (floor %d), stops at %d, bank %d, vitality %d of %d",
		side, m, chr, type + 1, s->entry, s->motion, s->btn, ( int )a->xyz.x.w.h, ( int )a->land_pos, s->tx, pl_bank( a ), a->damage_new, a->damage_max ) ;
}

/* the move's wait: the frames the script's step has, the stick and buttons it presses */
static Uint16 as_next( ASSIST_ST *s )
{
	Uint16 k ;

	if( s->step >= s->n ) return 0 ;
	if( !s->left ) s->left = s->frames[s->step] ;
	k = s->keys[s->step] ;
	if( -- s->left == 0 ) s->step ++ ;
	return k ;
}

/* whether an air throw would take as its button is read: after this frame's move of its own, before the opponent's */
static int as_air_reach( PLAYER_WORK *a, int no )
{
	__typeof__( a->xyz ) at = a->xyz ;
	int ok ;

	if( !a->jump_flag ) return 0 ;
	a->xyz.x.l += a->rate_x ;
	a->xyz.y.l += a->rate_y ;
	ok = jp_catch_check( a, no ) ;
	a->xyz = at ;
	return ok ;
}

/* what it presses this frame, and where in its story it is */
static void assist_drive( int no )
{
	int side = no & 1 ;
	ASSIST_ST *s = &assist_st[no] ;
	PLAYER_WORK *a = &assist_work[no] ;
	int sgn = a->pl_chr_dir ? 1 : -1, ahead = ( s->tx - ( int )a->xyz.x.w.h ) * sgn ;
	Uint16 keys = 0 ;

	s->age ++ ;
	s->timer ++ ;
	if( a->hit_flag || a->shl_hit_flag || a->catch_flag > 0 ) s->hit = 1 ;	/* a throw that holds counts */
	if( a->jump_flag ) s->jumped = 1 ;
	else if( s->jumped ) s->landed = 1 ;
	if( a->routine_2 == 7 || a->routine_2 == 8 ){
		s->moved = 1 ;
		s->kind = a->pl_sp_kind ;
	}
	if( a->code_ptr && a->code_ptr->atck_no ) s->atck = a->code_ptr->atck_no ;
	if( a->pl_atck_flag ) s->normal = 1 ;
	if( a->catch_flag > 0 ) s->moved = 1 ;	/* a throw that holds is the move done */
	if( a->vs_player->jump_flag ) s->eair = 1 ;
	if( a->damage_new < 0 ){
		if( s->phase != AS_KO ){
			as_phase( s, AS_KO ) ;
			assist_fell( no ) ;
		}
		s->hurt = 1 ;
	} else if( a->damage_new < s->dm0 && s->phase < AS_HURT ){
		s->hurt = 1 ;
		as_phase( s, AS_HURT ) ;
	}
	switch( s->phase ){
	case AS_IN :
		if( a->jump_flag && s->timer < AS_FLY * 2 ) break ;
		pl_to_normal( a ) ;	/* down: standing at once, as Marvel vs. Capcom 2's */
		a->xyz.y.w.h = a->land_pos ;
		a->jump_flag = 0 ;
		s->jumped = s->landed = 0 ;
		host_log( "assist: side %d landed at x %d after %d frames, the point fighter at %d, the opponent at %d", side, ( int )a->xyz.x.w.h, s->age, ( int )player_work[side].xyz.x.w.h, ( int )a->vs_player->xyz.x.w.h ) ;
		as_phase( s, AS_ENTER ) ;
		keys = 0 ;
	case AS_ENTER :
		switch( s->entry ){
		case EN_G :
			goto act ;
		case EN_RIDE :	/* Nakoruru on the hawk: her flight is special move 6 (214K), the move from it comes after (the second command) */
			goto act ;
		case EN_DR :	/* the dash in, on to within reach of the opponent: then the move */
			s->tx = ( int )a->vs_player->xyz.x.w.h - sgn * 56 ;
			ahead = ( s->tx - ( int )a->xyz.x.w.h ) * sgn ;
			keys = s->timer == 2 ? 0 : KEY_FORWARD ;
			if( s->motion == MO_THROW ){	/* on till a normal throw would take */
				if( catch_check( a, s->btn == KEY_HK ? a->nage_no_K : a->nage_no_P ) == 1 || s->timer > 120 ) goto act ;
				break ;
			}
			if( ahead <= 20 || s->timer > 120 ) goto act ;
			break ;
		case EN_AT :	/* an air throw: a forward jump at once, the throw on the way once it would take */
			if( !s->jumped ){
				if( s->timer > 60 ) as_phase( s, AS_WAITING ) ;
				else keys = KEY_UP | KEY_FORWARD ;
				break ;
			}
			goto act ;
		case EN_JA :	/* a forward jump at once, and the move at its top */
			if( !s->jumped ){
				if( s->timer > 60 ) as_phase( s, AS_WAITING ) ;
				else keys = KEY_UP | KEY_FORWARD ;
				break ;
			}
			keys = KEY_DOWN ;	/* held on the way up: the drop is down with the punch, pressed as it tops out */
			if( a->jump_flag && a->rate_y <= 0 ) goto act ;
			if( s->landed ) as_phase( s, AS_WAITING ) ;
			break ;
		case EN_JP :
			if( !s->jumped && s->timer < 40 ){
				keys = KEY_UP | KEY_FORWARD ;
				break ;
			}
			if( a->jump_flag && a->rate_y < 0 && ( int )a->xyz.y.w.h - ( int )a->land_pos <= 72 ) goto act ;	/* on its way down, low enough to land on the other */
			if( s->landed || s->timer > 90 ) as_phase( s, AS_WAITING ) ;
			break ;
		}
		break ;
	act :
		as_script( s, s->motion, s->btn ) ;
		as_phase( s, AS_ACT ) ;
	case AS_ACT :
		if( s->entry == EN_AT && !s->moved && s->step < s->n && !s->left && ( s->keys[s->step] & s->btn )
			&& !as_air_reach( a, s->tbtn ? s->tbtn : a->nage_no_AP ) ){
			/* out of its reach a normal throw's punch would be a jump attack, with no throw after, and a special one's only try
			   would miss: the button waits till the throw would take. Nearly down, the normal one's comes out as that attack; the
			   special one's is left (on the floor its command is another move's) */
			if( a->jump_flag && ( a->rate_y > 0 || ( int )a->xyz.y.w.h - ( int )a->land_pos > 24 ) ){
				keys = KEY_FORWARD ;
				break ;
			}
			if( s->tbtn || !a->jump_flag ){
				as_phase( s, AS_WAITING ) ;
				break ;
			}
		}
		keys = as_next( s ) ;
		if( s->step >= s->n ) as_phase( s, s->then ? AS_THEN : AS_WAITING ) ;
		break ;
	case AS_THEN :	/* the second command, once the first move is under way (from the ride: once she is up on the hawk and the opponent near) */
		keys = s->entry == EN_RIDE ? KEY_FORWARD : 0 ;
		if( s->timer > 150 ) as_phase( s, AS_WAITING ) ;
		else if( s->entry == EN_RIDE ? PL1E_LW( a )->ride_flag && a->routine_2 == 7 && a->pl_sp_kind == 6 && ( ( int )a->vs_player->xyz.x.w.h - ( int )a->xyz.x.w.h ) * sgn < 90
			: a->routine_2 == 7 && s->timer > 8 ){
			as_script( s, s->then, s->tbtn ) ;
			s->then = 0 ;
			as_phase( s, AS_ACT ) ;
		}
		break ;
	case AS_WAITING :
		if( s->moved && as_neutral( a ) && s->timer > 4 ) as_phase( s, AS_STAY ) ;
		else if( !s->moved && s->timer > 30 && as_neutral( a ) && !s->hurt && s->tries < 1 && s->motion != MO_BTN && s->entry != EN_JP && s->entry != EN_JA && s->entry != EN_AT ){
			s->tries ++ ;	/* the command did not take: once more, from standing */
			as_script( s, s->motion, s->btn ) ;
			as_phase( s, AS_ACT ) ;
		}
		else if( !s->moved && s->timer > 40 && as_neutral( a ) ) as_phase( s, AS_STAY ) ;
		else if( s->timer > 300 ) as_phase( s, AS_STAY ) ;
		break ;
	case AS_STAY :
		gr_side( side ) ;
		if( s->timer >= gr_assist_wait( AS_END, !player_work[side].pl_enemy_flag ) ) assist_end( no, 0, "left" ) ;	/* sooner with EX's cards */
		break ;
	case AS_HURT :
		if( as_neutral( a ) && s->timer > 10 ) assist_end( no, 0, "left hurt" ) ;
		else if( s->timer > 300 ) assist_end( no, 0, "left hurt, forced" ) ;
		break ;
	case AS_KO :
		if( s->timer >= 100 ) assist_end( no, 1, "knocked out" ) ;
		break ;
	}
	assist_sw[no].old = assist_sw[no].new ;
	assist_sw[no].new = as_raw( a, keys ) ;
}

/* whether one of the side's is out, or on its way off the screen */
static int assist_cooling( int side )
{
	int m ;

	for( m = 0 ; m < 3 ; m ++ ) if( assist_isout( side, m ) || tag_leaving[side][m] ) return 1 ;
	return 0 ;
}

/* whether the side's member may come out as an assist, as far as the bench goes: as Marvel vs. Capcom 2, not while another is
   out or still on its way off the screen Being hit costs no more than the time it takes to get up and
   leave. EX's card is a ticket for one call during such a cooldown, the other member's or the same one's once its move is done (assist_call spends it) */
static int assist_bench( int side, int m )
{
	if( tag_hp[side][m] == 1 ) return 0 ;	/* without vitality */
	if( snap_lock[side][m] ) return 0 ;	/* snapped out: as Marvel vs. Capcom 2, not for a while */
	if( !assist_cooling( side ) ) return 1 ;
	if( assist_isout( side, m ) && assist_st[AS_NO( side, m )].phase != AS_STAY ) return 0 ;
	gr_side( side ) ;
	return gr_assist_extra( !player_work[side].pl_enemy_flag ) ;
}

/* the tickets a side holds, for the display under its name (disp.c) */
int assist_tickets( int side )
{
	gr_side( side ) ;
	return gr_assist_extra( !player_work[side].pl_enemy_flag ) ;
}

/* the same, for its mark on the teammates' bar. flash: frames since it could be again, up to 255 */
int assist_ready( int side, int m, int *flash )
{
	*flash = assist_lit[side][m] ;
	return assist_bench( side, m ) ;
}

/* it knows a hit by its vitality going down (assist_drive) */
void assist_was_hit( PLAYER_WORK *w )
{
	assist_st[w - assist_work].dm0 = w->damage_max + 1 ;
}

/* the vitality cheat (s_play.c's cheat_apply keeps the one fighting full), for the rest of the side's team: those out as
   assists, whom a hit takes nothing from either (hit.c), and those waiting. The fallen stay down */
static void team_vital_full( void )
{
	int side, m ;

	for( side = 0 ; side < 2 ; side ++ ){
		if( !( host_cheats & ( 1 << side ) ) ) continue ;
		for( m = 0 ; m < 3 ; m ++ ){
			PLAYER_WORK *a = &assist_work[AS_NO( side, m )] ;

			if( assist_isout( side, m ) && a->damage_new >= 0 && a->damage_new != a->damage_max ) assist_st[AS_NO( side, m )].dm0 = a->damage_new = a->damage_old = a->damage_max ;
			if( tag_hp[side][m] <= 1 || ( tag_hp[side][m] > 1000 && tag_red[side][m] <= tag_hp[side][m] ) ) continue ;
			tag_hp[side][m] = tag_red[side][m] = 1001 ;
			tag_faces_send( &player_work[side] ) ;	/* and its picture in the top bar */
		}
	}
}

/* each side's assists, a frame: their keys read, their moves made */
static void assist_move( void )
{
	int side, m, no ;

	for( side = 0 ; side < 2 ; side ++ ){
		for( m = 0 ; m < 3 ; m ++ ) {
			if( tag_seen[side][m] ) tag_seen[side][m] -- ;
			else tag_leaving[side][m] = 0 ;
		}
		if( assist_again[side] && ( !tag_leaving[side][assist_again[side] - 1] || tag_leaving[side][assist_again[side] - 1] > 3 ) ){
			m = assist_again[side] - 1 ;
			assist_again[side] = 0 ;
			for( no = player_work[side].team_no + 1 ; no < 3 ; no ++ ) if( player_work[side].team_order[no] == m ) assist_call( &player_work[side], no ) ;
		}
		for( m = 0 ; m < 3 ; m ++ ){
			if( !assist_bench( side, m ) ) assist_lit[side][m] = 0 ;
			else if( assist_lit[side][m] < 255 ) assist_lit[side][m] ++ ;
		}
	}
	for( no = 0 ; no < ASSIST_MAX ; no ++ ){
		PLAYER_WORK *a = &assist_work[no] ;
		ASSIST_ST *s = &assist_st[no] ;

		if( s->phase == AS_OFF ) continue ;
		if( !host_assist || !host_tag || Sys->round_clr_flag || Sys->time_over_flag || ( Sys->game_demo_flag && s->phase != AS_KO ) ){
			assist_give( no ) ;
			assist_clear_no( no ) ;
			continue ;
		}
		chr_dir_sub( a, a->vs_player ) ;
		a->jump_flag_old = a->jump_flag ;
		a->reversal_flag = 0 ;
		assist_drive( no ) ;
		if( s->phase == AS_OFF ) continue ;
		pl_lever_set( a ) ;
		player_move( a ) ;
		if( s->phase == AS_IN ){	/* its place on the way in, which the walls don't hold: it starts past them */
			m = s->timer < AS_FLY && a->jump_flag ? s->timer : AS_FLY ;
			a->xyz.x.w.h = s->lastx + ( s->tx - s->lastx ) * m / AS_FLY ;
			if( s->chr == PL_NAKORURU && a->ef_w ) a->ef_w->xyz.x = a->xyz.x ;	/* the hawk with her: left behind, it would fly off and her moves want it */
		}
		a->obj_prio = 3 ;
	}
	team_vital_full() ;
}

/* whether the side's point fighter may call the member at team place j: as Marvel vs. Capcom 2's partner_ck */
static int assist_ok( PLAYER_WORK *p, int j )
{
	int side = p->pl_id, m ;

	if( !host_assist || !host_tag || Sys->battle_type == BATTLE_SINGLE || j >= p->team_cnt || j >= 3 ) return 0 ;
	m = p->team_order[j] ;
	if( m < 0 || m > 2 ) return 0 ;
	if( !assist_bench( side, m ) ) return 0 ;
	if( p->damage_new <= 0 || p->routine_0 != 1 || p->routine_1 != 0 || p->catch_flag || p->vs_player->catch_flag ) return 0 ;
	if( p->jump_flag && p->sjump_flag ) return 0 ;	/* not in a super jump */
	if( p->pl_special_req || p->vs_player->pl_special_req ) return 0 ;
	if( p->win_flag || Sys->no_attend_flag || Sys->game_demo_flag || Sys->here_busy_flag || Sys->time_over_flag ) return 0 ;
	return 1 ;
}

/* the computer's assist calls: the checks of Marvel vs. Capcom 2's computer fighters, the 43 condition sets it can tell from what this game
   keeps. Each is up to four terms all true: R a chance of 32, L the level of play, G the gauge's level, S seconds on point, A and D the
   opponent in a box by the fighter (half sizes, then its centre: across in front, up), N the term turned about. A set with no chance in it is
   given one of AS_CHANCE when it is drawn. A weight is how many fighters of that game used it */
enum { C_R, C_L, C_G, C_S, C_A, C_D } ;
typedef struct { Uint8 op, no ; Sint16 a, b, c, d ; } ASSIST_TERM ;
typedef struct { Uint8 weight ; ASSIST_TERM t[4] ; } ASSIST_CHECK ;
#define AS_CHANCE	16
#define TR( n )		{ C_R, 0, n }
#define NR( n )		{ C_R, 1, n }
#define TL( n )		{ C_L, 0, n }
#define NL( n )		{ C_L, 1, n }
#define TG( n )		{ C_G, 0, n }
#define NG( n )		{ C_G, 1, n }
#define NS( n )		{ C_S, 1, n }
#define TA( w, h, x, y )	{ C_A, 0, w, h, x, y }
#define NA( w, h, x, y )	{ C_A, 1, w, h, x, y }
#define TD( x, w, y, h )	{ C_D, 0, x, w, y, h }
#define ND( x, w, y, h )	{ C_D, 1, x, w, y, h }
static const ASSIST_CHECK assist_chk[] = {
	{ 1, { TG( 1 ), TR( 16 ), TA( 240, 48, 128, 48 ), TR( 8 ) } },
	{ 2, { TR( 16 ), NG( 5 ) } },
	{ 1, { TL( 24 ), TR( 16 ) } },
	{ 1, { NL( 24 ), TR( 10 ) } },
	{ 1, { TL( 24 ), TR( 12 ) } },
	{ 1, { NL( 24 ), TL( 16 ), TR( 8 ) } },
	{ 1, { NL( 24 ), NL( 16 ), TR( 4 ) } },
	{ 1, { TA( 64, 1, 64, 0 ), TL( 16 ), TR( 16 ) } },
	{ 1, { TA( 64, 1, 64, 0 ), NL( 16 ), TR( 8 ) } },
	{ 1, { NS( 10 ) } },
	{ 1, { TR( 16 ), TG( 2 ), TA( 96, 48, 96, 48 ) } },
	{ 3, { TR( 16 ) } },
	{ 12, { { 0 } } },
	{ 2, { TA( 64, 64, 16, 16 ) } },
	{ 1, { TG( 3 ), TR( 16 ) } },
	{ 4, { TR( 16 ), NG( 3 ) } },
	{ 2, { TA( 128, 64, 128, 16 ) } },
	{ 2, { TR( 16 ), TR( 10 ) } },
	{ 9, { TR( 16 ), NG( 2 ) } },
	{ 1, { TL( 16 ), TR( 6 ) } },
	{ 1, { TR( 4 ) } },
	{ 1, { TL( 18 ), TG( 5 ), NR( 4 ), TR( 4 ) } },
	{ 1, { TL( 18 ), TG( 5 ), NR( 4 ), NR( 4 ) } },
	{ 1, { TL( 18 ), NG( 5 ) } },
	{ 1, { TG( 1 ), NR( 16 ) } },
	{ 1, { TL( 24 ) } },
	{ 2, { NG( 1 ) } },
	{ 1, { TR( 12 ) } },
	{ 2, { NR( 16 ), TD( 96, 32, 96, 24 ) } },
	{ 2, { NR( 16 ), ND( 96, 32, 96, 24 ) } },
	{ 1, { NG( 2 ) } },
	{ 1, { TG( 3 ), TR( 18 ), NA( 64, 24, 64, 24 ) } },
	{ 1, { TG( 3 ), NR( 18 ), TD( 64, 32, 80, 32 ) } },
	{ 1, { TG( 3 ), NR( 18 ), ND( 64, 32, 80, 32 ) } },
	{ 1, { TR( 8 ) } },
	{ 1, { TG( 2 ), TR( 16 ) } },
	{ 1, { TG( 1 ), TR( 16 ), TA( 80, 48, 80, 48 ), TR( 8 ) } },
	{ 1, { NG( 1 ), TR( 6 ) } },
	{ 1, { TR( 10 ) } },
	{ 1, { NA( 192, 0, 0, 0 ), TA( 0, 32, 0, 128 ) } },
	{ 1, { NL( 30 ) } },
	{ 1, { TL( 16 ) } },
	{ 1, { NL( 24 ), TR( 8 ) } },
} ;
#define AS_CHECKS	( int )( sizeof assist_chk / sizeof assist_chk[0] )
static Uint8 assist_pick[2][3] ;	/* the three checks each computer side drew for the match */

/* the three checks a side has for the match, drawn by their weights and each different, as a match starts */
static void assist_draw( int side )
{
	int i, k, total, r ;

	for( i = 0 ; i < 3 ; i ++ ){
		total = 0 ;
		for( k = 0 ; k < AS_CHECKS ; k ++ ){
			int j, used = 0 ;

			for( j = 0 ; j < i ; j ++ ) if( assist_pick[side][j] == k ) used = 1 ;
			if( !used ) total += assist_chk[k].weight ;
		}
		r = ( int )( Rnd() % total ) ;
		for( k = 0 ; k < AS_CHECKS ; k ++ ){
			int j, used = 0 ;

			for( j = 0 ; j < i ; j ++ ) if( assist_pick[side][j] == k ) used = 1 ;
			if( used ) continue ;
			if( r < assist_chk[k].weight ) break ;
			r -= assist_chk[k].weight ;
		}
		assist_pick[side][i] = k ;
	}
	assist_drawn[side] = 1 ;
	host_log( "assist: side %d drew checks %d %d %d of %d", side, assist_pick[side][0], assist_pick[side][1], assist_pick[side][2], AS_CHECKS ) ;
}

/* one term of a check */
static int assist_term( PLAYER_WORK *w, const ASSIST_TERM *t )
{
	PLAYER_WORK *em = w->vs_player ;
	int ok, dx, dy, unit ;

	dx = ( int )em->xyz.x.w.h - ( int )w->xyz.x.w.h ;
	if( w->chr_dir ) dx = -dx ;	/* in front of it is plus */
	dy = ( int )em->xyz.y.w.h - ( int )w->xyz.y.w.h ;
	unit = w->gauge_type == 4 ? 72 : 48 ;
	switch( t->op ){
	case C_R :
		ok = ( int )( Rnd() & 31 ) < t->a ;
		break ;
	case C_L :
		ok = w->pl_nando >= t->a ;
		break ;
	case C_G :
		ok = w->sp_gauge >= t->a * unit ;
		break ;
	case C_S :
		ok = tag_point[w->pl_id] > t->a * 60 ;
		break ;
	case C_A :
		ok = abs( dx - t->c ) <= t->a && abs( dy - t->d ) <= t->b ;
		break ;
	default :	/* C_D: a zero half size takes any */
		ok = ( !t->b || abs( dx - t->a ) <= t->b ) && ( !t->d || abs( dy - t->c ) <= t->d ) ;
		break ;
	}
	return t->no ? !ok : ok ;
}

/* the computer's moment to call: it has just picked an attack script. Whether one of its checks holds, and the member it calls (more vitality, by
   the level, as a tag's) is taken if it may be called */
static int assist_computer( PLAYER_WORK *w )
{
	static const Uint8 healthier[32] = {
		16, 16, 16, 16, 18, 18, 20, 20, 20, 20, 22, 22, 22, 24, 24, 24,
		24, 24, 24, 24, 26, 26, 26, 26, 26, 26, 28, 28, 28, 30, 30, 30,
	} ;
	int side = w->pl_id, level = w->pl_nando > 31 ? 31 : w->pl_nando ;
	int i, k, j, best, other, hit = -1 ;

	if( !host_assist || !tag_cue[side] || w->team_no + 1 >= w->team_cnt ) return 0 ;
	for( k = 0, i = w->team_no + 1 ; i < w->team_cnt && i < 3 ; i ++ ) k |= assist_isout( side, w->team_order[i] ) ;
	if( k ) return 0 ;	/* (one at a time: the cards are the person's) */
	if( !assist_drawn[side] ) assist_draw( side ) ;
	for( i = 0 ; i < 3 && hit < 0 ; i ++ ){
		const ASSIST_CHECK *c = &assist_chk[assist_pick[side][i]] ;
		int ok = 1, chance = 0 ;

		for( k = 0 ; k < 4 && c->t[k].op + c->t[k].a + c->t[k].b + c->t[k].c + c->t[k].d + c->t[k].no != 0 ; k ++ ){
			if( c->t[k].op == C_R && !c->t[k].no ) chance = 1 ;
			if( !assist_term( w, &c->t[k] ) ) ok = 0 ;
		}
		if( ok && !chance && ( int )( Rnd() & 31 ) >= AS_CHANCE ) ok = 0 ;
		if( ok ) hit = i ;
	}
	if( hit < 0 ) return 0 ;
	j = w->team_no + 1 ;
	best = other = j ;
	k = j + 1 ;
	if( k < w->team_cnt ){
		if( tag_health( w, k ) > tag_health( w, j ) ) best = k ;
		else other = k ;
	}
	j = ( int )( Rnd() & 31 ) > healthier[level] ? other : best ;
	if( !assist_call( w, j ) ){
		k = j == best ? other : best ;
		if( k == j || !assist_call( w, k ) ) return 0 ;	/* the other one, if the first may not be */
	}
	host_log( "assist: side %d called by its check %d (%d)", side, hit, assist_pick[side][hit] ) ;
	tag_cue[side] = 0 ;
	return 1 ;
}

static int assist_call( PLAYER_WORK *p, int j )
{
	int side = p->pl_id, m = p->team_order[j], type = tag_assist[side][m], chr = p->team_pl_type[m] ;

	if( !assist_ok( p, j ) ) return 0 ;
	if( host_assist_test( 1 ) >= 0 ) type = host_assist_test( 1 ) ;
	if( host_assist_test( 2 ) >= 0 ) chr = host_assist_test( 2 ) ;
	if( type < 0 || type > 2 ) type = 0 ;
	if( assist_isout( side, m ) ){	/* still standing there: it leaves, and comes again */
		assist_end( AS_NO( side, m ), 0, "called again" ) ;
		assist_again[side] = m + 1 ;
		return 1 ;
	}
	if( assist_cooling( side ) ){
		gr_side( side ) ;
		gr_assist_spend( !p->pl_enemy_flag ) ;
	}
	assist_start( p, j, type, chr ) ;
	return 1 ;
}

/* a test's (CVS2_ASSIST_SWEEP): mode 1 has the first side call each character's three assists one after another, the
   other side standing 100 in front of where the assist stops; mode 2 the one character and type that CVS2_ASSIST_CHAR and
   CVS2_ASSIST_TYPE say, again and again, the other side playing */
/* a test's: side 0's assist, the first place that is out (none out: a place that is not) */
static ASSIST_ST *assist_first( void )
{
	int m ;

	for( m = 0 ; m < 2 && !assist_isout( 0, m ) ; m ++ ) ;
	return &assist_st[AS_NO( 0, m )] ;
}

/* a test's: against an air throw the other side jumps, every 70 frames of the assist's stay */
static void assist_poke( void )
{
	ASSIST_ST *s = assist_first() ;
	PLAYER_WORK *o = &player_work[1] ;

	int poke = host_assist_test( 4 ) ;

	PLAYER_WORK *p = &player_work[0] ;

	if( host_assist_test( 0 ) && poke == 5 && Sys->stage_timer > 300 ){	/* the point fighter goes down at the start, and again once the assist's member is down: the match with one fighter left */
		static Uint8 first ;

		if( !first && p->team_no == 0 && p->damage_new > 0 ){
			first = 1 ;
			p->damage_new = -1 ;
			host_log( "test: side 0's first member knocked out" ) ;
		}
		else if( first && p->team_no >= p->team_cnt - 1 && p->damage_new > 0 && s->phase == AS_OFF ){
			p->damage_new = -1 ;
			host_log( "test: side 0's last member knocked out after the assist's member" ) ;
		}
	}
	if( host_assist_test( 0 ) && poke > 0 && poke < 20 && s->phase != AS_OFF ){	/* the other side acts against the assist: 1 strikes it, 2 tags (LK+HP) once it has made its move, 3 is down to a hair's breadth of vitality as it holds, 4 jumps, 5 as 1 with the point fighters knocked out */
		if( ( poke == 1 || poke == 5 ) && s->age >= 10 && s->age < 90 && s->age % 8 < 2 ) o->sw_buff->new |= KEY_MP ;
		if( poke == 2 && s->moved && s->age % 12 < 6 ) o->sw_buff->new |= tag_pair[0] ;
		if( poke == 4 && Sys->stage_timer % 50 < 3 ) o->sw_buff->new |= KEY_UP ;	/* up now and then, at other moments of each assist's stay: the air throws want it in the air */
		if( poke == 3 && assist_work[s - assist_st].catch_flag > 0 && o->damage_new > 3 ) o->damage_new = o->damage_old = 3 ;
		return ;
	}
	if( host_assist_test( 0 ) != 1 || s->phase == AS_OFF ) return ;
	if( s->entry != EN_AT && s->motion != MO_BARC ) return ;
	if( s->age >= 22 - poke / 1000 && ( s->age - 22 + poke / 1000 ) % 70 < 4 ){	/* as it lands, or so many frames before (the thousands of the test's number) */
		o->sw_buff->new |= KEY_UP ;
	}
}

static void assist_sweep( void )
{
	static Sint16 n, begun, last = 48 * 3 ;
	int mode = host_assist_test( 0 ) ;
	PLAYER_WORK *p = &player_work[0] ;

	if( mode == 3 ){
		snap_sweep() ;
		return ;
	}
	if( mode == 5 ){	/* tags through every character from CVS2_ASSIST_CHAR on, each one's taunt seen */
		static Sint16 t, c = -1 ;

		if( Sys->stage_timer < 300 || Sys->here_busy_flag ) return ;
		player_work[1].pl_enemy_flag = p->pl_enemy_flag = 0 ;
		if( c < 0 ) c = host_assist_test( 2 ) > 0 ? host_assist_test( 2 ) : 0 ;
		if( tag_pose[0] == 1 ) host_log( "test: character %d's taunt, animation %d %d, move %d, state %d %d %d, voice off %d", p->pl_type, p->chrno, p->char_index,
			p->pl_sp_kind, p->routine_1, p->routine_2, p->routine_3, tag_posing( p ) ) ;
		if( ++ t % 130 == 0 && c < 49 && tag_free( p ) ){
			p->team_pl_type[p->team_order[p->team_no + 1]] = c < 48 ? c : 0 ;
			tag_hp[0][p->team_order[p->team_no + 1]] = 0 ;
			c ++ ;
			tag_start( p, p->team_no + 1 ) ;
		}
		return ;
	}
	if( mode == 4 ){	/* the gauges always full, for snapbacks by the buttons */
		static const Uint8 full[6] = { 168, 144, 192, 100, 216, 72 } ;
		int i ;

		for( i = 0 ; i < 2 ; i ++ ) if( player_work[i].gauge_type >= 0 && Sys->stage_timer > 60 ){
			player_work[i].sp_gauge = full[player_work[i].gauge_type] ;
			if( player_work[i].gauge_type == 5 && !player_work[i].power_up_flag ) player_work[i].power_up_flag = 600 ;
		}
		if( host_assist_test( 4 ) == 3 && player_work[1].damage_new > 0 ) player_work[1].damage_new = 1 ;	/* the other side a hit from falling, */
		if( host_assist_test( 4 ) == 6 && Sys->stage_timer == 120 ) player_work[1].team_no = player_work[1].team_cnt - 1 ;	/* or with its last one */
		return ;
	}
	if( !mode || Sys->stage_timer < 300 || p->team_no >= p->team_cnt - 1 ) return ;
	if( mode == 1 || host_assist_test( 4 ) > 0 ) player_work[1].pl_enemy_flag = 0 ;
	if( host_assist_test( 4 ) == 5 && p->team_no == 0 ) return ;	/* the first member goes down first */
	if( assist_first()->phase != AS_OFF ){
		assist_gap[0] = 150 ;	/* the leaving one's picture is gone before another character's data is in its bank */
		return ;
	}
	if( assist_gap[0] > 0 ){
		assist_gap[0] -- ;
		return ;
	}
	if( !begun ){
		begun = 1 ;
		if( mode == 1 && host_assist_test( 2 ) > 0 ) n = host_assist_test( 2 ) * 3 ;	/* from a character on */
		if( mode == 1 && host_assist_test( 1 ) > 0 ) last = n + host_assist_test( 1 ) * 3 ;	/* for this many of them */
	}
	if( n >= ( mode == 1 ? last : 12 ) ){
		if( n == ( mode == 1 ? last : 12 ) ) host_log( "assist: the sweep is done" ) ;
		n = mode == 1 ? last + 1 : 13 ;
		return ;
	}
	{
		int chr = mode == 1 ? n / 3 : host_assist_test( 2 ), type = mode == 1 ? n % 3 : host_assist_test( 1 ), j = p->team_no + 1 ;

		if( p->team_order[j] < 0 || p->team_order[j] > 2 ) return ;
		if( mode == 1 ){
			tag_wait[0][p->team_order[j]] = 0 ;
			tag_hp[0][p->team_order[j]] = 0 ;
		}
		else if( n == 0 && host_assist_test( 3 ) >= 0 ) tag_hp[0][p->team_order[j]] = host_assist_test( 3 ) + 1 ;
		if( !assist_ok( p, j ) ) return ;
		if( mode == 1 || host_assist_test( 4 ) > 0 ){	/* the other side where the move should reach it */
			PLAYER_WORK *o = &player_work[1] ;
			int sgn = p->pl_chr_dir ? 1 : -1 ;

			o->xyz.x.w.h = p->xyz.x.w.h + sgn * ( host_assist_test( 4 ) >= 20 ? host_assist_test( 4 ) % 1000 : 68 ) ;	/* (20 on: that far) */
		}
		n ++ ;
		assist_start( p, j, type < 0 ? 0 : type, chr < 0 ? 0 : chr ) ;
	}
}
#endif

/*==============================================================*/
/*	The guard at its start: full, less in the grooves that		*/
/*	parry or Just Defend										*/
/*==============================================================*/
void gc_init( PLAYER_WORK *w )
{
	w->guard_rec_wait = 0 ;
	w->guard_max = 48 ;
	if( w->blocking_flag == 1 ) w->guard_max = w->guard_max * 80 / 100 ;
	if( w->just_defence_ok == 1 ) w->guard_max = w->guard_max * 90 / 100 ;
#ifdef HOST_PORT
	gr_side( w->pl_id ) ;
	if( w->pl_enemy_flag == 0 ) w->guard_max = gr_guard( w->guard_max ) ;	/* Groove Endless's guard cards */
	if( w->pl_enemy_flag == 0 ) gr_note_guard( w->team_no >= 0 && w->team_no < 3 ? w->team_order[w->team_no] : -1, w->guard_max ) ;
#endif
	w->guard_point = w->guard_max ;
	w->guard_rec_timer = 0 ;
}

/*==============================================================*/
/*	The guard's level shown, 31 while it is over half			*/
/*==============================================================*/
void gc_ctr_set( PLAYER_WORK *w )
{
	const Sint8 *tbl ;

	if( w->blocking_flag ) goto max ;
	if( !w->just_defence_ok && w->guard_point < w->guard_max / 2 ){
		tbl = pl_guard_rec_tbl[w->pl_type] ;
		w->guard_rec_timer = tbl[w->guard_point] ;
	} else {
	max :
		w->guard_rec_timer = 31 ;
	}
}

/*==============================================================*/
/*	Every command's work cleared, then the character's own		*/
/*==============================================================*/
void pl_com_all_clr( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 12 ; i ++ ) pl_com_clr( &w->sys_com_w[i] ) ;
	pl_sp_clr_jmp[w->pl_type]( w ) ;
}

/*==============================================================*/
/*	The special moves' command works cleared					*/
/*==============================================================*/
void pl_command_clr( PLAYER_WORK *w )
{
	int i ;

	for( i = 0 ; i < 24 ; i ++ ) pl_com_clr( &w->com_w[i] ) ;
}

/*==============================================================*/
void pl_com_clr( COM_WORK *cw )
{
	cw->pl_check_no = 0 ;
	cw->pl_check_ptr = 0 ;
	cw->pl_check_cnt = 0 ;
	cw->pl_check_dir = 0 ;
	cw->pl_check_timer = 0 ;
	cw->pl_sw_flag = 0 ;
	cw->pl_check_ok = 0 ;
}

/*==============================================================*/
/*	A fighter's move by its routine_1, and its KO's sound		*/
/*==============================================================*/
void pl_move_2( PLAYER_WORK *w )
{
	static void ( *pl_move_tbl[] )( PLAYER_WORK *w ) = {
		pl_move0, pl_move1, pl_move2, pl_move3, pl_move4, pl_move5, pl_move6, pl_move7,
	} ;
	PLAYER_WORK *em = w->vs_player ;
	PL2D_LOCAL *elw = PL2D_LW( em ) ;

	if( ( w->pl_special_req | em->pl_special_req ) == 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	} else if( w->pl_special_req != 0 ){
		if( w->pl_enemy_flag != 0 ){
			if( em_eye_ck( w ) == 1 ) em_eye_set( w ) ;
		} else {
			pl_special_ck( w ) ;
		}
		timer_dec_sub( w ) ;
		pl_move_tbl[w->routine_1]( w ) ;
	}
	pl_r_check( w ) ;
	if( w->pl_dead_vc == 2 ){
		w->pl_dead_vc = 3 ;
		w->pl_dead_vc_time = 3 ;
		if( w->damage_new >= 0 || pl_finishes( w ) ) slow_time_set( w, 0 ) ;	/* KO slow motion: for a tag team, only its last */
	}
	if( w->pl_dead_vc == 3 && -- w->pl_dead_vc_time == 0 ){
		w->pl_dead_vc = 4 ;
		if( w->dam_type != 34 ){
			if( em->pl_type != PL_SHIN_GOUKI || !elw->ko_mute_flag ) CpSnd_pl_vo_Req( w, 0 ) ;
		} else CpSnd_pl_vo_Req( w, 23 ) ;
	}
	hit_type_clr( w ) ;
	pl_type_changer( w ) ;
	yoke_checker( w ) ;
}

/*==============================================================*/
/*	A fighter's move in the fight								*/
/*==============================================================*/
static void pl_move( PLAYER_WORK *w )
{
	PLAYER_WORK *em = w->vs_player ;

	target_dist( w ) ;
	if( ( ( w->pl_special_req == 0 ) | ( em->pl_special_req == 0 ) ) && w->routine_2 != 8 ) sp_gauge_sub( w ) ;
	vit_rcv_sub( w ) ;
#ifdef TARGET_DC
	switch( Sys->guard_gauge_mode[w->pl_id] ){
	case 0:
		if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_id] ){
			if( w->guard_gauge_mode_old == 1 ){
				gc_init( w ) ;
				break ;
			}
		}
		break ;
	case 2:
	case 3:
		break ;
	case 1:
		if( w->guard_point > 0 ) w->guard_point = 0 ;
		break ;
	}
	if( w->guard_gauge_mode_old != Sys->guard_gauge_mode[w->pl_id] ){
		gc_ctr_set( w ) ;
		w->guard_gauge_mode_old = Sys->guard_gauge_mode[w->pl_id] ;
	}
#endif
	pl_move_2( w ) ;
}

/*==============================================================*/
void vit_rcv_time_set( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( Sys->life_type[w->pl_id] == 2 || Sys->life_type[w->pl_id] == 1 ){
		vital_rec_timer[w->master_id] = 60 ;
		vital_rec_flag[w->pl_id] = 0 ;
	}
#endif
}

/*==============================================================*/
static void vit_rcv_sub( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	if( w->routine_1 != 0 ) return ;
	if( special_req_ck() == 1 ) return ;
	switch( Sys->life_type[w->pl_id] ){
	case 2:
		w->damage_new = w->damage_new ;	/* left out of the build */
		break ;
	default:
		break ;
	case 1:
		if( w->damage_new > w->pinch_vital ){
			w->damage_new = w->pinch_vital ;
			vital_rec_flag[w->pl_id] = 0 ;
		} else if( vital_rec_flag[w->pl_id] ){
			w->damage_new += 200 ;
			if( w->damage_new > w->pinch_vital ){
				w->damage_new = w->pinch_vital ;
				vital_rec_flag[w->pl_id] = 0 ;
			}
		}
		break ;
	case 0:
	case 3:
		return ;
	}
	if( vital_rec_flag[w->pl_id] ){
		if( Sys->cs_mode_flag == HOME_VERSUS || Sys->cs_mode_flag == HOME_REPLAY ){
			if( w->damage_new == w->vs_damage_max ){
				vital_rec_flag[w->pl_id] = 0 ;
			} else {
				w->damage_new += 200 ;
				if( w->damage_new > w->vs_damage_max ) w->damage_new = w->vs_damage_max ;
			}
		} else {
			if( w->damage_new == w->damage_max ){
				vital_rec_flag[w->pl_id] = 0 ;
			} else {
				w->damage_new += 200 ;
				if( w->damage_new > w->damage_max ) w->damage_new = w->damage_max ;
			}
		}
	} else if( vital_rec_timer[w->pl_id] ){
		if( -- vital_rec_timer[w->pl_id] == 0 ) vital_rec_flag[w->pl_id] = 1 ;
	} else {
		vital_rec_flag[w->pl_id] = 1 ;
	}
#else
	if( w->routine_1 == 0 ){
		if( special_req_ck() == 1 ){
			w->routine_1 ;	/* a statement that does nothing */
		}
	}
	return ;
#endif
}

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
static void tag_to( PLAYER_WORK *w, int j, int fallen ) ;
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
static Uint8 assist_lit[2][3] ;	/* frames since each member could be called as an assist again, up to 255 */
static Uint8 assist_drawn[2] ;	/* whether a computer side has drawn its checks for the match */
static void assist_clear( int side ) ;
static void assist_hawk_off( PLAYER_WORK *a ) ;
extern void tag_faces_send( PLAYER_WORK *pl ) ;	/* tex_load.c */
int assist_is( PLAYER_WORK *w ) ;
void assist_cancel( int side, int member ) ;
int assist_member( int side ) ;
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

#define TAG_LEAVE	45	/* frames the way out takes */

/* the leaving fighter, drawn on its way out: a back jump off the screen. Its own bank is still loaded */
static void tag_exit_move( PLAYER_WORK *ew )
{
	if( ++ ew->routine_1 > TAG_LEAVE ){
		Push_work( ew ) ;
		return ;
	}
	pl_rate_add( ew ) ;
	if( ( ew->code_ptr->head.b.seq_type & FRAME_END ) != FRAME_END && -- ew->cg_ctr == 0 ){
		ew->code_ptr ++ ;
		if( ew->cg_end_flag & FRAME_LOOP ) ew->code_ptr = ( FRAME_DATA * )( ew->table_bin->bin_tbl + ew->code_ptr->head.loop_ofs ) ;
		tag_frame( ew ) ;
	}
}

static Uint8 tag_leaving[2] ;	/* frames left of a side's fighter on its way out: no assist is called meanwhile */

static void tag_exit_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	Sint32 *top ;

	if( !( ew = Pull_work( NULL, 0, 0 ) ) ) return ;
	tag_leaving[w->pl_id] = TAG_LEAVE ;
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
	ew->src_mode = 4 ;	/* see through where the picture is empty */
	ew->dst_mode = 5 ;
	ew->xyz = w->xyz ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = -0x60000 ;	/* backwards */
	ew->rate_y = 0x90000 ;
	ew->rate_gy = -0x5000 ;
	rate_x_dir( ew ) ;
	/* its own back jump (animation 20 of table 0); the effects' routines want fields a fighter's frames do not use */
	top = ( Sint32 * )( w->char_tbl[0] + w->table_bin->bin_tbl ) ;
	ew->code_ptr = ( FRAME_DATA * )( top[20] + w->table_bin->bin_tbl ) ;
	tag_frame( ew ) ;
}

/* the incoming fighter in the air behind the place, on its way in */
static void tag_enter( PLAYER_WORK *w )
{
	w->xyz.x.w.h = scroll_work.center_x.w.h + ( w->chr_dir ? -( 192 + TAG_OUT ) : 192 + TAG_OUT ) ;
	w->xyz.y.w.h = w->land_pos + TAG_HIGH ;
	w->routine_0 = 1 ;
	w->routine_1 = 0 ;
	w->routine_2 = 3 ;
	w->routine_3 = 1 ;
	w->pl_stand_flag = 0 ;
	w->jump_flag = 1 ;
	w->sjump_flag = w->small_jump_flag = 0 ;
	w->dir = 1 ;
	w->rate_x = TAG_SPEED ;	/* forwards */
	w->rate_y = 0 ;	/* no rise: it comes down across the screen */
	w->rate_gx = 0 ;
	w->rate_gy = -0x6000 ;	/* Marvel vs. Capcom 2's fall, 0.375 a frame a frame */
	rate_x_dir( w ) ;
	pl_char_set( w, 0, 19 ) ;
	pl_jump_sd( w ) ;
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
			if( assist_member( side ) == m ) continue ;	/* out as an assist: it heals when it leaves */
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
		tag_point[side] = tag_cue[side] = tag_air[side] = tag_ko[side] = 0 ;
		assist_clear( side ) ;
	}
	if( !host_tag || m < 0 || m > 2 ) return ;
	if( !tag_now && !Sys->round && !w->team_no ){
		tag_hp[side][0] = tag_hp[side][1] = tag_hp[side][2] = 0 ;
		tag_red[side][0] = tag_red[side][1] = tag_red[side][2] = 0 ;
		assist_drawn[side] = 0 ;	/* a computer draws its checks again */
		tag_wait[side][0] = tag_wait[side][1] = tag_wait[side][2] = 0 ;
		tag_leaving[side] = 0 ;
		memset( assist_lit[side], 255, sizeof assist_lit[side] ) ;	/* all ready, and no news */
		if( w->pl_enemy_flag && host_assist ) assist_draw( side ) ;
	}
	if( Sys->cs_mode_flag == HOME_TRAINING ) return ;	/* training fills everyone up */
	if( Sys->win_player != side && tag_hp[side][m] ) w->damage_new = w->damage_old = w->damage_max * ( tag_hp[side][m] - 1 ) / 1000 ;
}

/* the member at team place j takes over where this one stands; the two trade places in the order, so the one
   leaving waits among those still to fight */
static void tag_to( PLAYER_WORK *w, int j, int fallen )
{
	int side = w->pl_id, out = w->team_order[w->team_no], in = w->team_order[j] ;
	__typeof__( w->xyz ) at = w->xyz ;
	int face = w->chr_dir, gauge = w->sp_gauge, vital ;
	Uint8 level = w->pl_nando, rank = w->em_level ;	/* the computer's, which the clearing below would lose */
	int floor_was ;

	if( out < 0 || out > 2 || in < 0 || in > 2 ) return ;
	assist_cancel( side, in ) ;	/* the one coming in is out as an assist */
	floor_was = w->land_pos ;
	if( !fallen ) tag_exit_set( w ) ;	/* a fallen one is just gone */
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
	w->pl_nando = level ;
	w->em_level = rank ;
	tag_point[side] = 0 ;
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
	if( ++ tag_point[side] < 240 || !k || !tag_free( w ) ) return ;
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
	chance = level >= 24 ? 3 : level >= 16 ? 2 : 1 ;
	if( tag_point[side] >= 20 * 60 ) chance = 4 ;
	if( mine <= 400 && theirs > mine && tag_health( w, best ) > mine ) chance = 8 ;
	if( ( int )( Rnd() & 31 ) >= chance ) return ;
	tag_to( w, ( int )( Rnd() & 31 ) > healthier[level] ? other : best, 0 ) ;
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
		tag_to( w, w->team_no + 1, 1 ) ;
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

/* HP+MK swaps to the next member in the order, MP+HK to the one after, as they are pressed. The pair is taken from
   the buttons while it is held, so that no attack comes out with it */
static void tag_check( PLAYER_WORK *w )
{
	static const Uint32 pair[2] = { KEY_HP | KEY_MK, KEY_MP | KEY_HK } ;
	int k, j ;

	if( !host_tag || Sys->battle_type == BATTLE_SINGLE ) return ;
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
	for( k = 0 ; host_assist && k < 2 ; k ++ ){	/* LK+HP calls the next member as an assist, LP+HK the one after, the same way */
		static const Uint32 call[2] = { KEY_LK | KEY_HP, KEY_LP | KEY_HK } ;
		int pressed = ( w->pl_sw_buff.on & call[k] ) != 0 ;

		j = w->team_no + 1 + k ;
		if( j >= w->team_cnt || ( w->pl_sw_buff.new & call[k] ) != call[k] ) continue ;
		w->pl_sw_buff.new &= ~call[k] ;
		w->pl_sw_buff.on &= ~call[k] ;
		w->pl_sw_buff.trg &= ~call[k] ;
		w->pl_sp_buff.new &= ~call[k] ;
		w->pl_sp_buff.on &= ~call[k] ;
		w->pl_sp_buff.trg &= ~call[k] ;
		w->atck_lever &= ~call[k] ;
		if( pressed && assist_call( w, j ) ) return ;
	}
	for( k = 0 ; k < 2 ; k ++ ){
		int pressed = ( w->pl_sw_buff.on & pair[k] ) != 0 ;

		j = w->team_no + 1 + k ;
		if( j >= w->team_cnt || ( w->pl_sw_buff.new & pair[k] ) != pair[k] ) continue ;
		w->pl_sw_buff.new &= ~pair[k] ;
		w->pl_sw_buff.on &= ~pair[k] ;
		w->pl_sw_buff.trg &= ~pair[k] ;
		w->pl_sp_buff.new &= ~pair[k] ;
		w->pl_sp_buff.on &= ~pair[k] ;
		w->pl_sp_buff.trg &= ~pair[k] ;
		w->atck_lever &= ~pair[k] ;
		if( pressed && tag_free( w ) ){
			tag_to( w, j, 0 ) ;
			return ;
		}
	}
}

/* ---- tag assists ----
   A member called from the bench is a fighter of its own, the side's assist_work, in the member's bank: it enters, does
   one move, waits and leaves, played by a script of stick and buttons through the same command checks a person's play
   goes through. It is hit by the other side's fighters and shots (hit.c) and takes its vitality from, and gives it back
   to, the member's tag_hp. Its work has its side's pl_id, so what the game keeps for a side is shared with the fighter. */
extern Sint8 tag_assist[2][3] ;	/* dc/sel_side.c: each member's assist type, 0 to 2 for I to III */
extern HIT_DATA *hit_keeper[2] ;	/* hit.c */

PLAYER_WORK assist_work[2] ;
static SW_WORK assist_sw[2] ;	/* the stick and buttons its script presses */

#define AS_END	40	/* frames an assist stays after its move before it leaves, as Marvel vs. Capcom 2's */
#define AS_MAX	128	/* the steps of a script: the longest is Vega's, a punch every other frame from the leap to the dive */
#define AS_WAIT	300	/* frames before the red health of a member that was hit as an assist starts to come back, as one tagged out's */
#define AS_CHARGE	62	/* the frames a charged move wants the stick held */
#define AS_EDGE	( 192 + 16 )	/* how far from the screen's middle it starts: just outside */

#define AS_SHORT	24	/* how far short of the opponent the aimed jump comes down */
#define AS_JUMP	45	/* frames an air throw waits for the opponent to jump */
enum { AS_OFF, AS_ENTER, AS_ACT, AS_WAITING, AS_STAY, AS_HURT, AS_KO, AS_THEN } ;
enum { EN_G, EN_J, EN_JP, EN_D, EN_GT, EN_DR, EN_JA, EN_RIDE, EN_AT } ;	/* its entry: from the edge on foot, a jump in, a jump in with a jump attack, a dash in */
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
	Uint8 charge, tries ;	/* the charge held, and the times its command was made again for a move that did not come */
	Sint16 lastx ;	/* where it stood a frame ago, and the frames it has not moved on foot: against a wall it acts where it is */
	Uint8 still ;	/* the frames it has held the stick for a charged move */
	Uint8 n, step, left ;	/* its script: the steps, the one it is at, the frames it has */
	Sint16 timer ;	/* frames in the phase */
	Sint16 age ;	/* frames since it was called */
	Sint16 tx ;	/* where it stops, x */
	Sint16 hp0, red0 ;	/* its vitality when called, in thousandths, and its red health's ceiling */
	Uint16 btn ;
	Uint16 keys[AS_MAX] ;
	Uint8 frames[AS_MAX] ;
} ASSIST_ST ;
static ASSIST_ST assist_st[2] ;
static Sint16 assist_gap[2] ;	/* the sweep's wait */

/* each character's three assists, I to III, in the order of notes/cvs2-tag-assist-set.md: the entry (on foot from the edge, a jump in, a
   jump in with the move in the air, a dash in, on foot to within a throw's reach), the command and the button. A charged move is made on a
   jump in, the stick held back or down as it comes down, which is most of the charge. The commands are the character's own checks (plXX.c) */
#define AG( m, b )	{ EN_G, m, b }
#define AJ( m, b )	{ EN_J, m, b }
#define AP( m, b )	{ EN_JP, m, b }
#define AD( m, b )	{ EN_D, m, b }
#define AT( m, b )	{ EN_GT, m, b }
#define AR( m, b )	{ EN_DR, m, b }	/* dashes in to the opponent first */
#define AA( m, b )	{ EN_JA, m, b }	/* a jump that comes down on the opponent */
#define A2( e, m, b, t, tb )	{ e, m, b, t, tb }
#define K3P	( KEY_LP | KEY_MP | KEY_HP )
static const ASSIST_MOVE assist_tbl[48][3] = {
	[PL_RYU] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_KEN] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_CHUN_LI] = { AG( MO_HCF, KEY_MP ), AG( MO_RAPID, KEY_LK ), AJ( MO_CHD, KEY_MK ) },
	[PL_GUILE] = { AJ( MO_CHB, KEY_MP ), AJ( MO_CHD, KEY_MK ), A2( EN_AT, MO_AIRT, KEY_HP, 0, 0 ) },
	[PL_ZANGIEF] = { AG( MO_BTN, K3P ), AT( MO_C360, KEY_HP ), AD( MO_DP, KEY_MP ) },
	[PL_DHALSIM] = { AG( MO_QCF, KEY_MP ), AG( MO_HCB, KEY_MP ), AG( MO_HCB, KEY_MK ) },
	[PL_HONDA] = { AG( MO_RAPID, KEY_MP ), AJ( MO_CHB, KEY_MP ), AT( MO_C360, KEY_HP ) },
	[PL_BLANKA] = { AJ( MO_CHD, KEY_MK ), AJ( MO_CHB, KEY_MP ), AG( MO_RAPID, KEY_LP ) },
	[PL_VEGA] = { AJ( MO_CH16, KEY_MK ), AJ( MO_CHB, KEY_MP ), AJ( MO_BARC, KEY_MP ) },
	[PL_SAGAT] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AD( MO_DP, KEY_MK ) },
	[PL_BISON] = { AJ( MO_CHB, KEY_MP ), AG( MO_DP, KEY_MP ), AJ( MO_CHB, KEY_MK ) },
	[PL_SAKURA] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_CAMMY] = { AG( MO_DP, KEY_MK ), AD( MO_QCF, KEY_MK ), AD( MO_HCB, KEY_MP ) },
	[PL_AKUMA] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_MORRIGAN] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AT( MO_HCB, KEY_MP ) },
	[PL_EVIL_RYU] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_KYO] = { AG( MO_DP, KEY_MP ), AD( MO_HCB, KEY_MK ), AG( MO_421, KEY_MK ) },
	[PL_IORI] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AT( MO_632146, KEY_MP ) },
	[PL_TERRY] = { AJ( MO_CHD, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_QCB, KEY_MP ) },
	[PL_RYO] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AJ( MO_CH16, KEY_MK ) },
	[PL_MAI] = { AG( MO_QCB, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_HCF, KEY_MK ) },
	[PL_KIM] = { AJ( MO_CHD, KEY_MK ), AG( MO_22, KEY_MK ), AD( MO_QCB, KEY_MK ) },
	[PL_GEESE] = { AG( MO_QCF, KEY_MP ), AD( MO_HCB, KEY_MK ), AP( MO_BTN, KEY_HK ) },
	[PL_YAMAZAKI] = { AG( MO_QCB, KEY_MP ), AR( MO_DP, KEY_MP ), AR( MO_THROW, KEY_HP ) },
	[PL_RAIDEN] = { AG( MO_HCB, KEY_MP ), AJ( MO_CHB, KEY_MP ), AD( MO_DP, KEY_MP ) },
	[PL_RUGAL] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MP ), AD( MO_HCB, KEY_MP ) },
	[PL_VICE] = { AG( MO_QCB, KEY_MK ), AD( MO_QCB, KEY_MP ), AT( MO_HCF, KEY_MP ) },
	[PL_BENIMARU] = { AG( MO_DP, KEY_MK ), AD( MO_QCF, KEY_MK ), AT( MO_632146, KEY_MP ) },
	[PL_YURI] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_HCB, KEY_MK ) },
	[PL_KING] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MK ), AG( MO_HCB, KEY_MK ) },
	[PL_NAKORURU] = { AG( MO_HCB, KEY_MP ), AG( MO_412, KEY_MP ), A2( EN_RIDE, MO_QCB, KEY_MK, MO_QCF, KEY_MP ) },
	[PL_OROCHI_IORI] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_HCB, KEY_MK ) },
	[PL_BALROG] = { AJ( MO_CHB, KEY_MP ), AJ( MO_CHD, KEY_MP ), AJ( MO_CH43, KEY_MP ) },
	[PL_DAN] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_JOE] = { AG( MO_DP, KEY_MK ), AG( MO_HCF, KEY_MP ), AJ( MO_CH16, KEY_MK ) },
	[PL_EAGLE] = { AG( MO_QCF, KEY_MP ), AG( MO_HCF, KEY_MK ), AD( MO_QCB, KEY_MK ) },
	[PL_MAKI] = { AG( MO_QCF, KEY_MP ), AA( MO_AIRD, KEY_MP ), A2( EN_AT, MO_HCF, KEY_MP, 0, 78 ) },
	[PL_KYOSUKE] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AD( MO_QCF, KEY_MK ) },
	[PL_ATHENA] = { AG( MO_DP, KEY_MP ), AG( MO_QCB, KEY_MP ), AT( MO_HCF, KEY_MP ) },
	[PL_CHANG] = { AG( MO_RAPID, KEY_MP ), AJ( MO_CHB, KEY_MP ), AT( MO_632146, KEY_MP ) },
	[PL_TODOH] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AT( MO_HCB, KEY_MP ) },
	[PL_ROCK] = { AJ( MO_CHD, KEY_MP ), AG( MO_QCF, KEY_MP ), AD( MO_QCB, KEY_MP ) },
	[PL_HIBIKI] = { AR( MO_DP, KEY_MK ), AG( MO_QCB, KEY_MP ), AG( MO_QCF, KEY_MP ) },
	[PL_HAOHMARU] = { AG( MO_DP, KEY_MP ), AG( MO_QCF, KEY_MP ), AG( MO_QCB, KEY_MP ) },
	[PL_YUN] = { AG( MO_QCF, KEY_MK ), AD( MO_DP, KEY_MP ), AT( MO_HCB, KEY_MK ) },
	[PL_SHIN_GOUKI] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MP ), AD( MO_QCB, KEY_MK ) },
	[PL_GOD_RUGAL] = { AG( MO_DP, KEY_MK ), AG( MO_QCF, KEY_MP ), AD( MO_HCB, KEY_MP ) },
	[PL_ROLENTO] = { AG( MO_QCF, KEY_MP ), AG( MO_DP, KEY_MK ), A2( EN_D, MO_QCB, KEY_MP, MO_BTN, KEY_MP ) },
} ;

int assist_is( PLAYER_WORK *w )
{
	return w == &assist_work[0] || w == &assist_work[1] ;
}

/* the side's assist, if one is out */
PLAYER_WORK *assist_out( int side )
{
	return assist_st[side].phase != AS_OFF ? &assist_work[side] : NULL ;
}

static void as_step( ASSIST_ST *s, int frames, Uint16 keys )
{
	if( s->n >= AS_MAX ) return ;
	s->frames[s->n] = frames ;
	s->keys[s->n ++] = keys ;
}

/* how far across a forward jump brings it, where its elbow drop at the top halves the speed on: its jump's own speeds, as the game moves it */
static int as_reach( PLAYER_WORK *a )
{
	const JUMP_SPD *wy = &a->jp_rate_ptr->way[1] ;
	long long x = 0, y = 0 ;
	Sint32 vx = wy->rate_x, vy = wy->rate_y ;
	int t, top = 0 ;

	for( t = 0 ; t < 200 ; t ++ ){
		y += vy ;
		vy += wy->rate_gy ;
		x += vx ;
		vx += wy->rate_gx ;
		if( !top && vy <= 0 ){
			top = 1 ;
			vx /= 2 ;
		}
		if( t > 0 && y <= 0 ) break ;
	}
	if( x < 0 ) x = -x ;
	return ( int )( x >> 16 ) ;
}

/* a command's script, its stick toward the opponent as forward */
static void as_script( ASSIST_ST *s, int motion, Uint16 b )
{
	int i ;

	s->n = s->step = s->left = 0 ;
	if( motion != MO_CHB && motion != MO_CHD && motion != MO_CH16 && motion != MO_CH43 && motion != MO_BARC && motion != MO_AIRD && motion != MO_THROW && s->entry != EN_JP && s->entry != EN_AT ) as_step( s, 12, 0 ) ;	/* the stick let go first: the walk's forward is no part of the command (a quarter circle forward would read as a 623 with it) */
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
	case MO_CHB :	/* held back (the 60 frames it takes, less what it has held), then forward and the button */
		if( s->charge < AS_CHARGE ) as_step( s, AS_CHARGE - s->charge, KEY_BACK ) ;
		as_step( s, 3, KEY_FORWARD | b ) ;
		break ;
	case MO_CHD :	/* held down, then up and the button */
		if( s->charge < AS_CHARGE ) as_step( s, AS_CHARGE - s->charge, KEY_DOWN ) ;
		as_step( s, 3, KEY_UP | b ) ;
		break ;
	case MO_CH16 :	/* held down and back, then forward */
		if( s->charge < AS_CHARGE ) as_step( s, AS_CHARGE - s->charge, KEY_DOWN | KEY_BACK ) ;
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
	case MO_CH43 :	/* held back, then down-forward and the button */
		if( s->charge < AS_CHARGE ) as_step( s, AS_CHARGE - s->charge, KEY_BACK ) ;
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
static void assist_fell( int side )
{
	PLAYER_WORK *a = &assist_work[side], *p = &player_work[side] ;
	int m = assist_st[side].member, j, k, n = 0 ;
	Sint8 rest[3] ;

	host_log( "tag: side %d, member %d is down (an assist's move), vitality %d and %d", side, m, a->damage_new, p->vs_player->damage_new ) ;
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
static void assist_give( int side )
{
	ASSIST_ST *s = &assist_st[side] ;
	PLAYER_WORK *a = &assist_work[side] ;
	int m = s->member, now ;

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
static void assist_end( int side, int how, const char *why )
{
	ASSIST_ST *s = &assist_st[side] ;
	PLAYER_WORK *a = &assist_work[side], *p = &player_work[side] ;
	int m = s->member ;

	host_log( "assist: side %d, member %d (character %d, type %d), entry %d: special move %d, attack %d, %s, move %s, hit %s, hurt %s, %s after %d frames, vitality %d from %d, opponent up %d, opponent lost %d",
		side, m, s->chr, s->type + 1, s->entry, s->kind, s->atck, s->motion ? "set" : "none", s->moved ? "done" : s->normal ? "a normal attack only" : "NOT DONE", s->hit ? "yes" : "no",
		s->hurt ? "yes" : "no", why, s->age, a->damage_max ? a->damage_new * 1000 / a->damage_max : 0, s->hp0, s->eair, s->em0 - a->vs_player->damage_new ) ;
	tag_keep_shots( a, m ) ;
	assist_give( side ) ;
	if( how == 0 ) tag_exit_set( a ) ;	/* its back jump off the screen (not a cancelled one's) */
	host_log( "assist: its member's vitality %d, red %d, wait %d, team place %d of %d, order %d %d %d", tag_hp[side][m], tag_red[side][m], tag_wait[side][m],
		p->team_no, p->team_cnt, p->team_order[0], p->team_order[1], p->team_order[2] ) ;
	tag_faces_send( p ) ;	/* and its picture in the top bar */
	assist_hawk_off( a ) ;
	a->be_flag = 0 ;
	a->in_screen = 0 ;
	s->phase = AS_OFF ;
}

/* the member out as the side's assist, -1 none */
int assist_member( int side )
{
	return assist_st[side].phase != AS_OFF ? assist_st[side].member : -1 ;
}

/* it is cut off: the point changing places with it (member -1 for any), or the round over */
void assist_cancel( int side, int member )
{
	if( assist_st[side].phase != AS_OFF && ( member < 0 || assist_st[side].member == member ) ) assist_end( side, 2, "cancelled" ) ;
}

/* the hawk that came in with Nakoruru goes */
static void assist_hawk_off( PLAYER_WORK *a )
{
	PLAYER_WORK *ew = a->ef_w ;

	if( a->pl_type == PL_NAKORURU && ew && ew->master_add == a && ew->pl_type == PL_NAKORURU && ew->be_flag ) Push_work( ew ) ;
	a->ef_w = 0 ;
}

/* a new round or match: nobody is out */
static void assist_clear( int side )
{
	assist_hawk_off( &assist_work[side] ) ;
	if( assist_st[side].phase == AS_OFF ) return ;
	assist_work[side].be_flag = 0 ;
	assist_work[side].in_screen = 0 ;
	assist_st[side].phase = AS_OFF ;
}

/* the member at team place j called as an assist of type `type`, as character `chr` and in the bank of its member */
static void assist_start( PLAYER_WORK *p, int j, int type, int chr )
{
	int side = p->pl_id, m = p->team_order[j], sgn ;
	PLAYER_WORK *a = &assist_work[side] ;
	ASSIST_ST *s = &assist_st[side] ;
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
	a->sw_buff = &assist_sw[side] ;
	a->load_pl_type = chr ;
	a->load_color = a->team_color[m] ;
	a->load_dm_rate = a->team_ratio[m] ;
	if( chr != a->team_pl_type[m] ) a->load_color = 0 ;	/* a test's: not its member's own colours */
	a->pl_type = a->load_pl_type ;
	a->pl_color = a->load_color ;
	a->chain_no = W_PL ;
	a->vs_player = &player_work[1 - side] ;
	pl_bank_set( a ) ;
	assist_sw[side].new = 0 ;
	assist_sw[side].old = 0 ;
	edit_player_set( a ) ;	/* its edited colours, if it has them, for its palette */
	pl_data_load( a ) ;
	edit_player_set( p ) ;
	a->land_pos = p->land_pos ;
	a->be_flag = 1 ;
	pl_type_set( a ) ;
	hit_keeper[side] = keeper ;	/* what pl_type_set put there is the side's fighter's */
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
	/* in from behind the point fighter's side of the screen's edge, and to where it stands, a little behind it */
	a->xyz = p->xyz ;
	a->xyz.x.w.h = scroll_work.center_x.w.h - sgn * AS_EDGE ;
	a->xyz.x.w.l = 0 ;
	a->xyz.y.w.h = a->land_pos ;
	a->xyz.y.w.l = 0 ;
	s->tx = p->xyz.x.w.h - sgn * 32 ;
	a->routine_0 = 1 ;
	a->routine_1 = 0 ;
	a->in_screen = 1 ;
	a->obj_prio = 3 ;
	a->prio_level = 0 ;
	pl_to_normal( a ) ;
	s->kind = -1 ;
	s->em0 = a->vs_player->damage_new ;
	s->dm0 = a->damage_new ;
	if( chr == PL_NAKORURU ){	/* her moves want Mamahaha with her: it comes in with her and goes with her */
		pet1e_set( a ) ;
		PL1E_LW( a )->hawk_flag = 1 ;
	}
	s->phase = AS_ENTER ;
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

/* what it presses this frame, and where in its story it is */
static void assist_drive( int side )
{
	ASSIST_ST *s = &assist_st[side] ;
	PLAYER_WORK *a = &assist_work[side] ;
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
			assist_fell( side ) ;
		}
		s->hurt = 1 ;
	} else if( a->damage_new < s->dm0 && s->phase < AS_HURT ){
		s->hurt = 1 ;
		as_phase( s, AS_HURT ) ;
	}
	switch( s->phase ){
	case AS_ENTER :
		switch( s->entry ){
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
		case EN_AT :	/* an air throw: the dash in to just before the opponent, a while there for it to jump, then a hop up with it (a hop, as
				it meets a hop and the start of a full jump alike), the throw on the way. One that never jumps is hopped at all the same */
			if( !s->jumped ){
				s->tx = ( int )a->vs_player->xyz.x.w.h - sgn * ( s->tbtn ? 44 : 18 ) ;	/* a normal throw reaches less than Maki's */
				ahead = ( s->tx - ( int )a->xyz.x.w.h ) * sgn ;
				if( ahead > 6 && s->timer <= 120 && !s->still ){
					keys = s->timer == 2 ? 0 : KEY_FORWARD ;
					break ;
				}
				if( s->still < 200 ) s->still ++ ;	/* the frames in its place */
				if( s->charge || s->still > AS_JUMP || ( a->vs_player->jump_flag && a->vs_player->rate_y > 0 ) ){
					keys = s->charge < 2 ? KEY_UP : 0 ;	/* let go at once: a hop */
					if( ++ s->charge > 14 ) s->charge = 0 ;	/* not up yet (its dash was still ending): again */
				}
				break ;
			}
			s->still = 0 ;
			goto act ;
		case EN_JA :	/* on foot till one jump lands on the opponent, then the jump, and the move at its top */
			if( !s->jumped ){
				int dist = ( ( int )a->vs_player->xyz.x.w.h - ( int )a->xyz.x.w.h ) * sgn ;
				int reach = as_reach( a ) + AS_SHORT ;	/* from where one jump lands this far short of the other: the elbow reaches forward and down; further off, on in; nearer, back first */

				s->still = ( int )a->xyz.x.w.h == s->lastx ? s->still + 1 : 0 ;	/* against the edge it jumps from where it is */
				s->lastx = ( int )a->xyz.x.w.h ;
				keys = s->timer > 150 || s->still > 6 || ( dist <= reach && dist >= reach - 6 ) ? KEY_UP | KEY_FORWARD : dist > reach ? KEY_FORWARD : KEY_BACK ;
				break ;
			}
			keys = KEY_DOWN ;	/* held on the way up: the drop is down with the punch, pressed as it tops out */
			if( a->jump_flag && a->rate_y <= 0 ) goto act ;
			if( s->landed ) as_phase( s, AS_WAITING ) ;
			break ;
		case EN_D :
			keys = s->timer == 2 ? 0 : KEY_FORWARD ;	/* forward, let go, forward: the step dash */
			if( ahead <= 70 || s->timer > 90 ) goto act ;
			break ;
		case EN_J :
		case EN_JP :
			if( !s->jumped && s->timer < 40 ){
				keys = KEY_UP | KEY_FORWARD ;
				break ;
			}
			if( s->entry == EN_JP ){
				if( s->timer >= 14 && !s->landed && ( ( ( int )a->vs_player->xyz.x.w.h - ( int )a->xyz.x.w.h ) * sgn <= 48 || s->timer >= 45 ) ) goto act ;	/* in the air, once the other is within reach (or the jump is far on) */
				if( s->landed || s->timer > 90 ) as_phase( s, AS_WAITING ) ;
				break ;
			}
			if( s->motion == MO_CHB || s->motion == MO_CHD || s->motion == MO_CH16 || s->motion == MO_CH43 || s->motion == MO_BARC ){	/* the stick held while it comes down and stands, and the move */
				keys = s->motion == MO_CHB || s->motion == MO_CH43 ? KEY_BACK : s->motion == MO_CHD || s->motion == MO_BARC ? KEY_DOWN : KEY_DOWN | KEY_BACK ;
				if( s->charge < 250 ) s->charge ++ ;
				if( ( s->charge >= AS_CHARGE && !a->jump_flag ) || s->timer > 200 ) goto act ;
				break ;
			}
			if( !s->landed && s->jumped && s->timer < 120 ) break ;
			/* landed: on foot to its place */
			goto walk ;
		case EN_GT :	/* on foot to within reach of the other side's point */
			s->tx = ( int )a->vs_player->xyz.x.w.h - sgn * 44 ;
			ahead = ( s->tx - ( int )a->xyz.x.w.h ) * sgn ;
		default :
		walk :
			keys = KEY_FORWARD ;
			s->still = ( int )a->xyz.x.w.h == s->lastx ? s->still + 1 : 0 ;
			s->lastx = ( int )a->xyz.x.w.h ;
			if( ahead <= 6 || s->timer > 200 || s->still > 8 ) goto act ;
			break ;
		}
		break ;
	act :
		as_script( s, s->motion, s->btn ) ;
		as_phase( s, AS_ACT ) ;
	case AS_ACT :
		if( s->entry == EN_AT && !s->moved && s->step < s->n && !s->left && ( s->keys[s->step] & s->btn )
			&& !( a->jump_flag && jp_catch_check( a, s->tbtn ? s->tbtn : a->nage_no_AP ) ) ){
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
			s->charge = 0 ;
			as_script( s, s->motion, s->btn ) ;
			as_phase( s, AS_ACT ) ;
		}
		else if( !s->moved && s->timer > 40 && as_neutral( a ) ) as_phase( s, AS_STAY ) ;
		else if( s->timer > 300 ) as_phase( s, AS_STAY ) ;
		break ;
	case AS_STAY :
		if( s->timer >= AS_END ) assist_end( side, 0, "left" ) ;
		break ;
	case AS_HURT :
		if( as_neutral( a ) && s->timer > 10 ) assist_end( side, 0, "left hurt" ) ;
		else if( s->timer > 300 ) assist_end( side, 0, "left hurt, forced" ) ;
		break ;
	case AS_KO :
		if( s->timer >= 100 ) assist_end( side, 1, "knocked out" ) ;
		break ;
	}
	assist_sw[side].old = assist_sw[side].new ;
	assist_sw[side].new = as_raw( a, keys ) ;
}

/* whether the side's member may come out as an assist, as far as the bench goes: as Marvel vs. Capcom 2, not while another is
   out or still on its way off the screen. Being hit costs no more than the time it takes to get up and leave */
static int assist_bench( int side, int m )
{
	return assist_st[side].phase == AS_OFF && !tag_leaving[side] && tag_hp[side][m] != 1 ;	/* (1: without vitality) */
}

/* the same, for its mark on the teammates' bar. flash: frames since it could be again, up to 255 */
int assist_ready( int side, int m, int *flash )
{
	*flash = assist_lit[side][m] ;
	return assist_bench( side, m ) ;
}

/* each side's assist, a frame: its keys read, its move made */
static void assist_move( void )
{
	int side, m ;

	for( side = 0 ; side < 2 ; side ++ ){
		PLAYER_WORK *a = &assist_work[side] ;
		ASSIST_ST *s = &assist_st[side] ;

		if( tag_leaving[side] ) tag_leaving[side] -- ;
		for( m = 0 ; m < 3 ; m ++ ){
			if( !assist_bench( side, m ) ) assist_lit[side][m] = 0 ;
			else if( assist_lit[side][m] < 255 ) assist_lit[side][m] ++ ;
		}
		if( s->phase == AS_OFF ) continue ;
		if( !host_assist || !host_tag || Sys->round_clr_flag || Sys->time_over_flag || ( Sys->game_demo_flag && s->phase != AS_KO ) ){
			assist_give( side ) ;
			assist_clear( side ) ;
			continue ;
		}
		chr_dir_sub( a, a->vs_player ) ;
		a->jump_flag_old = a->jump_flag ;
		a->reversal_flag = 0 ;
		assist_drive( side ) ;
		if( s->phase == AS_OFF ) continue ;
		pl_lever_set( a ) ;
		player_move( a ) ;
		a->obj_prio = 3 ;
	}
}

/* whether the side's point fighter may call the member at team place j: as Marvel vs. Capcom 2's partner_ck */
static int assist_ok( PLAYER_WORK *p, int j )
{
	int side = p->pl_id, m ;

	if( !host_assist || !host_tag || Sys->battle_type == BATTLE_SINGLE || j >= p->team_cnt || j >= 3 ) return 0 ;
	m = p->team_order[j] ;
	if( m < 0 || m > 2 ) return 0 ;
	if( !assist_bench( side, m ) ) return 0 ;	/* one out at a time */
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

	if( !host_assist || !tag_cue[side] || assist_st[side].phase != AS_OFF || w->team_no + 1 >= w->team_cnt ) return 0 ;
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
	assist_start( p, j, type, chr ) ;
	return 1 ;
}

/* a test's (CVS2_ASSIST_SWEEP): mode 1 has the first side call each character's three assists one after another, the
   other side standing 100 in front of where the assist stops; mode 2 the one character and type that CVS2_ASSIST_CHAR and
   CVS2_ASSIST_TYPE say, again and again, the other side playing */
/* a test's: against an air throw the other side jumps, every 70 frames of the assist's stay */
static void assist_poke( void )
{
	ASSIST_ST *s = &assist_st[0] ;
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
	if( host_assist_test( 0 ) && poke > 0 && s->phase != AS_OFF ){	/* the other side acts against the assist: 1 strikes it, 2 tags (HP+MK) once it has made its move, 3 is down to a hair's breadth of vitality as it holds, 4 jumps, 5 as 1 with the point fighters knocked out */
		if( ( poke == 1 || poke == 5 ) && s->age >= 10 && s->age < 90 && s->age % 8 < 2 ) o->sw_buff->new |= KEY_MP ;
		if( poke == 2 && s->moved && s->age % 12 < 6 ) o->sw_buff->new |= KEY_HP | KEY_MK ;
		if( poke == 4 && Sys->stage_timer % 50 < 3 ) o->sw_buff->new |= KEY_UP ;	/* up now and then, at other moments of each assist's stay: the air throws want it in the air */
		if( poke == 3 && assist_work[0].catch_flag > 0 && o->damage_new > 3 ) o->damage_new = o->damage_old = 3 ;
		return ;
	}
	if( host_assist_test( 0 ) != 1 || s->phase == AS_OFF ) return ;
	if( s->motion != MO_AIRT && s->motion != MO_BARC && !( s->entry == EN_JP && s->motion == MO_HCF ) ) return ;
	if( s->age % 70 < 4 ){
		o->sw_buff->new |= KEY_UP ;
	}
}

static void assist_sweep( void )
{
	static Sint16 n, begun, last = 48 * 3 ;
	int mode = host_assist_test( 0 ) ;
	PLAYER_WORK *p = &player_work[0] ;

	if( !mode || Sys->stage_timer < 300 || p->team_no >= p->team_cnt - 1 ) return ;
	if( mode == 1 || host_assist_test( 4 ) > 0 ) player_work[1].pl_enemy_flag = 0 ;
	if( host_assist_test( 4 ) == 5 && p->team_no == 0 ) return ;	/* the first member goes down first */
	if( assist_st[0].phase != AS_OFF ){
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

			o->xyz.x.w.h = assist_tbl[chr < 0 ? 0 : chr][type < 0 ? 0 : type].entry == EN_JA ? scroll_work.center_x.w.h + sgn * ( 190 - AS_EDGE ) : p->xyz.x.w.h + sgn * 68 ;	/* the aimed jump from where it comes in */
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

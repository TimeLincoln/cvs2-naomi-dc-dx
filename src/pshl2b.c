/* Haohmaru's shot: the Senpuu Retsuzan's tornado, on along the floor for three seconds or
   till it leaves the screen, its hit by what it met. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "ef_char.h"

static void pshl2b_move( PLAYER_WORK *ew ) ;
static void pshl2b_00_move( PLAYER_WORK *ew ) ;
static void pshl2b_00_int( PLAYER_WORK *ew ) ;
static void pshl2b_00_mov( PLAYER_WORK *ew ) ;
static void pshl2b_00_die( PLAYER_WORK *ew ) ;
static void pshl2b_00_die0( PLAYER_WORK *ew ) ;
static void pshl2b_00_die1( PLAYER_WORK *ew ) ;
static void pshl2b_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Haohmaru's set, by its type; the last set	*/
/*			is his shot_w										*/
/****************************************************************/
PLAYER_WORK *pshl2b_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl2b_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->be_flag = 1 ;
		ew->obj_prio = w->obj_prio ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl2b_move( PLAYER_WORK *ew )
{
	static void ( *pshl2b_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2b_00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl2b_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The tornado, by step								*/
/*==============================================================*/
static void pshl2b_00_move( register PLAYER_WORK *ew )
{
	static void ( *pshl2b_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2b_00_int,
		pshl2b_00_mov,
		pshl2b_00_die,
		pshl2b_ers
	} ;

	pshl2b_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			72 before him, its speed by his strength			*/
/*--------------------------------------------------------------*/
static void pshl2b_00_int( PLAYER_WORK *ew )
{
	static const Sint32 pshl2b_00_spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->chr_dir = w->chr_dir ;
	ew->rate_x = pshl2b_00_spd_tbl[ew->atck_level] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( w->scale.x * 72.0f ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( w->scale.x * 72.0f ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->dir = 0 ;
}

/*--------------------------------------------------------------*/
/*			On till its time is up or it leaves the screen		*/
/*			(dir then set); after a hit (routine_1) set out		*/
/*			again two frames later								*/
/*--------------------------------------------------------------*/
static void pshl2b_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->type ) ;
		}
		return ;
	}
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		ew->dir = 1 ;
	}
	else if( ew->timer0 -- < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl2b_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl2b_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl2b_00_die0,
		pshl2b_00_die1
	} ;

	pshl2b_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out; on a fighter (hit_flag 1) stood up	*/
/*			at that fighter's place with its sound, unless it	*/
/*			left the screen										*/
/*--------------------------------------------------------------*/
static void pshl2b_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	if( ew->hit_flag == 1 ){
		ew->scale.y = 1.2f ;
		if( ew->reflect_flag ) ew->xyz.x.w.h = w->xyz.x.w.h ;
		else ew->xyz.x.w.h = em->xyz.x.w.h ;
		shell_char_set( ew, tbl, 3 ) ;
		if( ew->dir == 0 ) CpSnd_wk_vo_Req( ew, 42 ) ;
	}
	else shell_char_set( ew, tbl, 4 ) ;
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl2b_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl2b_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

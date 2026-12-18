/* Kim's Haki Kyaku: the crack in the floor under his heel, which hits for a few frames while
   his kick goes on and then is seen to its end. */
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"
#include "pl15_def.h"

static void pshl15_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void move_free( PLAYER_WORK *ew ) ;
static void move_damg( PLAYER_WORK *ew ) ;
static void pshl15_die( PLAYER_WORK *ew ) ;
static void pshl15_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			The Haki Kyaku's crack set							*/
/****************************************************************/
PLAYER_WORK *pshl15_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl15_move ;
		ew->type = 0 ;
		ew->type0 = 0 ;
		ew->atck_level = w->atck_level ;
		ew->square_flag = 0 ;
		ew->master_add = w ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->pl_no = w->pl_id ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame; gone once his work is another fighter's	*/
/*==============================================================*/
static void pshl15_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The crack, by step									*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pshl15_die,
		pshl15_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At his place, unseen, for 4 frames					*/
/*--------------------------------------------------------------*/
static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	ew->damage_new = 255 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 0 ;
	ew->range_l = ew->range_r = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 4 ;
	type00_mov( ew ) ;
}

/*--------------------------------------------------------------*/
/*			By step: while it hits, and once it has hit			*/
/*--------------------------------------------------------------*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		move_free,
		move_damg,
		move_damg,
		move_damg
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With him, till its time is up or his kick (special	*/
/*			move 7) is past										*/
/*--------------------------------------------------------------*/
static void move_free( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( -- ew->timer0 <= 0 || w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
	ew->xyz = w->xyz ;
}

/*--------------------------------------------------------------*/
/*			Once it has hit, ready to hit again					*/
/*--------------------------------------------------------------*/
static void move_damg( PLAYER_WORK *ew )
{
	ew->be_flag = 1 ;
	ew->damage_new = 255 ;
	ew->routine_1 = 0 ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer seen								*/
/*--------------------------------------------------------------*/
static void pshl15_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*--------------------------------------------------------------*/
static void pshl15_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

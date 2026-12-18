/* Todoh's waves: the Kuuga (0), upward (1), in the air (2) and the super combo's (3), each set
   as pieces by number, laid out from him. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl28_move( PLAYER_WORK *ew ) ;
static void pshl28_00_move( PLAYER_WORK *ew ) ;
static void pshl28_00_int( PLAYER_WORK *ew ) ;
static void pshl28_01_move( PLAYER_WORK *ew ) ;
static void pshl28_01_int( PLAYER_WORK *ew ) ;
static void pshl28_02_move( PLAYER_WORK *ew ) ;
static void pshl28_02_int( PLAYER_WORK *ew ) ;
static void pshl28_00_mov( PLAYER_WORK *ew ) ;
static void pshl28_00_die( PLAYER_WORK *ew ) ;
static void pshl28_00_die0( PLAYER_WORK *ew ) ;
static void pshl28_00_die1( PLAYER_WORK *ew ) ;
static void pshl28_03_move( PLAYER_WORK *ew ) ;
static void pshl28_03_int( PLAYER_WORK *ew ) ;
static void pshl28_03_mov( PLAYER_WORK *ew ) ;
static void pshl28_03_die( PLAYER_WORK *ew ) ;
static void pshl28_03_die0( PLAYER_WORK *ew ) ;
static void pshl28_03_die1( PLAYER_WORK *ew ) ;
static void pshl28_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A piece of one of Todoh's waves set, by its type	*/
/*			and number; the last set is his shot_w				*/
/****************************************************************/
PLAYER_WORK *pshl28_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl28_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->be_flag = 1 ;
		ew->obj_prio = w->obj_prio ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A piece, by its type								*/
/*==============================================================*/
static void pshl28_move( PLAYER_WORK *ew )
{
	static void ( *pshl28_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_00_move,
		pshl28_01_move,
		pshl28_02_move,
		pshl28_03_move
	} ;

	pshl28_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The Kuuga, by step; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl28_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl28_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_00_int,
		pshl28_00_mov,
		pshl28_00_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	pshl28_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pieces one behind another before him, by his	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl28_00_int( PLAYER_WORK *ew )
{
	static Sint16 pshl28_00_pos[3] = { 8, -16, -40 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level * 3 + ew->type0 ) ;
	ew->xyz = w->xyz ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h -= ( Sint16 )( w->scale.x * ew->type0 * 16.0f - pshl28_00_pos[ew->atck_level] * w->scale.x ) ;
	else ew->xyz.x.w.h += ( Sint16 )( w->scale.x * ew->type0 * 16.0f - pshl28_00_pos[ew->atck_level] * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h - ( Sint16 )( w->scale.y * ew->type0 * 8.0f ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	switch( ew->type0 ){
	case 0 :
		ew->prio_level = -3 ;
		break ;
	case 1 :
		ew->prio_level = -2 ;
		break ;
	case 2 :
		ew->prio_level = -1 ;
		break ;
	}
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The wave upward, by step							*/
/*==============================================================*/
static void pshl28_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl28_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_01_int,
		pshl28_00_mov,
		pshl28_00_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	pshl28_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pieces one over another before him				*/
/*--------------------------------------------------------------*/
static void pshl28_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 9 ) ;
	switch( ew->type0 ){
	case 0 :
		x = 13 ;
		y = 110 ;
		break ;
	case 1 :
		x = 29 ;
		y = 106 ;
		break ;
	case 2 :
		x = 45 ;
		y = 102 ;
		break ;
	}
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( x * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( x * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( y * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->scale.x = ew->scale.y = 0.75f ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->cg_ctr += ew->atck_level + ew->type0 ;
}

/*==============================================================*/
/*			The wave in the air, by step						*/
/*==============================================================*/
static void pshl28_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl28_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_02_int,
		pshl28_00_mov,
		pshl28_00_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	pshl28_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its pieces before him and over him, by his strength	*/
/*--------------------------------------------------------------*/
static void pshl28_02_int( PLAYER_WORK *ew )
{
	static Sint16 x_tbl[3] = { 32, 56, 80 } ;
	static Sint16 y_tbl[3] = { 40, 48, 56 } ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x, y ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	x = x_tbl[ew->atck_level] ;
	y = y_tbl[ew->atck_level] ;
	switch( ew->type0 ){
	case 0 :
		break ;
	case 1 :
		x += 16 ;
		y -= 8 ;
		break ;
	case 2 :
		x += 32 ;
		y -= 16 ;
		break ;
	}
	ew->xyz = w->xyz ;
	if( !w->chr_dir ) ew->xyz.x.w.h -= ( Sint16 )( x * w->scale.x ) ;
	else ew->xyz.x.w.h += ( Sint16 )( x * w->scale.x ) ;
	ew->xyz.y.w.h += ( Sint16 )( y * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->prio_level = -1 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->cg_ctr += ew->type0 ;
}

/*--------------------------------------------------------------*/
/*			Its animation, gone at its end or off the screen;	*/
/*			after a hit (routine_1) set out again two frames	*/
/*			later												*/
/*--------------------------------------------------------------*/
static void pshl28_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->type ) ;
			return ;
		}
		else return ;
	}
	else if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl28_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl28_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_00_die0,
		pshl28_00_die1
	} ;

	pshl28_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl28_00_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl28_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The super combo's wave, by step						*/
/*==============================================================*/
static void pshl28_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl28_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_03_int,
		pshl28_03_mov,
		pshl28_03_die,
		pshl28_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_hitck( ew ) ;
		return ;
	}
	pshl28_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its six pieces on the floor before him, 32 apart,	*/
/*			each set out his strength plus one times			*/
/*--------------------------------------------------------------*/
static void pshl28_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;
	Sint16 x ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->shell_no_death = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ( ew->type0 & 1 ) + 1 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 15 ) ;
	switch( ew->type0 ){
	case 0 :
		x = 96 ;
		break ;
	case 1 :
		x = 128 ;
		break ;
	case 2 :
		x = 160 ;
		break ;
	case 3 :
		x = 192 ;
		break ;
	case 4 :
		x = 224 ;
		break ;
	case 5 :
		x = 256 ;
		break ;
	}
	if( !w->chr_dir ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( x * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( x * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale.x = ew->scale.y = ew->scale.z = 1.0f ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->timer0 = ew->atck_level + 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 64 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->cg_ctr += ew->type0 * 6 + 1 ;
}

/*--------------------------------------------------------------*/
/*			On his floor; at its animation's end set again 192	*/
/*			further on, till timer0 runs out					*/
/*--------------------------------------------------------------*/
static void pshl28_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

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
	}
	else if( ew->cg_end_flag < 0 ){
		if( -- ew->timer0 == 0 ){
			ew->routine_0 ++ ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
		}
		else {
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
			shell_char_set( ew, tbl, ew->atck_level + 15 ) ;
			ew->be_flag = 1 ;
			ew->no_hit_flag = 0 ;
			if( ew->chr_dir ) ew->xyz.x.w.h += 192 ;
			else ew->xyz.x.w.h -= 192 ;
		}
	}
	shell_char_move( ew ) ;
	ew->xyz.y.w.h = w->land_pos ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl28_03_die( PLAYER_WORK *ew )
{
	static void ( *pshl28_03_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl28_03_die0,
		pshl28_03_die1
	} ;

	pshl28_03_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			No longer out										*/
/*--------------------------------------------------------------*/
static void pshl28_03_die0( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	ew->routine_1 ++ ;
	if( ew->reflect_flag ){
		em->pl_shl_cnt -- ;
		if( em->pl_shl_adrs == ew ) em->pl_shl_adrs = 0 ;
	}
	else {
		w->pl_shl_cnt -- ;
		w->pl_shl_adrs = 0 ;
	}
}

/*--------------------------------------------------------------*/
/*			Its animation, till it ends							*/
/*--------------------------------------------------------------*/
static void pshl28_03_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl28_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

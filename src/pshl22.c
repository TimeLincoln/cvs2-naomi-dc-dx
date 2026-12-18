/* Joe Higashi's tornados: the Hurricane Upper's (0, 7) and his second super combo's (8, 9), the
   Screw Upper's, first held at him (1 to 3) and then thrown (4 to 6, with a vitality), and a great
   one held at him (11, 12); each with effects of its own (pls22_set2). */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "ef_char.h"

static void pshl22_00_move( PLAYER_WORK *ew ) ;
static void pshl22_00_int( PLAYER_WORK *ew ) ;
static void pshl22_00_mov( PLAYER_WORK *ew ) ;
static void pshl22_01_move( PLAYER_WORK *ew ) ;
static void pshl22_01_int( PLAYER_WORK *ew ) ;
static void pshl22_01_mov( PLAYER_WORK *ew ) ;
static void pshl22_02_move( PLAYER_WORK *ew ) ;
static void pshl22_02_int( PLAYER_WORK *ew ) ;
static void pshl22_02_mov( PLAYER_WORK *ew ) ;
static void pshl22_03_move( PLAYER_WORK *ew ) ;
static void pshl22_03_int( PLAYER_WORK *ew ) ;
static void pshl22_03_mov( PLAYER_WORK *ew ) ;
static void pshl22_00_die( PLAYER_WORK *ew ) ;
static void pshl22_00_die0( PLAYER_WORK *ew ) ;
static void pshl22_00_die1( PLAYER_WORK *ew ) ;
static void pshl22_00_ers( PLAYER_WORK *ew ) ;
static void pshl22_char_set( PLAYER_WORK *ew, Uint32 no ) ;
static void pshl22_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w ) ;

/****************************************************************/
/*			A tornado of Joe's set, by the move					*/
/****************************************************************/
PLAYER_WORK *pshl22_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl22_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_00_move,
		pshl22_01_move,
		pshl22_01_move,
		pshl22_01_move,
		pshl22_02_move,
		pshl22_02_move,
		pshl22_02_move,
		pshl22_00_move,
		pshl22_00_move,
		pshl22_00_move,
		pshl22_00_move,
		pshl22_03_move,
		pshl22_03_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->be_flag = 1 ;
		ew->jmp_addr = pshl22_set_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->dm_rate = w->dm_rate ;
		ew->oricom_flag = w->oricom_flag ;
		ew->obj_prio = 2 ;
		ew->prio_level = w->prio_level - 1 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			The Hurricane Upper's tornado, by step; gone once	*/
/*			his work is another fighter's						*/
/*==============================================================*/
static void pshl22_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_00_int,
		pshl22_00_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl22_00_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him, its picture, speed and time by the move	*/
/*			and strength										*/
/*--------------------------------------------------------------*/
static void pshl22_00_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl[3] = { 0x30000, 0x40000, 0x50000 } ;
	static Sint16 time_tbl[3] = { 32, 32, 240 } ;
	PLAYER_WORK *w = ew->master_add ;
	Uint32 no ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	switch( ew->type ){
	case 0 :
	case 7 :
		if( w->atck_level != 2 ) no = ew->atck_level ;
		else no = 9 ;
		break ;
	case 8 :
	case 9 :
		no = ew->atck_level + 11 ;
		break ;
	default :
		no = 0 ;
		break ;
	}
	pshl22_char_set( ew, no ) ;
	ew->rate_x = spd_tbl[ew->atck_level] ;
	ew->timer0 = time_tbl[ew->atck_level] ;
	ew->chr_dir = w->chr_dir ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 64.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 64.0f * w->scale.x ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	pshl22_init_comn( ew, w ) ;
	pls22_set2( ew, 0 ) ;
	pls22_set2( ew, 2 ) ;
}

/*--------------------------------------------------------------*/
/*			Across till it leaves the screen or its time ends	*/
/*--------------------------------------------------------------*/
static void pshl22_00_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The Screw Upper's first tornado, by step			*/
/*==============================================================*/
static void pshl22_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_01_int,
		pshl22_01_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl22_01_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before him for 20 frames, its box and picture by	*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void pshl22_01_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, ew->atck_level + 1 ) ;
	pshl22_char_set( ew, ew->atck_level + 3 ) ;
	ew->rate_x = 0 ;
	ew->chr_dir = w->chr_dir ;
	if( ew->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 80.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 80.0f * w->scale.x ) ;
	ew->timer0 = 20 ;
	pshl22_init_comn( ew, w ) ;
	pls22_set2( ew, 0 ) ;
	pls22_set2( ew, 2 ) ;
}

/*--------------------------------------------------------------*/
/*			Held till its time ends								*/
/*--------------------------------------------------------------*/
static void pshl22_01_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( !screen_lr_ck( ew ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*==============================================================*/
/*			The Screw Upper's second tornado, by step			*/
/*==============================================================*/
static void pshl22_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_02_int,
		pshl22_02_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl22_02_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Further before him, its vitality, box, picture and	*/
/*			speed by strength									*/
/*--------------------------------------------------------------*/
static void pshl22_02_int( PLAYER_WORK *ew )
{
	static const Sint32 pshl22_01_spd_tbl[3] = { 0, 0x14000, 0x30000 } ;
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = w->atck_level + 2 ;
	pshl_tbl_set( ew, ew->atck_level + 4 ) ;
	pshl22_char_set( ew, ew->atck_level + 6 ) ;
	ew->rate_x = pshl22_01_spd_tbl[ew->atck_level] ;
	ew->chr_dir = w->chr_dir ;
	if( w->chr_dir == 0 ) ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 96.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 96.0f * w->scale.x ) ;
	ew->timer0 = 60 ;
	pshl22_init_comn( ew, w ) ;
	pls22_set2( ew, 1 ) ;
}

/*--------------------------------------------------------------*/
/*			Across, a pause between its hits					*/
/*--------------------------------------------------------------*/
static void pshl22_02_mov( PLAYER_WORK *ew )
{
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 3 ;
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
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
}

/*==============================================================*/
/*			The great tornado, by step							*/
/*==============================================================*/
static void pshl22_03_move( PLAYER_WORK *ew )
{
	static void ( *pshl22_03_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_03_int,
		pshl22_03_mov,
		pshl22_00_die,
		pshl22_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl22_03_jmp_tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At him, drawn as he is								*/
/*--------------------------------------------------------------*/
static void pshl22_03_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 11 ;
	pshl_tbl_set( ew, 7 ) ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += ( w->chr_dir == 0 ) ? -1 : 1 ;
	ew->rate_x = 0 ;
	ew->timer0 = 60 ;
	pshl22_init_comn( ew, w ) ;
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level ;
	pshl22_char_set( ew, 14 ) ;
	pls22_set2( ew, 5 ) ;
	pls22_set2( ew, 6 ) ;
}

/*--------------------------------------------------------------*/
/*			Held till its time ends or he is hit; a pause		*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void pshl22_03_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		return ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 4 ;
			shell_char_move( ew ) ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, 7 ) ;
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
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit, by step									*/
/*--------------------------------------------------------------*/
static void pshl22_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl22_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl22_00_die0,
		pshl22_00_die1
	} ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	pshl22_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its tornado no longer out, and its burst			*/
/*--------------------------------------------------------------*/
static void pshl22_00_die0( PLAYER_WORK *ew )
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
	pshl22_char_set( ew, 10 ) ;
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl22_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl22_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

/*--------------------------------------------------------------*/
/*			A picture of his effects'							*/
/*--------------------------------------------------------------*/
static void pshl22_char_set( PLAYER_WORK *ew, Uint32 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, no ) ;
}

/*--------------------------------------------------------------*/
/*			The rest of a tornado's start: at his height, its	*/
/*			speed by his facing, drawn as he is					*/
/*--------------------------------------------------------------*/
static void pshl22_init_comn( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	ew->xyz.y.w.h = w->xyz.y.w.h ;
	ew->rate_y = 0 ;
	if( ew->chr_dir == 0 ) ew->rate_x = -ew->rate_x ;
	ew->in_screen = 1 ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* Akuma's shots: the Gou Hadouken (0), the Zankuu Hadouken from the air (1), the Shakunetsu
   (2 to 4), the Messatsu Gou Hadou (5 to 7) and the Tenma Gou Zankuu (8 to 10), the last three
   by strength; those from the air end on the floor. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "ef_char.h"

static void pshl0d_00_move( PLAYER_WORK *ew ) ;
static void pshl0d_01_move( PLAYER_WORK *ew ) ;
static void pshl0d_02_move( PLAYER_WORK *ew ) ;
static void pshl0d_05_move( PLAYER_WORK *ew ) ;
static void pshl0d_08_move( PLAYER_WORK *ew ) ;
static void pshl0d_00_int( PLAYER_WORK *ew ) ;
static void pshl0d_01_int( PLAYER_WORK *ew ) ;
static void pshl0d_02_int( PLAYER_WORK *ew ) ;
static void pshl0d_05_int( PLAYER_WORK *ew ) ;
static void pshl0d_08_int( PLAYER_WORK *ew ) ;
static void pshl0d_00_mov( PLAYER_WORK *ew ) ;
static void pshl0d_00_die( PLAYER_WORK *ew ) ;
static void pshl0d_00_die0( PLAYER_WORK *ew ) ;
static void pshl0d_00_die1( PLAYER_WORK *ew ) ;
static void pshl0d_00_ers( PLAYER_WORK *ew ) ;

/* the shots' speeds by strength */
static const Sint32 pshl0d_00_spd_tbl[4] = { 0x30000, 0x40000, 0x50000, 0x50000 } ;

/****************************************************************/
/*			A shot of Akuma's set, by type						*/
/****************************************************************/
PLAYER_WORK *pshl0d_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *pshl0d_set_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_00_move,
		pshl0d_01_move,
		pshl0d_02_move,
		pshl0d_02_move,
		pshl0d_02_move,
		pshl0d_05_move,
		pshl0d_05_move,
		pshl0d_05_move,
		pshl0d_08_move,
		pshl0d_08_move,
		pshl0d_08_move
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl0d_set_tbl[type] ;
		ew->type = type ;
		ew->atck_level = w->atck_level ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->dm_rate = w->dm_rate ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			Each frame, by type; gone once his work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl0d_00_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_00_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_00_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0d_00_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl0d_01_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_01_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_01_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0d_01_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl0d_02_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_02_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0d_02_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl0d_05_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_05_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_05_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0d_05_jmp_tbl[ew->routine_0]( ew ) ;
}

static void pshl0d_08_move( PLAYER_WORK *ew )
{
	static void ( *pshl0d_08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_08_int,
		pshl0d_00_mov,
		pshl0d_00_die,
		pshl0d_00_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl0d_08_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The Gou Hadouken's first step						*/
/*==============================================================*/
static void pshl0d_00_int( PLAYER_WORK *ew )
{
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
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->rate_x = pshl0d_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 87.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 87.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Zankuu's: down at an angle					*/
/*==============================================================*/
static void pshl0d_01_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl2[3 * 2] = {	/* x and y, by strength */
		0x28000, -0x30000,
		0x30000, -0x38000,
		0x38000, -0x40000
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->damage_new = 0 ;
	ew->damage_old = 0 ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 3 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 58.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 58.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 54.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Shakunetsu's: its boxes by strength			*/
/*==============================================================*/
static void pshl0d_02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 1 ;
	ew->baigaeshi_ok = 1 ;
	ew->repel_ok = 1 ;
	ew->shot_one_hit = 1 ;
	ew->damage_new = ew->atck_level ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 6 ) ;
	ew->rate_x = pshl0d_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 87.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 87.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Messatsu Gou Hadou's: its vitality by strength	*/
/*==============================================================*/
static void pshl0d_05_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->atck_level * 2 + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 9 ) ;
	ew->rate_x = pshl0d_00_spd_tbl[ew->atck_level] ;
	ew->rate_y = 0 ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 87.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 87.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 64.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The Tenma Gou Zankuu's: down at an angle			*/
/*==============================================================*/
static void pshl0d_08_int( PLAYER_WORK *ew )
{
	static const Sint32 spd_tbl2[3 * 2] = {	/* x and y, by strength */
		0x50000, -0x40000,
		0x50000, -0x40000,
		0x50000, -0x40000
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->atck_level * 2 + 3 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->type ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->rate_x = spd_tbl2[ew->atck_level * 2] ;
	ew->rate_y = spd_tbl2[ew->atck_level * 2 + 1] ;
	if( w->chr_dir == 0 ){
		ew->rate_x = -ew->rate_x ;
		ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 62.0f * w->scale.x ) ;
	}
	else ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 62.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 49.0f * w->scale.y ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->timer0 = 180 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 16 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its flight, till it leaves the screen, its time is	*/
/*			up or it reaches the floor; a pause between its hits	*/
/*==============================================================*/
static void pshl0d_00_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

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
	else if( ew->timer0 -- <= 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
	}
	else if( w->land_pos > ew->xyz.y.w.h ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->routine_2 = 0 ;
		ew->routine_3 = 0 ;
		pl_setoff_sd( ew ) ;
	}
	shell_char_move( ew ) ;
	ew->xyz.x.l += ew->rate_x ;
	ew->xyz.y.l += ew->rate_y ;
}

/*==============================================================*/
/*			Its hit, by step									*/
/*==============================================================*/
static void pshl0d_00_die( PLAYER_WORK *ew )
{
	static void ( *pshl0d_00_die_tbl[] )( PLAYER_WORK *ew ) = {
		pshl0d_00_die0,
		pshl0d_00_die1
	} ;

	pshl0d_00_die_tbl[ew->routine_1]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its shot no longer out, and its burst by type		*/
/*--------------------------------------------------------------*/
static void pshl0d_00_die0( PLAYER_WORK *ew )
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
	switch( ew->type ){
	default :
	case 0 :
		shell_char_set( ew, tbl, 15 ) ;
		break ;
	case 1 :
		shell_char_set( ew, tbl, 16 ) ;
		ew->scale.x *= 0.8f ;
		ew->scale.y *= 0.8f ;
		break ;
	case 2 :
	case 3 :
	case 4 :
		shell_char_set( ew, tbl, 17 ) ;
		break ;
	case 5 :
	case 6 :
	case 7 :
		shell_char_set( ew, tbl, 18 ) ;
		break ;
	case 8 :
	case 9 :
	case 10 :
		shell_char_set( ew, tbl, 19 ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
/*			The burst, till its animation ends					*/
/*--------------------------------------------------------------*/
static void pshl0d_00_die1( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void pshl0d_00_ers( PLAYER_WORK *ew )
{
	Push_hitck( ew ) ;
}

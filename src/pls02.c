/* Chun-Li's effects: the thing she throws up in one of her entrances, which lands, waits for her
   and flies off across the screen when she kicks it. */
#include "pl_char.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "effect.h"
#include "se_req.h"
#include "pl02_def.h"

static void pls02_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void ty00_m01( PLAYER_WORK *ew ) ;
static void ty00_m02( PLAYER_WORK *ew ) ;
static void ty00_m03( PLAYER_WORK *ew ) ;
static void pls02_die( PLAYER_WORK *ew ) ;
static void pls02_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of hers, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls02_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls02_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as she is, just behind her, and	*/
/*			its type run unless her opponent's pl_special_req is	*/
/*			set; gone once her work is another fighter's		*/
/*==============================================================*/
static void pls02_move( PLAYER_WORK *ew )
{
	static void ( *pls02_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) pls02_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the thing of her entrance, by its step		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls02_die,
		pls02_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0, set out from her hand,	*/
/*			thrown up and away									*/
/*==============================================================*/
static void type00_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	if( ew->chr_dir ) ew->xyz.x.w.h -= ( int )( ew->scale.x * 128.0f ) ;
	else ew->xyz.x.w.h += ( int )( ew->scale.x * 128.0f ) ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 64.0f ) ;
	ew->rate_x = -0x70000 ;
	ew->rate_gx = 0x1000 ;
	ew->rate_y = 0x30000 ;
	ew->rate_gy = -0x5000 ;
	if( ew->chr_dir ){
		ew->rate_x = -ew->rate_x ;
		ew->rate_gx = -ew->rate_gx ;
	}
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

/*==============================================================*/
/*			Its moves, by its second step						*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *type00_mov_tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00,
		ty00_m01,
		ty00_m02,
		ty00_m03
	} ;

	type00_mov_tbl[ew->routine_1]( ew ) ;
}

/* falling to the floor; picture 1 and her landing's sound there */
static void ty00_m00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( ew->xyz.y.w.h < w->land_pos ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 1 ) ;
		pl_land_sd( w ) ;
	}
}

/* on the floor until her timer1 is set; picture 3 then */
static void ty00_m01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( w->timer1 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 3 ) ;
	}
}

/* kicked once her unk_3c5 is 1: picture 2, a hit's spark and sound, sent away fast */
static void ty00_m02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	if( PL02_LW( w )->prop_kick_flag == 1 ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 2 ) ;
		ef_phit_spe_set( ew, 0, 48 ) ;
		pl_punch1_sd( w ) ;
		ew->rate_x = 0x40000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0 ;
		ew->rate_gy = 0 ;
		if( ew->chr_dir ){
			ew->rate_x = -ew->rate_x ;
			ew->rate_gx = -ew->rate_gx ;
		}
	}
}

/* flying off; hidden once it is off the screen */
static void ty00_m03( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	pl_rate_add( ew ) ;
	if( screen_lr_ck( ew ) == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls02_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls02_ers( ew ) ;
}

static void pls02_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

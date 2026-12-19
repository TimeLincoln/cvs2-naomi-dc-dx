/* Ryuji Yamazaki's effects: the flashes of his kicks and his grab, the paler ones and the one
   thrown in his entrance against character 18. */
#include "pl_char.h"
#include "effect.h"
#include "se_req.h"

static void efct_set( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move( PLAYER_WORK *ew ) ;
static void pls17_int( PLAYER_WORK *ew ) ;
static void pls17_mov( PLAYER_WORK *ew ) ;
static PLAYER_WORK *efct_set2( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move2( PLAYER_WORK *ew ) ;
static void pls17_int2( PLAYER_WORK *ew ) ;
static void pls17_mov2( PLAYER_WORK *ew ) ;
static PLAYER_WORK *free_set2( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move3( PLAYER_WORK *ew ) ;
static void pls17_int3( PLAYER_WORK *ew ) ;
static PLAYER_WORK *free_set3( PLAYER_WORK *w, Uint8 no ) ;
static PLAYER_WORK *efct_set3( PLAYER_WORK *w, Uint8 no ) ;
static PLAYER_WORK *free_set4( PLAYER_WORK *w, Uint8 no ) ;
static void pls17_move4( PLAYER_WORK *ew ) ;
static void pls17_int4( PLAYER_WORK *ew ) ;
static void pls17_mov4( PLAYER_WORK *ew ) ;
static void pls17_mv40( PLAYER_WORK *ew ) ;
static void pls17_mv41( PLAYER_WORK *ew ) ;
static void pls17_mv42( PLAYER_WORK *ew ) ;
static void pls17_move5( PLAYER_WORK *ew ) ;
static void pls17_die( PLAYER_WORK *ew ) ;
static void pls17_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls17_set( PLAYER_WORK *w, Uint8 no )
{
	switch( no ){
	case 0 :
		free_set2( w, 17 ) ;
		efct_set3( w, 18 ) ;
		break ;
	case 1 :
		efct_set( w, 18 ) ;
		break ;
	case 2 :
		free_set2( w, 19 ) ;
		break ;
	case 3 :
		efct_set2( w, 28 ) ;
		break ;
	case 4 :
		free_set3( w, w->atck_level + 50 ) ;
		break ;
	case 5 :
		free_set4( w, 48 ) ;
		break ;
	}
}

/*==============================================================*/
/*			A flash in front of him: picture no					*/
/*==============================================================*/
static void efct_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls17_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = 1 ;
	}
}

/* each frame: drawn as he is, behind him or in front by type0, unless his opponent is stopped;
   gone once his work is another fighter's */
static void pls17_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int,
		pls17_mov,
		pls17_die,
		pls17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	if( !ew->type0 ) ew->prio_level = w->prio_level - 1 ;
	else ew->prio_level = w->prio_level + 1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* picture type at his place, solid */
static void pls17_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type ) ;
	ew->xyz = w->xyz ;
	ew->xyz.z.w.h -= 4 ;
	ew->col.a = 1.0f ;
	ew->draw_type = w->draw_type ;
	ew->draw_type |= OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* at his x to its animation's end, while his special move goes on */
static void pls17_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
	ew->draw_type = w->draw_type ;
}

/*==============================================================*/
/*			A flash drawn with his own flags					*/
/*==============================================================*/
static PLAYER_WORK *efct_set2( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->jmp_addr = pls17_move2 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->unk_8d = 0 ;
		ew->type0 = 1 ;
	}
	return ew ;
}

static void pls17_move2( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int2,
		pls17_mov2,
		pls17_die,
		pls17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	if( !ew->type0 ) ew->prio_level = w->prio_level - 1 ;
	else ew->prio_level = w->prio_level + 1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls17_int2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls17_int( ew ) ;
	ew->draw_type = w->draw_type ;
}

static void pls17_mov2( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->cg_end_flag < 0 || w->routine_0 != 1 || w->routine_1 != 0 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ef_char_move( ew ) ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
	}
	ew->draw_type = w->draw_type ;
}

/*==============================================================*/
/*			A paler flash behind him, half as tall again		*/
/*==============================================================*/
static PLAYER_WORK *free_set2( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 0, 0 ) ) ){
		ew->jmp_addr = pls17_move5 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = 0 ;
	}
	return ew ;
}

/*==============================================================*/
/*			A paler flash, at 0.7								*/
/*==============================================================*/
static void pls17_move3( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int3,
		pls17_mov,
		pls17_die,
		pls17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a * 0.7f ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	if( !ew->type0 ) ew->prio_level = w->prio_level - 1 ;
	else ew->prio_level = w->prio_level + 1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls17_int3( PLAYER_WORK *ew )
{
	pls17_int( ew ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->col.a = 0.7f ;
	ew->draw_type |= OBJ_TRNSL ;
}

/* a flash behind him; it clears his own type0, not the effect's */
static PLAYER_WORK *free_set3( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls17_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		w->type0 = 0 ;
	}
	return ew ;
}

/* a paler flash in front of him */
static PLAYER_WORK *efct_set3( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls17_move3 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			His entrance's: thrown before him, it sounds as his	*/
/*			opponent's when its frames say, and turns to		*/
/*			picture 49 when his opponent's frame says			*/
/*==============================================================*/
static PLAYER_WORK *free_set4( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls17_move4 ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->type = no ;
		ew->be_flag = 1 ;
		ew->square_flag = 0 ;
		ew->type0 = 0 ;
	}
	return ew ;
}

static void pls17_move4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int4,
		pls17_mov4,
		pls17_die,
		pls17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a ;
	ew->draw_type = w->draw_type ;
	ew->scale = w->scale ;
	ew->obj_prio = w->obj_prio ;
	if( !ew->type0 ) ew->prio_level = w->prio_level - 10 ;
	else ew->prio_level = w->prio_level + 10 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* 59 before him at his size, moving on at 6.25 a frame */
static void pls17_int4( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	pls17_int( ew ) ;
	ew->routine_1 = 0 ;
	ew->rate_x = w->chr_dir ? 0x64000 : -0x64000 ;
	ew->xyz.x.w.h += w->chr_dir ? ( Sint16 )( w->scale.x * 59.0f ) : ( Sint16 )-( w->scale.x * 59.0f ) ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
}

static void pls17_mov4( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_mv40,
		pls17_mv41,
		pls17_mv42
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	tbl[ew->routine_1]( ew ) ;
	ew->draw_type = w->draw_type ;
}

/* on while its frames say, to its animation's end */
static void pls17_mv40( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->cg_end_flag < 0 ) ew->routine_1 ++ ;
	ef_char_move( ew ) ;
	if( ew->cg_prm ){
		ew->cg_prm = 0 ;
		ew->pl_no = em->pl_id ;
		ew->pl_type = em->pl_type ;
		CpSnd_wk_vo_Req( ew, 44 ) ;
		ew->pl_no = w->pl_id ;
		ew->pl_type = w->pl_type ;
	}
	if( ew->cg_type ) ew->xyz.x.l += ew->rate_x ;
}

static void pls17_mv41( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	if( em->cg_type ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 49 ) ;
		ew->pl_no = em->pl_id ;
		ew->pl_type = em->pl_type ;
		CpSnd_wk_vo_Req( ew, 44 ) ;
		ew->pl_no = w->pl_id ;
		ew->pl_type = w->pl_type ;
	}
}

static void pls17_mv42( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	ef_char_move( ew ) ;
}

/* paler, and half as tall again */
static void pls17_move5( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls17_int3,
		pls17_mov,
		pls17_die,
		pls17_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->col.a = w->col.a * 0.7f ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->scale = w->scale ;
	ew->scale.y *= 1.5f ;
	ew->obj_prio = w->obj_prio ;
	if( !ew->type0 ) ew->prio_level = w->prio_level - 1 ;
	else ew->prio_level = w->prio_level + 1 ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls17_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls17_ers( ew ) ;
}

static void pls17_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

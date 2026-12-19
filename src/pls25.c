/* Kyosuke's effects: works drawn from his pictures at his size and colour, each kind by its own
   steps: picture no following him (0) or left where it was set (1), and one on the floor under the
   opponent, shown with a sound once his hop's hit_flag is set (2). */
#include "work.h"
#include "pl_char.h"
#include "effect.h"
#include "se_req.h"

static void pls25_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void type01_mov( PLAYER_WORK *ew ) ;
static void type02_move( PLAYER_WORK *ew ) ;
static void type02_int( PLAYER_WORK *ew ) ;
static void type02_mov( PLAYER_WORK *ew ) ;
static void pls25_die( PLAYER_WORK *ew ) ;
static void pls25_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, of kind type, his picture no		*/
/****************************************************************/
PLAYER_WORK *pls25_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls25_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
		ew->xyz = w->xyz ;
	}
	return ew ;
}

/* gone with his work or his pl_damage_flag; its steps wait while the opponent's pl_special_req is set */
static void pls25_move( PLAYER_WORK *ew )
{
	static void ( *pls25_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move,
		type02_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type || w->pl_damage_flag ){
		Push_work( ew ) ;
		return ;
	}
	if( em->pl_special_req == 0 ) pls25_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Kind 0: following him till its animation ends		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls25_die,
		pls25_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* kinds 0 and 1: his picture no at his place, his size and colour */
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
	ef_char_set( ew, tbl, ew->type0 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( Sint16 )( ew->scale.y * 0.0f ) ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

static void type00_mov( PLAYER_WORK *ew )
{
	ew->xyz = ew->master_add->xyz ;
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 1: where it was set, till its animation ends	*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type01_mov,
		pls25_die,
		pls25_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

static void type01_mov( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Kind 2: picture 25 on the floor under the opponent	*/
/*==============================================================*/
static void type02_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type02_int,
		type02_mov,
		pls25_die,
		pls25_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* unseen till his hop sets it off */
static void type02_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_3 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 25 ) ;
	ew->scale.x = w->scale.x ;
	ew->scale.y = w->scale.y ;
	ew->scale.z = w->scale.z ;
	ew->col = w->col ;
	ew->draw_type = w->draw_type ;
	ew->obj_prio = 2 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 0 ;
	ew->xyz = em->xyz ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* while his jump_flag is 1: shown with sound 42 once his hit_flag is set, till its animation ends */
static void type02_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
#ifdef CVS2_REV2
	PLAYER_WORK *em = w->vs_player ;
#endif

	if( ew->routine_3 == 0 ){
		if( w->jump_flag == 1 ){
			if( w->hit_flag ){
#ifdef CVS2_REV2
				/* the Dreamcast's puts it under the opponent again as it is shown */
				ew->routine_3 ++ ;
				ew->in_screen = 1 ;
				ew->xyz = em->xyz ;
				ew->xyz.y.w.h = w->land_pos ;
#else
				ew->in_screen = 1 ;
				ew->routine_3 ++ ;
#endif
				CpSnd_wk_vo_Req( ew, 42 ) ;
			}
		}
		else {
			ew->routine_0 ++ ;
			ew->routine_3 = 0 ;
			ew->in_screen = 0 ;
		}
	}
	else {
		ef_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ){
			ew->routine_0 ++ ;
			ew->routine_3 = 0 ;
			ew->in_screen = 0 ;
		}
	}
}

static void pls25_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls25_ers( ew ) ;
}

static void pls25_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

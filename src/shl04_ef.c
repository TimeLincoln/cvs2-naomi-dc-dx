/* Zangief's effects: the whirl on the floor under his Double Lariat, following him across until
   his spin ends. */
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls04_move( PLAYER_WORK *ew ) ;
static void pls04_int( PLAYER_WORK *ew ) ;
static void pls04_mov( PLAYER_WORK *ew ) ;
static void pls04_die( PLAYER_WORK *ew ) ;
static void pls04_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls04_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		free_set( w, 7 ) ;
		break ;
	}
}

/*==============================================================*/
/*			The whirl's work									*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls04_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->obj_prio = 2 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, with	*/
/*			OBJ_TRNSL_MODE, and its step run unless his		*/
/*			opponent's pl_special_req is set; gone once his work	*/
/*			is another fighter's								*/
/*==============================================================*/
static void pls04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls04_int,
		pls04_mov,
		pls04_die,
		pls04_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type | OBJ_TRNSL_MODE ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 7, below him on the floor	*/
/*==============================================================*/
static void pls04_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 7 ) ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h = w->land_pos ;
	ew->xyz.y.w.l = 0 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Following him across; hidden once his pl_damage_flag	*/
/*			is set, or in his move 1, 7 with type 2 until its	*/
/*			cg_type is 2; picture 8 once his Double Lariat's	*/
/*			spin is over										*/
/*==============================================================*/
static void pls04_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	ew->xyz.x.w.h = w->xyz.x.w.h ;
	if( w->routine_0 == 1 && w->routine_1 == 7 && w->type == 2 ){
		if( w->cg_type != 2 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	else if( w->pl_damage_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else if( !( w->routine_0 == 1 && w->routine_1 == 0 && w->routine_2 == 7 && ( w->pl_sp_kind == 3 || w->pl_sp_kind == 4 ) && ( w->routine_3 == 2 || w->routine_3 == 3 ) ) ){
		ew->routine_0 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 8 ) ;
	}
}

/*==============================================================*/
/*			The end: once its picture has run out				*/
/*==============================================================*/
static void pls04_die( PLAYER_WORK *ew )
{
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		pls04_ers( ew ) ;
	}
	else ef_char_move( ew ) ;
}

static void pls04_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

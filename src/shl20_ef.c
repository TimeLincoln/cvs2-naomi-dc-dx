/* Mai Shiranui's effects: two flames on her through the Hishou Ryuu En Jin (her special move 7),
   behind her and in front, the one behind ending in picture 22. Nothing in either program sets
   them; they sit between Terry's effects and Geese's, and hers is the only move 7 there that is
   a special move. */
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"

static void ef20_set( PLAYER_WORK *w, Uint8 no ) ;
static void ef20_main( PLAYER_WORK *ew ) ;
static void ef20_init( PLAYER_WORK *ew ) ;
static void ef20_move( PLAYER_WORK *ew ) ;
static void ef20_on( PLAYER_WORK *ew ) ;
static void ef20_end( PLAYER_WORK *ew ) ;
static void ef20_die( PLAYER_WORK *ew ) ;
static void ef20_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A flame: 0 behind her, 1 in front					*/
/****************************************************************/
void shl20_ef_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		ef20_set( w, 0 ) ;
		break ;
	case 1 :
		ef20_set( w, 1 ) ;
		break ;
	}
}

/*==============================================================*/
/*			Its work, of kind no								*/
/*==============================================================*/
static void ef20_set( PLAYER_WORK *w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = ef20_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = no ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: drawn as she is at twice her size, by	*/
/*			its step unless her opponent is stopped; gone once	*/
/*			her work is another fighter's						*/
/*==============================================================*/
static void ef20_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef20_init,
		ef20_move,
		ef20_die,
		ef20_free
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	if( ew->type ) ew->prio_level = w->prio_level + 1 ;
	else ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->scale.x *= 2.0f ;
	ew->scale.y *= 2.0f ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/* picture 20 or 21 by its kind, at her place as she faces */
static void ef20_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, ew->type + 20 ) ;
	ew->rate_x = 70 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 32 ;
	ew->range_l = ew->range_r = 32 ;
}

static void ef20_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ef20_on,
		ef20_end
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* at her place while her comn_free[1] is set and the move goes on; then the one behind shows
   picture 22, the one in front is hidden */
static void ef20_on( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 *p = w->comn_free ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz = w->xyz ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_1 ++ ;
	else if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || p[1] == 0 ){
		ew->routine_1 ++ ;
		if( !ew->type ){
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 22 ) ;
		}
		else ew->in_screen = 0 ;
	}
	else if( ew->type == 1 && ew->cg_end_flag < 0 ){
		ew->routine_1 ++ ;
		ew->in_screen = 0 ;
	}
	else if( w->routine_2 != 7 || w->pl_sp_kind != 7 ){
		ew->routine_1 ++ ;
		if( !ew->type ){
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
			ef_char_set( ew, tbl, 22 ) ;
		}
	}
	ef_char_move( ew ) ;
}

/* at her place to its animation's end, or until her move is over */
static void ef20_end( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( screen_lr_ck( ew ) == 0 ) ew->routine_0 ++ ;
	else if( ( w->routine_0 != 1 && w->routine_1 != 1 ) || ew->cg_end_flag < 0
	  || w->routine_2 != 7 || w->pl_sp_kind != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	ef_char_move( ew ) ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef20_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void ef20_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

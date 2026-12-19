/* E. Honda's effects: the picture shown with his stamp, as he comes in and in his taunt. */
#include "pl_char.h"
#include "effect.h"

static void pls06_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void ty00_m00( PLAYER_WORK *ew ) ;
static void pls06_die( PLAYER_WORK *ew ) ;
static void pls06_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls06_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls06_move ;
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
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its type run unless his opponent's pl_special_req is	*/
/*			set; gone once his work is another fighter's		*/
/*==============================================================*/
static void pls06_move( PLAYER_WORK *ew )
{
	static void ( *pls06_jmp_tbl[] )( PLAYER_WORK *ew ) = {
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
	if( em->pl_special_req == 0 ) pls06_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the picture of his stamp, by its step		*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls06_die,
		pls06_ers
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: picture 0 at his place and way,		*/
/*			4 less on z											*/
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
	ew->xyz.z.w.h -= 4 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its moves, by its second step						*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		ty00_m00
	} ;
	PLAYER_WORK *w = ew->master_add ;

	tbl[ew->routine_1]( ew ) ;
}

/* the picture run; hidden once it has run out */
static void ty00_m00( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls06_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	pls06_ers( ew ) ;
}

static void pls06_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* Ryo's effects: a loose part, a work drawn from pictures his frames name just behind him, set
   at his place and way while it is shown. */
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

/* its own work, over the fighter's fields from obj_mtx */
typedef struct SHL19_WORK {
	Sint32	*tbl ;		/* 000: his pictures' table */
} SHL19_WORK ;
#define SHL19_WK( w )	( ( SHL19_WORK * )&( w )->obj_mtx )

static void efct13_main( PLAYER_WORK *ew ) ;
static void efct13_int( PLAYER_WORK *ew ) ;
static void efct13_mov( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void efct13_die( PLAYER_WORK *ew ) ;
static void efct13_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			His part set up when he comes in, its work returned	*/
/****************************************************************/
PLAYER_WORK *efct13_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = efct13_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
		ew->id = w->pl_id ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him, and	*/
/*			its step run unless a super stops the screen		*/
/*==============================================================*/
static void efct13_main( PLAYER_WORK *ew )
{
	static void ( *efct13_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		efct13_int,
		efct13_mov,
		efct13_die,
		efct13_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) efct13_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, pictures' table, place	*/
/*			and colours taken, hidden							*/
/*==============================================================*/
static void efct13_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	SHL19_WORK *wk = SHL19_WK( ew ) ;
	PL_CHAR_HEAD *hd ;

	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	wk->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its steps, by its type; gone once his work is		*/
/*			another fighter's									*/
/*==============================================================*/
static void efct13_mov( PLAYER_WORK *ew )
{
	static void ( *efct13_mov_jp[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	efct13_mov_jp[ew->type]( ew ) ;
}

/*==============================================================*/
/*			The picture his frame names for the part, set when	*/
/*			it changes, at his place and way; hidden for none	*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	SHL19_WORK *wk = SHL19_WK( ew ) ;
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->dir = 0 ;
	case 1 :
		if( w->code_ptr->free_no ){
			ew->in_screen = 1 ;
			if( ew->dir != w->code_ptr->free_no ){
				ew->dir = w->code_ptr->free_no ;
				ef_char_set( ew, wk->tbl, w->code_ptr->free_no ) ;
			}
			ew->chr_dir = w->chr_dir ;
			ew->xyz = w->xyz ;
		}
		else {
			ew->in_screen = 0 ;
			ew->dir = 0 ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void efct13_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void efct13_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

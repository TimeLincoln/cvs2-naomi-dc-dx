/* Cammy's entrance effect: a work drawn from her pictures on the floor below her, which jumps
   away once she lands and fades out. */
#include "work.h"
#include "pl_char.h"
#include "pl_act.h"
#include "effect.h"

/* its own work, over the fighter's fields from obj_mtx */
typedef struct SHL12_APPEAR_WORK {
	Sint32	*tbl ;		/* 000: Cammy's pictures' table */
} SHL12_APPEAR_WORK ;
#define APPEAR_WK( w )	( ( SHL12_APPEAR_WORK * )&( w )->obj_mtx )

static void pl0c_eff_main( PLAYER_WORK *ew ) ;
static void pl0c_eff_init( PLAYER_WORK *ew ) ;
static void pl0c_eff_move( PLAYER_WORK *ew ) ;
static void type_0000( PLAYER_WORK *ew ) ;
static void pl0c_eff_die( PLAYER_WORK *ew ) ;
static void pl0c_eff_erase( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			Her entrance effect of type type set, its work		*/
/*			returned											*/
/****************************************************************/
PLAYER_WORK *pl0c_eff_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pl0c_eff_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 1 ;
		ew->be_flag = 1 ;
		ew->type = type ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: gone once her work is another			*/
/*			fighter's; else her size taken, just behind her,	*/
/*			and its step run unless a super stops the screen	*/
/*==============================================================*/
static void pl0c_eff_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pl0c_eff_init,
		pl0c_eff_move,
		pl0c_eff_die,
		pl0c_eff_erase
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( special_req_ck() == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: her data and pictures' table taken,	*/
/*			hidden until she lands								*/
/*==============================================================*/
static void pl0c_eff_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w ;
	PL_CHAR_HEAD *hd ;

	ew->routine_0 ++ ;
	w = ew->master_add ;
	ew->table_bin = w->table_bin ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	APPEAR_WK( ew )->tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pl0c_eff_move( ew ) ;
}

/*==============================================================*/
/*			Its steps, by its type								*/
/*==============================================================*/
static void pl0c_eff_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type_0000,
		type_0000
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Put on the floor below her; once she has landed it	*/
/*			jumps up and away from her way, then fades out		*/
/*==============================================================*/
static void type_0000( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->draw_type = 0 ;
		ef_char_set( ew, APPEAR_WK( ew )->tbl, 1 ) ;
		ew->chr_dir = w->chr_dir ;
		ew->xyz.x.w.h = w->xyz.x.w.h ;
		ew->xyz.y.w.h = w->land_pos ;
		ew->in_screen = 0 ;
		break ;
	case 1 :
		if( Sys->wait_appear_flag ) break ;
		if( w->cg_type == 0 ) break ;
		ew->routine_1 ++ ;
		ew->in_screen = 1 ;
		ew->timer0 = 19 ;
		ew->rate_x = 0x20000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x4000 ;
		if( ew->chr_dir ) ew->rate_x = -ew->rate_x ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_1 ++ ;
			ew->timer0 = 32 ;
			ew->col.a = 1.0f ;
		}
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
		break ;
	case 3 :
		ew->draw_type = OBJ_TRNSL ;
		ew->col.a -= 0.03125f ;
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		pl_jump_sub( ew ) ;
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pl0c_eff_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void pl0c_eff_erase( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

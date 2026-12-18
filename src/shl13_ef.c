/* Akuma's effects: the mark shown on the frames of his that ask for it, the pictures beside him
   that fade out after his Shun Goku Satsu and fade in after one of his throws, the picture that
   follows his frames, and the mark at the middle of the screen after his Shun Goku Satsu; on the
   Dreamcast also a solid picture beside him. */
#include "work.h"
#include "pl_char.h"
#include "effect.h"

static void free_set( PLAYER_WORK *w, Uint8 type ) ;
static void free_set2( PLAYER_WORK *w, Uint8 type ) ;
static void efct_set( PLAYER_WORK *w, Uint8 type ) ;
static void pls0d_fr1_move( PLAYER_WORK *ew ) ;
static void pls0d_fr2_move( PLAYER_WORK *ew ) ;
#ifdef CVS2_REV2
static void pls0d_fr5_move( PLAYER_WORK *ew ) ;
#endif
static void pls0d_fr3_move( PLAYER_WORK *ew ) ;
static void pls0d_fr4_move( PLAYER_WORK *ew ) ;
static void pls0d_fr4_int( PLAYER_WORK *ew ) ;
static void pls0d_fr4_mov( PLAYER_WORK *ew ) ;
static void pls0d_move( PLAYER_WORK *ew ) ;
static void pls0d_fr1_int( PLAYER_WORK *ew ) ;
static void pls0d_fr2_int( PLAYER_WORK *ew ) ;
#ifdef CVS2_REV2
static void pls0d_fr5_int( PLAYER_WORK *ew ) ;
#endif
static void pls0d_fr3_int( PLAYER_WORK *ew ) ;
static void pls0d_int( PLAYER_WORK *ew ) ;
static void pls0d_fr1_mov( PLAYER_WORK *ew ) ;
static void pls0d_fr2_mov( PLAYER_WORK *ew ) ;
#ifdef CVS2_REV2
static void pls0d_fr5_mov( PLAYER_WORK *ew ) ;
#endif
static void pls0d_mov( PLAYER_WORK *ew ) ;
static void pls0d_fr3_mov( PLAYER_WORK *ew ) ;
static void pls0d_die( PLAYER_WORK *ew ) ;
static void pls0d_ers( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type						*/
/****************************************************************/
void pls0d_set( PLAYER_WORK *w, Uint8 type )
{
	switch( type ){
	case 0 :
		efct_set( w, 2 ) ;
		break ;
	case 1 :
		free_set( w, 0 ) ;
		break ;
	case 2 :
		free_set( w, 1 ) ;
		break ;
	case 3 :
		free_set( w, 3 ) ;
		break ;
	case 4 :
		free_set2( w, 4 ) ;
		break ;
#ifdef CVS2_REV2
	case 5 :
		free_set( w, 5 ) ;
		break ;
#endif
	}
}

/*==============================================================*/
/*			The works, each run by its own main					*/
/*==============================================================*/
static void free_set( PLAYER_WORK *w, Uint8 type )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr1_move,
		pls0d_fr2_move,
		pls0d_fr2_move,
		pls0d_fr3_move,
		pls0d_fr4_move
#ifdef CVS2_REV2
		, pls0d_fr5_move
#endif
	} ;
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

static void free_set2( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 2, 0 ) ) ){
		ew->jmp_addr = pls0d_fr4_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

static void efct_set( PLAYER_WORK *w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls0d_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->be_flag = 1 ;
	}
}

/*==============================================================*/
/*			Each frame: at his size just behind him, its step	*/
/*			run unless his opponent's pl_special_req is set; gone	*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void pls0d_fr1_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr1_int,
		pls0d_fr1_mov,
		pls0d_die,
		pls0d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

static void pls0d_fr2_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr2_int,
		pls0d_fr2_mov,
		pls0d_die,
		pls0d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

#ifdef CVS2_REV2
/* in his colour */
static void pls0d_fr5_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr5_int,
		pls0d_fr5_mov,
		pls0d_die,
		pls0d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}
#endif

/* drawn as he is */
static void pls0d_fr3_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr3_int,
		pls0d_fr3_mov,
		pls0d_die,
		pls0d_ers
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
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The mark at the screen's middle: drawn as he is,	*/
/*			on its own layer, 88 over his floor and with the	*/
/*			screen's shake; its step run every frame			*/
/*==============================================================*/
static void pls0d_fr4_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_fr4_int,
		pls0d_fr4_mov,
		pls0d_die,
		pls0d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = 7 ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = scroll_work.shake_y / 2 + w->land_pos + 88 ;
	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0, unturned, for at least 10 frames; run at once */
static void pls0d_fr4_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->chr_dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->xyz.x.w.h = scroll_work.center_x.w.h ;
	ew->xyz.y.w.h = w->land_pos + 88 ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->timer0 = 10 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	pls0d_fr4_mov( ew ) ;
}

/* hidden once its frames are up and Sys->akebono_timer is clear */
static void pls0d_fr4_mov( PLAYER_WORK *ew )
{
	if( ew->timer0 == 0 ){
		if( Sys->akebono_timer == 0 ){
			ew->routine_0 ++ ;
			ew->in_screen = 0 ;
		}
	}
	else ew->timer0 -- ;
}

/*==============================================================*/
/*			The mark on his frames: at his size and look just	*/
/*			in front of him										*/
/*==============================================================*/
static void pls0d_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		pls0d_int,
		pls0d_mov,
		pls0d_die,
		pls0d_ers
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first steps										*/
/*==============================================================*/
/* picture 1, solid, 21 to the side he faces */
static void pls0d_fr1_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 1 ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->draw_type = w->draw_type | OBJ_TRNSL ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	if( w->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* picture 1, 21 to the side he faces; on the Dreamcast, from clear */
static void pls0d_fr2_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 1 ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
#ifdef CVS2_REV2
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 0.0f ;
#endif
	if( w->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

#ifdef CVS2_REV2
/* as the one that fades in, but solid from the start */
static void pls0d_fr5_int( PLAYER_WORK *ew )
{
	pls0d_fr2_int( ew ) ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
}
#endif

/* picture 17, its dir his way */
static void pls0d_fr3_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = w->chr_dir ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 17 ) ;
	ew->xyz = w->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/* the picture of its type, hidden until a frame of his asks for it */
static void pls0d_int( PLAYER_WORK *ew )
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
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			The moves											*/
/*==============================================================*/
/* beside him; fading out once his frame's cg_type is clear, hidden when gone */
static void pls0d_fr1_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_type == 0 ){
		if( ew->col.a > 0.0f ){
			if( ( ew->col.a -= 0.1f ) <= 0.0f ){
				ew->routine_0 ++ ;
				ew->in_screen = 0 ;
			}
		}
	}
	ew->xyz = w->xyz ;
	if( w->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
}

/* beside him, fading in */
static void pls0d_fr2_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->col.a < 1.0f ) ew->col.a += 0.1f ;
	ew->xyz = w->xyz ;
	if( w->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
}

#ifdef CVS2_REV2
/* beside him */
static void pls0d_fr5_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->xyz = w->xyz ;
	if( w->chr_dir ) ew->xyz.x.w.h += ( int )( ew->scale.x * 21.0f ) ;
	else ew->xyz.x.w.h -= ( int )( ew->scale.x * 21.0f ) ;
}
#endif

/* shown at his place on the frames whose pl_free is set */
static void pls0d_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->code_ptr->pl_free == 0 ) ew->in_screen = 0 ;
	else {
		ew->in_screen = 1 ;
		ew->xyz = w->xyz ;
		ew->chr_dir = w->chr_dir ;
		ef_char_move( ew ) ;
	}
}

/* at his place until his picture runs out */
static void pls0d_fr3_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->cg_end_flag < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
	else {
		ew->in_screen = 1 ;
		ew->xyz = w->xyz ;
		ew->chr_dir = w->chr_dir ;
		ef_char_move( ew ) ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls0d_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

static void pls0d_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

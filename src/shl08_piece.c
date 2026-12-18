/* Vega's pieces, which nothing in the game sets: works drawn from his pictures that drop, bounce on
   the floor or fly at the opponent, each kind by its own routine. */
#include "pl_char.h"
#include "o_sub1.h"
#include "effect.h"
#include "pl08_def.h"

/* its own work, over the fighter's fields from obj_mtx */
typedef struct SHL08_PIECE_WORK {
	Sint8	unk_00 ;	/* 000 */
	Sint32	*tbl ;		/* 004: Vega's pictures' table */
	Sint16	unk_08 ;
	Sint16	floor ;		/* 00a: the height it lands at */
} SHL08_PIECE_WORK ;
#define PIECE_WK( w )	( ( SHL08_PIECE_WORK * )&( w )->obj_mtx )

static void piece_main( PLAYER_WORK *ew ) ;
static void type00_int( PLAYER_WORK *ew ) ;
static void type00_mov( PLAYER_WORK *ew ) ;
static void piece_next( PLAYER_WORK *ew ) ;
static void piece_3( PLAYER_WORK *ew ) ;
static void piece_4( PLAYER_WORK *ew ) ;
static void piece_5( PLAYER_WORK *ew ) ;
static void piece_10( PLAYER_WORK *ew ) ;
static void type01_int( PLAYER_WORK *ew ) ;
static void piece_13( PLAYER_WORK *ew ) ;
static void pls08_die( PLAYER_WORK *ew ) ;
static void pls08_ers( PLAYER_WORK *ew ) ;
static void piece_spd( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A piece of kind kind set, its work returned			*/
/****************************************************************/
PLAYER_WORK *shl08_piece_set( PLAYER_WORK *w, Sint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = piece_main ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->be_flag = 1 ;
		ew->id = w->pl_id ;
		ew->type = kind ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: drawn as he is, just behind him; gone	*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void piece_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		type00_int,
		type00_mov,
		pls08_die,
		pls08_ers,
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level - 1 ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			The first step: his data, pictures, place, way and	*/
/*			colours taken										*/
/*==============================================================*/
static void type00_int( PLAYER_WORK *ew )
{
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = ew->master_add->table_bin ;
	ew->dir = 0 ;
	tbl = ( Sint32 * )ew->master_add->table_bin->bin_tbl ;
	PIECE_WK( ew )->tbl = ( Sint32 * )( tbl[3] + ew->master_add->table_bin->bin_tbl ) ;
	ew->xyz = ew->master_add->xyz ;
	ew->color_flag = 1 ;
	ew->obj_color = ew->master_add->obj_color ;
	ew->chr_dir = ew->master_add->chr_dir ;
	ew->in_screen = 1 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
}

/*==============================================================*/
/*			Its kind's routine run								*/
/*==============================================================*/
static void type00_mov( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		piece_next,
		piece_next,
		piece_next,
		piece_3,
		piece_4,
		piece_5,
		piece_5,
		piece_5,
		piece_5,
		piece_5,
		piece_10,
		type01_int,
		piece_next,
		piece_13,
		piece_next,
		piece_next,
	} ;

	tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			A kind with nothing to do: gone at once				*/
/*==============================================================*/
static void piece_next( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
}

/*==============================================================*/
/*			Kind 3: dropped beside him and bounced, gone after	*/
/*			its time or its bounces								*/
/*==============================================================*/
static void piece_3( PLAYER_WORK *ew )
{
	Float ofs = 40.0f ;
	Uint16 no ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->timer0 = 120 ;
		if( ew->chr_dir ) ew->xyz.x.w.h = ew->master_add->xyz.x.w.h + ( Sint16 )( ew->master_add->scale.x * ofs ) ;
		else ew->xyz.x.w.h = ew->master_add->xyz.x.w.h - ( Sint16 )( ew->master_add->scale.x * ofs ) ;
		no = Rnd() & 63 ;
		ew->xyz.y.w.h = ( no + 96 ) * ew->master_add->scale.y ;
		ew->rate_gx = 0 ;
		ew->rate_gy = -0x4000 ;
		ew->timer1 = 3 ;
		no = Rnd() & 7 ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, no + 7 ) ;
		break ;
	case 1 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ( Sint16 )( ew->master_add->scale.y * ofs ) ){
			ew->xyz.y.w.h = ew->master_add->scale.y * ofs ;
			ew->routine_1 ++ ;
			ew->rate_y = -ew->rate_y ;
			ew->rate_y /= 2 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		ew->timer0 -- ;
		if( ew->timer0 <= 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ( Sint16 )( ew->master_add->scale.y * ofs ) ){
			ew->xyz.y.w.h = ew->master_add->scale.y * ofs ;
			ew->timer1 -- ;
			if( ew->timer1 < 0 ) ew->routine_0 ++ ;
			else {
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/* each piece's height to land at over the floor, its x speed's start and its y speed */
static Sint16 piece_floor_tbl[24] = {
	0x10, 0x10, 0x18, 0x10, 0x18, 0x20, 0x10, 0x18, 0x20, 0x28, 0x10, 0x18,
	0x20, 0x28, 0x30, 0x10, 0x18, 0x20, 0x28, 0x30, 0x38, 0x38, 0x38, 0x38,
} ;
static Sint32 piece_x_tbl[24] = {
	0, 0x100000, 0x80000, -0x100000, -0x80000, 0, 0x200000, 0x180000,
	0x100000, 0x80000, -0x200000, -0x180000, -0x100000, -0x80000, 0, 0x300000,
	0x280000, 0x200000, 0x180000, 0x100000, 0x80000, 0x80000, 0x80000, 0x80000,
} ;
static Sint32 piece_y_tbl[24] = {
	0x9c000, 0x9c000, 0x9e000, 0x9c000, 0x9e000, 0xa0000, 0x9c000, 0x9e000,
	0xa0000, 0xa2000, 0x9c000, 0x9e000, 0xa0000, 0xa2000, 0xa4000, 0x9c000,
	0x9e000, 0xa0000, 0xa2000, 0xa4000, 0xa6000, 0xa6000, 0xa6000, 0xa6000,
} ;

/*==============================================================*/
/*			Kind 4: thrown up from him to fall at the			*/
/*			opponent, then left lying							*/
/*==============================================================*/
static void piece_4( PLAYER_WORK *ew )
{
	Sint32 x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		ew->xyz = ew->master_add->xyz ;
		ew->xyz.y.w.h += ( int )( ew->master_add->scale.y * 72.0f ) ;
		PIECE_WK( ew )->floor = piece_floor_tbl[ew->timer0] + ew->master_add->land_pos ;
		x = piece_x_tbl[ew->timer0] ;
		ew->rate_x = x + ew->master_add->vs_player->xyz.x.l - ew->xyz.x.l ;
		ew->rate_y = piece_y_tbl[ew->timer0] ;
		ew->rate_gx = 0 ;
		ew->rate_gy = -0x5800 ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		break ;
	case 1 :
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= PIECE_WK( ew )->floor ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = PIECE_WK( ew )->floor ;
			ew->xyz.y.w.l = 0 ;
			ef_char_set( ew, PIECE_WK( ew )->tbl, ( Rnd() & 3 ) + 62 ) ;
		}
		ef_char_move( ew ) ;
		break ;
	case 2 :
		break ;
	}
}

/*==============================================================*/
/*			Kinds 5 to 9: thrown the same way, then sliding to	*/
/*			a stop												*/
/*==============================================================*/
static void piece_5( PLAYER_WORK *ew )
{
	Sint32 x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		ew->xyz = ew->master_add->xyz ;
		ew->xyz.y.w.h += ( int )( ew->master_add->scale.y * 72.0f ) ;
		PIECE_WK( ew )->floor = piece_floor_tbl[ew->timer0] + ew->master_add->land_pos ;
		x = piece_x_tbl[ew->timer0] ;
		ew->rate_x = x + ew->master_add->vs_player->xyz.x.l - ew->xyz.x.l ;
		ew->rate_y = piece_y_tbl[ew->timer0] ;
		ew->rate_gx = 0 ;
		ew->rate_gy = -0x5800 ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		break ;
	case 1 :
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= PIECE_WK( ew )->floor ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = PIECE_WK( ew )->floor ;
			ew->rate_x = ew->rate_gx = 0 ;
			ew->rate_y /= 4 ;
			ef_char_set( ew, PIECE_WK( ew )->tbl, ew->timer1 + 66 ) ;
		}
		else ef_char_move( ew ) ;
		break ;
	case 2 :
		break ;
	}
}

/* where each side's pieces start from him, x then y, their pictures and their speeds as they fly */
static Sint32 piece_pos_tbl[2][12] = {
	{ 0x480000, 0x600000, 0x780000, 0x540000, 0x6c0000, 0x6000, 0x80000, 0x80000, 0x80000, 0x180000, 0x180000, 0x280000 },
	{ 0x80000, 0x200000, 0x380000, 0x140000, 0x2c0000, 0x200000, 0x80000, 0x80000, 0x80000, 0x180000, 0x180000, 0x280000 },
} ;
static Sint32 piece_no_tbl[8] = { 0x60, 0x68, 0x78, 0x70, 0x68, 0x80, 0x80, 0x80 } ;
static struct { Sint32 x, y ; } piece_spd_tbl[6] = {
	{ -0x30000, 0x40000 }, { -0x10000, 0x40000 }, { 0x10000, 0x40000 },
	{ -0x40000, 0x40000 }, { 0x20000, 0x40000 }, { 0x10000, 0x40000 },
} ;

/*==============================================================*/
/*			Kind 10: kept on him until he is hit, then flung	*/
/*			off to bounce on the floor							*/
/*==============================================================*/
static void piece_10( PLAYER_WORK *ew )
{
	Uint32 n ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->xyz.x.l = ew->master_add->xyz.x.l ;
		ew->xyz.y.w.h = ew->master_add->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->xyz.x.l += ( int )( piece_pos_tbl[ew->master_add->pl_id][ew->timer0] * ew->master_add->scale.x ) ;
		ew->xyz.y.l += ( int )( piece_pos_tbl[ew->master_add->pl_id][ew->timer0 + 6] * ew->master_add->scale.y ) ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, piece_no_tbl[ew->timer0] ) ;
		break ;
	case 1 :
		if( PL08_LW( ew->master_add )->claw_hit_flag ){
			ew->routine_1 ++ ;
			ew->rate_x = piece_spd_tbl[ew->timer1].x ;
			ew->rate_y = piece_spd_tbl[ew->timer1].y ;
			ew->rate_gx = 0 ;
			ew->rate_gy = -0x5800 ;
			n = Rnd() << 10 ;
			n &= 0x1ffff ;
			ew->xyz.y.l += ( int )( n * ew->master_add->scale.y ) ;
			ew->timer1 = 2 ;
		}
		break ;
	case 2 :
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_add->land_pos ){
			ew->xyz.y.w.h = ew->master_add->land_pos ;
			ew->xyz.y.w.l = 0 ;
			ew->timer1 -- ;
			if( ew->timer1 < 0 ) ew->routine_0 ++ ;
			else {
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
			ef_char_move( ew ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*			Kind 11: on him until his frame's cg_type is set,	*/
/*			then gone once it is not below 0					*/
/*==============================================================*/
static void type01_int( PLAYER_WORK *ew )
{
	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 4 ;
		ew->xyz = ew->master_add->xyz ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, 136 ) ;
		break ;
	case 1 :
		if( ew->master_add->cg_type ) ew->routine_1 ++ ;
	case 2 :
		ew->chr_dir = ew->master_add->chr_dir ;
		ew->xyz = ew->master_add->xyz ;
		if( ew->master_add->cg_type >= 0 ) ew->routine_0 ++ ;
		break ;
	}
}

/*==============================================================*/
/*			Kind 13: shown beside him for a time, then dropped	*/
/*			to bounce twice										*/
/*==============================================================*/
static void piece_13( PLAYER_WORK *ew )
{
	Sint16 x ;

	switch( ew->routine_1 ){
	case 0 :
		ew->routine_1 ++ ;
		ew->chr_dir = ew->master_add->chr_dir ;
		PIECE_WK( ew )->unk_00 = 2 ;
		ew->timer1 = Rnd() & 31 ;
		x = ( Uint8 )Rnd() ;
		ew->xyz.x.w.h = ew->master_add->xyz.x.w.h + ( Sint16 )( x * ew->master_add->scale.x ) ;
		ew->xyz.y.w.h = ew->master_add->land_pos + ( Sint16 )( ew->master_add->scale.y * 232.0f ) ;
		ew->xyz.y.w.h = 0 ;		/* the height is put back to 0 at once */
		ew->timer0 = 2 ;
		ef_char_set( ew, PIECE_WK( ew )->tbl, 17 ) ;
		break ;
	case 1 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_1 ++ ;
			ew->timer1 = 120 ;
			ew->rate_gx = 0 ;
			ew->rate_x = 0 ;
			ew->rate_y = 0 ;
			ew->rate_gy = -0x5800 ;
		}
		break ;
	case 2 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_add->land_pos ){
			ew->routine_1 ++ ;
			ew->xyz.y.w.h = ew->master_add->land_pos ;
			ew->xyz.y.w.l = 0 ;
			ew->rate_y = -ew->rate_y ;
			ew->rate_y /= 2 ;
		}
		ef_char_move( ew ) ;
		break ;
	case 3 :
		ew->timer1 -- ;
		if( ew->timer1 < 0 ){
			ew->routine_0 ++ ;
			break ;
		}
		piece_spd( ew ) ;
		if( ew->xyz.y.w.h <= ew->master_add->land_pos ){
			ew->timer0 -- ;
			if( ew->timer0 < 0 ) ew->routine_0 ++ ;
			else {
				ew->xyz.y.w.h = ew->master_add->land_pos ;
				ew->xyz.y.w.l = 0 ;
				ew->rate_y = -ew->rate_y ;
				ew->rate_y /= 2 ;
			}
		}
		ef_char_move( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void pls08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}
static void pls08_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			Moved by its speed, and its speed by its pull		*/
/*==============================================================*/
static void piece_spd( PLAYER_WORK *ew )
{
	ew->xyz.x.l += ew->rate_x ;
	ew->rate_x += ew->rate_gx ;
	ew->xyz.y.l += ew->rate_y ;
	ew->rate_y += ew->rate_gy ;
}

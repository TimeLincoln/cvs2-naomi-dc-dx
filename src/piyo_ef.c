/* The stars of a dizzy fighter: four pictures that circle over its head while it is dizzy, nearer or
   further as they go round. */
#include "work.h"
#include "pl_act.h"

/* each star's picture and where it starts round the circle */
typedef struct PIYO_DATA {
	Uint8	no ;
	Sint32	ang ;
} PIYO_DATA ;

/* where the circle stands from each fighter's feet */
typedef struct PIYO_POS {
	Sint16	x, y ;
} PIYO_POS ;

/* its own work, over the fighter's fields from 090 */
typedef struct PIYO_WORK {
	Sint32	no ;	/* 000: its picture */
	Sint32	x, y ;	/* 004: the circle's middle */
} PIYO_WORK ;
#define PIYO_WK( w )	( ( PIYO_WORK * )&( w )->rate_x )

static void ef_piyo_move( PLAYER_WORK *ew ) ;
static void ef_piyo_int( PLAYER_WORK *ew ) ;
static void ef_piyo_mov( PLAYER_WORK *ew ) ;
static void ef_piyo_die( PLAYER_WORK *ew ) ;
static void ef_piyo_ers( PLAYER_WORK *ew ) ;
static void pos_set( PLAYER_WORK *ew ) ;

static PIYO_POS piyo_pos_tbl[PL_MAX] = {
	{ -4, 94 }, { -4, 94 }, { 4, 80 }, { -16, 97 }, { -5, 112 }, { 0, 92 }, { -23, 80 }, { -3, 116 },
	{ -3, 102 }, { -16, 117 }, { -24, 88 }, { -7, 85 }, { 2, 86 }, { -5, 96 }, { 12, 86 }, { -5, 94 },
	{ -14, 89 }, { 7, 87 }, { -24, 84 }, { -26, 94 }, { 4, 56 }, { -19, 82 }, { -17, 69 }, { -13, 66 },
	{ 16, 92 }, { 3, 113 }, { -21, 85 }, { -9, 101 }, { -13, 77 }, { -8, 98 }, { -7, 80 }, { 7, 87 },
	{ -14, 108 }, { -5, 94 }, { -5, 89 }, { -7, 87 }, { 0, 85 }, { -7, 84 }, { 0, 76 }, { -2, 84 },
	{ -2, 104 }, { 0, 82 }, { 4, 80 }, { 2, 66 }, { -16, 68 }, { -5, 94 }, { 3, 113 }, { -7, 85 }
} ;

/****************************************************************/
/*			The four stars over a dizzy fighter					*/
/****************************************************************/
void ef_piyo_set( PLAYER_WORK *w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( NULL, 4, 0 ) ) == NULL ) return ;
		ew->jmp_addr = ef_piyo_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_no ;
		ew->draw_type = OBJ_POS | OBJ_SCALE ;
		ew->id = i ;
		ew->chr_dir = w->chr_dir ;
		ew->disp_ang = 0 ;
		ew->obj_prio = w->obj_prio ;
		ew->scale.x = 2.0f ;
		ew->scale.y = 2.0f ;
		ew->scale.z = 2.0f ;
	}
}

/*==============================================================*/
/*			Its routines									*/
/*==============================================================*/
static void ef_piyo_move( PLAYER_WORK *ew )
{
	static void ( *ef_piyo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_piyo_int, ef_piyo_mov, ef_piyo_die, ef_piyo_ers } ;

	ef_piyo_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Its picture, its place round the circle and the		*/
/*			circle's middle									*/
/*==============================================================*/
static void ef_piyo_int( PLAYER_WORK *ew )
{
	static const PIYO_DATA piyo_data[4] = {
		{ 0x90, 0x2000 }, { 0x91, 0x6000 }, { 0x90, 0xa000 }, { 0x91, 0xe000 },
	} ;
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	PIYO_WK( ew )->no = piyo_data[ew->id].no ;
	ew->obj_no = PIYO_WK( ew )->no ;
	ew->obj = effect_head->obj[( Sint16 )PIYO_WK( ew )->no] ;
	ew->disp_ang = piyo_data[ew->id].ang ;
	if( w->chr_dir == 0 ) PIYO_WK( ew )->x = w->xyz.x.w.h + piyo_pos_tbl[w->pl_type].x ;
	else PIYO_WK( ew )->x = w->xyz.x.w.h - piyo_pos_tbl[w->pl_type].x ;
	PIYO_WK( ew )->y = w->xyz.y.w.h + piyo_pos_tbl[w->pl_type].y ;
	pos_set( ew ) ;
	ew->in_screen = 1 ;
}

/*==============================================================*/
/*			Round while the fighter is dizzy					*/
/*==============================================================*/
static void ef_piyo_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( ew->pl_type != w->pl_type ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	if( w->pl_piyo_flag == 0 && ( w->routine_0 != 1 || w->routine_1 != 1 || w->routine_2 != 1 || w->dam_r_no != 6 ) ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	pos_set( ew ) ;
}

/*==============================================================*/
/*			A turn of the circle, over the fighter's head; in	*/
/*			front of it on the near half, bigger at the front	*/
/*==============================================================*/
static void pos_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Float c, s, f ;
	Uint16 ang ;

	ew->disp_ang += 0x200 ;
	ew->disp_ang &= 0xffff ;
	c = nlCos( ( Sint32 )( ew->disp_ang * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
	s = nlSin( ( Sint32 )( ew->disp_ang * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
	if( w->chr_dir == 0 ) PIYO_WK( ew )->x = w->xyz.x.w.h + piyo_pos_tbl[w->pl_type].x ;
	else PIYO_WK( ew )->x = w->xyz.x.w.h - piyo_pos_tbl[w->pl_type].x ;
	PIYO_WK( ew )->y = w->xyz.y.w.h + piyo_pos_tbl[w->pl_type].y ;
	ew->xyz.x.w.h = PIYO_WK( ew )->x + c * 32.0f ;
	ew->xyz.y.w.h = PIYO_WK( ew )->y + s * 6.4f ;
	ew->obj_prio = w->obj_prio ;
	if( s > 0.0f ) ew->prio_level = 1 ;
	else ew->prio_level = -1 ;
	ang = ew->disp_ang + 0xc000 ;
	if( ang >= 0x8000 ) f = 0x10000 - ang ;
	else f = ang ;
	ew->scale.x = ew->scale.y = ( 0.5f + f / 32768.0f * 0.5f ) * 2.0f ;
}

static void ef_piyo_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void ef_piyo_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

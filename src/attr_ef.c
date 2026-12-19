/* The glow of a hit's element on the fighter it struck: fire, electricity and others, four pictures round
   the fighter at its frame's places, tinted by the element, till the element ends or the fighter falls. */
#include "work.h"
#include "pl_act.h"

/* a picture's first frames while it glows and as it ends */
typedef struct ATTR_NO {
	Uint8	*loop ;
	Uint8	*end ;
} ATTR_NO ;

/* each element's pictures and its tint */
typedef struct ATTR_DATA {
	ATTR_NO	*no ;
	Uint32	col ;
} ATTR_DATA ;

/* its own work, over the fighter's fields from 090 */
typedef struct ATTR_WORK {
	Sint32	no ;	/* 000: the element */
	Sint32	loop ;	/* 004: the first frame while it glows */
	Sint32	end ;	/* 008: the first frame as it ends */
} ATTR_WORK ;
#define ATTR_WK( w )	( ( ATTR_WORK * )&( w )->rate_x )

static void ef_fire_move( PLAYER_WORK *ew ) ;
static int status_check( PLAYER_WORK *w ) ;
static void ef_fire_int( PLAYER_WORK *ew ) ;
static void ef_fire_mov( PLAYER_WORK *ew ) ;
static void ef_fire_die( PLAYER_WORK *ew ) ;
static void ef_fire_ers( PLAYER_WORK *ew ) ;
static void ef_fire_pl_die( PLAYER_WORK *w ) ;
static void ef_fire_sub_ini( PLAYER_WORK *ew ) ;

static Uint8 attr_no[7] = { 64, 72, 48, 56, 88, 96, 104 } ;
static ATTR_NO attr_no0[4] = {
	{ &attr_no[0], &attr_no[1] }, { &attr_no[0], &attr_no[1] }, { &attr_no[2], &attr_no[3] }, { &attr_no[2], &attr_no[3] }
} ;
static ATTR_NO attr_no1[4] = {
	{ &attr_no[4], &attr_no[4] }, { &attr_no[4], &attr_no[4] }, { &attr_no[5], &attr_no[5] }, { &attr_no[6], &attr_no[6] }
} ;
static ATTR_DATA attr_data[5] = {
	{ attr_no0, 0xffff9f15 }, { attr_no0, 0xffff9f15 }, { attr_no0, 0xffe45aec }, { attr_no1, 0xffffffff },
	{ attr_no0, 0xff00ff00 }
} ;

/****************************************************************/
/*			The element's glow, once for each new element		*/
/****************************************************************/
void ef_fire_set( PLAYER_WORK *w, int type )
{
	PLAYER_WORK *ew ;
	int i ;

	if( status_check( w ) == -1 ) return ;
	for( i = 0 ; i < 4 ; i ++ ){
		if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ){
			ef_fire_pl_die( w ) ;
			return ;
		}
		ew->jmp_addr = ef_fire_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->draw_type = OBJ_POS ;
		/* an effect's bytes: id its number in the set, type0 the model its loop starts at */
		ew->id = i ;
		ew->unk_8d = 0 ;
		ATTR_WK( ew )->no = w->elem_disp ;
		ew->type = 0 ;
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->src_mode = 4 ;
		ew->dst_mode = 1 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = -1 ;
	}
}

/*==============================================================*/
/*			-1 if the fighter already glows with this element	*/
/*==============================================================*/
static int status_check( PLAYER_WORK *w )
{
	if( w->elem_disp == 0 ){
		w->elem_disp = w->dm_elem ;
		return 0 ;
	} else if( w->elem_disp == w->dm_elem ) return -1 ;
	else {
		w->elem_disp = w->dm_elem ;
		return 0 ;
	}
}

/*==============================================================*/
/*			Its routines									*/
/*==============================================================*/
static void ef_fire_move( PLAYER_WORK *ew )
{
	static void ( *attr_tbl[4] )( PLAYER_WORK *ew ) = { ef_fire_int, ef_fire_mov, ef_fire_die, ef_fire_ers } ;

	attr_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Its pictures and its tint							*/
/*==============================================================*/
static void ef_fire_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ATTR_WK( ew )->loop = *attr_data[ATTR_WK( ew )->no].no[ew->id].loop ;
	ATTR_WK( ew )->end = *attr_data[ATTR_WK( ew )->no].no[ew->id].end ;
	ew->chr_dir = 0 ;
	ef_fire_sub_ini( ew ) ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = ( attr_data[ATTR_WK( ew )->no].col >> 16 & 0xff ) / 255.0f ;
	ew->col.g = ( attr_data[ATTR_WK( ew )->no].col >> 8 & 0xff ) / 255.0f ;
	ew->col.b = ( attr_data[ATTR_WK( ew )->no].col & 0xff ) / 255.0f ;
	ew->draw_type |= OBJ_SCALE ;
	ew->scale.x = 4.0f ;
	ew->scale.y = 4.0f ;
	ew->scale.z = 4.0f ;
	ew->type0 = ATTR_WK( ew )->loop ;
	ew->obj_no = ew->type0 ;
	ew->obj = effect_head->obj[ew->type0] ;
	ew->obj_prio = w->obj_prio ;
	ew->in_screen = 1 ;
}

/*==============================================================*/
/*			Round the fighter while the element lasts; as it	*/
/*			ends, its last frames							*/
/*==============================================================*/
static void ef_fire_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Sint32 no ;

	if( w->routine_1 == 4 || w->routine_1 == 5 || w->routine_1 == 6 ){
		w->elem_disp = 0 ;
		ef_fire_pl_die( w ) ;
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	if( w->dm_elem == 0 ){
		if( ATTR_WK( ew )->no != w->dm_elem ){
			w->elem_disp = w->dm_elem ;
			ATTR_WK( ew )->no = w->elem_disp ;
			ef_fire_pl_die( w ) ;
		}
		ef_fire_sub_ini( ew ) ;
		no = ATTR_WK( ew )->end ;
		ew->obj_no = ( Uint8 )no + ew->timer1 ;
		ew->obj = effect_head->obj[( Uint8 )no + ew->timer1] ;
		ew->timer1 ++ ;
		if( ew->timer1 >= 8 ){
			ew->in_screen = 0 ;
			ew->routine_0 += 1 ;
			return ;
		}
		return ;
	}
	if( w->elem_disp != ATTR_WK( ew )->no ){
		ew->in_screen = 0 ;
		ew->routine_0 ++ ;
		return ;
	}
	ew->timer0 ++ ;
	if( ew->timer0 >= 8 ) ew->timer0 = 0 ;
	ew->obj_prio = w->obj_prio ;
	ef_fire_sub_ini( ew ) ;
	no = ATTR_WK( ew )->loop ;
	ew->obj_no = ( Uint8 )no + ew->timer0 ;
	ew->obj = effect_head->obj[( Uint8 )no + ew->timer0] ;
}

/*==============================================================*/
/*			The fighter's own colour back						*/
/*==============================================================*/
static void ef_fire_pl_die( PLAYER_WORK *w )
{
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
}

static void ef_fire_die( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	ef_fire_ers( ew ) ;
}

static void ef_fire_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			At the fighter, by its frame's place for this		*/
/*			picture, turned with it							*/
/*==============================================================*/
static void ef_fire_sub_ini( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint8 no = w->code_ptr->ef_pos_no ;
	PL_DATA_HEAD *hd = ( PL_DATA_HEAD * )w->table_bin->bin_hit ;
	ATTR_SET *set = ( ATTR_SET * )( hd->ef_pos_tbl + w->table_bin->bin_hit ) ;
	Sint8 rl ;

	set += no ;
	ew->chr_dir = 0 ;
	if( w->chr_dir == 0 ) rl = 1 ;
	else rl = -1 ;
	ew->xyz = w->xyz ;
	ew->xyz.x.w.h += set->pos[ew->id].x * rl ;
	ew->xyz.y.w.h += set->pos[ew->id].y ;
}

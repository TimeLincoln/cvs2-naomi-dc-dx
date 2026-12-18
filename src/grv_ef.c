/* The after-images of a move, by the fighter's groove: two copies of the fighter that trail it,
   drawn at its places of some frames before, kept in a ring of places for each side. */
#include "work.h"
#include "pl_act.h"

extern void *memset( void *s, int c, unsigned long n ) ;

/* each move's after-images: how far apart they trail, and how solid each is */
typedef struct GRV_IMG {
	Sint32	cnt ;		/* 000: the frames between the two */
	Float	a[2] ;		/* 004 */
} GRV_IMG ;

static const GRV_IMG dt_tbl[11] = {
	{ 12, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 12, { 0.5f, 0.7f } },
	{ 6, { 0.5f, 0.7f } }, { 12, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 3, { 0.5f, 0.7f } },
	{ 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } }, { 6, { 0.5f, 0.7f } },
} ;

/* their colours, 0xaarrggbb, by the attack's strength */
static const Uint32 level_col_tbl[3] = { 0xff999999, 0xff6060ff, 0xffff2020 } ;

static void ef_zanzo_move00( PLAYER_WORK *ew ) ;
static void ef_zanzo_move01( PLAYER_WORK *ew ) ;
static void ef_zanzo_move02( PLAYER_WORK *ew ) ;
static void ef_zanzo_move03( PLAYER_WORK *ew ) ;
static void ef_zanzo_move04( PLAYER_WORK *ew ) ;
static void ef_zanzo_move05( PLAYER_WORK *ew ) ;
static void ef_zanzo_move06( PLAYER_WORK *ew ) ;
static void ef_zanzo_move07( PLAYER_WORK *ew ) ;
static void ef_zanzo_move08( PLAYER_WORK *ew ) ;
static void ef_zanzo_move09( PLAYER_WORK *ew ) ;
static void ef_zanzo_move0A( PLAYER_WORK *ew ) ;
static void ef_zanzo_int00( PLAYER_WORK *ew ) ;
static void ef_zanzo_int01( PLAYER_WORK *ew ) ;
static void ef_zanzo_int05( PLAYER_WORK *ew ) ;
static void ef_zanzo_int06( PLAYER_WORK *ew ) ;
static void ef_zanzo_int07( PLAYER_WORK *ew ) ;
static void ef_zanzo_int08( PLAYER_WORK *ew ) ;
static void ef_zanzo_int( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov00( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov01( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov02( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov03( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov04( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov05( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov06( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov07( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov08( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov09( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov0A( PLAYER_WORK *ew ) ;
static void ef_zanzo_mov( PLAYER_WORK *ew ) ;
static void ef_zanzo_die( PLAYER_WORK *ew ) ;
static void ef_zanzo_ers( PLAYER_WORK *ew ) ;
static void ef_get_pl_data( PLAYER_WORK *ew ) ;
static void init_pl_bak_data( Uint16 side, int no ) ;


/****************************************************************/
/*			A move's after-images, of kind no, unless the		*/
/*			fighter is held or has them off						*/
/****************************************************************/
void ef_zanzo_set( PLAYER_WORK *w, int type )
{
	static void ( *add_tbl[11] )( PLAYER_WORK *ew ) = {
		ef_zanzo_move00, ef_zanzo_move01, ef_zanzo_move02, ef_zanzo_move03, ef_zanzo_move04, ef_zanzo_move05,
		ef_zanzo_move06, ef_zanzo_move07, ef_zanzo_move08, ef_zanzo_move09, ef_zanzo_move0A,
	} ;
	PLAYER_WORK *ew ;
	int i ;

	if( w->oricom_flag != 0 ) return ;
#ifdef CVS2_REV2
	if( w->sp_chain_flag == 1 ) return ;
#else
	if( w->sp_chain_flag != 0 ) return ;
#endif
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( ew = Pull_work( NULL, 0, 0 ) ) == NULL ) break ;
		ew->jmp_addr = add_tbl[type] ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = w->square_flag ;
		ew->in_screen = 0 ;
		ew->draw_type = 0 ;
		/* an afterimage's bytes: id its number (0 the first), type its kind, type0 1 for grooves 3 to 5 */
		ew->id = i ;
		ew->type = type ;
		ew->utimer = w->atck_level ;
		switch( w->gauge_type ){
		case 0 :
		case 1 :
		case 2 :
		case -1 :
			ew->type0 = 0 ;
			break ;
		case 3 :
		case 4 :
		case 5 :
			ew->type0 = 1 ;
			break ;
		}
		ew->src_mode = 4 ;
		ew->dst_mode = 5 ;
		ew->obj_prio = w->obj_prio ;
		ew->prio_level = 1 ;
	}
}

/*==============================================================*/
/*			Each kind's routines, run while its fighter is the	*/
/*			same													*/
/*==============================================================*/
static void ef_zanzo_move00( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int00, ef_zanzo_mov00, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move01( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov01, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move02( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov02, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move03( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov03, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move04( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov04, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move05( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int05, ef_zanzo_mov05, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move06( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int06, ef_zanzo_mov06, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move07( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int07, ef_zanzo_mov07, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move08( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int08, ef_zanzo_mov08, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move09( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov09, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

static void ef_zanzo_move0A( PLAYER_WORK *ew )
{
	static void ( *ef_zanzo_jmp_tbl[4] )( PLAYER_WORK *ew ) = { ef_zanzo_int01, ef_zanzo_mov0A, ef_zanzo_die, ef_zanzo_ers } ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ef_zanzo_jmp_tbl[ew->routine_0]( ew ) ;
}

/*==============================================================*/
/*			Set up, in the colour of the attack's strength		*/
/*==============================================================*/
static void ef_zanzo_int00( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = ( ( level_col_tbl[ew->utimer] >> 16 ) & 0xff ) / 255.0f ;
	ew->col.g = ( ( level_col_tbl[ew->utimer] >> 8 ) & 0xff ) / 255.0f ;
	ew->col.b = ( level_col_tbl[ew->utimer] & 0xff ) / 255.0f ;
}

/*==============================================================*/
/*			Set up													*/
/*==============================================================*/
static void ef_zanzo_int01( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
}

/*==============================================================*/
/*			Set up, in blue										*/
/*==============================================================*/
static void ef_zanzo_int05( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = 0.0f ;
	ew->col.g = 173.0f / 255.0f ;
	ew->col.b = 1.0f ;
}

/*==============================================================*/
/*			Set up, for 30 frames								*/
/*==============================================================*/
static void ef_zanzo_int06( PLAYER_WORK *ew )
{
	ew->timer0 = 30 ;
	ef_zanzo_int( ew ) ;
}

/*==============================================================*/
/*			Set up, for 8 frames									*/
/*==============================================================*/
static void ef_zanzo_int07( PLAYER_WORK *ew )
{
	ew->timer0 = 8 ;
	ef_zanzo_int( ew ) ;
}

/*==============================================================*/
/*			Set up, in the medium attack's colour				*/
/*==============================================================*/
static void ef_zanzo_int08( PLAYER_WORK *ew )
{
	ef_zanzo_int( ew ) ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.r = ( ( level_col_tbl[1] >> 16 ) & 0xff ) / 255.0f ;
	ew->col.g = ( ( level_col_tbl[1] >> 8 ) & 0xff ) / 255.0f ;
	ew->col.b = ( level_col_tbl[1] & 0xff ) / 255.0f ;
}

/*==============================================================*/
/*			A copy of the fighter as it stands, hidden till it	*/
/*			has its trail; the side's ring set up				*/
/*==============================================================*/
static void ef_zanzo_int( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->code_ptr = w->code_ptr ;
	ew->spr_no = w->spr_no ;
	ew->xyz = w->xyz ;
	ew->draw_type = OBJ_TRNSL ;
	ew->col.a = dt_tbl[ew->type].a[ew->id] ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->cg_ctr = dt_tbl[ew->type].cnt * ( 2 - ew->id ) ;
	ew->in_screen = 0 ;
	init_pl_bak_data( w->pl_id, ew->type ) ;
}

/*==============================================================*/
/*			Trail the fighter while it is in its move			*/
/*==============================================================*/
static void ef_zanzo_mov00( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 8 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov01( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 3 || w->routine_3 != 1 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov02( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 10 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov03( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov04( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->dam_r_no != 4 || w->routine_3 < 3 || w->routine_3 > 5
	 || ( w->routine_0 == 1 && w->routine_1 == 1 && w->routine_2 == 2 && w->routine_3 == 0 ) ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov05( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( !w->oricom_flag ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov06( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov07( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 14 || -- ew->timer0 < 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov08( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 7 || ew->spr_no == w->timer1 || w->timer1 == 0 || w->oricom_flag != 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov09( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 9 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

static void ef_zanzo_mov0A( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->routine_0 != 1 || w->routine_1 || w->routine_2 != 19 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		return ;
	}
	ef_zanzo_mov( ew ) ;
}

/*==============================================================*/
/*			Shown with the fighter once its wait is over, just	*/
/*			behind it, at a place from its ring					*/
/*==============================================================*/
static void ef_zanzo_mov( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( -- ew->cg_ctr < 0 ){
		ew->in_screen = w->in_screen ;
		ew->cg_ctr = -1 ;
	}
	ew->obj_prio = w->obj_prio ;
	ew->prio_level = w->prio_level + 1 ;
	ew->scale = w->scale ;
	ef_get_pl_data( ew ) ;
}

/*==============================================================*/
/*			Hidden, then freed									*/
/*==============================================================*/
static void ef_zanzo_die( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	ew->routine_0 ++ ;
}

static void ef_zanzo_ers( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
/*			The first image writes the fighter's place into the	*/
/*			ring; each moves on a place in it and takes that		*/
/*==============================================================*/
static void ef_get_pl_data( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	Uint16 pl_id = w->pl_id ;

	if( !ew->id ){
		pl_bak_ptr[pl_id][ew->id]->pos_x = w->xyz.x.w.h ;
		pl_bak_ptr[pl_id][ew->id]->pos_y = w->xyz.y.w.h ;
		pl_bak_ptr[pl_id][ew->id]->pno = w->spr_no ;
		pl_bak_ptr[pl_id][ew->id]->chr_dir = w->chr_dir ;
	}
	pl_bak_ptr[pl_id][ew->id] = pl_bak_ptr[pl_id][ew->id]->next ;
	ew->xyz.x.w.h = pl_bak_ptr[pl_id][ew->id]->pos_x ;
	ew->xyz.y.w.h = pl_bak_ptr[pl_id][ew->id]->pos_y ;
	ew->spr_no = pl_bak_ptr[pl_id][ew->id]->pno ;
	ew->chr_dir = pl_bak_ptr[pl_id][ew->id]->chr_dir ;
}

/*==============================================================*/
/*			A side's ring cleared and linked, twice the kind's	*/
/*			gap long, with its images a gap apart				*/
/*==============================================================*/
static void init_pl_bak_data( Uint16 side, int no )
{
	Sint32 i ;
	int n ;

	memset( afterimg_buf[side], 0, sizeof( afterimg_buf[side] ) ) ;
	n = dt_tbl[no].cnt ;
	for( i = 0 ; i < n * 2 - 1 ; i ++ ) afterimg_buf[side][i].next = &afterimg_buf[side][i + 1] ;
	afterimg_buf[side][n * 2 - 1].next = &afterimg_buf[side][0] ;
	for( i = 0 ; i < 2 ; i ++ ) pl_bak_ptr[side][i] = &afterimg_buf[side][n * i] ;
}

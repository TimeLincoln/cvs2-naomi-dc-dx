/* The sparks of a guarded hit, and the sparks the fighters' moves set: a flash that grows and fades,
   and bursts drawn frame by frame. */
#include "work.h"
#include "effect.h"
#include "se_req.h"

/* a frame of a burst: its time, the end of them (0x80) and its picture; the work keeps the frame
   it shows, over the fighter's fields from 090 */
typedef struct GUARD_FRAME {
	Sint8	time ;
	Uint8	flag ;
	Sint16	no ;
} GUARD_FRAME ;
#define GUARD_WK( w )	( ( GUARD_FRAME * )&( w )->rate_x )

static void ef_mark_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no ) ;
static void motion_move( PLAYER_WORK *ew ) ;
static void ef_guard_move( PLAYER_WORK *ew ) ;
static void ef_guard_move0( PLAYER_WORK *ew ) ;
static void ef_guard_move3( PLAYER_WORK *ew ) ;
static void set03_char_set( PLAYER_WORK *ew, GUARD_FRAME *f ) ;
static Sint8 set03_char_move( PLAYER_WORK *ew ) ;

/* each kind's size and brightness */
static TBL_POINT guard_s0[4] = { { 11, 0 }, { 22, 1 }, { 33, 2 }, { 44, 8 } } ;
static TBL_POINT guard_col0[2] = { { 16, 3 }, { 0, 8 } } ;
static TBL_POINT guard_s1[3] = { { 4, 0 }, { 44, 8 }, { 50, 12 } } ;
static TBL_POINT guard_col1[2] = { { 16, 5 }, { 0, 12 } } ;
static TBL_POINT guard_s2[2] = { { 22, 0 }, { 0, 12 } } ;
static TBL_POINT guard_col2[2] = { { 16, 0 }, { 0, 12 } } ;
static TBL_POINT guard_s3[3] = { { 22, 0 }, { 33, 4 }, { 33, 13 } } ;
static TBL_POINT guard_col3[2] = { { 16, 9 }, { 0, 13 } } ;
static TBL_POINT guard_s4[2] = { { 56, 0 }, { 56, 31 } } ;
static TBL_POINT guard_col4[2] = { { 16, 26 }, { 0, 31 } } ;
static TBL_POINT guard_s5[3] = { { 33, 0 }, { 44, 4 }, { 44, 13 } } ;
static TBL_POINT guard_col5[2] = { { 16, 9 }, { 0, 13 } } ;

static TBL_POINT *guard_tbl[12] = {
	guard_s0, guard_s1, guard_s2, guard_s3, guard_s4, guard_s5,
	guard_col0, guard_col1, guard_col2, guard_col3, guard_col4, guard_col5
} ;
static Sint8 guard_cnt[12] = { 4, 3, 2, 3, 2, 3, 2, 2, 2, 2, 2, 2 } ;
static Uint8 set03_mdl_tbl[6] = { 137, 138, 146, 151, 151, 151 } ;
static Uint8 set03_time_tbl[6] = { 8, 12, 12, 13, 13, 13 } ;

/* the bursts' frames, kinds 3 to 5 */
static GUARD_FRAME guard_anim3[4] = { { 4, 0, 151 }, { 2, 0, 152 }, { 2, 0, 153 }, { 5, 0xff, 154 } } ;
static GUARD_FRAME guard_anim4[12] = {
	{ 3, 0, 155 }, { 3, 0, 156 }, { 3, 0, 157 }, { 3, 0, 158 }, { 3, 0, 159 }, { 3, 0, 160 },
	{ 3, 0, 161 }, { 2, 0, 162 }, { 2, 0, 163 }, { 2, 0, 164 }, { 2, 0, 165 }, { 2, 0xff, 166 }
} ;
static GUARD_FRAME guard_anim5[11] = {
	{ 2, 0, 167 }, { 2, 0, 168 }, { 1, 0, 169 }, { 1, 0, 170 }, { 1, 0, 171 }, { 1, 0, 172 },
	{ 1, 0, 173 }, { 1, 0, 174 }, { 1, 0, 175 }, { 1, 0, 176 }, { 1, 0xff, 177 }
} ;
static GUARD_FRAME *guard_anim[3] = { guard_anim3, guard_anim4, guard_anim5 } ;

/****************************************************************/
/*			A guarded hit's sparks at the hit's place, one more	*/
/*			for a special or a super							*/
/****************************************************************/
void ef_guard_set( PLAYER_WORK *w )
{
	HIT_DATA *hd = w->hit_adrs_buff ;
	Sint16 x = w->hit_mark_x ;
	Sint16 y = w->hit_mark_y ;

	if( hd->waz_kind >= WAZA_SPECIAL ) ef_mark_comn( w, x, y, 3, 0 ) ;
	ef_mark_comn( w, x, y, 5, 0 ) ;
}

/****************************************************************/
/*			A spark at x and y from the fighter					*/
/****************************************************************/
void ef_spark1_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x += w->xyz.x.w.h ;
	y += w->xyz.y.w.h ;
	ef_mark_comn( w, x, y, 3, 0 ) ;
}

/****************************************************************/
/*			Two sparks at x and y from the fighter				*/
/****************************************************************/
void ef_pguard_sp_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x += w->xyz.x.w.h ;
	y += w->xyz.y.w.h ;
	ef_mark_comn( w, x, y, 3, 0 ) ;
	ef_mark_comn( w, x, y, 5, 0 ) ;
}

/****************************************************************/
/*			The other guard's burst at the hit's place, with	*/
/*			its sound											*/
/****************************************************************/
void ef_gcrush_set( PLAYER_WORK *w )
{
	Sint16 x = w->hit_mark_x ;
	Sint16 y = w->hit_mark_y ;

	ef_mark_comn( w, x, y, 4, 0 ) ;
	pl_crash_sd( w ) ;
}

/*==============================================================*/
/*			One spark at x and y on the stage					*/
/*==============================================================*/
static void ef_mark_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = ef_guard_move ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = 0 ;
	ew->type = kind ;
	ew->type0 = no ;
	ew->obj_no = set03_mdl_tbl[ew->type] ;
	ew->obj = effect_head->obj[set03_mdl_tbl[ew->type]] ;
	ew->obj_prio = 0 ;
	ew->xyz.x.w.h = x ;
	ew->xyz.y.w.h = y ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_ang = 0 ;
	ew->draw_type |= OBJ_FADE ;
	ew->col.b = 1.0f ;
	ew->col.g = 1.0f ;
	ew->col.r = 1.0f ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
}

/*==============================================================*/
/*			Its size and brightness at this frame				*/
/*==============================================================*/
static void motion_move( PLAYER_WORK *ew )
{
	ew->scale.x = motion_float_liner( guard_tbl[ew->type], ew->timer0, guard_cnt[ew->type] ) / 16.0f ;
	ew->scale.y = motion_float_liner( guard_tbl[ew->type], ew->timer0, guard_cnt[ew->type] ) / 16.0f ;
	ew->col.r = motion_float_liner( guard_tbl[ew->type + 6], ew->timer0, guard_cnt[ew->type + 6] ) / 16.0f ;
	ew->col.g = ew->col.b = ew->col.r ;
}

/*==============================================================*/
/*			Its routine by its kind								*/
/*==============================================================*/
static void ef_guard_move( PLAYER_WORK *ew )
{
	switch( ew->type ){
	case 0 :
	case 1 :
	case 2 :
		ef_guard_move0( ew ) ;
		break ;
	case 3 :
	case 4 :
	case 5 :
		ef_guard_move3( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kinds 0 to 2: a flash after a wait (kind 1), or one	*/
/*			that spins out on a shrinking circle (kind 2)		*/
/*==============================================================*/
static void ef_guard_move0( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->timer1 = 0 ;
		if( ew->type == 1 ) ew->timer1 = ew->type0 * 8 ;
		else if( ew->type == 2 ){
			ew->utimer = 12 ;
			ew->spd.y = ew->spd.x = ew->type0 * 45 ;
		}
	case 1 :
		ew->timer0 = 0 ;
		if( ew->type != 2 ){
			if( -- ew->timer1 >= 0 ) break ;
			ew->timer1 = 0 ;
		}
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
	case 2 :
		motion_move( ew ) ;
		ew->timer0 ++ ;
		if( ew->type == 2 ){
			ew->xyz.x.w.h += ( Sint32 )( nlCos( ( Sint32 )( ew->spd.x * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * ew->utimer ) ;
			ew->xyz.y.w.h += ( Sint32 )( nlSin( ( Sint32 )( ew->spd.y * 65536.0f / 360.0f + 0.5f ) & 0xffff ) * ew->utimer ) ;
			ew->spd.y -= 0.25f ;
			ew->utimer -- ;
		}
		if( ew->timer0 > set03_time_tbl[ew->type] ) ew->routine_0 = 3 ;
		break ;
	case 3 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			Kinds 3 to 5: a burst's frames, then freed			*/
/*==============================================================*/
static void ef_guard_move3( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		set03_char_set( ew, guard_anim[ew->type - 3] ) ;
	case 1 :
		motion_move( ew ) ;
		ew->timer0 ++ ;
		if( ew->timer0 >= set03_time_tbl[ew->type] ) ew->timer0 = set03_time_tbl[ew->type] ;
		if( set03_char_move( ew ) < 0 ) Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			A frame of its burst: its time, its end and its		*/
/*			picture											*/
/*==============================================================*/
static void set03_char_set( PLAYER_WORK *ew, GUARD_FRAME *f )
{
	ew->code_ptr = ( FRAME_DATA * )f ;
	GUARD_WK( ew )->time = f->time ;
	GUARD_WK( ew )->flag = f->flag ;
	GUARD_WK( ew )->no = f->no ;
	ew->obj_no = f->no ;
	ew->obj = effect_head->obj[f->no] ;
}

/*==============================================================*/
/*			Its next frame when this one's time is up; less		*/
/*			than 0 when the last is done						*/
/*==============================================================*/
static Sint8 set03_char_move( PLAYER_WORK *ew )
{
	GUARD_FRAME *f = ( GUARD_FRAME * )ew->code_ptr ;
	Sint8 end = 0 ;

	if( -- GUARD_WK( ew )->time == 0 ){
		if( ( end = GUARD_WK( ew )->flag & 0x80 ) == 0 ){
			f ++ ;
			set03_char_set( ew, f ) ;
		}
	}
	return end ;
}

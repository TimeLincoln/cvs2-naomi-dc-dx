/* A blow's spark: a flash that grows and fades, and a burst of sparks drawn frame by frame, turned
   one of sixteen ways. */
#include "work.h"
#include "o_sub1.h"
#include "pl_act.h"

/* a frame of a blow's sparks: its time, the end of them (0x80) and its picture; the work keeps
   the frame it shows, over the fighter's fields from 090 */
typedef struct BLOW_FRAME {
	Sint8	time ;
	Uint8	flag ;
	Sint16	no ;
} BLOW_FRAME ;
#define BLOW_WK( w )	( ( BLOW_FRAME * )&( w )->rate_x )

static void ef_work_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no ) ;
static void set09_mv( PLAYER_WORK *ew ) ;
static void set09_char_set( PLAYER_WORK *ew, BLOW_FRAME *f ) ;
static Sint8 set09_char_move( PLAYER_WORK *ew ) ;

/* the flash's size and brightness, and the burst's */
static TBL_POINT blow_s0[4] = { { 22, 0 }, { 44, 5 }, { 56, 10 }, { 67, 25 } } ;
static TBL_POINT blow_col0[4] = { { 16, 10 }, { 12, 15 }, { 3, 20 }, { 0, 25 } } ;
static TBL_POINT blow_s1[2] = { { 56, 0 }, { 56, 32 } } ;
static TBL_POINT blow_col1[3] = { { 16, 0 }, { 16, 27 }, { 0, 32 } } ;

static TBL_POINT *blow_tbl[4] = { blow_s0, blow_col0, blow_s1, blow_col1 } ;
static Sint8 blow_cnt[4] = { 4, 4, 2, 3 } ;
static Uint8 blow_no[2] = { 231, 231 } ;
static Uint8 blow_end[2] = { 25, 32 } ;

static BLOW_FRAME blow_anim0[1] = { { 32, 0xff, 231 } } ;
static BLOW_FRAME blow_anim1[18] = {
	{ 1, 0, 213 }, { 1, 0, 214 }, { 1, 0, 215 }, { 1, 0, 216 }, { 1, 0, 217 }, { 1, 0, 218 }, { 1, 0, 219 },
	{ 2, 0, 220 }, { 2, 0, 221 }, { 2, 0, 222 }, { 2, 0, 223 }, { 2, 0, 224 }, { 2, 0, 225 }, { 2, 0, 226 },
	{ 2, 0, 227 }, { 2, 0, 228 }, { 2, 0, 229 }, { 5, 0xff, 230 }
} ;
static BLOW_FRAME *blow_anim[2] = { blow_anim0, blow_anim1 } ;

/****************************************************************/
/*			A blow's spark at x and y from the fighter: a flash	*/
/*			and a burst, of one of sixteen turns				*/
/****************************************************************/
void ef_explosion_set( PLAYER_WORK *w, Sint16 x, Sint16 y )
{
	Sint8 no ;

	if( w->chr_dir ) x = w->xyz.x.w.h - x ;
	else x += w->xyz.x.w.h ;
	y += w->xyz.y.w.h ;
	no = Rnd() & 15 ;
	ef_work_comn( w, x, y, 0, no ) ;
	ef_work_comn( w, x, y, 1, no ) ;
}

/*==============================================================*/
/*			One of them at x and y on the stage					*/
/*==============================================================*/
static void ef_work_comn( PLAYER_WORK *w, Sint16 x, Sint16 y, int kind, int no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	ew->jmp_addr = set09_mv ;
	ew->master_add = w ;
	ew->pl_type = w->pl_type ;
	ew->pl_no = w->pl_id ;
	ew->draw_type = 0 ;
	ew->type = kind ;
	ew->type0 = no ;
	ew->obj_no = blow_no[ew->type] ;
	ew->obj = effect_head->obj[blow_no[ew->type]] ;
	ew->obj_prio = kind == 0 ? 5 : 2 ;
	ew->xyz.x.w.h = x ;
	ew->xyz.y.w.h = y ;
	ew->scale.x = 1.0f ;
	ew->scale.y = 1.0f ;
	ew->scale.z = 1.0f ;
	ew->chr_dir = w->chr_dir ;
	ew->disp_ang = ew->type0 * 0x1000 + 0x800 ;
	if( kind == 0 ){
		ew->draw_type |= OBJ_FADE ;
		ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	}
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->draw_type |= OBJ_TRNSL_MODE ;
}

/*==============================================================*/
/*			Its size and brightness by frame, and its pictures	*/
/*			in turn, then freed								*/
/*==============================================================*/
static void set09_mv( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case 0 :
		ew->in_screen = 1 ;
		ew->routine_0 ++ ;
		ew->timer0 = 0 ;
		set09_char_set( ew, blow_anim[ew->type] ) ;
	case 1 :
		ew->scale.x = motion_float_liner( blow_tbl[ew->type * 2], ew->timer0, blow_cnt[ew->type * 2] ) / 16.0f ;
		ew->scale.y = motion_float_liner( blow_tbl[ew->type * 2], ew->timer0, blow_cnt[ew->type * 2] ) / 16.0f ;
		ew->col.r = motion_float_liner( blow_tbl[ew->type * 2 + 1], ew->timer0, blow_cnt[ew->type * 2 + 1] ) / 16.0f ;
		ew->col.g = ew->col.b = ew->col.r ;
		ew->timer0 ++ ;
		if( ew->timer0 >= blow_end[ew->type] ) ew->timer0 = blow_end[ew->type] ;
		if( Sys->akebono_timer > -1 ) ew->in_screen = 1 ;
		else ew->in_screen = 0 ;
		if( set09_char_move( ew ) < 0 ) Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*			A frame of its pictures: its time, its end and its	*/
/*			picture											*/
/*==============================================================*/
static void set09_char_set( PLAYER_WORK *ew, BLOW_FRAME *f )
{
	ew->code_ptr = ( FRAME_DATA * )f ;
	BLOW_WK( ew )->time = f->time ;
	BLOW_WK( ew )->flag = f->flag ;
	BLOW_WK( ew )->no = f->no ;
	ew->obj_no = f->no ;
	ew->obj = effect_head->obj[f->no] ;
}

/*==============================================================*/
/*			Its next frame when this one's time is up; less		*/
/*			than 0 when the last is done						*/
/*==============================================================*/
static Sint8 set09_char_move( PLAYER_WORK *ew )
{
	BLOW_FRAME *f = ( BLOW_FRAME * )ew->code_ptr ;
	Sint8 end = 0 ;

	if( -- BLOW_WK( ew )->time == 0 ){
		if( ( end = BLOW_WK( ew )->flag & 0x80 ) == 0 ){
			f ++ ;
			set09_char_set( ew, f ) ;
		}
	}
	return end ;
}

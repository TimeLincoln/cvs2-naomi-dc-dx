/* The commands read from the stick and the buttons: the dashes, the super jump, the buttons pressed
   together, the special moves' motions, charges, turns of the stick and mashing, and a button held. */
#include "work.h"
#include "o_sub1.h"
#include "pl_com.h"

/* the mashing of a button: the presses counted and the frames allowed between them */
typedef struct RENDA_WORK {
	Uint16	sw ;		/* the buttons pressed this frame */
	Uint16	mask ;		/* the buttons counted */
	Uint16	time ;		/* the frames allowed between presses */
	Uint16	max ;		/* the presses to count */
	Sint8	*timer ;	/* the frames left */
	Sint8	*cnt ;		/* the presses counted */
} RENDA_WORK ;

static int dash_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int button0_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int button1_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int command_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int charge_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_tame2_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int round_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int command_st_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rapid_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int shotchg_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int cmd_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int cmd_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int cmd_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int chg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int chg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int chg_ck_wait( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int chg_ck_levr( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int chg_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int com_tame2_lever( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int com_tame2_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rnd_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int rnd_ck_lev0( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rnd_ck_lev1( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int rnd_ck_lev2( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int rnd_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int cmd_st_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int cmd_st_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int dash_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int dash_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 lev ) ;
static int dash_ck_move2( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw ) ;
static int dash_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 lev ) ;
static int rapid_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int rapid_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int rapid_ck_sub( RENDA_WORK *rw ) ;
static int button0_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int btn_ck_ok_ck( COM_WORK *cw, Uint16 c ) ;
static int button0_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int button1_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int button1_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl ) ;
static int schg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int schg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int schg_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) ;
static int dash_check_next( COM_WORK *cw ) ;
static int cmd_check_next( COM_WORK *cw ) ;
static int rnd_check_next( COM_WORK *cw ) ;
static int btn_check_next( COM_WORK *cw ) ;
static int check_reset( COM_WORK *cw ) ;
static int check_until( COM_WORK *cw ) ;
static int check_ok( COM_WORK *cw, Sint16 sw ) ;
static int btn_check_ok( COM_WORK *cw ) ;
static int schg_check_ok( PLAYER_WORK *w, COM_WORK *cw ) ;

/* each command: the stick's ways, then the buttons */
#define COM_ANY		0x1000	/* any way of the stick that holds these */
#define COM_LAST	0x2000	/* the last of the stick's ways */
#define COM_PK		0x4000	/* in the buttons: a punch with a kick; tested in cmd_ck_shot, no table uses it */
#define COM_ALL		0x8000	/* in the buttons: all three punches or all three kicks */
static Uint16 btn_28_tbl[] = { COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP } ;
static Uint16 btn_aa6cd_tbl[] = { KEY_LP, KEY_LP, KEY_FORWARD, KEY_LK, COM_LAST | KEY_HP } ;
static Uint16 cmd_6hplp66[] = { KEY_FORWARD, KEY_HP, KEY_LP, KEY_FORWARD, COM_LAST | KEY_FORWARD } ;
static Uint16 cmd_hold_lp[] = { KEY_LP } ;
static Uint16 cmd_hold_hp[] = { KEY_HP } ;
static Uint16 cmd_hold_p[] = { KEY_PUNCH } ;
static Uint16 cmd_hold_lk[] = { KEY_LK } ;
static Uint16 cmd_hold_hk[] = { KEY_HK } ;
static Uint16 schg_LMP_tbl[] = { KEY_LP | KEY_MP } ;
static Uint16 schg_LHP_tbl[] = { KEY_LP | KEY_HP } ;
static Uint16 schg_MHP_tbl[] = { KEY_MP | KEY_HP } ;
static Uint16 schg_LMK_tbl[] = { KEY_LK | KEY_MK } ;
static Uint16 schg_LHK_tbl[] = { KEY_LK | KEY_HK } ;
static Uint16 schg_MHK_tbl[] = { KEY_MK | KEY_HK } ;
static Uint16 cmd_hold_k[] = { KEY_KICK } ;
static Uint16 chg_46p_tbl[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 chg_46k_tbl[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 chg_16k_tbl[] = { 60, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_tame16p[] = { 60, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 chg_43p_tbl[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 chg_43k_tbl[] = { 60, COM_ANY | KEY_BACK, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 chg_28p_tbl[] = { 60, COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP, KEY_PUNCH } ;
static Uint16 cmd_tame28k[] = { 60, COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP, KEY_KICK } ;
static Uint16 chg_4646p_tbl[] = { 60, COM_ANY | KEY_BACK, COM_ANY | KEY_FORWARD, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 chg_4646k_tbl[] = { 60, COM_ANY | KEY_BACK, COM_ANY | KEY_FORWARD, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_tame4646pk[] = { 60, COM_ANY | KEY_BACK, COM_ANY | KEY_FORWARD, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_BUTTON } ;
static Uint16 chg_1318k_tbl[] = { 60, KEY_DOWN | KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN | KEY_BACK, COM_ANY | COM_LAST | KEY_UP, KEY_KICK } ;
static Uint16 chg_1318p_tbl[] = { 60, KEY_DOWN | KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN | KEY_BACK, COM_ANY | COM_LAST | KEY_UP, KEY_PUNCH } ;
static Uint16 cmd_16k_tbl[] = { KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_22p_tbl[] = { 0, COM_ANY | KEY_DOWN, 0, COM_ANY | COM_LAST | KEY_DOWN, KEY_PUNCH } ;
static Uint16 cmd_22k_tbl[] = { 0, COM_ANY | KEY_DOWN, 0, COM_ANY | COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_2k[] = { COM_ANY | COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_214pk[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_BUTTON } ;
static Uint16 cmd_646p_tbl[] = { KEY_FORWARD, KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_236p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_28k_tbl[] = { COM_ANY | KEY_DOWN, COM_ANY | COM_LAST | KEY_UP, KEY_KICK } ;
static Uint16 cmd_236k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_632k[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_63214pk[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_BUTTON } ;
static Uint16 cmd_6463214k[] = { KEY_FORWARD, KEY_BACK, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_64632k[] = { KEY_FORWARD, KEY_BACK, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_63214k_tbl[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_632146p_tbl[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_632146k_tbl[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_1632143p_tbl[] = { KEY_DOWN | KEY_BACK, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_2363214p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_2363214k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_2141236p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_21416p_tbl[] = { KEY_DOWN, KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_2141236k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_2369k[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, COM_LAST | KEY_UP | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_2369p[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, COM_LAST | KEY_UP | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_236236s[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD } ;
static Uint16 cmd_236s_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD } ;
static Uint16 cmd_214s_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK } ;
static Uint16 cmd_412p_tbl[] = { KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_DOWN, KEY_PUNCH } ;
static Uint16 cmd_412k[] = { KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_DOWN, KEY_KICK } ;
static Uint16 cmd_623p_tbl[] = { KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_623k_tbl[] = { KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_421p_tbl[] = { KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_421k_tbl[] = { KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_1236p[] = { KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_41236p_tbl[] = { KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_41236k_tbl[] = { KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_641236p_tbl[] = { KEY_FORWARD, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_641236k[] = { KEY_FORWARD, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_1239p_tbl[] = { KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_UP | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_63214p_tbl[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_214p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_214k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_214214p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_214214k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_21416k_tbl[] = { KEY_DOWN, KEY_BACK, KEY_DOWN | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_23623k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_236236k_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_KICK } ;
static Uint16 cmd_236236p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_23623p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_4123641236p[] = { KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
static Uint16 cmd_632163214p_tbl[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_PUNCH } ;
static Uint16 cmd_632163214k_tbl[] = { KEY_FORWARD, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_DOWN | KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_BACK, COM_LAST | KEY_BACK, KEY_KICK } ;
static Uint16 cmd_623pks[] = { KEY_FORWARD, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_FORWARD, COM_ALL | KEY_BUTTON } ;
static Uint16 cmd_421pks[] = { KEY_BACK, KEY_DOWN, COM_LAST | KEY_DOWN | KEY_BACK, COM_ALL | KEY_BUTTON } ;
static Uint16 rapid_p_tbl[] = { KEY_PUNCH, 16, 4, 14, 4, 12, 4 } ;
static Uint16 rapid_k_tbl[] = { KEY_KICK, 16, 4, 14, 4, 12, 4 } ;
static Uint16 round1_p_tbl[] = { 2, KEY_PUNCH } ;
static Uint16 round2_p_tbl[] = { 6, KEY_PUNCH } ;
static Uint16 round2_k_tbl[] = { 6, KEY_KICK } ;
static Uint16 round1_k_tbl[] = { 2, KEY_KICK } ;
static Uint16 cmd_360pk[] = { 2, KEY_BUTTON } ;

/* the stick's four ways in turning order: up, forward, down, back */
static Uint16 rnd_check_tbl[4] = { KEY_UP, KEY_FORWARD, KEY_DOWN, KEY_BACK } ;

/* each side's mashing, of the heavy buttons and of the light */
static RENDA_WORK renda_w[2][2] ;

/****************************************************************/
/*			The dashes and the super jump: the stick tapped		*/
/*			twice one way, and down then up						*/
/****************************************************************/
int fdash_check( PLAYER_WORK *w )
{
	return dash_check( w, &w->sys_com_w[0], KEY_FORWARD ) ;
}

/*==============================================================*/
int bdash_check( PLAYER_WORK *w )
{
	return dash_check( w, &w->sys_com_w[1], KEY_BACK ) ;
}

/*==============================================================*/
int sjump_check( PLAYER_WORK *w )
{
	return button0_check( w, &w->sys_com_w[2], btn_28_tbl ) ;
}

/*==============================================================*/
int com_22( PLAYER_WORK *w )
{
	return dash_check( w, &w->sys_com_w[3], KEY_DOWN ) ;
}

/*==============================================================*/
int com_88( PLAYER_WORK *w )
{
	return dash_check( w, &w->sys_com_w[4], KEY_UP ) ;
}

/*==============================================================*/
int btn_aa6cd_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return button1_check( w, cw, btn_aa6cd_tbl ) ;
}

#if defined( HOST_PORT ) && defined( TARGET_DC )
/*==============================================================*/
/*	Whether w has that command and only its last button is left	*/
/*==============================================================*/
int btn_aa6cd_due( PLAYER_WORK *w )
{
	COM_WORK *cw ;

	switch( w->pl_type ){	/* where each keeps it (its btn_aa6cd_check) */
	case PL_AKUMA :
	case PL_SHIN_GOUKI :
		cw = &w->com_w[11] ;
		break ;
	case PL_MORRIGAN :
		cw = &w->com_w[6] ;
		break ;
	case PL_EVIL_RYU :
		cw = &w->com_w[7] ;
		break ;
	case PL_GOD_RUGAL :
		cw = &w->com_w[12] ;
		break ;
	default :
		return 0 ;
	}
	return cw->pl_check_no == 1 && ( btn_aa6cd_tbl[cw->pl_check_ptr] & COM_LAST ) ;
}
#endif

/*==============================================================*/
int com_6hplp66( PLAYER_WORK *w, COM_WORK *cw )
{
	return button1_check( w, cw, cmd_6hplp66 ) ;
}

/****************************************************************/
/*			Buttons pressed together							*/
/****************************************************************/
int cmd_PP_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[5] ;

	if( ( w->pl_sw_buff.trg & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_KK_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[6] ;

	if( ( w->pl_sw_buff.trg & ( KEY_LK | KEY_MK ) ) == ( KEY_LK | KEY_MK ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_LK | KEY_HK ) ) == ( KEY_LK | KEY_HK ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_MK | KEY_HK ) ) == ( KEY_MK | KEY_HK ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_PPP_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[7] ;

	if( ( w->pl_sw_buff.trg & ( KEY_LP | KEY_MP ) ) == ( KEY_LP | KEY_MP ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_LP | KEY_HP ) ) == ( KEY_LP | KEY_HP ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_MP | KEY_HP ) ) == ( KEY_MP | KEY_HP ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_KKK_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[8] ;

	if( ( w->pl_sw_buff.trg & ( KEY_LK | KEY_MK ) ) == ( KEY_LK | KEY_MK ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_LK | KEY_HK ) ) == ( KEY_LK | KEY_HK ) ) cw->pl_check_ok = 2 ;
	else if( ( w->pl_sw_buff.trg & ( KEY_MK | KEY_HK ) ) == ( KEY_MK | KEY_HK ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_LL_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[9] ;

	if( ( ( w->pl_sw_buff.on | w->pl_sw_buff.on1 ) & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_MM_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[10] ;

	if( ( ( w->pl_sw_buff.on | w->pl_sw_buff.on1 ) & ( KEY_MP | KEY_MK ) ) == ( KEY_MP | KEY_MK ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_HH_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[11] ;

	if( ( ( w->pl_sw_buff.on | w->pl_sw_buff.on1 ) & ( KEY_HP | KEY_HK ) ) == ( KEY_HP | KEY_HK ) ) cw->pl_check_ok = 2 ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_gc_check( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	/* the training's setting for the side: always, or now and then */
	switch( Sys->guard_type[w->pl_id] ){
	case 9 :
		w->gc_1st ++ ;
		if( w->gc_1st == 2 && ( Rnd() & 1 ) ) return 1 ;
		break ;
	case 8 :
		return 1 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 6 :
	case 7 :
	case 10 :
	case 11 :
	case 12 :
	case 13 :
		break ;
	}
#endif
#ifdef CVS2_REV2
	if( w->pl_enemy_flag ) return 0 ;
#endif
	if( ( w->pl_sp_buff.new & KEY_LEVER ) == KEY_FORWARD ){
		if( ( ( w->pl_sw_buff.on | w->pl_sw_buff.on1 ) & ( KEY_MP | KEY_MK ) ) == ( KEY_MP | KEY_MK ) ) return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
int cmd_gc_r_check( PLAYER_WORK *w )
{
#ifdef TARGET_DC
	switch( Sys->guard_type[w->pl_id] ){
	case 12 :
		w->gc_1st ++ ;
		if( w->gc_1st == 2 && ( Rnd() & 1 ) ) return 1 ;
		break ;
	case 10 :
	case 11 :
		return 1 ;
	case 0 :
	case 1 :
	case 2 :
	case 3 :
	case 4 :
	case 5 :
	case 6 :
	case 7 :
	case 8 :
	case 9 :
	case 13 :
		break ;
	}
#endif
#ifdef CVS2_REV2
	if( w->pl_enemy_flag == 0 ){
		if( ( ( w->pl_sw_buff.on | w->pl_sw_buff.on1 ) & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) && !( w->pl_sw_buff.new & ( KEY_UP | KEY_DOWN ) ) ) return 1 ;
	}
#else
	if( ( ( w->pl_sw_buff.on | w->pl_sw_buff.on1 ) & ( KEY_LP | KEY_LK ) ) == ( KEY_LP | KEY_LK ) && !( w->pl_sw_buff.new & ( KEY_UP | KEY_DOWN ) ) ) return 1 ;
#endif
	return 0 ;
}

/****************************************************************/
/*			The special moves' and super combos' commands		*/
/****************************************************************/
/*==============================================================*/
int cmd_16k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_16k_tbl ) ;
}

/*==============================================================*/
int cmd_28k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_28k_tbl ) ;
}

/*==============================================================*/
int cmd_22p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_22p_tbl ) ;
}

/*==============================================================*/
int cmd_22k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_22k_tbl ) ;
}

/*==============================================================*/
int com_2k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2k ) ;
}

/*==============================================================*/
int com_214pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214pk ) ;
}

/*==============================================================*/
int cmd_646p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_646p_tbl ) ;
}

/*==============================================================*/
int cmd_236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236p_tbl ) ;
}

#if defined( HOST_PORT ) && defined( TARGET_DC )
/* the same with any button, for the snapback's (pl_main.c) */
int cmd_236pk_check( PLAYER_WORK *w, COM_WORK *cw )
{
	static Uint16 cmd_236pk[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_BUTTON } ;

	return command_check( w, cw, cmd_236pk ) ;
}
#endif

/*==============================================================*/
int cmd_236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236k_tbl ) ;
}

/*==============================================================*/
int com_632k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632k ) ;
}

/*==============================================================*/
int com_63214pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_63214pk ) ;
}

/*==============================================================*/
int cmd_63214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_63214k_tbl ) ;
}

/*==============================================================*/
int cmd_632146p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632146p_tbl ) ;
}

/*==============================================================*/
int cmd_632146k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632146k_tbl ) ;
}

/*==============================================================*/
int cmd_1632143p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_1632143p_tbl ) ;
}

/*==============================================================*/
int cmd_2363214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2363214p_tbl ) ;
}

/*==============================================================*/
int cmd_2363214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2363214k_tbl ) ;
}

/*==============================================================*/
int cmd_2141236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2141236p_tbl ) ;
}

/*==============================================================*/
int cmd_21416p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_21416p_tbl ) ;
}

/*==============================================================*/
int cmd_2141236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2141236k_tbl ) ;
}

/*==============================================================*/
int com_2369k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2369k ) ;
}

/*==============================================================*/
int com_2369p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_2369p ) ;
}

/*==============================================================*/
int com_1236p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_1236p ) ;
}

/*==============================================================*/
int com_6463214k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_6463214k ) ;
}

/*==============================================================*/
int com_64632k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_64632k ) ;
}

/*==============================================================*/
int cmd_41236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_41236p_tbl ) ;
}

/*==============================================================*/
int cmd_41236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_41236k_tbl ) ;
}

/*==============================================================*/
int cmd_641236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_641236p_tbl ) ;
}

/*==============================================================*/
int com_641236p2( PLAYER_WORK *w, COM_WORK *cw )
{
	return cmd_641236p_check( w, cw ) ;
}

/*==============================================================*/
int com_641236k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_641236k ) ;
}

/*==============================================================*/
int cmd_1239p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_1239p_tbl ) ;
}

/*==============================================================*/
int com_4123641236p( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_4123641236p ) ;
}

/*==============================================================*/
int cmd_63214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_63214p_tbl ) ;
}

/*==============================================================*/
int cmd_623p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_623p_tbl ) ;
}

/*==============================================================*/
int cmd_623k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_623k_tbl ) ;
}

/*==============================================================*/
int cmd_421p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_421p_tbl ) ;
}

/*==============================================================*/
int cmd_421k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_421k_tbl ) ;
}

/*==============================================================*/
int cmd_214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214p_tbl ) ;
}

/*==============================================================*/
int cmd_214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214k_tbl ) ;
}

/*==============================================================*/
int cmd_412p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_412p_tbl ) ;
}

/*==============================================================*/
int com_412k( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_412k ) ;
}

/*==============================================================*/
int cmd_214214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214214p_tbl ) ;
}

/*==============================================================*/
int cmd_214214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_214214k_tbl ) ;
}

/*==============================================================*/
int cmd_21416k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_21416k_tbl ) ;
}

/*==============================================================*/
int cmd_23623k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_23623k_tbl ) ;
}

/*==============================================================*/
int cmd_236236p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236236p_tbl ) ;
}

/*==============================================================*/
int cmd_236236k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_236236k_tbl ) ;
}

/*==============================================================*/
int cmd_23623p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_23623p_tbl ) ;
}

/*==============================================================*/
int cmd_6321463214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return cmd_632163214p_check( w, cw ) ;
}

/*==============================================================*/
int cmd_6321463214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return cmd_632163214k_check( w, cw ) ;
}

/*==============================================================*/
int cmd_632163214p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632163214p_tbl ) ;
}

/*==============================================================*/
int cmd_632163214k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_632163214k_tbl ) ;
}

/*==============================================================*/
int com_623pks( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_623pks ) ;
}

/*==============================================================*/
int com_421pks( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_check( w, cw, cmd_421pks ) ;
}

/*==============================================================*/
int round1_p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return round_check( w, cw, round1_p_tbl ) ;
}

/*==============================================================*/
int round2_p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return round_check( w, cw, round2_p_tbl ) ;
}

/*==============================================================*/
int round2_k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return round_check( w, cw, round2_k_tbl ) ;
}

/*==============================================================*/
int round1_k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return round_check( w, cw, round1_k_tbl ) ;
}

/*==============================================================*/
int com_360pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return round_check( w, cw, cmd_360pk ) ;
}

/*==============================================================*/
int chg_46p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_46p_tbl ) ;
}

/*==============================================================*/
int chg_43p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_43p_tbl ) ;
}

/*==============================================================*/
int chg_46k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_46k_tbl ) ;
}

/*==============================================================*/
int chg_16k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_16k_tbl ) ;
}

/*==============================================================*/
int com_tame16p( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, cmd_tame16p ) ;
}

/*==============================================================*/
int chg_43k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_43k_tbl ) ;
}

/*==============================================================*/
int chg_28p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_28p_tbl ) ;
}

/*==============================================================*/
int chg_28k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, cmd_tame28k ) ;
}

/*==============================================================*/
int chg_4646p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_4646p_tbl ) ;
}

/*==============================================================*/
int chg_4646k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_4646k_tbl ) ;
}

/*==============================================================*/
int com_tame4646pk( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, cmd_tame4646pk ) ;
}

/*==============================================================*/
int chg_1318k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_1318k_tbl ) ;
}

/*==============================================================*/
int chg_1318p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return charge_check( w, cw, chg_1318p_tbl ) ;
}

/*==============================================================*/
int com_tame4646p2( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame2_ck( w, cw, chg_4646p_tbl ) ;
}

/*==============================================================*/
int com_tame4646k2( PLAYER_WORK *w, COM_WORK *cw )
{
	return com_tame2_ck( w, cw, chg_4646k_tbl ) ;
}

/*==============================================================*/
int rapid_p_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return rapid_check( w, cw, rapid_p_tbl ) ;
}

/*==============================================================*/
int rapid_k_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return rapid_check( w, cw, rapid_k_tbl ) ;
}

/*==============================================================*/
int com_hold_lp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lp ) ;
}

/*==============================================================*/
int com_hold_hp( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_hp ) ;
}

/*==============================================================*/
int com_hold_p( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_p ) ;
}

/*==============================================================*/
int com_hold_lk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_lk ) ;
}

/*==============================================================*/
int com_hold_hk( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_hk ) ;
}

/*==============================================================*/
int schg_LMP_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, schg_LMP_tbl ) ;
}

/*==============================================================*/
int schg_LHP_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, schg_LHP_tbl ) ;
}

/*==============================================================*/
int schg_MHP_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, schg_MHP_tbl ) ;
}

/*==============================================================*/
int schg_LMK_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, schg_LMK_tbl ) ;
}

/*==============================================================*/
int schg_LHK_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, schg_LHK_tbl ) ;
}

/*==============================================================*/
int schg_MHK_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, schg_MHK_tbl ) ;
}

/*==============================================================*/
int com_hold_k( PLAYER_WORK *w, COM_WORK *cw )
{
	return shotchg_check( w, cw, cmd_hold_k ) ;
}

/*==============================================================*/
int cmd_start_check( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->sys_com_w[12] ;

#ifdef TARGET_DC
	if( ( w->pl_sp_buff.on & KEY_START ) && ( w->pl_sp_buff.new & KEY_LK ) ) cw->pl_check_ok = 2 ;	/* with the light kick held */
#else
	if( w->pl_sp_buff.on & KEY_START ) cw->pl_check_ok = 2 ;
#endif
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return 0 ;
}

/*==============================================================*/
int cmd_236236s_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_st_check( w, cw, cmd_236236s ) ;
}

/*==============================================================*/
int cmd_236s_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_st_check( w, cw, cmd_236s_tbl ) ;
}

/*==============================================================*/
int cmd_214s_check( PLAYER_WORK *w, COM_WORK *cw )
{
	return command_st_check( w, cw, cmd_214s_tbl ) ;
}

/****************************************************************/
/*			Motions: the stick's ways in time, then the			*/
/*			buttons												*/
/****************************************************************/
static int command_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *cmd_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		cmd_ck_init, cmd_ck_move, cmd_ck_shot,
	} ;

	if( w->blocking_now ) pl_com_clr( cw ) ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return cmd_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int cmd_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 tbl_buff, lev ;

	cw->pl_check_ptr = 0 ;
	lev = w->pl_sp_buff.new & KEY_LEVER ;
	tbl_buff = com_tbl[0] ;
	if( cw->pl_sw_flag && ( w->routine_0 != 1 || w->routine_2 == 7 || w->routine_2 == 8 ) ) lev = w->pl_sw_buff.new & KEY_LEVER ;
	if( ( tbl_buff & KEY_LEVER ) != lev ) return check_reset( cw ) ;
	else {
		cw->pl_check_no ++ ;
		if( !( tbl_buff & COM_LAST ) ) return cmd_check_next( cw ) ;
		else {
			cw->pl_check_no ++ ;
			cmd_check_next( cw ) ;
			return cmd_ck_shot( w, cw, com_tbl ) ;
		}
	}
}

/*==============================================================*/
static int cmd_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 tbl_buff, lev ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	tbl_buff = com_tbl[cw->pl_check_ptr] ;
	lev = w->pl_sp_buff.new & KEY_LEVER ;
	if( cw->pl_sw_flag && ( w->routine_0 != 1 || w->routine_2 == 7 || w->routine_2 == 8 ) ) lev = w->pl_sw_buff.new & KEY_LEVER ;
	if( ( tbl_buff & KEY_LEVER ) != ( lev & KEY_LEVER ) ) return check_until( cw ) ;
	else if( !( tbl_buff & COM_LAST ) ) return cmd_check_next( cw ) ;
	else {
		cw->pl_check_no ++ ;
		cmd_check_next( cw ) ;
		return cmd_ck_shot( w, cw, com_tbl ) ;
	}
}

/*==============================================================*/
static int cmd_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 tbl_buff, lev ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	tbl_buff = com_tbl[cw->pl_check_ptr] ;
	if( w->oricom_flag == 0 ) lev = w->pl_sp_buff.trg & KEY_BUTTON ;
	else lev = w->pl_sp_buff.on & KEY_BUTTON ;
	if( tbl_buff & COM_PK ){
		if( ( ( lev & KEY_KICK ) >> 3 ) & lev & KEY_PUNCH ) goto ok ;
		return check_until( cw ) ;
	} else if( tbl_buff & COM_ALL ){
		if( tbl_buff & lev ){
			if( ( tbl_buff & KEY_PUNCH ) == KEY_PUNCH && ( lev & KEY_PUNCH ) == KEY_PUNCH ) return check_ok( cw, lev ) ;
			if( ( tbl_buff & KEY_KICK ) == KEY_KICK && ( lev & KEY_KICK ) == KEY_KICK ) return check_ok( cw, lev ) ;
		}
	} else if( tbl_buff & lev ){
	ok :
		return check_ok( cw, lev ) ;
	}
	return check_until( cw ) ;
}

/****************************************************************/
/*			Charges: a way held, then the others and the		*/
/*			buttons												*/
/****************************************************************/
static int charge_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *chg_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		chg_ck_init, chg_ck_move, chg_ck_wait, chg_ck_levr, chg_ck_shot,
	} ;

	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	if( w->routine_1 == 0 ){
		if( w->routine_2 == 13 || w->routine_2 == 18 ) cw->pl_check_timer ++ ;
	}
	return chg_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int chg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	cw->pl_check_ptr = 0 ;
	cw->pl_check_no ++ ;
	if( w->oricom_flag == 0 ) cw->pl_check_timer = com_tbl[0] ;
	else cw->pl_check_timer = 1 ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
	{
		extern int assist_is( PLAYER_WORK *w ) ;	/* pl_main.c */

		if( assist_is( w ) ) cw->pl_check_timer = 1 ;	/* an assist's is charged as it lands, as Marvel vs. Capcom 2's */
	}
#endif
	return chg_ck_move( w, cw, com_tbl ) ;
}

/*==============================================================*/
static int chg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 c, lev ;

	c = com_tbl[1] ;
	lev = w->pl_sp_buff.new & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) != ( lev & KEY_LEVER ) ) return check_reset( cw ) ;
	} else if( !( c & lev ) ) return check_reset( cw ) ;
	if( -- cw->pl_check_timer == 0 ){
		cw->pl_check_no ++ ;
		cw->pl_check_ptr ++ ;
	}
	return check_until( cw ) ;
}

/*==============================================================*/
static int chg_ck_wait( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 c, lev ;

	c = com_tbl[1] ;
	lev = w->pl_sp_buff.new & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) == ( lev & KEY_LEVER ) ) return check_until( cw ) ;
	} else if( c & lev ) return check_until( cw ) ;
	cw->pl_check_no ++ ;
	cmd_check_next( cw ) ;
	return chg_ck_levr( w, cw, com_tbl ) ;
}

/*==============================================================*/
static int chg_ck_levr( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 c, lev ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	c = com_tbl[cw->pl_check_ptr] ;
	lev = w->pl_sp_buff.new & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) != ( lev & KEY_LEVER ) ) return check_until( cw ) ;
	} else if( !( c & lev ) ) return check_until( cw ) ;
	if( !( c & COM_LAST ) ) return cmd_check_next( cw ) ;
	else {
		cw->pl_check_no ++ ;
		cw->pl_check_ptr ++ ;
		cw->pl_check_timer = 12 ;
		return chg_ck_shot( w, cw, com_tbl ) ;
	}
}

/*==============================================================*/
static int chg_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 tbl_buff, lev ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	tbl_buff = com_tbl[cw->pl_check_ptr] ;
	if( w->oricom_flag == 0 ) lev = w->pl_sp_buff.trg & KEY_BUTTON ;
	else lev = w->pl_sp_buff.on & KEY_BUTTON ;
	if( tbl_buff & lev ){
		if( lev & KEY_BUTTON ) return check_ok( cw, lev ) ;
	} else return check_until( cw ) ;
	return 0 ;
}

/****************************************************************/
/*			Charges whose last way is held with the buttons		*/
/****************************************************************/
static int com_tame2_ck( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *com_tame2_jmp[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		chg_ck_init, chg_ck_move, chg_ck_wait, com_tame2_lever, com_tame2_sw,
	} ;

	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	if( w->routine_1 == 0 ){
		if( w->routine_2 == 13 || w->routine_2 == 18 ) cw->pl_check_timer ++ ;
	}
	return com_tame2_jmp[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int com_tame2_lever( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	c = com[cw->pl_check_ptr] ;
	lever = w->pl_sp_buff.new & KEY_LEVER ;
	if( !( c & COM_ANY ) ){
		if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return check_until( cw ) ;
	} else if( !( c & lever ) ) return check_until( cw ) ;
	if( !( c & COM_LAST ) ) return cmd_check_next( cw ) ;
	else {
		cw->pl_check_no ++ ;
		cw->pl_check_ptr ++ ;
		cw->pl_check_timer = 12 ;
		return com_tame2_sw( w, cw, com ) ;
	}
}

/*==============================================================*/
static int com_tame2_sw( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever, sw ;

	c = com[cw->pl_check_ptr - 1] ;
	lever = w->pl_sp_buff.new & KEY_LEVER ;
	if( !( c & lever ) ) return check_reset( cw ) ;
	c = com[cw->pl_check_ptr] ;
	if( w->oricom_flag == 0 ) sw = w->pl_sp_buff.trg & KEY_BUTTON ;
	else sw = w->pl_sp_buff.on & KEY_BUTTON ;
	if( c & sw ){
		if( sw & KEY_BUTTON ) return check_ok( cw, sw ) ;
	} else return check_until( cw ) ;
	return 0 ;
}

/****************************************************************/
/*			Turns of the stick, com[0] quarter turns either		*/
/*			way, then the buttons								*/
/****************************************************************/
static int round_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *rnd_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		rnd_ck_init, rnd_ck_lev0, rnd_ck_lev1, rnd_ck_lev2, rnd_ck_shot,
	} ;

	if( w->blocking_now ) pl_com_clr( cw ) ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return rnd_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int rnd_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 lever ;

	lever = w->pl_io_buff.new & KEY_LEVER ;
	if( lever == 0 ) return check_reset( cw ) ;
	else {
		cw->pl_check_no ++ ;
		cw->pl_check_cnt = com_tbl[0] ;
		if( lever == 1 ) cw->pl_check_ptr = 0 ;
		else if( lever == 4 ) cw->pl_check_ptr = 1 ;
		else if( lever == 2 ) cw->pl_check_ptr = 2 ;
		else if( lever == 8 ) cw->pl_check_ptr = 3 ;
		else return check_reset( cw ) ;
		return rnd_check_next( cw ) ;
	}
}

/*==============================================================*/
static int rnd_ck_lev0( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 lev ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	else {
		lev = w->pl_io_buff.new & KEY_LEVER ;
		if( lev ){
			if( lev == rnd_check_tbl[( cw->pl_check_ptr + 1 ) & 3] ){
				cw->pl_check_no ++ ;
				cw->pl_check_cnt -- ;
				cw->pl_check_dir = 1 ;
				cw->pl_check_ptr = cw->pl_check_ptr + 1 ;
			} else if( lev == rnd_check_tbl[( cw->pl_check_ptr - 1 ) & 3] ){
				cw->pl_check_no ++ ;
				cw->pl_check_cnt -- ;
				cw->pl_check_dir = -1 ;
				cw->pl_check_ptr = cw->pl_check_ptr - 1 ;
			} else return check_until( cw ) ;
			cw->pl_check_ptr &= 3 ;
			cw->pl_check_timer = 12 ;
		}
		return check_until( cw ) ;
	}
}

/*==============================================================*/
static int rnd_ck_lev1( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 lev ;
	Sint16 rnd_ck_buff ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	else {
		lev = w->pl_io_buff.new & KEY_LEVER ;
		if( lev ){
			rnd_ck_buff = ( cw->pl_check_ptr + cw->pl_check_dir ) & 3 ;
			if( lev == rnd_check_tbl[rnd_ck_buff] ){
				if( -- cw->pl_check_cnt == 0 ) cw->pl_check_no ++ ;
				cw->pl_check_ptr = rnd_ck_buff ;
				return rnd_check_next( cw ) ;
			}
		}
		return check_until( cw ) ;
	}
}

/*==============================================================*/
static int rnd_ck_lev2( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 lev ;
	Sint16 i ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	lev = w->pl_io_buff.new & KEY_LEVER ;
	if( lev ){
		i = ( cw->pl_check_ptr + cw->pl_check_dir ) & 3 ;
		if( lev == rnd_check_tbl[i] ){
			cw->pl_check_no ++ ;
			rnd_check_next( cw ) ;
			return rnd_ck_shot( w, cw, com_tbl ) ;
		}
	}
	return check_until( cw ) ;
}

/*==============================================================*/
static int rnd_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 lev, c ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	else {
		if( w->oricom_flag == 0 ) lev = w->pl_sp_buff.trg & KEY_BUTTON ;
		else lev = w->pl_sp_buff.on & KEY_BUTTON ;
		c = com_tbl[1] & KEY_BUTTON ;
		if( !( lev & c ) ) return check_until( cw ) ;
		return check_ok( cw, lev ) ;
	}
}

/****************************************************************/
/*			Motions with the start button						*/
/****************************************************************/
static int command_st_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *cmd_st_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		cmd_ck_init, cmd_st_ck_move, cmd_st_ck_shot,
	} ;

	if( w->blocking_now ) pl_com_clr( cw ) ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return cmd_st_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int cmd_st_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 c, lever ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	c = com[cw->pl_check_ptr] ;
	lever = w->pl_sp_buff.new & KEY_LEVER ;
	if( cw->pl_sw_flag && ( w->routine_0 != 1 || w->routine_2 == 7 || w->routine_2 == 8 ) ) lever = w->pl_sw_buff.new & KEY_LEVER ;
	if( ( c & KEY_LEVER ) != ( lever & KEY_LEVER ) ) return check_until( cw ) ;
	else if( !( c & COM_LAST ) ) return cmd_check_next( cw ) ;
	else {
		cw->pl_check_no ++ ;
		cmd_check_next( cw ) ;
		return cmd_st_ck_shot( w, cw, com ) ;
	}
}

/*==============================================================*/
static int cmd_st_ck_shot( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	Uint16 sw ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	else {
		if( w->oricom_flag == 0 ) sw = w->pl_sw_buff.trg ;
		else sw = w->pl_sw_buff.on ;
#ifdef TARGET_DC
		if( ( sw & KEY_START ) && ( w->pl_sw_buff.new & KEY_LK ) ) return check_ok( cw, sw ) ;
#else
		if( sw & KEY_START ) return check_ok( cw, sw ) ;
#endif
		return check_until( cw ) ;
	}
}

/****************************************************************/
/*			Dashes: the way, the stick back to the middle,		*/
/*			and the way again									*/
/****************************************************************/
static int dash_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	static int ( *dash_check_tbl[] )() = {
		dash_ck_init, dash_ck_move, dash_ck_move2, dash_ck_exit,
	} ;

	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return dash_check_tbl[cw->pl_check_no]( w, cw, sw ) ;
}

/*==============================================================*/
static int dash_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	if( !( w->pl_sp_buff.new & KEY_LEVER ) ) return dash_check_next( cw ) ;
	return check_reset( cw ) ;
}

/*==============================================================*/
static int dash_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 lev )
{
	if( w->pl_sp_buff.new & KEY_LEVER ){
		if( ( w->pl_sp_buff.new & KEY_LEVER ) == lev ) return dash_check_next( cw ) ;
		return check_reset( cw ) ;
	}
	return check_until( cw ) ;
}

/*==============================================================*/
static int dash_ck_move2( PLAYER_WORK *w, COM_WORK *cw, Uint16 sw )
{
	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	if( !( w->pl_sp_buff.new & KEY_LEVER ) ) return dash_check_next( cw ) ;
	return check_until( cw ) ;
}

/*==============================================================*/
static int dash_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 lev )
{
	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	else if( w->pl_sp_buff.new & KEY_LEVER ){
		if( ( w->pl_sp_buff.new & KEY_LEVER ) == lev ) return check_ok( cw, lev ) ;
		return check_reset( cw ) ;
	}
	return check_until( cw ) ;
}

/****************************************************************/
/*			Mashing: a heavy or a light button pressed fast		*/
/****************************************************************/
static int rapid_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *rapid_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		rapid_ck_init, rapid_ck_move,
	} ;

	if( w->blocking_now ) pl_com_clr( cw ) ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return rapid_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int rapid_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	cw->pl_check_no ++ ;
	cw->pl_check_ptr = 1 ;
	cw->pl_check_dir = 0 ;
	cw->pl_check_timer = 1 ;
	cw->pl_sw_flag = 0 ;
	return rapid_ck_move( w, cw, com_tbl ) ;
}

/*==============================================================*/
static int rapid_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Sint16 lev ;

	lev = w->pl_sw_buff.trg ;
	renda_w[w->pl_id][0].sw = w->pl_sw_buff.on ;
	renda_w[w->pl_id][0].mask = com_tbl[0] ;
	renda_w[w->pl_id][0].time = com_tbl[3] ;
	renda_w[w->pl_id][0].max = com_tbl[4] ;
	renda_w[w->pl_id][0].timer = &cw->pl_check_timer ;
	renda_w[w->pl_id][0].cnt = &cw->pl_sw_flag ;
	if( ( com_tbl[0] & ( KEY_HP | KEY_HK ) ) && rapid_ck_sub( &renda_w[w->pl_id][0] ) == 1 ) return check_ok( cw, lev ) ;
	renda_w[w->pl_id][1].sw = w->pl_sw_buff.on ;
	renda_w[w->pl_id][1].mask = com_tbl[0] ;
	renda_w[w->pl_id][1].time = com_tbl[1] ;
	renda_w[w->pl_id][1].max = com_tbl[2] ;
	renda_w[w->pl_id][1].timer = &cw->pl_check_ptr ;
	renda_w[w->pl_id][1].cnt = &cw->pl_check_dir ;
	if( ( com_tbl[0] & ( KEY_LP | KEY_LK ) ) && rapid_ck_sub( &renda_w[w->pl_id][1] ) == 1 ) return check_ok( cw, lev ) ;
	return 0 ;
}

/*==============================================================*/
static int rapid_ck_sub( RENDA_WORK *rw )
{
	if( rw->sw & rw->mask ){
		*rw->timer = rw->time ;
		( *rw->cnt ) ++ ;
		if( *rw->cnt > rw->max ){
			*rw->cnt = rw->max ;
			return 1 ;
		}
		return 0 ;
	} else {
		( *rw->timer ) -- ;
		if( *rw->timer == 0 ){
			*rw->timer = rw->time ;
			*rw->cnt = 0 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			The super jump: the stick's ways with the buttons	*/
/*			pressed												*/
/****************************************************************/
static int button0_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *button0_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		button0_ck_init, button0_ck_move,
	} ;

	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return button0_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int button0_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 c ;

	cw->pl_check_ptr = 0 ;
	c = com_tbl[0] ;
	if( !( w->pl_sp_buff.on & c & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_reset( cw ) ;
	else if( c & COM_ANY ){
		cw->pl_check_no ++ ;
		return btn_ck_ok_ck( cw, c ) ;
	} else if( ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) != ( c & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_reset( cw ) ;
	else {
		cw->pl_check_no ++ ;
		return btn_ck_ok_ck( cw, c ) ;
	}
}

/*==============================================================*/
static int btn_ck_ok_ck( COM_WORK *cw, Uint16 c )
{
	if( c & COM_LAST ) return btn_check_ok( cw ) ;
	return btn_check_next( cw ) ;
}

/*==============================================================*/
static int button0_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 tbl_buff ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	tbl_buff = com_tbl[cw->pl_check_ptr] ;
	if( !( w->pl_sp_buff.trg & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_until( cw ) ;
	else if( tbl_buff & COM_ANY ){
		if( !( w->pl_sp_buff.trg & tbl_buff & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_until( cw ) ;
	} else {
		if( !( w->pl_sp_buff.trg & tbl_buff & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_reset( cw ) ;
		else if( ( w->pl_sp_buff.new & ( KEY_LEVER | KEY_BUTTON ) ) != ( tbl_buff & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_reset( cw ) ;
	}
	return btn_ck_ok_ck( cw, tbl_buff ) ;
}

/****************************************************************/
/*			Sequences: the stick and buttons pressed in turn	*/
/****************************************************************/
static int button1_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *button1_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		button1_ck_init, button1_ck_move,
	} ;

	if( w->blocking_now ) pl_com_clr( cw ) ;
	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return button1_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int button1_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 c ;

	cw->pl_check_ptr = 0 ;
	c = com_tbl[cw->pl_check_ptr] ;
	if( !( w->pl_sp_buff.on & c & ( KEY_LEVER | KEY_BUTTON ) ) ) return check_reset( cw ) ;
	else {
		cw->pl_check_no ++ ;
		return btn_ck_ok_ck( cw, c ) ;
	}
}

/*==============================================================*/
static int button1_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com_tbl )
{
	Uint16 c ;
	Uint16 sw ;

	if( -- cw->pl_check_timer == 0 ) return check_reset( cw ) ;
	c = com_tbl[cw->pl_check_ptr] ;
	sw = w->pl_sp_buff.on ;
	if( ( sw & ( KEY_LEVER | KEY_BUTTON ) ) == ( c & ( KEY_LEVER | KEY_BUTTON ) ) ) return btn_ck_ok_ck( cw, c ) ;
	return check_until( cw ) ;
}

/****************************************************************/
/*			Buttons held: the level by the frames held			*/
/****************************************************************/
static int shotchg_check( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	static int ( *schg_check_tbl[] )( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com ) = {
		schg_ck_init, schg_ck_move, schg_ck_exit,
	} ;

	if( cw->pl_check_ok && w->routine_2 != 13 && -- cw->pl_check_ok ) return 1 ;
	return schg_check_tbl[cw->pl_check_no]( w, cw, com ) ;
}

/*==============================================================*/
static int schg_ck_init( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	if( ( w->pl_sp_buff.new & com[0] & KEY_BUTTON ) != com[0] ){
		check_reset( cw ) ;
		return 0 ;
	} else {
		cw->pl_check_no ++ ;
		cw->pl_check_timer = 60 ;
		if( w->oricom_flag ) cw->pl_check_timer /= 2 ;
		cw->pl_check_cnt = 0 ;
		check_until( cw ) ;
	}
	return 0 ;
}

/*==============================================================*/
static int schg_ck_move( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	if( ( w->pl_sp_buff.new & com[0] & KEY_BUTTON ) != com[0] ) check_reset( cw ) ;
	else {
		cw->pl_check_cnt ++ ;
		if( -- cw->pl_check_timer == 0 ) cw->pl_check_no ++ ;
		check_until( cw ) ;
	}
	return 0 ;
}

/*==============================================================*/
static int schg_ck_exit( PLAYER_WORK *w, COM_WORK *cw, Uint16 *com )
{
	if( ( w->pl_sp_buff.new & com[0] & KEY_BUTTON ) != com[0] ) return schg_check_ok( w, cw ) ;
	if( cw->pl_check_cnt != 0x8000 ) cw->pl_check_cnt ++ ;
	check_until( cw ) ;
	return 0 ;
}

/****************************************************************/
/*			A command's steps								*/
/****************************************************************/
static int dash_check_next( COM_WORK *cw )
{
	cw->pl_check_no ++ ;
	cw->pl_check_timer = 10 ;
	return check_until( cw ) ;
}

/*==============================================================*/
static int cmd_check_next( COM_WORK *cw )
{
	cw->pl_check_ptr ++ ;
	cw->pl_check_timer = 12 ;
	return check_until( cw ) ;
}

/*==============================================================*/
static int rnd_check_next( COM_WORK *cw )
{
	cw->pl_check_timer = 12 ;
	return check_until( cw ) ;
}

/*==============================================================*/
static int btn_check_next( COM_WORK *cw )
{
	cw->pl_check_ptr ++ ;
	cw->pl_check_timer = 12 ;
	return check_until( cw ) ;
}

/*==============================================================*/
static int check_reset( COM_WORK *cw )
{
	cw->pl_check_no = 0 ;
	return check_until( cw ) ;
}

/*==============================================================*/
static int check_until( COM_WORK *cw )
{
	cw->pl_sw_flag = 0 ;
	return 0 ;
}

/*==============================================================*/
static int check_ok( COM_WORK *cw, Sint16 sw )
{
	cw->pl_check_ok = 2 ;
	cw->pl_check_cnt = sw ;
	return 1 ;
}

/*==============================================================*/
static int btn_check_ok( COM_WORK *cw )
{
	cw->pl_check_ok = 2 ;
	return 1 ;
}

/*==============================================================*/
static int schg_check_ok( PLAYER_WORK *w, COM_WORK *cw )
{
	cw->pl_check_ok = 2 ;
	cw->pl_check_no = 0 ;
	if( w->oricom_flag ){
		if( cw->pl_check_cnt < 61 ){
			cw->pl_check_cnt = 0 ;
			return 1 ;
		} else if( cw->pl_check_cnt < 121 ){
			cw->pl_check_cnt = 0 ;
			return 2 ;
		} else if( cw->pl_check_cnt < 241 ){
			cw->pl_check_cnt = 0 ;
			return 3 ;
		} else if( cw->pl_check_cnt < 481 ){
			cw->pl_check_cnt = 0 ;
			return 4 ;
		} else if( cw->pl_check_cnt < 721 ){
			cw->pl_check_cnt = 0 ;
			return 5 ;
		} else if( cw->pl_check_cnt < 961 ){
			cw->pl_check_cnt = 0 ;
			return 6 ;
		} else if( cw->pl_check_cnt < 1201 ){
			cw->pl_check_cnt = 0 ;
			return 7 ;
		} else if( cw->pl_check_cnt < 1441 ){
			cw->pl_check_cnt = 0 ;
			return 8 ;
		} else if( cw->pl_check_cnt < 1681 ){
			cw->pl_check_cnt = 0 ;
			return 9 ;
		}
	} else {
		if( cw->pl_check_cnt < 121 ){
			cw->pl_check_cnt = 0 ;
			return 1 ;
		} else if( cw->pl_check_cnt < 241 ){
			cw->pl_check_cnt = 0 ;
			return 2 ;
		} else if( cw->pl_check_cnt < 481 ){
			cw->pl_check_cnt = 0 ;
			return 3 ;
		} else if( cw->pl_check_cnt < 961 ){
			cw->pl_check_cnt = 0 ;
			return 4 ;
		} else if( cw->pl_check_cnt < 1441 ){
			cw->pl_check_cnt = 0 ;
			return 5 ;
		} else if( cw->pl_check_cnt < 1921 ){
			cw->pl_check_cnt = 0 ;
			return 6 ;
		} else if( cw->pl_check_cnt < 2401 ){
			cw->pl_check_cnt = 0 ;
			return 7 ;
		} else if( cw->pl_check_cnt < 2881 ){
			cw->pl_check_cnt = 0 ;
			return 8 ;
		} else if( cw->pl_check_cnt < 3361 ){
			cw->pl_check_cnt = 0 ;
			return 9 ;
		}
	}
	cw->pl_check_cnt = 0 ;
	return 10 ;
}

/* The frame's late work: routines queued to run after the scene is drawn, and lines of text
   queued with GTrPrint and printed then. A second pair of queues works the same way. */
#include "scr.h"

#define TRANS_MAX	16	/* routines in a queue */
#define STR_MAX		128	/* lines of text */
#define STR2_MAX	48

/* the C library's */
#ifdef HOST_PORT
#include <stdarg.h>	/* a host passes the arguments as its own ABI says, not always on the stack */
#define VA_START( ap, last )	va_start( ap, last )
#else
typedef char *va_list ;
#endif
extern int vsprintf( char *s, const char *fmt, va_list ap ) ;

#ifndef HOST_PORT
/* the arguments after last, kept on the stack and four-byte aligned */
#define VA_START( ap, last )	( ( ap ) = ( Uint32 )( ( char * )&( last ) + sizeof( last ) ) % 4u \
	? ( char * )&( last ) + sizeof( last ) + ( 4u - sizeof( last ) % 4u ) \
	: ( char * )&( last ) + sizeof( last ) )
#endif

static int trans_cnt ;
static int str_cnt ;
static int str2_cnt ;
static int trans2_cnt ;
static MES_WORK str_buf[STR_MAX] ;
static MES_WORK str2_buf[STR2_MAX] ;
static void ( *trans_tbl[TRANS_MAX] )( void ) ;
static void ( *trans2_tbl[TRANS_MAX] )( void ) ;


/****************************************************************/
/*			Empty the queues									*/
/****************************************************************/
void GameTransReset( void )
{
	trans_cnt = 0 ;
	str_cnt = 0 ;
}

/****************************************************************/
/*			Queue a routine										*/
/****************************************************************/
void GameTransSet( void ( *func )( void ) )
{
	if( trans_cnt == TRANS_MAX ) return ;
	trans_tbl[trans_cnt] = func ;
	trans_cnt ++ ;
}

/****************************************************************/
/*			Queue a line of text								*/
/****************************************************************/
void GTrPrint( Sint16 cx, Sint16 cy, Sint32 pal, const char *fmt, ... )
{
	va_list ap ;
	MES_WORK *ptr ;
	char *cptr ;

	if( str_cnt == STR_MAX ) return ;
	VA_START( ap, fmt ) ;
	ptr = &str_buf[str_cnt] ;
	ptr->x = cx ;
	ptr->y = cy ;
	ptr->type = pal ;
	cptr = ptr->str ;
	cptr += vsprintf( ptr->str, fmt, ap ) ;
	*cptr = 0 ;
	str_cnt ++ ;
}

/****************************************************************/
/*			Run the queued routines, then print the queued		*/
/*			text												*/
/****************************************************************/
void GameTrans( void )
{
	int tmp ;
	MES_WORK *tbl ;
	void ( **fptr )( void ) ;

	tmp = trans_cnt ;
	fptr = trans_tbl ;
	while( tmp ){
		( *fptr )() ;
		tmp -- ;
		fptr ++ ;
	}
	mes_font_start() ;
	tmp = str_cnt ;
	tbl = str_buf ;
	while( tmp ){
		FontPut( tbl, 0.9f ) ;
		tmp -- ;
		tbl ++ ;
	}
	mes_font_end() ;
}

/****************************************************************/
/*			Empty the second queues								*/
/****************************************************************/
void SysTransReset2( void )
{
	trans2_cnt = 0 ;
	str2_cnt = 0 ;
}

/****************************************************************/
/*			Queue a routine on the second queue					*/
/****************************************************************/
void SysTransSet( void ( *func )( void ) )
{
	if( trans2_cnt == TRANS_MAX ) return ;
	trans2_tbl[trans2_cnt] = func ;
	trans2_cnt ++ ;
}

/****************************************************************/
/*			Queue a line of text on the second queue			*/
/****************************************************************/
void STrPrint2( Sint16 x, Sint16 y, Sint32 col, const char *fmt, ... )
{
	va_list ap ;
	MES_WORK *mes ;
	char *s ;

	if( str2_cnt == STR2_MAX ) return ;
	VA_START( ap, fmt ) ;
	mes = &str2_buf[str2_cnt] ;
	mes->x = x ;
	mes->y = y ;
	mes->type = col ;
	s = mes->str ;
	s += vsprintf( mes->str, fmt, ap ) ;
	*s = 0 ;
	str2_cnt ++ ;
}

/****************************************************************/
/*			Run the second queues								*/
/****************************************************************/
void SysTrans2( void )
{
	int i ;
	MES_WORK *mes ;
	void ( **func )( void ) ;

	i = trans2_cnt ;
	func = trans2_tbl ;
	while( i ){
		( *func )() ;
		i -- ;
		func ++ ;
	}
	mes_font_start() ;
	i = str2_cnt ;
	mes = str2_buf ;
	while( i ){
		FontPut( mes, 0.9f ) ;
		i -- ;
		mes ++ ;
	}
	mes_font_end() ;
}

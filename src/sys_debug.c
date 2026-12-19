/* The developers' switches: all cleared, and every check of one 0. Their menu is left out of the
   arcade's build. */
#include "work.h"

#define DBG_FLAG_MAX	56


/****************************************************************/
/*			All switches off									*/
/****************************************************************/
void softdip_init( void )
{
	int i ;

	for( i = 0 ; i < DBG_FLAG_MAX ; i ++ ) SD[i] = 0 ;
}

/****************************************************************/
/*			A switch: always off								*/
/****************************************************************/
Sint8 dbg_flag_ck( Sint8 col, Sint8 row )
{
	return 0 ;
}

/****************************************************************/
/*			The switches' menu: left out						*/
/****************************************************************/
void dbg_menu_move( void )
{
}

void dbg_menu_disp( void )
{
}

void dbg_menu_ck( void )
{
}

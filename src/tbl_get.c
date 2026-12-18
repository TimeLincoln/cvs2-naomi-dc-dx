/* Values read from a table of points by their key: on the line between two points, or the last
   point's. */
#include "work.h"

/****************************************************************/
/*			The value at key x, on the line between the points	*/
/*			about it; the first or last point's outside them	*/
/****************************************************************/
Float motion_float_liner( TBL_POINT *tbl, int x, int n )
{
	Float ret, a ;
	int i, j ;

	for( i = 0 ; i < n ; i ++ ) if( tbl[i].key > x ) break ;
	if( i == n ) ret = ( tbl + i - 1 )->val ;
	else if( i == 0 ) ret = tbl[0].val ;
	else {
		j = i - 1 ;
		a = ( Float )( x - tbl[j].key ) / ( Float )( tbl[i].key - tbl[j].key ) ;
		ret = tbl[j].val + ( ( Float )tbl[i].val - ( Float )tbl[j].val ) * a ;
	}
	return ret ;
}

/****************************************************************/
/*			The value of the last point at or before key x		*/
/****************************************************************/
Sint16 tbl_step_get( TBL_POINT *tbl, int x, int n )
{
	int i ;

	for( i = 0 ; i < n ; i ++ ) if( tbl[i].key > x ) break ;
	if( i == 0 ) return tbl[0].val ;
	return ( tbl + i - 1 )->val ;
}

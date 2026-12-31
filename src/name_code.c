/* A player's name as the game keeps it, eight codes of a letter less 32, and as text: '^' and a
   letter for the font's second set; a work showing one letter of a name; on the Dreamcast, an edited
   name checked. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#include "fighter.h"

extern char *strncpy( char *s1, const char *s2, unsigned long n ) ;
extern unsigned long strlen( const char *s ) ;
#ifdef TARGET_DC
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern unsigned long strcspn( const char *s1, const char *s2 ) ;
extern int strcmp( const char *s1, const char *s2 ) ;

extern Sint8 pl_name_code[][8] ;	/* each character's name, coded */
extern char *ng_word_tbl[54] ;	/* the words a name may not be */
#else
extern char pl_name_jpn[][8] ;
extern char pl_name_etc[][8] ;
#endif


/****************************************************************/
/*			A name's text from its codes: its length, without	*/
/*			the blanks at its end								*/
/****************************************************************/
int no2code( Sint8 *code, char *str )
{
	Uint8 buf[8] ;
	Sint8 i ;
	int n ;

	n = 0 ;
	for( i = 0 ; i < 8 ; i ++ ) buf[i] = code[i] + 32 ;
	for( i = 0 ; i < 8 ; i ++ ){
		*str = buf[i] ;
		if( buf[i] == '^' ){
			str ++ ;
			*str = 'Y' ;
		}
		str ++ ;
		if( code[i] == 0 ) n ++ ;
		else n = 0 ;
	}
	*str = 0 ;
	return 8 - n ;
}

/****************************************************************/
/*			The same, each code a letter						*/
/****************************************************************/
int no2code2( Sint8 *code, char *str )
{
	Uint8 buf[8] ;
	Sint8 i ;
	int n ;
	char *p ;

	p = str ;
	n = 0 ;
	for( i = 0 ; i < 8 ; i ++ ) buf[i] = code[i] + 32 ;
	for( i = 0 ; i < 8 ; i ++ ){
		*p = buf[i] ;
		p ++ ;
		if( code[i] == 0 ) n ++ ;
		else n = 0 ;
	}
	*p = 0 ;
	return 8 - n ;
}

/****************************************************************/
/*			One code's text										*/
/****************************************************************/
void no2codeOne( Uint8 c, char *str )
{
	c += 32 ;
	*str = c ;
	if( c == '^' ){
		str ++ ;
		*str = 'Y' ;
	}
	str ++ ;
	*str = 0 ;
}

/****************************************************************/
/*			A name's codes from its text						*/
/****************************************************************/
void name_encode( Sint8 *code, char *str )
{
	Sint8 i ;
	char c ;
	char *p ;

	p = str ;
	for( i = 0 ; i < 8 ; i ++ ){
		c = *p ;
		if( c == 0 ) return ;
		else {
			if( c == '^' ){
				p ++ ;
				c = *p + 60 ;
			}
			code[i] = c - 32 ;
			p ++ ;
		}
	}
}

/****************************************************************/
/*			The next code as a letter is picked, up or down,	*/
/*			past code 60										*/
/****************************************************************/
Sint8 SelCharcode( int down, Sint8 c )
{
	if( !down ){
		c = ( c + 1 ) % 91 ;
		if( c == 60 ) c ++ ;
	}
	else {
		c = ( c + 90 ) % 91 ;
		if( c == 60 ) c -- ;
	}
	return c ;
}

/****************************************************************/
/*			Letter w->id of the name of member no of the	*/
/*			fighter w belongs to; w is hidden past its end		*/
/****************************************************************/
void EndingNameSet( PLAYER_WORK *w, int no )
{
	char name[32] ;
	char *p ;
	Sint8 i, len ;
	Sint8 c ;
	Float f ;
#ifdef TARGET_DC
	Sint8 *code ;
#else
	PLAYER_WORK *mw ;
#endif

#ifdef TARGET_DC
	c = w->master_add->team_pl_type[no] ;
#ifdef HOST_PORT
	/* two players reading two languages: no letters for a name that isn't the same in both */
	if( host_mixed_text ){
		switch( c ){
		case PL_VEGA :
		case PL_BISON :
		case PL_BALROG :
		case PL_AKUMA :
		case PL_SHIN_GOUKI :
			w->in_screen = 0 ;
			return ;
		}
	}
#endif
	if( w->master_add->pl_color > 7 ) code = PlayerName[c] ;
	else code = pl_name_code[c] ;
	len = no2code( code, name ) ;
	p = name ;
#else
	mw = w->master_add ;
	no = mw->team_pl_type[no] ;	/* no now the member's character, a byte */
	p = name ;
	if( !Sys->country_flag ) strncpy( p, pl_name_jpn[( Sint8 )no], 8 ) ;
	else strncpy( p, pl_name_etc[( Sint8 )no], 8 ) ;
	p[8] = 0 ;
	len = strlen( p ) ;
#endif
	if( len <= w->id ){
		w->in_screen = 0 ;
		return ;
	}
	w->in_screen = 1 ;
	if( w->id ){
		for( i = 0 ; i < w->id ; i ++ ){
			c = *p ;
			if( c == '^' ) p ++ ;
			p ++ ;
		}
	}
	c = *p ;
	if( c == '^' ){
		p ++ ;
		c = *p + 60 ;
		if( *p == 'Z' ) c = 92 ;
		if( *p == 'Y' ) c = 94 ;
	}
	c -= 32 ;
	f = ( c & 15 ) / 16.0f ;
	w->scroll_u = f ;
	f = ( c >> 4 ) / 16.0f ;
	w->scroll_v = f ;
}

#ifdef TARGET_DC
/****************************************************************/
/*			An edited name checked: its spaces and signs taken	*/
/*			out, and with nothing left or a word it may not be,	*/
/*			character chr's own name again						*/
/****************************************************************/
void EditNameSlangCheck( Sint8 *code, Sint8 chr )
{
	char str[24] ;
	char **p ;
	int i, j ;

	j = no2code2( code, str ) ;
	str[j] = 0 ;
	for( i = 0 ; str[i] != 0 ; i ++ ){
		if( str[i] == ' ' ){
			/* the letters after it moved down one */
			for( j = i ; str[j] ; j ++ ) str[j] = str[( int )( j + 1 )] ;
			i -- ;
		}
	}
	if( str[0] == 0 ){
		memcpy( code, pl_name_code[chr], 8 ) ;
		return ;
	}
	while( ( j = strcspn( str, "!\"#$%&'()*+,-./:;<=>?@[]^`_" ) ) != strlen( str ) ){
		for( ; str[j] != 0 ; j ++ ) str[j] = str[( int )( j + 1 )] ;
	}
	if( str[0] == 0 ) return ;
	for( i = 0 ; i < strlen( str ) ; i ++ ){
		if( str[i] >= 'a' && str[i] <= 'z' ) str[i] -= 32 ;
	}
	for( p = ng_word_tbl ; p < &ng_word_tbl[54] ; p ++ ){
		if( strcmp( str, *p ) == 0 ){
			memcpy( code, pl_name_code[chr], 8 ) ;
			return ;
		}
	}
}
#else
/****************************************************************/
/*			Do nothing											*/
/****************************************************************/
void name_chr_dummy( void )
{
}
#endif

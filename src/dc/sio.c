/* The serial port (the SH4's SCIF): set up with a ring buffer the receive interrupts fill, bytes
   sent with a time limit, and text printed to it. */
#include "shinobi.h"
#include "sio.h"

/* SHC's built-ins, as its umachine.h names them */
#define get_imask()	_builtin_get_imask()
#define set_imask( mask )	_builtin_set_imask( mask )
#define get_vbr()	_builtin_get_vbr()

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

/* the SCIF's registers, and the interrupt controller's */
#define SCSMR2	( *( volatile Uint16 * )0xffe80000 )
#define SCBRR2	( *( volatile Uint8 * )0xffe80004 )
#define SCSCR2	( *( volatile Uint16 * )0xffe80008 )
#define SCFTDR2	( *( volatile Uint8 * )0xffe8000c )
#define SCFSR2	( *( volatile Sint16 * )0xffe80010 )
#define SCFRDR2	( *( volatile Uint8 * )0xffe80014 )
#define SCFCR2	( *( volatile Uint16 * )0xffe80018 )
#define SCSPTR2	( *( volatile Uint16 * )0xffe80020 )
#define SCLSR2	( *( volatile Sint16 * )0xffe80024 )
#define ICR	( *( volatile Uint16 * )0xffd00000 )
#define IPRC	( *( volatile Uint16 * )0xffd0000c )

/* the system's table of interrupt routines, from the VBR */
#define INT_FUNC( off )	( *( void ( ** )( void ) )( ( Uint32 )get_vbr() + ( off ) ) )

Sint32 sio_open_brr( Uint8 brr ) ;
Sint32 sio_put_ready( void ) ;
Sint32 sio_put_now( Uint8 c ) ;
Sint32 sio_peek( void ) ;
Sint32 sio_err_get( void ) ;
void sio_clear( void ) ;
void sio_puts( const char *s ) ;
void sio_printf( const char *fmt, ... ) ;
void sio_err_func_set( void ( *func )( Sint32 err ) ) ;
void sio_rx_int( void ) ;
void sio_rx_int2( void ) ;

static char *sio_buf ;		/* the ring of bytes received */
static Uint32 sio_size ;	/* its size, a power of two */
static Uint32 sio_wp ;		/* where the next byte received goes */
static Uint32 sio_rp ;		/* and the next one read */
static Sint32 sio_stat ;	/* the last receive: 0, -1 the ring was full, -2 overrun, -4 error */
static Sint32 sio_err ;
static Uint32 sio_brr ;
static Uint32 sio_limit ;	/* the timer's counts a byte may take to send */
static void ( *sio_err_func )( Sint32 err ) ;	/* called when a send takes too long */
static char sio_str[512] ;

/* the port set up, its receive interrupts on */
Sint32 sio_init( char *buf, Uint32 size )
{
	Sint32 mask ;

	mask = get_imask() ;
	set_imask( 15 ) ;
	sio_buf = buf ;
	sio_size = size ;
	sio_wp = 0 ;
	sio_rp = 0 ;
	sio_stat = 0 ;
	sio_err = 0 ;
	SCSCR2 = 0 ;
	SCSPTR2 = 0 ;
	sio_limit = 1000000 ;
	sio_err_func = NULL ;
	INT_FUNC( 0x2a4 ) = sio_rx_int ;
	INT_FUNC( 0x2a0 ) = sio_rx_int2 ;
	INT_FUNC( 0x2a8 ) = sio_rx_int2 ;
	ICR = 0 ;
	IPRC |= 0xf0 ;
	set_imask( mask ) ;
	return 0 ;
}

/* the port stopped, its interrupts off */
void sio_exit( void )
{
	Sint32 mask ;

	mask = get_imask() ;
	set_imask( 15 ) ;
	sio_close() ;
	IPRC &= 0xff0f ;
	set_imask( mask ) ;
}

/* the port opened at a bit rate and mode */
Sint32 sio_open( SIO_PARAM *prm )
{
	Uint8 brr ;
	Sint32 i ;

	SCSCR2 = 0 ;
	SCFCR2 = 6 ;
	SCSCR2 = 0 ;
	SCSMR2 = prm->chr | prm->pe | prm->stop ;
	brr = prm->brr ;
	SCBRR2 = brr ;
	for( i = 0x8000 ; --i ; ) ;
	if( 0 ) sio_brr = i ;	/* left out of the build */
	SCFCR2 = prm->fcr | 0xc0 ;
	SCSCR2 = 0x70 ;
	sio_brr = brr ;
	sio_wp = 0 ;
	return sio_rp = 0 ;
}

/* the port opened at a bit rate, eight bits and no parity */
Sint32 sio_open_brr( register Uint8 brr )
{
	Sint32 i ;

	SCSCR2 = 0 ;
	SCFCR2 = 6 ;
	SCSCR2 = 0 ;
	SCSMR2 = 0 ;
	SCBRR2 = brr ;
	for( i = 0x8000 ; --i ; ) ;
	SCFCR2 = 0xc0 ;
	SCSCR2 = 0x70 ;
	sio_brr = brr ;
	sio_wp = 0 ;
	return sio_rp = 0 ;
}

/* the port closed */
Sint32 sio_close( void )
{
	SCSCR2 = 0 ;
	SCFCR2 = 0 ;
	sio_wp = 0 ;
	sio_rp = 0 ;
	return 0 ;
}

/* a byte can be sent now */
Sint32 sio_put_ready( void )
{
	if( SCFSR2 & 0x20 ) return 1 ;
	return 0 ;
}

/* a byte sent if it can be now, and waited for */
Sint32 sio_put_now( Uint8 c )
{
	Uint32 start ;
	void ( *func )( Sint32 err ) ;

	if( !sio_put_ready() ) return 0 ;
	SCFTDR2 = c ;
	SCFSR2 &= ~0x20 ;
	start = syTmrGetCount() ;
	while( !( SCFSR2 & 0x40 ) ){
		if( syTmrDiffCount( start, syTmrGetCount() ) > sio_limit ){
			if( ( func = sio_err_func ) != NULL ) func( -1 ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* a byte sent when it can be, and waited for */
Sint32 sio_put( Uint8 c )
{
	Uint32 start ;

	start = syTmrGetCount() ;
	while( !( SCFSR2 & 0x20 ) ){
		if( syTmrDiffCount( start, syTmrGetCount() ) > sio_limit ){
			if( sio_err_func ) sio_err_func( -1 ) ;
			return 0 ;
		}
	}
	SCFTDR2 = c ;
	SCFSR2 &= ~0x20 ;
	start = syTmrGetCount() ;
	while( !( SCFSR2 & 0x40 ) ){
		if( syTmrDiffCount( start, syTmrGetCount() ) > sio_limit ){
			if( sio_err_func ) sio_err_func( -1 ) ;
			return 0 ;
		}
	}
	return 1 ;
}

/* the next byte received, or 0xff if there is none */
Sint32 sio_get( void )
{
	Sint32 mask ;
	Uint8 c ;

	mask = get_imask() ;
	set_imask( 15 ) ;
	if( sio_rp == sio_wp ){
		c = 0xff ;
	} else {
		c = sio_buf[sio_rp ++] ;
		sio_rp &= sio_size - 1 ;
	}
	set_imask( mask ) ;
	return c ;
}

/* the next byte received, left in the ring */
Sint32 sio_peek( void )
{
	Sint32 mask ;
	Uint8 c ;

	mask = get_imask() ;
	set_imask( 15 ) ;
	if( sio_rp == sio_wp ){
		c = 0xff ;
	} else {
		c = sio_buf[sio_rp] ;
	}
	set_imask( mask ) ;
	return c ;
}

/* a byte has been received */
Sint32 sio_have( void )
{
	Sint32 mask ;
	Sint32 ret ;

	mask = get_imask() ;
	set_imask( 15 ) ;
	ret = sio_rp == sio_wp ? 0 : 1 ;
	set_imask( mask ) ;
	return ret ;
}

/* the error, cleared */
Sint32 sio_err_get( void )
{
	Sint32 err ;

	err = sio_err ;
	sio_err = 0 ;
	return err ;
}

/* the bytes received thrown away */
void sio_clear( void )
{
	Sint32 mask ;

	mask = get_imask() ;
	set_imask( 15 ) ;
	sio_wp = 0 ;
	sio_rp = 0 ;
	set_imask( mask ) ;
}

/* a string sent, each new line as CR LF */
void sio_puts( const char *s )
{
	for( ; *s ; s ++ ){
		if( *s == '\n' ){
			sio_put( 13 ) ;
			sio_put( 10 ) ;
		} else {
			sio_put( *s ) ;
		}
	}
}

/* text sent, as printf */
void sio_printf( const char *fmt, ... )
{
	va_list ap ;

	VA_START( ap, fmt ) ;
	vsprintf( sio_str, fmt, ap ) ;
	sio_puts( sio_str ) ;
}

/* the routine called when a send takes too long */
void sio_err_func_set( void ( *func )( Sint32 err ) )
{
	sio_err_func = func ;
}

/* the receive interrupt: a byte put in the ring */
void sio_rx_int( void )
{
	Sint16 fsr, lsr ;
	Uint8 c ;

	fsr = SCFSR2 ;
	lsr = SCLSR2 ;
	if( lsr & 1 ){
		SCLSR2 &= ~1 ;
		sio_stat = -2 ;
	} else if( fsr & 0x80 ){
		SCFSR2 &= ~0x80 ;
		sio_stat = -4 ;
	} else {
		c = SCFRDR2 ;
		if( ( ( sio_wp + 1 ) & ( sio_size - 1 ) ) == sio_rp ){
			sio_stat = -1 ;
			sio_wp = 0 ;
			sio_rp = 0 ;
			goto end ;
		}
		sio_buf[sio_wp ++] = c ;
		sio_wp &= sio_size - 1 ;
	}
end :
	SCFSR2 &= ~3 ;
}

/* the error and break interrupts: a byte put in the ring, and the errors cleared */
void sio_rx_int2( void )
{
	Sint16 fsr, lsr ;
	Uint8 c ;
	volatile Sint16 dummy ;

	fsr = SCFSR2 ;
	lsr = SCLSR2 ;
	if( lsr & 1 ) sio_stat = -2 ;
	if( fsr & 0x80 ) sio_stat = -4 ;
	if( fsr & 1 ){
		c = SCFRDR2 ;
		if( ( ( sio_wp + 1 ) & ( sio_size - 1 ) ) == sio_rp ){
			sio_stat = -1 ;
			sio_wp = 0 ;
			sio_rp = 0 ;
		} else {
store :	/* nothing jumps here */
			sio_buf[sio_wp ++] = c ;
			sio_wp &= sio_size - 1 ;
			sio_stat = 0 ;
		}
	}
	SCFSR2 &= ~0x91 ;
	SCLSR2 &= ~1 ;
	dummy = SCFSR2 ;
	dummy = SCLSR2 ;
}

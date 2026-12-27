/* syCom 0.42: a session with a linked machine over the serial port. Each packet is a head of eight
   bytes and its data, between a mark of 0xff 0 and one of 0 0xff, each byte 0 or 0xff sent twice. */
#include "types.h"
#include "sio.h"
#include "sycom.h"

extern void *memset( void *s, int c, unsigned long n ) ;

/* a packet's head */
typedef struct SYCOM_HEAD {
	Uint8	id;		/* 000: the side that sent it */
	Uint8	cmd;		/* 001: what it is: 0 data, 2 the port made faster, 49 a session asked for */
	Uint8	seq;		/* 002: its number, which the answer repeats */
	Uint8	opt[3];		/* 003: [1] and [2] the data's sum, high byte first */
	Uint8	len_hi;		/* 006: the data's length */
	Uint8	len_lo;		/* 007 */
} SYCOM_HEAD;

/* the session */
typedef struct SYCOM_WORK {
	Sint32	mode;		/* 000: 0 this side asks, 1 it answers */
	Uint8	*tx_buf;	/* 004: the packet being sent */
	Uint8	*rx_buf;	/* 008: the packet received, as it came */
	Uint8	*data;		/* 00c: its data */
	Uint32	size;		/* 010: each buffer's size */
	Uint8	id;		/* 014 */
	Uint8	id2;		/* 015 */
	Uint16	code0;		/* 016 */
	Uint16	code1;		/* 018 */
	Uint16	check;		/* 01a */
	Sint16	wait;		/* 01c */
	Sint32	fmt;		/* 020: the port's flow control (sycom_fcr) */
	Sint32	open;		/* 024: set while the port is open */
	Sint32	rate;		/* 028: its rate (sycom_brr) */
	Sint32	timer;		/* 02c: the frames waited for an answer, or left to wait */
	Sint32	limit0;		/* 030: the frames the first answer may take */
	Sint32	limit1;		/* 034: and the others */
	Sint32	step;		/* 038 */
	Uint32	step_old;	/* 03c: the step the session ended in */
	Sint32	result;		/* 040: its end: 1 done, 0x81 a bad packet, 0x82 no answer, 0x83 the wrong codes */
	Sint32	req;		/* 044: set while a request waits */
	Sint32	unk_48;		/* 048 */
	Sint32	run;		/* 04c: set while the session runs */
	Sint32	tx_len;		/* 050: the bytes in tx_buf */
	Sint32	seq;		/* 054: the next packet's number */
	Sint32	rx_step;	/* 058: 0 waiting for a packet's mark, 1 reading it, 2 read */
	Uint8	rx_last;	/* 05c: the byte before, or 0x80 */
	Sint32	rx_len;		/* 060: the bytes in rx_buf */
	Sint32	unk_64;		/* 064 */
	SYCOM_HEAD	rx;	/* 068: the packet received */
	Uint16	rx_code0;	/* 070: the codes it answered with */
	Uint16	rx_code1;	/* 072 */
	Sint32	unk_74;		/* 074 */
	Uint8	*req_buf;	/* 078: the data asked to be sent */
	Sint32	req_size;	/* 07c */
	SYCOM_HEAD	tx;	/* 080: the packet being sent */
	Sint32	unk_88;		/* 088 */
	Sint32	frames;		/* 08c: the frames the session has run */
} SYCOM_WORK;

void sycom_close( void ) ;
Sint32 sycom_open( Sint32 rate, Sint32 fmt ) ;
void sycom_id_set( Uint8 id ) ;
void sycom_cmd_set( Uint8 cmd ) ;
void sycom_seq_set( Uint8 seq ) ;
Sint32 sycom_opt_set( Uint8 c, Uint32 n ) ;
Uint32 sycom_sum( const Uint8 *p, Uint32 n ) ;
void sycom_sum_set( Uint16 sum ) ;
Sint32 sycom_ready( void ) ;
Sint32 sycom_send( const Uint8 *p, Uint32 n ) ;
Sint32 sycom_recv( void ) ;
Sint32 sycom_unpack( void ) ;
Sint32 sycom_size( void ) ;
Uint8 sycom_data_get( Sint32 n ) ;
Uint16 sycom_data_code0( void ) ;
Uint16 sycom_data_code1( void ) ;
Sint32 sycom_sum_ck( void ) ;

const Uint8 sycom_ok[1] = { 1 } ;	/* the data of the packet that makes the port faster */
const Uint8 sycom_brr[5] = { 0xa2, 0x50, 0x28, 0x1a, 0x0d } ;	/* 9600 to 115200 bits a second */
const Uint8 sycom_fcr[2] = { 0x00, 0x08 } ;	/* no flow control, and the modem's lines */
const char sycom_ver[] = "\nsyCom Ver 0.42 Build:Aug 01 2001 02:40:45\n" ;

SYCOM_WORK sycom_w ;

/* the session set up from prm, and the port opened at its slowest */
void sycom_init( SYCOM_PARAM *prm )
{
	sycom_w.mode = prm->mode ;
	sycom_w.tx_buf = prm->tx_buf ;
	sycom_w.rx_buf = prm->rx_buf ;
	sycom_w.data = prm->data ;
	sycom_w.size = prm->size ;
	sycom_w.id = prm->id ;
	sycom_w.id2 = prm->id2 ;
	sycom_w.code0 = prm->code0 ;
	sycom_w.code1 = prm->code1 ;
	sycom_w.check = prm->check ;
	sycom_w.wait = 2 ;
	sycom_w.open = 0 ;
	sycom_w.limit0 = 10 ;
	sycom_w.limit1 = 120 ;
	sycom_w.step_old = sycom_w.step = 16 ;
	sycom_w.result = 0 ;
	sycom_w.req = 0 ;
	sycom_w.unk_48 = 0 ;
	sycom_w.run = 0 ;
	sycom_w.tx_len = 0 ;
	sycom_w.seq = 0 ;
	sycom_w.rx_step = 0 ;
	sycom_w.rx_last = 0x80 ;
	sycom_w.rx_len = 0 ;
	sycom_w.tx.id = 49 ;
	sycom_w.tx.cmd = 49 ;
	sycom_w.tx.seq = 0 ;
	sycom_w.tx.opt[0] = 0 ;
	sycom_w.tx.opt[1] = 0 ;
	sycom_w.tx.opt[2] = 0 ;
	sycom_w.tx.len_hi = 0 ;
	sycom_w.tx.len_lo = 0 ;
	sycom_w.frames = 0 ;
	sio_init( prm->sio_buf, prm->size ) ;
	sycom_open( 0, 0 ) ;
}

/* the same, with prm's wait */
void sycom_init2( SYCOM_PARAM *prm )
{
	sycom_w.mode = prm->mode ;
	sycom_w.tx_buf = prm->tx_buf ;
	sycom_w.rx_buf = prm->rx_buf ;
	sycom_w.data = prm->data ;
	sycom_w.size = prm->size ;
	sycom_w.id = prm->id ;
	sycom_w.id2 = prm->id2 ;
	sycom_w.code0 = prm->code0 ;
	sycom_w.code1 = prm->code1 ;
	sycom_w.check = prm->check ;
	sycom_w.wait = prm->wait ;
	sycom_w.open = 0 ;
	sycom_w.limit0 = 10 ;
	sycom_w.limit1 = 120 ;
	sycom_w.step_old = sycom_w.step = 16 ;
	sycom_w.result = 0 ;
	sycom_w.req = 0 ;
	sycom_w.unk_48 = 0 ;
	sycom_w.run = 0 ;
	sycom_w.tx_len = 0 ;
	sycom_w.seq = 0 ;
	sycom_w.rx_step = 0 ;
	sycom_w.rx_last = 0x80 ;
	sycom_w.rx_len = 0 ;
	sycom_w.tx.id = 49 ;
	sycom_w.tx.cmd = 49 ;
	sycom_w.tx.seq = 0 ;
	sycom_w.tx.opt[0] = 0 ;
	sycom_w.tx.opt[1] = 0 ;
	sycom_w.tx.opt[2] = 0 ;
	sycom_w.tx.len_hi = 0 ;
	sycom_w.tx.len_lo = 0 ;
	sycom_w.frames = 0 ;
	sio_init( prm->sio_buf, prm->size ) ;
	sycom_open( 0, 0 ) ;
}

/* the session, a step a frame: 0 while it runs, 1 once it is done, -1 if it failed */
Sint32 sycom_main( void )
{
	SYCOM_WORK *w ;
	Sint32 size ;
	Sint32 ret ;
	Sint32 unused ;		/* the routine's frame has it */
	Sint32 rx ;
	Uint8 buf[4] ;
	Uint16 code ;

	w = &sycom_w ;
	ret = 0 ;
	switch( w->mode ){
	case 0:		/* this side asks */
		switch( w->step ){
		case 16:	/* a request waits */
			if( w->req ){
				w->req = 0 ;
				w->frames = 0 ;
				if( w->unk_48 == 0 ){
					w->step ++ ;
					w->run = 1 ;
				}
			}
			break ;
		case 17:	/* a session asked for */
			sycom_id_set( 49 ) ;
			sycom_cmd_set( 49 ) ;
			sycom_seq_set( w->seq ) ;
			sycom_opt_set( 0, 0 ) ;
			sycom_opt_set( 0, 1 ) ;
			sycom_opt_set( 0, 2 ) ;
			sycom_send( w->data, 0 ) ;
			w->seq ++ ;
			w->step ++ ;
			w->timer = 0 ;
			break ;
		case 18:	/* answered with the other side's codes */
			rx = sycom_recv() ;
			if( rx == -1 ) ret = 0x81 ;
			else if( rx ){
				if( sycom_unpack() == 0 ){
					if( w->id2 != w->rx.id ) ret = 0x83 ;
					else if( w->rx.cmd == 0 && w->tx.seq == w->rx.seq && sycom_size() == 4 ){
						w->rx_code0 = sycom_data_code0() ;
						w->rx_code1 = sycom_data_code1() ;
						if( ( w->check & 1 ) && w->code0 != w->rx_code0 ) ret = 0x83 ;
						if( ( w->check & 2 ) && w->code1 != w->rx_code1 ) ret = 0x83 ;
						if( ret == 0 ) w->step ++ ;
					}
					else ret = 0x81 ;
				}
				else ret = 0x81 ;
			}
			else {
				w->timer ++ ;
				if( w->timer >= w->limit0 ) ret = 0x82 ;
			}
			break ;
		case 19:	/* the port to be made faster */
			sycom_id_set( w->id2 ) ;
			sycom_cmd_set( 2 ) ;
			sycom_seq_set( w->seq ) ;
			sycom_opt_set( 0, 0 ) ;
			sycom_opt_set( 0, 1 ) ;
			sycom_opt_set( 0, 2 ) ;
			sycom_send( sycom_ok, 1 ) ;
			w->seq ++ ;
			w->step ++ ;
			w->timer = 0 ;
			break ;
		case 20:
			if( sycom_recv() ){
				if( sycom_unpack() == 0 ){
					if( w->id2 == w->rx.id && w->rx.cmd == 0 && w->tx.seq == w->rx.seq ) w->step ++ ;
					else ret = 0x81 ;
				}
			}
			else {
				w->timer ++ ;
				if( w->timer >= w->limit1 ) ret = 0x82 ;
			}
			break ;
		case 21:	/* made faster, with flow control */
			w->rate = 1 ;
			w->fmt = 1 ;
			sycom_open( w->rate, w->fmt ) ;
			w->step ++ ;
			if( w->wait ) w->timer = w->wait ;
			else w->step ++ ;
			break ;
		case 22:
			w->timer -- ;
			if( w->timer == 0 ) w->step ++ ;
			break ;
		case 23:	/* the request's data */
			if( w->req_size <= 0x1ff ){
				sycom_id_set( w->id2 ) ;
				sycom_cmd_set( 0 ) ;
				sycom_seq_set( w->seq ) ;
				sycom_opt_set( 0, 0 ) ;
				sycom_opt_set( 0, 1 ) ;
				sycom_opt_set( 0, 2 ) ;
				sycom_send( w->req_buf, w->req_size ) ;
				w->seq ++ ;
				w->step ++ ;
				w->timer = 0 ;
			}
			else ret = 0x81 ;
			break ;
		case 24:	/* and the answer's */
			rx = sycom_recv() ;
			if( rx == -1 ) ret = 0x81 ;
			else if( rx ){
				if( sycom_unpack() == 0 ){
					if( w->id2 == w->rx.id && w->rx.cmd == 0 && w->tx.seq == w->rx.seq && sycom_size() <= 0x1ff ) w->step ++ ;
					else ret = 0x81 ;
				}
				else ret = 0x81 ;
			}
			else {
				w->timer ++ ;
				if( w->timer >= w->limit1 ) ret = 0x82 ;
			}
			break ;
		case 25:
			ret = 1 ;
			break ;
		}
		break ;
	case 1:		/* this side answers */
		switch( w->step ){
		case 16:	/* a session asked for */
			rx = sycom_recv() ;
			if( rx == -1 ) ret = 0x81 ;
			else if( rx ){
				if( sycom_unpack() == 0 ){
					if( w->rx.id == 49 && w->rx.cmd == 49 && sycom_size() <= 0x1ff ){
						w->step ++ ;
						w->run = 1 ;
						w->frames = 0 ;
					}
					else ret = 0x81 ;
				}
				else ret = 0x81 ;
			}
			break ;
		case 17:	/* answered with this side's codes */
			sycom_id_set( w->id ) ;
			sycom_cmd_set( 0 ) ;
			sycom_seq_set( w->rx.seq ) ;
			sycom_opt_set( 0, 0 ) ;
			sycom_opt_set( 0, 1 ) ;
			sycom_opt_set( 0, 2 ) ;
			code = w->code0 ;
			code >>= 8 ;
			code &= 0xff ;
			buf[0] = ( Uint8 )code ;
			code = w->code0 ;
			code = code & 0xff ;
			buf[1] = code ;
			code = w->code1 ;
			code >>= 8 ;
			code &= 0xff ;
			buf[2] = ( Uint8 )code ;
			code = w->code1 ;
			code = code & 0xff ;
			buf[3] = code ;
			sycom_send( buf, 4 ) ;
			w->step ++ ;
			w->timer = 0 ;
			break ;
		case 18:	/* the port to be made faster */
			rx = sycom_recv() ;
			if( rx == -1 ) ret = 0x81 ;
			else if( rx ){
				if( sycom_unpack() == 0 ){
					if( w->id == w->rx.id && w->rx.cmd == 2 && sycom_size() == 1 ){
						if( sycom_data_get( 0 ) == 1 ) w->step ++ ;
						else ret = 0x81 ;
					}
					else ret = 0x81 ;
				}
				else ret = 0x81 ;
			}
			else {
				w->timer ++ ;
				if( w->timer >= w->limit1 ) ret = 0x82 ;
			}
			break ;
		case 19:
			sycom_id_set( w->id ) ;
			sycom_cmd_set( 0 ) ;
			sycom_seq_set( w->rx.seq ) ;
			sycom_opt_set( 0, 0 ) ;
			sycom_opt_set( 0, 1 ) ;
			sycom_opt_set( 0, 2 ) ;
			sycom_send( sycom_ok, 1 ) ;
			w->seq ++ ;
			w->step ++ ;
			w->timer = 0 ;
			break ;
		case 20:
			w->timer ++ ;
			if( w->timer >= 1 ) w->step ++ ;
			break ;
		case 21:	/* made faster, with flow control */
			w->rate = 1 ;
			w->fmt = 1 ;
			sycom_open( w->rate, w->fmt ) ;
			w->step ++ ;
			if( w->wait ) w->timer = w->wait ;
			else w->step ++ ;
			break ;
		case 22:
			w->timer -- ;
			if( w->timer == 0 ) w->step ++ ;
			break ;
		case 23:	/* the other side's data */
			rx = sycom_recv() ;
			if( rx == -1 ) ret = 0x81 ;
			else if( rx ){
				if( sycom_unpack() == 0 ){
					if( w->id == w->rx.id && w->rx.cmd == 0 && sycom_size() <= 0x1ff ){
						if( sycom_sum_ck() == 0 ) w->step ++ ;
						else ret = 0x81 ;
					}
					else ret = 0x81 ;
				}
				else ret = 0x81 ;
			}
			else {
				w->timer ++ ;
				if( w->timer >= w->limit1 ) ret = 0x82 ;
			}
			break ;
		case 24:	/* answered with this side's */
			sycom_id_set( w->id ) ;
			sycom_cmd_set( 0 ) ;
			sycom_seq_set( w->rx.seq ) ;
			sycom_opt_set( 0, 0 ) ;
			sycom_opt_set( 0, 1 ) ;
			sycom_opt_set( 0, 2 ) ;
			size = ( w->rx.len_hi << 8 ) + w->rx.len_lo ;
			sycom_send( w->data, size ) ;
			w->step ++ ;
			break ;
		case 25:
			w->step ++ ;
			break ;
		case 26:
			ret = 1 ;
			break ;
		}
		break ;
	}
	if( w->run ) w->frames ++ ;
	if( ret ){
		w->step_old = w->step ;
		w->step = 16 ;
		w->result = ret ;
		if( ret != 1 ) ret = -1 ;
		w->rx_last = 0x80 ;
		w->run = 0 ;
		sycom_close() ;
		sycom_open( 0, 0 ) ;
	}
	return ret ;
}

/* how the last session ended */
Sint32 sycom_result_get( void )
{
	return sycom_w.result ;
}

/* the session ended, the port's interrupts off */
void sycom_exit( void )
{
	sycom_close() ;
	sio_exit() ;
}

/* the next packet's head, set while no request waits */
void sycom_id_set( Uint8 id )
{
	if( sycom_ready() ) sycom_w.tx.id = id ;
}

void sycom_cmd_set( Uint8 cmd )
{
	if( sycom_ready() ) sycom_w.tx.cmd = cmd ;
}

void sycom_seq_set( Uint8 seq )
{
	if( sycom_ready() ) sycom_w.tx.seq = seq ;
}

Sint32 sycom_opt_set( Uint8 c, Uint32 n )
{
	Sint32 ret ;

	ret = -1 ;
	if( sycom_ready() ){
		if( n < 3 ){
			sycom_w.tx.opt[n] = c ;
			ret = 0 ;
		}
	}
	return ret ;
}

/* the sum of n bytes */
Uint32 sycom_sum( const Uint8 *p, Uint32 n )
{
	Uint32 i ;
	register Uint32 sum ;
	Uint32 c ;

	sum = 0 ;
	i = 0 ;
	if( n ){
		for( ; i < n ; i ++ ){
			c = *p ++ ;
			sum += c ;
		}
	}
	return sum ;
}

void sycom_sum_set( Uint16 sum )
{
	if( sycom_ready() ){
		sycom_w.tx.opt[1] = sum >> 8 ;
		sycom_w.tx.opt[2] = sum ;
	}
}

/* no request waits */
Sint32 sycom_ready( void )
{
	SYCOM_WORK *w ;
	Sint32 ret ;

	w = &sycom_w ;
	ret = 0 ;
	if( w->req == 0 ) ret = 1 ;
	return ret ;
}

/* size bytes of buf to be sent, once the session is asked for: 1, or 0 if a request waits */
Sint32 sycom_req( Uint8 *buf, Sint32 size )
{
	SYCOM_WORK *w ;
	Sint32 ret ;

	w = &sycom_w ;
	ret = 0 ;
	if( w->req == 0 ){
		w->req = 1 ;
		w->req_buf = buf ;
		w->req_size = size ;
		w->unk_48 = 0 ;
		ret = 1 ;
	}
	return ret ;
}

Sint32 sycom_open_get( void )
{
	return sycom_w.open ;
}

Sint32 sycom_mode_get( void )
{
	return sycom_w.mode ;
}

Sint32 sycom_rate_get( void )
{
	return sycom_w.rate ;
}

Sint32 sycom_fmt_get( void )
{
	return sycom_w.fmt ;
}

/* the port opened at a rate (0 to 4) and flow control (0 or 1): 0, or -1 if there are none such */
Sint32 sycom_open( Sint32 rate, Sint32 fmt )
{
	SYCOM_WORK *w ;
	SIO_PARAM prm ;
	Sint32 ret ;

	w = &sycom_w ;
	ret = 0 ;
	if( rate >= 0 && rate < 5 && fmt >= 0 && fmt < 2 ){
		w->rate = rate ;
		w->fmt = fmt ;
		memset( &prm, 0, sizeof( prm ) ) ;
		prm.brr = sycom_brr[rate] ;
		prm.fcr = sycom_fcr[fmt] ;
		prm.chr = 0 ;
		prm.pe = 0 ;
		prm.stop = 0 ;
		sio_open( &prm ) ;
		w->open = 1 ;
	}
	else ret = -1 ;
	return ret ;
}

void sycom_close( void )
{
	sio_close() ;
	sycom_w.open = 0 ;
}

/* the packet built in tx_buf, sent */
void sycom_flush( void )
{
	SYCOM_WORK *w ;
	Uint8 *buf ;
	Sint32 i ;
	Sint32 n ;

	w = &sycom_w ;
	n = w->tx_len ;
	buf = w->tx_buf ;
	for( i = 0 ; i < n ; i ++ ) sio_put( buf[i] ) ;
}

/* a byte added to the packet */
void sycom_put( Uint8 c )
{
	SYCOM_WORK *w ;
	Uint8 *buf ;

	w = &sycom_w ;
	buf = w->tx_buf ;
	if( w->tx_len < w->size ){
		buf[w->tx_len] = c ;
		w->tx_len ++ ;
	}
}

/* the marks a packet starts and ends with */
void sycom_put_start( void )
{
	sycom_put( 0xff ) ;
	sycom_put( 0 ) ;
}

void sycom_put_end( void )
{
	sycom_put( 0 ) ;
	sycom_put( 0xff ) ;
}

/* a byte, twice if it could be read as a mark */
void sycom_put_esc( Uint8 c )
{
	if( c == 0 || c == 0xff ) sycom_put( c ) ;
	sycom_put( c ) ;
}

/* the data's length, high byte first, and its bytes */
void sycom_put_data( const Uint8 *p, register Uint32 n )
{
	Uint32 i ;
	Sint8 c ;
	volatile Uint32 len ;	/* each length byte as sent; never read */

	sycom_put_esc( len = ( n >> 8 ) & 0xff ) ;
	sycom_put_esc( len = n & 0xff ) ;
	for( i = 0 ; i < n ; i ++ ){
		c = *p ;
		p = p + 1 ;
		sycom_put_esc( c ) ;
	}
}

/* a packet of n bytes of data, built and sent */
Sint32 sycom_packet( const Uint8 *p, Uint32 n )
{
	SYCOM_WORK *w ;
	Uint32 c ;

	w = &sycom_w ;
	c = n >> 8 ;
	w->tx.len_hi = c ;
	c = n & 0xff ;
	w->tx.len_lo = c ;
	sycom_put_start() ;
	sycom_put_esc( w->tx.id ) ;
	sycom_put_esc( w->tx.cmd ) ;
	sycom_put_esc( w->tx.seq ) ;
	sycom_put_esc( w->tx.opt[0] ) ;
	sycom_put_esc( w->tx.opt[1] ) ;
	sycom_put_esc( w->tx.opt[2] ) ;
	sycom_put_data( p, n ) ;
	sycom_put_end() ;
	sycom_flush() ;
	w->tx_len = 0 ;
	return 0 ;
}

/* n bytes of data sent, with their sum */
Sint32 sycom_send( const Uint8 *p, Uint32 n )
{
	sycom_sum_set( sycom_sum( p, n ) ) ;
	return sycom_packet( p, n ) ;
}

/* the bytes received, read up to a packet's end: 1 once one is whole, 0 not yet, -1 too long */
Sint32 sycom_recv( void )
{
	SYCOM_WORK *w ;
	Sint32 ret ;
	Uint8 *buf ;
	Sint32 end ;
	Uint8 c ;

	w = &sycom_w ;
	buf = w->rx_buf ;
	ret = 0 ;
	end = 0 ;
	while( !end ){
		if( sio_have() ){
			c = sio_get() ;
			switch( w->rx_step ){
			case 0:		/* waiting for the mark */
				if( w->rx_last == 0xff && c == 0 ){
					w->rx_step = 1 ;
					buf[w->rx_len ++] = w->rx_last ;
					buf[w->rx_len ++] = c ;
					break ;
				}
				w->rx_last = c ;
				break ;
			case 1:
				if( w->rx_len < w->size ){
					buf[w->rx_len ++] = c ;
					if( w->rx_last == 0 && c == 0xff ){	/* the end */
						w->rx_step = 2 ;
						end = 1 ;
						c = 0x80 ;
						ret = 1 ;
					}
					else if( ( w->rx_last == 0 && c == 0 ) || ( w->rx_last == 0xff && c == 0xff ) ) c = 0x80 ;	/* a byte sent twice */
					w->rx_last = c ;
				}
				else ret = -1 ;
				break ;
			case 2:
				end = 1 ;
				ret = 1 ;
				break ;
			}
		}
		else end = 1 ;
	}
	return ret ;
}

/* a head's byte */
void sycom_rx_set( Sint32 n, Uint8 c )
{
	SYCOM_WORK *w ;

	w = &sycom_w ;
	switch( n ){
	case 0: w->rx.id = c ; break ;
	case 1: w->rx.cmd = c ; break ;
	case 2: w->rx.seq = c ; break ;
	case 3: w->rx.opt[0] = c ; break ;
	case 4: w->rx.opt[1] = c ; break ;
	case 5: w->rx.opt[2] = c ; break ;
	case 6: w->rx.len_hi = c ; break ;
	case 7: w->rx.len_lo = c ; break ;
	}
}

/* the packet received split into its head and data, each byte sent twice taken once: 0, or -1
   if it is broken */
Sint32 sycom_unpack( void )
{
	SYCOM_WORK *w ;
	Uint8 *src ;
	Uint8 *dst ;
	Sint32 ret ;
	Sint32 i ;
	Sint32 n ;
	Sint32 k ;
	Uint32 end ;
	Sint32 step ;
	Sint32 put ;
	Uint8 last ;
	Uint8 c ;

	w = &sycom_w ;
	src = w->rx_buf ;
	dst = w->data ;
	ret = -1 ;
	end = 0 ;
	i = 0 ;
	n = 0 ;
	k = step = end ;
	if( w->rx_step == 2 ){
		w->rx_step = 0 ;
		last = src[i ++] ;
		while( !end ){
			c = src[i ++] ;
			switch( step ){
			case 0:		/* the mark */
				if( last == 0xff && c == 0 ){
					step = 1 ;
					last = 0x80 ;
				}
				else end = 1 ;
				break ;
			case 1:
				if( last == 0 && c == 0xff ){	/* the end: whole if the head was */
					end = 1 ;
					if( k == 8 ) ret = 0 ;
				}
				else if( last == 0xff && c == 0 ) end = 1 ;
				else {
					put = 1 ;
					if( c == 0 || c == 0xff ){
						if( c != last ){
							put = 0 ;
							last = c ;
						}
						else last = 0x80 ;
					}
					else last = c ;
					if( put ){
						if( k != 8 ){
							sycom_rx_set( k, c ) ;
							k ++ ;
						}
						else dst[n ++] = c ;
					}
				}
				break ;
			}
		}
		w->rx_len = 0 ;
		if( sycom_size() != n ) ret = -1 ;
	}
	return ret ;
}

/* the data's length, as the head has it */
Sint32 sycom_size( void )
{
	SYCOM_WORK *w ;
	Sint32 size ;

	w = &sycom_w ;
	size = ( w->rx.len_hi << 8 ) + w->rx.len_lo ;
	return size ;
}

Uint16 sycom_rx_code0( void )
{
	return sycom_w.rx_code0 ;
}

Uint16 sycom_rx_code1( void )
{
	return sycom_w.rx_code1 ;
}

Uint8 sycom_data_get( Sint32 n )
{
	SYCOM_WORK *w ;
	Uint8 *p ;

	w = &sycom_w ;
	p = w->data ;
	return p[n] ;
}

/* the codes in the data, high bytes first */
Uint16 sycom_data_code0( void )
{
	SYCOM_WORK *w ;
	Uint8 *p ;

	w = &sycom_w ;
	p = w->data ;
	return ( p[0] << 8 ) | p[1] ;
}

Uint16 sycom_data_code1( void )
{
	SYCOM_WORK *w ;
	Uint8 *p ;

	w = &sycom_w ;
	p = w->data ;
	return ( p[2] << 8 ) | p[3] ;
}

/* the data's sum checked with the head's: 0, or -1 */
Sint32 sycom_sum_ck( void )
{
	SYCOM_WORK *w ;
	Uint8 *p ;
	Sint32 ret ;
	Uint16 sum ;
	Uint16 n ;
	Sint32 i ;
	Sint32 len ;

	w = &sycom_w ;
	p = w->data ;
	ret = 0 ;
	sum = 0 ;
	n = sycom_size() ;
	if( n ){
		len = n ;
		for( i = 0 ; i < len ; i ++ ) sum += p[i] ;
		n = w->rx.opt[1] ;
		n = n << 8 ;
		n = n + w->rx.opt[2] ;
		if( sum != n ) ret = -1 ;
	}
	else if( w->rx.opt[1] != 0 || w->rx.opt[2] != 0 ) ret = -1 ;
	return ret ;
}

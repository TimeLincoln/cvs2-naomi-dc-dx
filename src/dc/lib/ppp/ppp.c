/* ppp: the PPP link's framing: builds each frame's header, escapes it and adds its check sum on the
   way out, and on the way in collects the bytes from the modem into frames and hands each one to
   its protocol. */

#define NULL	( ( void * )0 )

#define PPP_FLAG		0x7E	/* starts and ends a frame */
#define PPP_ESCAPE		0x7D	/* the next byte has 0x20 flipped */
#define PPP_TRANS		0x20
#define PPP_GOODFCS		0xF0B8	/* a frame's check sum, taken over its own */

#define PPP_ADDR		0xFF
#define PPP_CONTROL		0x03

/* the protocols */
#define PPP_IP_PROTOCOL		0x0021
#define PPP_COMPR_PROTOCOL	0x002D	/* VJ compressed TCP/IP */
#define PPP_UNCOMP_PROTOCOL	0x002F	/* VJ uncompressed TCP/IP */
#define PPP_IPCP_PROTOCOL	0x8021
#define PPP_LCP_PROTOCOL	0xC021
#define PPP_PAP_PROTOCOL	0xC023
#define PPP_CHAP_PROTOCOL	0xC223

/* PP_slhc_compress's answers */
#define SL_TYPE_IP					0x40
#define SL_TYPE_UNCOMPRESSED_TCP	0x70
#define SL_TYPE_COMPRESSED_TCP		0x80

/* the link's protocols, in PP_ppp_str.fsm */
#define LCP		0
#define PAP		1
#define IPCP	2
#define CHAP	3

#define FSM_OPENED	5
#define PROT_REJ	8		/* LCP's protocol reject */

/* LCP_SIDE's work */
#define LCP_N_ACCM		0x0004
#define LCP_N_PFC		0x0080
#define LCP_N_ACFC		0x0100

/* IPCP_SIDE's work */
#define IPCP_N_COMPRESS	0x0004

/* PPP_ConnectionStatus */
/* the link's phase (PP_ppp_str.phase) */
#define PHASE_DEAD		0	/* down */
#define PHASE_LCP		1	/* LCP opening */
#define PHASE_AP		2	/* the login */
#define PHASE_READY		3	/* IPCP opening, then open */

/* ppp_iostatus' requests */
#define PARAM_DOWN		0x81
#define PARAM_UP		0x82

#define PPP_DIALING			3
#define PPP_CONNECTING		4
#define PPP_DISCONNECTED	5
#define PPP_IDLE			0
#define PPP_CLOSED			7

#define TRACE_LEN	0x2000		/* bytes of each trace */
#define RX_LEN		0x800		/* the longest frame taken in */
#define COM_LEN		0x100		/* bytes read from the modem at a time */

/* a packet */
typedef struct {
	unsigned char *data;
	unsigned short len;
	char unk_06[0x92];
} MBUF;

/* a frame on its way out: its packet header and its bytes */
typedef struct {
	unsigned char *data;
	unsigned short len;
	char unk_06[18];
	unsigned char buf[0x1000];
} FRAME;

/* a frame's header */
typedef struct {
	unsigned char addr;
	unsigned char control;
	unsigned short protocol;
} PPP_HDR;

/* a protocol's state machine */
typedef struct {
	unsigned char state;
	char unk_01[47];
	void *pdv;			/* the protocol's own options */
} PPP_FSM;

/* the link (pppcon) */
typedef struct {
	unsigned char phase;		/* PHASE_DEAD ... */
	PPP_FSM fsm[4];			/* LCP, PAP, IPCP and CHAP */
	char unk_D4[8];
	long out_octets;		/* bytes sent */
	long out_flags;			/* frames sent */
	short out_ncp[4];		/* frames out, by protocol */
	short out_error;		/* frames that could not be sent */
	short out_memory;		/* frames with no room for their header */
	long in_octets;
	long in_flags;
	short in_ncp[4];		/* frames in, by protocol */
	short in_unknown;		/* frames of protocols the link does not know */
	short in_checksum;
	short in_frame;
	short in_error;			/* frames dropped */
	short in_memory;		/* rejects that could not be sent */
	char unk_10A[2];
} PPP_STR;

/* one side of LCP's options */
typedef struct {
	char unk_00[28];
	short work;				/* the options in force */
	char unk_1E[2];
	unsigned long accm;		/* the control characters to escape */
	char unk_24[16];
} LCP_SIDE;

typedef struct {
	LCP_SIDE local;
	LCP_SIDE remote;
} LCP_PDV;

/* one side of IPCP's options */
typedef struct {
	long unk_00[10];
	short work;				/* the options in force */
	short unk_2A;
	long unk_2C[3];
	unsigned char slot_compress;
	char unk_39[3];
	long unk_3C[4];
} IPCP_SIDE;

typedef struct {
	IPCP_SIDE local;
	IPCP_SIDE remote;
	void *slhcp;			/* VJ compression's state */
} IPCP_PDV;

void *memcpy( void *d, void *s, unsigned long n );
void *memset( void *p, int c, unsigned long n );
void dbPrint( long level, char *fmt, ... );
short PP_len_p( MBUF *bp );
void PP_trim_mbuf( MBUF **bpp, short len );
MBUF *PP_pushdown( MBUF *bp, unsigned short size );
short PP_pullup( MBUF **bpp, void *buf, unsigned short n );
short PP_slhc_compress( void *comp, MBUF **bpp, short compress_cid );
short PP_slhc_uncompress( void *comp, MBUF **bpp );
short PP_slhc_remember( void *comp, MBUF **bpp );
void PP_fsm_send( PPP_FSM *fsm, char code, char id, MBUF *bp );
void PP_fsm_proc( PPP_FSM *fsm, MBUF *bp );
void PP_fsm_start( PPP_FSM *fsm );
void PP_fsm_down( PPP_FSM *fsm );
void PP_lcp_init( PPP_STR *ps );
void lcp_opening( PPP_FSM *fsm );
void PP_pap_proc( PPP_FSM *fsm, MBUF *bp );
void PP_pap_init( PPP_STR *ps );
void PP_chap_proc( PPP_FSM *fsm, MBUF *bp );
void PP_chap_init( PPP_STR *ps );
void PP_ipcp_init( PPP_STR *ps );
short PP_ip_route( MBUF *bp, long unk );
void PP_put16( unsigned char *p, unsigned short v );
unsigned short PP_get16( unsigned char *p );
long PP_ComWrite( unsigned short n, unsigned char *buf );
long PP_ComRead( unsigned short n, unsigned char *buf, unsigned short *got );
unsigned short PP_ComLineSence( void );
short ppp_output( long unk_0, long unk_1, unsigned short protocol, MBUF *bp );
void ppp_proc( MBUF *bp );

extern long dbDebug;
extern unsigned short PP_fcstab[256];
extern PPP_STR PP_ppp_str;
extern long PPP_ConnectionStatus;

static unsigned char hdr_buf[4];
static unsigned char pull_char;
unsigned char txTraceBuf[TRACE_LEN];
unsigned char rxTraceBuf[TRACE_LEN];
unsigned char *txTracePtr;
unsigned char *rxTracePtr;
static FRAME tx_frame[1];
static MBUF rx_mbuf;
static unsigned char rx_buf[RX_LEN];
static unsigned char com_buf[COM_LEN];

long initializeTraceFlag = 0;
static MBUF *rx_bp = NULL;			/* the frame coming in */
static unsigned char *com_rd = com_buf;		/* the bytes read from the modem, still to take */
static unsigned char *com_wr = com_buf;
static unsigned short rx_fcs = 0xFFFF;
static long rx_flags = 0;			/* 1: the last byte was an escape */

/* the next byte of a packet, or -1 at its end */
#define PULLCHAR( bpp )	( ( bpp ) != NULL && *( bpp ) != NULL && ( *( bpp ) )->len > 1 ? \
	( ( *( bpp ) )->len--, *( *( bpp ) )->data++ ) : \
	( PP_pullup( bpp, &pull_char, 1 ) != 1 ? -1 : pull_char ) )

/* takes two bytes off a packet */
#define PULL16( bpp )	( PP_pullup( bpp, hdr_buf, 2 ) == 2 ? PP_get16( hdr_buf ) : -1 )

/* prints a packet's first 64 bytes, 16 to a line, as hex and as text */
void DumpPacket( char *title, unsigned short len, unsigned char *p )
{
	long i;
	long j;
	long c;

	if( !( dbDebug & 8 ) )
		return;
	dbPrint( 4, "--- %s(%d):\n", title, len );
	for( i = 0 ; i < ( ( len > 64 ) ? 64 : len ) ; i += 16 ){
		dbPrint( 4, "  %04x: ", i );
		for( j = 0 ; j < 16 ; j++ ){
			if( i + j > len )
				dbPrint( 4, "   " );
			else
				dbPrint( 4, "%02x ", p[i + j] );
		}
		dbPrint( 4, "[", i );
		for( j = 0 ; j < 16 ; j++ ){
			if( i + j > len )
				dbPrint( 4, "  " );
			else {
				c = p[i + j];
				dbPrint( 4, "%c ", ( c > ' ' && c < 0x7F ) ? c : '.' );
			}
		}
		dbPrint( 4, "]\n" );
	}
}

/* puts a frame's header in front of a packet */
static MBUF *ppp_htonppp( PPP_HDR *hdr, MBUF *bp )
{
	MBUF *nbp;
	unsigned char *p;

	nbp = PP_pushdown( bp, 4 );
	p = nbp->data;
	*p++ = hdr->addr;
	*p++ = hdr->control;
	PP_put16( p, hdr->protocol );
	return nbp;
}

/* sends a packet as a frame: compresses its header as LCP agreed, escapes it, adds its check sum
   and writes it to the modem */
static long ppp_asy_send( MBUF *bp )
{
	PPP_HDR hdr;
	PPP_STR *ps;
	LCP_PDV *lcp;
	FRAME *fp;
	unsigned char *p;
	unsigned char *q;
	unsigned long accm;
	unsigned short fcs;
	long full_addr;
	long full_prot;
	long lcp_frame;
	long hlen;
	long c;

	ps = &PP_ppp_str;
	lcp = ps->fsm[LCP].pdv;
	fcs = 0xFFFF;
	accm = 0xFFFFFFFF;
	hlen = 4;
	ps->out_octets += PP_len_p( bp ) + 2;
	if( bp == NULL || bp->len < 4 ){
		ps->out_error++;
		return -1;
	}
	hdr.addr = bp->data[0];
	hdr.control = bp->data[1];
	hdr.protocol = PP_get16( bp->data + 2 );
	lcp_frame = ( hdr.protocol == PPP_LCP_PROTOCOL );
	if( !lcp_frame && ( lcp->remote.work & LCP_N_ACCM ) )
		accm = lcp->remote.accm;
	full_prot = ( !lcp_frame && ( lcp->remote.work & LCP_N_PFC ) && hdr.protocol < 0xFF ) ? 0 : 1;
	if( !full_prot )
		hlen--;
	full_addr = ( !lcp_frame && ( lcp->remote.work & LCP_N_ACFC ) ) ? 0 : 1;
	if( !full_addr )
		hlen -= 2;
	if( 0 ) full_addr = 0xFFFF ;	/* left out of the build */
	if( 0 ) full_addr = 0xFFFF ;	/* left out of the build */
	bp->len -= 4 - hlen;
	bp->data += 4 - hlen;
	p = bp->data;
	if( full_addr ){
		*p++ = hdr.addr;
		*p++ = hdr.control;
	}
	if( full_prot )
		*p++ = hdr.protocol >> 8;
	*p = hdr.protocol;

	fp = tx_frame;
	p = tx_frame->buf;
	fp->data = p;
	q = p;
	*q++ = PPP_FLAG;
	ps->out_flags++;
	while( ( c = PULLCHAR( &bp ) ) != -1 ){
		fcs = ( fcs >> 8 ) ^ PP_fcstab[( fcs ^ c ) & 0xFF];
		if( ( c < 0x20 && ( accm & ( 1 << c ) ) ) || c == PPP_ESCAPE || c == PPP_FLAG ){
			*q++ = PPP_ESCAPE;
			*q++ = c ^ PPP_TRANS;
		}else
			*q++ = c;
	}
	fcs ^= 0xFFFF;
	c = fcs & 0xFF;
	if( ( c < 0x20 && ( accm & ( 1 << c ) ) ) || c == PPP_ESCAPE || c == PPP_FLAG ){
		*q++ = PPP_ESCAPE;
		*q++ = c ^ PPP_TRANS;
	}else
		*q++ = c;
	c = fcs >> 8;
	if( ( c < 0x20 && ( accm & ( 1 << c ) ) ) || c == PPP_ESCAPE || c == PPP_FLAG ){
		*q++ = PPP_ESCAPE;
		*q++ = c ^ PPP_TRANS;
	}else
		*q++ = c;
	*q++ = PPP_FLAG;
	fp->len = q - fp->data;

	if( PPP_ConnectionStatus == PPP_CLOSED || PPP_ConnectionStatus == PPP_IDLE )
		return 0;
	if( !initializeTraceFlag ){
		initializeTraceFlag = 1;
		memset( txTraceBuf, 0, TRACE_LEN );
		memset( rxTraceBuf, 0, TRACE_LEN );
		txTracePtr = txTraceBuf;
		rxTracePtr = rxTraceBuf;
	}
	if( txTracePtr + fp->len < txTraceBuf + TRACE_LEN ){
		memcpy( txTracePtr, fp->data, fp->len );
		txTracePtr += fp->len;
	}
	return PP_ComWrite( fp->len, fp->data );
}

/* sends an IP packet, VJ compressed if IPCP agreed it */
short ppp_send( MBUF *bp )
{
	PPP_STR *ps;
	IPCP_PDV *ipcp;
	long protocol;

	ps = &PP_ppp_str;
	protocol = PPP_IP_PROTOCOL;
	if( ps->fsm[IPCP].state != FSM_OPENED ){
		ps->out_error++;
		return -1;
	}
	ipcp = ps->fsm[IPCP].pdv;
	if( ipcp->remote.work & IPCP_N_COMPRESS ){
		switch( PP_slhc_compress( ipcp->slhcp, &bp, ipcp->remote.slot_compress ) ){
		case SL_TYPE_IP:
			protocol = PPP_IP_PROTOCOL;
			break;
		case SL_TYPE_COMPRESSED_TCP:
			protocol = PPP_COMPR_PROTOCOL;
			break;
		case SL_TYPE_UNCOMPRESSED_TCP:
			protocol = PPP_UNCOMP_PROTOCOL;
			break;
		default:
			ps->out_error++;
			return -1;
		}
	}
	if( 0 )
		dbPrint( 4, "%02x ", protocol );	/* left out of the build */
	return ppp_output( 0, 0, protocol, bp );
}

/* sends a packet of a protocol */
short ppp_output( long unk_0, long unk_1, unsigned short protocol, MBUF *bp )
{
	PPP_STR *ps;
	PPP_HDR hdr;
	MBUF *nbp;

	ps = &PP_ppp_str;
	if( !ps->phase ){
		ps->out_error++;
		return -1;
	}
	hdr.addr = PPP_ADDR;
	hdr.control = PPP_CONTROL;
	hdr.protocol = protocol;
	nbp = ppp_htonppp( &hdr, bp );
	if( nbp == NULL ){
		ps->out_memory++;
		return -1;
	}
	return ppp_asy_send( nbp );
}

void ppp_ini_recv_buff( void )
{
	com_rd = com_buf;
	com_wr = com_buf;
}

/* takes the bytes the modem has, until a whole frame is in: 1 when one was handed on */
long ppp_recv( void )
{
	unsigned short got;
	unsigned char c;

	for( ;; ){
		if( com_rd == com_wr ){
			if( PP_ComRead( COM_LEN, com_buf, &got ) || got < 1 )
				break;
			com_rd = com_buf;
			com_wr = com_buf + got;
			if( !initializeTraceFlag ){
				initializeTraceFlag = 1;
				memset( txTraceBuf, 0, TRACE_LEN );
				memset( rxTraceBuf, 0, TRACE_LEN );
				txTracePtr = txTraceBuf;
				rxTracePtr = rxTraceBuf;
			}
			if( rxTracePtr + got < rxTraceBuf + TRACE_LEN ){
				memcpy( rxTracePtr, com_buf, got );
				rxTracePtr += got;
			}
		}
		if( ( c = *com_rd++ ) == PPP_FLAG ){
			if( rx_bp ){
				if( rx_bp->len < RX_LEN && rx_fcs == PPP_GOODFCS ){
					PP_trim_mbuf( &rx_bp, PP_len_p( rx_bp ) - 2 );
					ppp_proc( rx_bp );
					rx_bp = NULL;
					return 1;
				}else if( rx_bp && rx_bp->len > 0 )
					;		/* a bad frame: its report is compiled out */
			}
			rx_bp = NULL;
			continue;
		}
		if( c == PPP_ESCAPE ){
			rx_flags |= 1;
			continue;
		}
		if( rx_bp == NULL ){
			rx_bp = &rx_mbuf;
			rx_bp->data = &rx_buf[0];
			rx_bp->len = 0;
			rx_flags = 0;
			rx_fcs = 0xFFFF;
		}
		if( rx_flags & 1 ){
			rx_flags &= ~1;
			c ^= PPP_TRANS;
		}
		if( rx_bp->len < RX_LEN ){
			rx_bp->data[rx_bp->len++] = c;
			rx_fcs = ( rx_fcs >> 8 ) ^ PP_fcstab[( rx_fcs ^ c ) & 0xFF];
		}
	}
	if( PPP_ConnectionStatus == PPP_DIALING || PPP_ConnectionStatus == PPP_CONNECTING ){
		if( 0 ) { if( com_rd ) if( com_rd ) ; }	/* left out of the build */
		if( !PP_ComLineSence() )
			PPP_ConnectionStatus = PPP_DISCONNECTED;
	}
	return 0;
}

/* hands a frame to its protocol */
void ppp_proc( MBUF *bp )
{
	PPP_STR *ps;
	PPP_HDR hdr;
	IPCP_PDV *ipcp;
	MBUF *rbp;

	if( bp == NULL )
		return;
	ps = &PP_ppp_str;
	if( bp->data[0] == PPP_ADDR && bp->data[1] == PPP_CONTROL )
		PULL16( &bp );
	hdr.addr = PPP_ADDR;
	hdr.control = PPP_CONTROL;
	hdr.protocol = PULLCHAR( &bp );
	if( !( hdr.protocol & 1 ) )
		hdr.protocol = ( hdr.protocol << 8 ) | PULLCHAR( &bp );
	switch( hdr.protocol ){
	case PPP_IP_PROTOCOL:
		if( ps->fsm[IPCP].state != FSM_OPENED ){
			ps->in_error++;
			return;
		}
		PP_ip_route( bp, 0 );
		break;
	case PPP_COMPR_PROTOCOL:
		if( ps->fsm[IPCP].state != FSM_OPENED ){
			ps->in_error++;
			return;
		}
		ipcp = ps->fsm[IPCP].pdv;
		if( !( ipcp->local.work & IPCP_N_COMPRESS ) ){
			ps->in_error++;
			return;
		}
		if( PP_slhc_uncompress( ipcp->slhcp, &bp ) <= 0 ){
			ps->in_error++;
			return;
		}
		PP_ip_route( bp, 0 );
		break;
	case PPP_UNCOMP_PROTOCOL:
		if( ps->fsm[IPCP].state != FSM_OPENED ){
			ps->in_error++;
			return;
		}
		ipcp = ps->fsm[IPCP].pdv;
		if( !( ipcp->local.work & IPCP_N_COMPRESS ) ){
			ps->in_error++;
			return;
		}
		if( PP_slhc_remember( ipcp->slhcp, &bp ) <= 0 ){
			ps->in_error++;
			return;
		}
		PP_ip_route( bp, 0 );
		break;
	case PPP_LCP_PROTOCOL:
		ps->in_ncp[LCP]++;
		PP_fsm_proc( &ps->fsm[LCP], bp );
		break;
	case PPP_PAP_PROTOCOL:
		if( ps->phase == PHASE_AP || ps->phase == PHASE_READY ){
			ps->in_ncp[PAP]++;
			PP_pap_proc( &ps->fsm[PAP], bp );
			return;
		}
		ps->in_error++;
		if( ps->phase == PHASE_DEAD )
			lcp_opening( &ps->fsm[LCP] );
		break;
	case PPP_CHAP_PROTOCOL:
		if( ps->phase != PHASE_AP && ps->phase != PHASE_READY ){
			ps->in_error++;
			if( ps->phase == PHASE_DEAD )
				lcp_opening( &ps->fsm[LCP] );
			break;
		}
		ps->in_ncp[CHAP]++;
		PP_chap_proc( &ps->fsm[CHAP], bp );
		return;
	case PPP_IPCP_PROTOCOL:
		if( ps->phase != PHASE_READY ){
			ps->in_error++;
			break;
		}
		ps->in_ncp[IPCP]++;
		PP_fsm_proc( &ps->fsm[IPCP], bp );
		break;
	default:
		ps->in_unknown++;
		if( ( rbp = ppp_htonppp( &hdr, bp ) ) == NULL ){
			ps->in_memory++;
			return;
		}
		PULL16( &rbp );
		PP_fsm_send( &ps->fsm[LCP], PROT_REJ, 0, rbp );
		return;
	}
}

/* brings the link up or down */
short ppp_iostatus( short req )
{
	PPP_STR *ps;

	ps = &PP_ppp_str;
	switch( req ){
	case PARAM_UP:
		if( ps->phase == PHASE_DEAD )
			ps->phase = PHASE_LCP;
		PP_fsm_start( &ps->fsm[LCP] );
		return 0;
	case PARAM_DOWN:
		PP_fsm_down( &ps->fsm[LCP] );
		ps->phase = PHASE_DEAD;
		return 0;
	}
	return -1;
}

/* sets the link and its protocols up, and starts LCP */
short ppp_init( long unk )
{
	PPP_STR *ps;

	ps = &PP_ppp_str;
	memset( ps, 0, sizeof( PPP_STR ) );
	ps->phase = PHASE_DEAD;
	PP_lcp_init( ps );
	PP_pap_init( ps );
	PP_chap_init( ps );
	PP_ipcp_init( ps );
	ppp_iostatus( PARAM_UP );
	return 0;
}

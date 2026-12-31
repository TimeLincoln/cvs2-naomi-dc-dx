/* The network game's connection: the dial-up line opened with the network library (AvePPP) and the
   provider's settings, the name server, the game's server reached by a socket, and the line closed. */
#include "dc.h"
#include "scr.h"

extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern void CS_Music_Pause( int on ) ;

/* the network library's (AvePPP, its name server and sockets) */
typedef struct AvepppSerialParam {
	short	speed;
	short	stop;
	short	parity;
	short	databit;
	short	flow;
	long	reserved_1;
	long	reserved_2;
} AvepppSerialParam;

typedef struct AvepppTelephoneParam {
	short	dialtype;
	short	outside_line;
	short	timeout;
	short	dial_retry;
	short	dial_interval;
	char	*outside_number;
	long	reserved_1;
	long	reserved_2;
} AvepppTelephoneParam;

typedef struct AvepppConnectionParam {
	Uint32	his_ip;
	Uint32	my_ip;
	short	recognize;
	short	mru;
	long	magic_number;
	short	acfcomp;
	short	protocomp;
	short	vjcomp;
	long	reserved_1;
	long	reserved_2;
} AvepppConnectionParam;

typedef struct AvepppOpenParam {
	AvepppSerialParam	*serial;
	AvepppTelephoneParam	*telephone;
	AvepppConnectionParam	*pppconection;
	char	*login_script1;
	char	*login_script2;
	const char	*telephone_number;
	char	*login;
	char	*password;
	char	*signup;
	long	reserved_1;
	long	reserved_2;
} AvepppOpenParam;

struct in_addr {
	Uint32	s_addr;
};

struct sockaddr_in {
	short	sin_family;
	Uint16	sin_port;
	struct in_addr	sin_addr;
	char	sin_zero[8];
};

struct hostent {
	char	*h_name;
	char	**h_aliases;
	int	h_addrtype;
	int	h_length;
	char	**h_addr_list;
};

extern short AvepppInitialize( void ) ;
extern void AvepppTerminate( void ) ;
extern short AvepppOpen( AvepppOpenParam *param ) ;
extern short AvepppClose( short hn ) ;
extern void AvepppSetDns( unsigned long my_ip, unsigned long his_ip, unsigned long my_dns1, unsigned long my_dns2, unsigned long his_dns1, unsigned long his_dns2 ) ;
extern void AvepppGetDns( Uint32 *my_ip, Uint32 *his_ip, Uint32 *my_dns1, Uint32 *my_dns2, Uint32 *his_dns1, Uint32 *his_dns2 ) ;
extern void ADNS_Initialize( char *domain, Uint32 dns ) ;
extern void ADNS_Finalize( void ) ;
extern int socket( int domain, int type, int protocol ) ;
extern int connect( int s, struct sockaddr_in *name, int len ) ;
extern struct hostent *gethostbyname( char *name ) ;
extern Uint16 htons( Uint16 x ) ;
extern int sock_close( int s ) ;	/* the socket closed */
extern void vsInitVSyncProc( Sint32 ( *func )( void ) ) ;	/* the routine the library runs while it waits */
extern void vsFinishVSyncProc( void ) ;
extern Sint32 AT_init( int a ) ;
extern short AT_disp( void *arg ) ;

/* the network game's other modules */
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_new_ck( int key ) ;
extern void Dcon_Work_Init( void ) ;

extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 DialType ;	/* the dial type: 0 tone, 1 pulse */
extern Uint8 net_line_up ;	/* the line is open */
extern Uint8 COM_R_No_0 ;	/* the connection's step */
extern Uint8 COM_R_No_1 ;	/* the step within it */
extern Uint8 COM_R_No_2 ;
extern Uint8 COM_R_No_3 ;
extern Uint8 net_line_close_step ;	/* the line's closing step */
extern Sint8 COM_RET ;
extern Uint8 Net_mode_state ;
extern Sint16 Vs_Cnt_0 ;	/* the connection's timer */
extern Sint16 Vs_Cnt_1 ;	/* the dials left */
extern Sint16 Vs_Cnt_2 ;
extern Sint8 SEL_PLAYER ;
extern Uint8 net_exit_flag ;
extern Uint8 net_mdm_kind ;
extern int net_sock ;	/* the socket to the game's server */
extern Sint32 Connect_cansel_ctr ;	/* the frames the cancel button has been held */
extern Sint16 isp_ping_timer ;
extern Uint16 isp_ping_flag ;
extern Sint32 isp_rest_timer ;
extern Sint16 DISCONNECT_FLAG ;

/* a long's bytes reversed, for the network's order */
#define SWAP32( x )	( ( ( x ) & 0xff00 ) << 8 | ( ( x ) & 0xff0000 ) >> 8 | ( ( x ) & 0xff000000 ) >> 24 \
	| ( ( x ) & 0xff ) << 24 )

Sint32 vSyncCallbackProc( void ) ;
Sint32 ppp_lib_on( void ) ;
void avetcp_terminate( void ) ;
void dialing_00( void ) ;
void dialing_10_00( void ) ;
void dialing_10_01( void ) ;
void dialing_10_02( void ) ;
void dialing_10( void ) ;
void dialing_20( void ) ;
void dialing_30( void ) ;
void dialing_40( void ) ;
void dialing_50( void ) ;
void dialing_60( void ) ;
void dialing_70( void ) ;
void dialing_proc( void ) ;
Sint32 ppp_close( void ) ;
Sint32 tcp_init( Sint8 port ) ;
void internet_connect_00( void ) ;
void internet_connect_10( void ) ;
void internet_to_modem( void ) ;
void internet_disconnect( void ) ;

static Sint32 ppp_hn ;		/* the line's handle */
static char ppp_domain[128] ;
static Uint32 ppp_dns1, ppp_dns2 ;	/* the name servers, in the network's order */
static AvepppStatus ppp_st ;
static Sint8 ppp_err ;		/* why the connection failed */
static Uint32 ppp_myip, ppp_hisip, ppp_mydns1, ppp_mydns2, ppp_hisdns1, ppp_hisdns2 ;
static AvepppSerialParam ppp_serial ;
static AvepppTelephoneParam ppp_tel ;
static AvepppConnectionParam ppp_con ;
static AvepppOpenParam ppp_prm ;
static char ppp_outside[8] ;
static const char ppp_tel_no[] = "186005363121201" ;	/* the provider's access number */

/* the routine the network library runs while it waits: the screen still drawn */
Sint32 vSyncCallbackProc( void )
{
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	scene_disp_h() ;
	nlWaitVSync() ;
	return 0 ;
}

Sint32 ppp_lib_on( void )
{
	Sint32 ret ;

	ret = AT_init( 0 ) ;
	return ret ;
}

void avetcp_terminate( void )
{
	AT_disp( 0 ) ;
}

/* the line opened */
void dialing_00( void )
{
	vsInitVSyncProc( vSyncCallbackProc ) ;
	COM_R_No_1 ++ ;
	COM_R_No_2 = COM_R_No_3 = 0 ;
	dialing_10() ;
}

/* the line's settings: the port, the dialling, PPP, the scripts, the number and the account */
void dialing_10_00( void )
{
	MDM_SCR scr ;

	ppp_prm.serial = &ppp_serial ;
	ppp_prm.telephone = &ppp_tel ;
	ppp_prm.pppconection = &ppp_con ;
	mdm_scr_set( net_mdm_kind, &scr ) ;
	ppp_prm.login_script1 = scr.init ;
	ppp_prm.login_script2 = scr.dial ;
	ppp_prm.reserved_1 = 0 ;
	ppp_prm.reserved_2 = 0 ;
	ppp_prm.serial->speed = 7 ;
	ppp_prm.serial->stop = 0 ;
	ppp_prm.serial->parity = 2 ;
	ppp_prm.serial->flow = 0 ;
	ppp_prm.serial->databit = 0 ;
	ppp_prm.serial->reserved_1 = 0 ;
	ppp_prm.serial->reserved_2 = 0 ;
	ppp_prm.telephone->dialtype = DialType ;
	ppp_prm.telephone->outside_line = net_outside_flag ;
	ppp_prm.telephone->timeout = 120 ;
	ppp_prm.telephone->dial_retry = 0 ;
	ppp_prm.telephone->dial_interval = 30 ;
	ppp_prm.telephone->outside_number = ppp_outside ;
	ppp_prm.telephone->reserved_1 = 0 ;
	ppp_prm.telephone->reserved_2 = 0 ;
	ppp_prm.pppconection->mru = 1500 ;
	ppp_prm.pppconection->magic_number = 0x12345678 ;
	ppp_prm.pppconection->acfcomp = 0 ;
	ppp_prm.pppconection->protocomp = 0 ;
	ppp_prm.pppconection->vjcomp = 0 ;
	ppp_prm.pppconection->recognize = 4 ;
	ppp_prm.pppconection->reserved_1 = 0 ;
	ppp_prm.pppconection->reserved_2 = 0 ;
	ppp_prm.login = "mmducp1" ;
	ppp_prm.password = "cpcm1" ;
	ppp_prm.telephone_number = ppp_tel_no ;
	memset( ppp_outside, 0, 8 ) ;
	if( net_outside_flag ){
		strcpy( ppp_outside, net_outside_no ) ;
		ppp_outside[strlen( ppp_outside )] = ',' ;
	}
	COM_R_No_2 ++ ;
}

void dialing_10_01( void )
{
	COM_R_No_2 ++ ;
	Vs_Cnt_1 = 3 ;
	Vs_Cnt_2 = 2 ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	Vs_Cnt_0 = 32 ;
	tk_disp_dialog( 24 ) ;
	screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
	sdStreamStopN() ;
}

void dialing_10_02( void )
{
	Vs_Cnt_0 -- ;
	if( Vs_Cnt_0 > 0 ) return ;
	COM_R_No_1 ++ ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	Vs_Cnt_0 = 100 ;
	net_exit_flag = 1 ;
	net_line_up = 1 ;
	Connect_cansel_ctr = 0 ;
	AvepppInitialize() ;
	ppp_lib_on() ;
	AvepppSetDns( 0, 0, 0, 0, 0, 0 ) ;
	ppp_hn = AvepppOpen( &ppp_prm ) ;
}

void dialing_10( void )
{
	static void ( *ppp_0_tbl[] )( void ) = {
		dialing_10_00, dialing_10_01, dialing_10_02,
	} ;

	ppp_0_tbl[COM_R_No_2]() ;
}

/* waited on: the cancel button held a second gives up */
void dialing_20( void )
{
	net_exit_flag = 1 ;
	if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
	else Connect_cansel_ctr = 0 ;
	if( Connect_cansel_ctr > 60 ) Vs_Cnt_0 = 0 ;
	if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
	else AvepppGetStatus( &ppp_st ) ;
}

/* the line's state: open, or why it failed */
void dialing_30( void )
{
	net_exit_flag = 1 ;
	ppp_err = -8 ;
	if( ppp_st.phase == AvepppConnectEstablished ){
		COM_R_No_1 ++ ;
	}
	else {
		if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
		else Connect_cansel_ctr = 0 ;
		if( Connect_cansel_ctr > 60 ){
			COM_R_No_0 = 5 ;
			COM_R_No_1 = 0 ;
			sdStreamStopN() ;
			ppp_err = -19 ;
			return ;
		}
		if( ppp_st.phase == AvepppConnectFail || ppp_st.phase == AvepppConnectDisconnected ){
			switch( ppp_st.last_error ){
			case AvepppErrorBusy :
				ppp_err = -12 ;
				break ;
			case AvepppErrorNoDialTone :
				if( Net_mode_state != 3 ){
					ppp_err = -14 ;
					Vs_Cnt_2 = 0 ;
					break ;
				}
				if( -- Vs_Cnt_2, Vs_Cnt_2 ){
					COM_R_No_1 = 7 ;
					COM_R_No_2 = 0 ;
					Connect_cansel_ctr = 0 ;
					return ;
				}
				else {
					ppp_err = -14 ;
					Vs_Cnt_2 = 0 ;
					break ;
				}
			case AvepppErrorAuth :
				ppp_err = -13 ;
				break ;
			case AvepppErrorModem :
				if( -- Vs_Cnt_1, Vs_Cnt_1 ){
					COM_R_No_1 = 7 ;
					COM_R_No_2 = 0 ;
					Connect_cansel_ctr = 0 ;
					return ;
				}
				else Vs_Cnt_1 = 0 ;
			case AvepppErrorScript :
			case AvepppErrorLcp :
			case AvepppErrorIpcp :
			case AvepppErrorTcp :
			case AvepppErrorNon :
			default :
				ppp_err = -8 ;
				break ;
			}
			COM_R_No_0 = 5 ;
			COM_R_No_1 = 0 ;
			sdStreamStopN() ;
		}
		else {
			COM_R_No_1 = 2 ;
			Vs_Cnt_0 = 100 ;
		}
	}
}

/* the name server set up */
void dialing_40( void )
{
	net_exit_flag = 1 ;
	strcpy( ppp_domain, "" ) ;
	AvepppGetDns( &ppp_myip, &ppp_hisip, &ppp_mydns1, &ppp_mydns2, &ppp_hisdns1, &ppp_hisdns2 ) ;
	ppp_dns1 = SWAP32( ppp_mydns1 ) ;
	ppp_dns2 = SWAP32( ppp_mydns2 ) ;
	ADNS_Initialize( ppp_domain, ppp_dns1 ) ;
	COM_R_No_1 ++ ;
}

void dialing_50( void )
{
	if( -- dcon_tk_w.timer[0] > 0 ) return ;
	sdStreamStopN() ;
	COM_R_No_1 ++ ;
}

void dialing_60( void )
{
	if( -- dcon_tk_w.timer[0] > 0 ) return ;
	COM_R_No_0 ++ ;
	COM_R_No_1 = 0 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
}

/* the line closed to dial again */
void dialing_70( void )
{
	switch( COM_R_No_2 ){
	case 0 :
		COM_R_No_2 ++ ;
		net_line_close_step = 0 ;
		break ;
	case 1 :
		if( ppp_close() ){
			COM_R_No_2 ++ ;
			Vs_Cnt_0 = 300 ;
		}
		break ;
	case 2 :
		if( tk_sw_new_ck( 0x8000 ) ) Connect_cansel_ctr ++ ;
		else Connect_cansel_ctr = 0 ;
		if( Connect_cansel_ctr > 60 ){
			COM_R_No_0 = 5 ;
			COM_R_No_1 = 0 ;
			Vs_Cnt_0 = 0 ;
			sdStreamStopN() ;
			ppp_err = -19 ;
		}
		else {
			Vs_Cnt_0 -- ;
			if( Vs_Cnt_0 < 0 ){
				COM_R_No_1 = 1 ;
				COM_R_No_2 = 2 ;
				Vs_Cnt_0 = 0 ;
			}
		}
		break ;
	}
}

/* the line's connection run a step */
void dialing_proc( void )
{
	static void ( *ppp_tbl[] )( void ) = {
		dialing_00, dialing_10, dialing_20, dialing_30, dialing_40, dialing_50, dialing_60, dialing_70,
	} ;

	ppp_tbl[COM_R_No_1]() ;
}

/* the line closed and the library finished: 1 when done */
Sint32 ppp_close( void )
{
	register Sint32 ret = 0 ;

	net_exit_flag = 1 ;
	switch( net_line_close_step ){
	case 0 :
		net_line_close_step ++ ;
		Vs_Cnt_0 = 100 ;
		AvepppClose( ppp_hn ) ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 < 0 ) net_line_close_step ++ ;
		break ;
	case 2 :
		AvepppGetStatus( &ppp_st ) ;
		if( ppp_st.phase == AvepppConnectUnused || ppp_st.phase == AvepppConnectFail ) net_line_close_step ++ ;
		else {
			net_line_close_step = 1 ;
			Vs_Cnt_0 = 100 ;
		}
		break ;
	case 3 :
		ADNS_Finalize() ;
		avetcp_terminate() ;
		AvepppTerminate() ;
		vsFinishVSyncProc() ;
		net_line_up = 0 ;
		ret = 1 ;
		net_line_close_step = 0 ;
		break ;
	}
	return ret ;
}

/* the game's server reached on one of its two ports: 0, or -1 */
Sint32 tcp_init( Sint8 port )
{
	struct sockaddr_in adr ;
	struct hostent *hp ;
	char *src, *dst ;
	int i ;

	if( ( net_sock = socket( 2, 1, 0 ) ) < 0 ) return -1 ;
	memset( &adr, 0, sizeof( adr ) ) ;
	adr.sin_family = 2 ;
	if( port == 0 ) adr.sin_port = htons( 9700 ) ;
	else adr.sin_port = htons( 9876 ) ;
	if( ( hp = gethostbyname( "ca1201.mmcp6" ) ) == NULL ){
		sock_close( net_sock ) ;
		return -1 ;
	}
	src = hp->h_addr_list[0] ;
	dst = ( char * )&adr.sin_addr ;
	for( i = 4 ; i ; i -- ) *dst ++ = *src ++ ;
	if( connect( net_sock, &adr, 16 ) < 0 ){
		sock_close( net_sock ) ;
		return -1 ;
	}
	return 0 ;
}

void internet_connect_00( void )
{
	dialing_proc() ;
}

/* the game's server reached */
void internet_connect_10( void )
{
	if( tcp_init( 1 ) == -1 ){
		COM_R_No_0 = 5 ;
		ppp_err = -17 ;
	} else {
		COM_R_No_0 ++ ;
		COM_R_No_1 = 0 ;
		COM_R_No_2 = 0 ;
		isp_rest_timer = 54000 ;
		isp_ping_timer = 7200 ;
		isp_ping_flag = 1 ;
		DISCONNECT_FLAG = 0 ;
	}
}

/* the socket and the line closed after a game */
void internet_to_modem( void )
{
	net_exit_flag = 1 ;
	switch( COM_R_No_1 ){
	case 0 :
		COM_R_No_1 ++ ;
		sdStreamStopN() ;
		break ;
	case 1 :
		COM_R_No_1 ++ ;
		net_line_close_step = COM_R_No_3 = 0 ;
		Vs_Cnt_0 = 60 ;
		sock_close( net_sock ) ;
		break ;
	case 2 :
		if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
		break ;
	case 3 :
		if( ppp_close() ){
			CS_Music_Pause( 0 ) ;
			COM_R_No_1 ++ ;
			COM_R_No_3 = COM_R_No_2 = 0 ;
		}
		break ;
	case 4 :
		net_exit_flag = 0 ;
		COM_R_No_1 ++ ;
		dcon_tk_w.timer[0] = 32 ;
		tk_disp_dialog_matching() ;
		break ;
	case 5 :
		net_exit_flag = 0 ;
		if( -- dcon_tk_w.timer[0] > 0 ) break ;
		COM_R_No_1 ++ ;
		sdStreamStopN() ;
		break ;
	case 6 :
		COM_R_No_0 = 8 ;
		COM_R_No_1 = COM_R_No_2 = COM_R_No_3 = 0 ;
		if( USER_PL_ID ) SEL_PLAYER = 2 ;
		else SEL_PLAYER = 1 ;
		break ;
	}
}

/* the socket and the line closed after an error */
void internet_disconnect( void )
{
	switch( COM_R_No_1 ){
	case 0 :
		COM_R_No_1 ++ ;
		sdStreamStopN() ;
		break ;
	case 1 :
		COM_R_No_1 ++ ;
		sock_close( net_sock ) ;
		Vs_Cnt_0 = 60 ;
		COM_R_No_3 = 0 ;
		net_line_close_step = 0 ;
		break ;
	case 2 :
		if( -- Vs_Cnt_0 < 0 ) COM_R_No_1 ++ ;
		break ;
	case 3 :
		if( ppp_close() ){
			sdStreamStopN() ;
			COM_R_No_0 = 16 ;
			COM_RET = ppp_err ;
		}
		break ;
	}
}

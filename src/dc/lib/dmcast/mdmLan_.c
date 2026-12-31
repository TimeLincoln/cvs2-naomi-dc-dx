/* mdmLan_: mdmAPI's driver for a modem on the serial port: moves bytes between the callers and the ring
   buffers the port's interrupts fill and empty, keeps the port's settings and hangs the modem up. */

#define get_imask()	_builtin_get_imask()
#define set_imask( m )	_builtin_set_imask( m )

/* the serial port (SCIF) */
#define SCSMR2	( *( volatile short * )0xFFE80000 )
#define SCSCR2	( *( volatile short * )0xFFE80008 )
#define SCFTDR2	( *( volatile char * )0xFFE8000C )
#define SCFSR2	( *( volatile short * )0xFFE80010 )
#define SCFRDR2	( *( volatile char * )0xFFE80014 )
#define SCFDR2	( *( volatile short * )0xFFE8001C )

/* SCSMR2's and SCFSR2's bits */
#define SCSMR_CHR	0x40		/* 7-bit characters */
#define SCSMR_PE	0x20		/* parity */
#define SCSMR_OE	0x10		/* odd parity */
#define SCSMR_STOP	0x08		/* two stop bits */
#define SCFSR_BRK	0x10		/* a break received */

/* a port's settings' values (mdmAPI.h's names) */
#define MDD_MCR_DTR_OFF		0x00
#define MDD_MCR_DTR_ON		0x01
#define MDD_MCR_RTS_ON		0x02
#define MDD_LCR_CHARLEN_7	0x02
#define MDD_LCR_CHARLEN_8	0x03
#define MDD_LCR_STOPBIT_1B	0x00
#define MDD_LCR_STOPBIT_2B	0x04
#define MDD_LCR_PARITY_NONE	0x00
#define MDD_LCR_PARITY_ODD	0x08
#define MDD_LCR_PARITY_EVEN	0x18
#define MDD_LINESPEED_300	1
#define MDD_LINESPEED_1200	2
#define MDD_LINESPEED_2400	3
#define MDD_LINESPEED_4800	4
#define MDD_LINESPEED_9600	6
#define MDD_LINESPEED_14400	8
#define MDD_LINESPEED_19200	10
#define MDD_LINESPEED_38400	27
#define MDD_LINESPEED_57600	46
#define MDD_LINESPEED_115200	51
#define MDD_LINESPEED_230400	53
#define MDD_LINESPEED_460800	54

/* a port's settings (mdmAPI.h) */
typedef struct {
	char Dtr;
	char Rts;
	char CharLen;
	char Parity;
	char StopBit;
	char SetBreak;
	char LineSpeed;
	char Cts;
	char Dsr;
	char Ri;
	char Dcd;
	char Brk;
} MDS_DCB;

unsigned long syTmrGetCount( void );
unsigned long syTmrDiffCount( unsigned long start, unsigned long end );
unsigned long syTmrCountToMicro( unsigned long count );
void lanDdalOpen( void );
void lanDdalClose( void );
void lanDdalSetBaudRate( float baud );

/* the ring buffers (lanDDAL_) */
extern unsigned long lanDdalTxBufferSize;
extern unsigned long lanDdalRxBufferSize;
extern char *lanDdalTxBuffer;
extern char *lanDdalTxBufferReadPtr;
extern char *lanDdalTxBufferWritePtr;
extern long lanDdalTxLeastSize;		/* the room left */
extern char *lanDdalRxBuffer;
extern char *lanDdalRxBufferReadPtr;
extern char *lanDdalRxBufferWritePtr;
extern long lanDdalRxLeastSize;
extern long lanDdalLineSpeed;		/* the dcb's code for it */

void lanSetCommState( MDS_DCB dcb );
void lanSetCommState2( long h, MDS_DCB dcb );
void lanGetCommState2( long h, MDS_DCB *dcb );
void lanSetSpeed( unsigned long speed );
void lanPurgeTxBuffer( long h );
void lanPurgeRxBuffer( long h );
void lanHangUp( long h );

volatile long lanTxStop;			/* the sending interrupt is off: the buffer ran empty */
volatile long lanRxStop;			/* the receiving interrupt is off: the buffer ran full */
volatile long lanScifReg;		/* the last port register set */
long lanDtr;			/* DTR is on */
MDS_DCB lanDcb;
char lanOpenStatus;		/* the port is open */
long lanReadCount;
long lanWriteCount;

/* waits ms milliseconds */
void lanWait( unsigned long ms )
{
	unsigned long start;

	start = syTmrGetCount();
	do
		;
	while( syTmrCountToMicro( syTmrDiffCount( start, syTmrGetCount() ) ) <= ms * 1000 );
}

void lanDropDtr( long h )
{
	lanGetCommState2( h, &lanDcb );
	lanDcb.Dtr = MDD_MCR_DTR_OFF;
	lanSetCommState2( h, lanDcb );
}

void lanEnableDtr( long h )
{
	lanGetCommState2( h, &lanDcb );
	lanDcb.Dtr = MDD_MCR_DTR_ON;
	lanSetCommState2( h, lanDcb );
}

long lanRxAvailSize( long h )
{
	return lanDdalRxBufferSize - lanDdalRxLeastSize;
}

long lanRxFreeSize( long h )
{
	return lanDdalRxLeastSize;
}

long lanTxAvailSize( long h )
{
	return lanDdalTxBufferSize - lanDdalTxLeastSize;
}

long lanTxFreeSize( long h )
{
	return lanDdalTxLeastSize;
}

void lanInit( char *tx, char *rx, unsigned long tx_size, unsigned long rx_size )
{
	short imask;

	imask = get_imask();
	set_imask( 15 );
	lanTxStop = 0;
	lanRxStop = 0;
	lanDdalTxBuffer = tx;
	lanDdalTxBufferSize = tx_size;
	lanDdalRxBuffer = rx;
	lanDdalRxBufferSize = rx_size;
	lanDcb.Dtr = MDD_MCR_DTR_ON;
	lanDtr = 1;
	lanDcb.Rts = MDD_MCR_RTS_ON;
	lanDcb.CharLen = MDD_LCR_CHARLEN_8;
	lanDcb.Parity = MDD_LCR_PARITY_NONE;
	lanDcb.LineSpeed = MDD_LINESPEED_115200;
	lanDcb.Cts = 0;
	lanDcb.Dsr = 0;
	lanDcb.Ri = 0;
	lanDcb.Dcd = 0;
	lanDcb.Brk = 0;
	lanOpenStatus = 0;
	set_imask( imask );
}

long lanOpen( long dev )
{
	short imask;
	unsigned long i;
	long ret;

	if( lanOpenStatus != 1 ){
		imask = get_imask();
		set_imask( 15 );
		lanDdalTxBufferReadPtr = lanDdalTxBufferWritePtr = lanDdalTxBuffer;
		lanDdalTxLeastSize = lanDdalTxBufferSize;
		lanDdalRxBufferReadPtr = lanDdalRxBufferWritePtr = lanDdalRxBuffer;
		lanDdalRxLeastSize = lanDdalRxBufferSize;
		for( i = 0 ; i < lanDdalTxBufferSize ; i++ )
			lanDdalTxBuffer[i] = 0;
		for( i = 0 ; i < lanDdalRxBufferSize ; i++ )
			lanDdalRxBuffer[i] = 0;
		lanDdalOpen();
		lanOpenStatus = 1;
		lanSetCommState( lanDcb );
		ret = 0;
		lanWriteCount = 0;
		lanReadCount = 0;
		set_imask( imask );
	}else
		ret = -1;
	return ret;
}

long lanRead( long h, char *buf, long size )
{
	short imask;
	long n;

	n = size;
	lanReadCount++;
	if( lanOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		while( lanDdalRxBufferSize - lanDdalRxLeastSize > 0 && n > 0 ){
			*buf++ = *lanDdalRxBufferReadPtr++;
			lanDdalRxLeastSize++;
			n--;
			if( lanDdalRxBufferReadPtr >= lanDdalRxBuffer + lanDdalRxBufferSize )
				lanDdalRxBufferReadPtr = lanDdalRxBuffer;
		}
		if( lanRxStop == 1 && size > 0 ){
			lanRxStop = 0;
			SCSCR2 |= 0x40;
			lanScifReg = SCSCR2;
		}
		set_imask( imask );
		return size - n;
	}
	return 0;
}

long lanWrite( long h, char *buf, long size )
{
	short imask;
	long n;

	n = size;
	lanWriteCount++;
	if( lanOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		while( lanDdalTxLeastSize > 0 && n > 0 ){
			*lanDdalTxBufferWritePtr++ = *buf++;
			lanDdalTxLeastSize--;
			n--;
			if( lanDdalTxBufferWritePtr >= lanDdalTxBuffer + lanDdalTxBufferSize )
				lanDdalTxBufferWritePtr = lanDdalTxBuffer;
		}
		if( lanTxStop == 1 && size > 0 ){
			lanTxStop = 0;
			SCSCR2 |= 0x80;
			lanScifReg = SCSCR2;
		}
		set_imask( imask );
		return size - n;
	}
	return 0;
}

void lanSetCommState( MDS_DCB dcb )
{
	short imask;

	if( lanOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		switch( dcb.CharLen ){
		case MDD_LCR_CHARLEN_8:
			SCSMR2 &= ~SCSMR_CHR;
			break;
		case MDD_LCR_CHARLEN_7:
			SCSMR2 |= SCSMR_CHR;
			break;
		}
		lanScifReg = SCSMR2;
		switch( dcb.StopBit ){
		case MDD_LCR_STOPBIT_1B:
			SCSMR2 &= ~SCSMR_STOP;
			break;
		case MDD_LCR_STOPBIT_2B:
			SCSMR2 |= SCSMR_STOP;
			break;
		}
		lanScifReg = SCSMR2;
		switch( dcb.Parity ){
		case MDD_LCR_PARITY_NONE:
			SCSMR2 &= ~SCSMR_PE;
			break;
		case MDD_LCR_PARITY_EVEN:
			SCSMR2 |= SCSMR_PE;
			SCSMR2 &= ~SCSMR_OE;
			break;
		case MDD_LCR_PARITY_ODD:
			SCSMR2 |= SCSMR_PE;
			SCSMR2 |= SCSMR_OE;
			lanScifReg = SCSMR2;
			break;
		}
		lanScifReg = SCSMR2;
		if( !dcb.Dtr ){
			if( lanDtr == 1 ){
				lanHangUp( 2 );
				lanDtr = 0;
			}
		}else
			lanDtr = 1;
		lanSetSpeed( dcb.LineSpeed );
		if( 0 )		/* the port has no RTS to set */
			dcb.Rts;
		set_imask( imask );
	}
}

void lanSetCommState2( register long h, MDS_DCB dcb )
{
	short imask;

	if( lanOpenStatus ){
		imask = get_imask();
		set_imask( 15 );
		switch( dcb.CharLen ){
		case MDD_LCR_CHARLEN_8:
			SCSMR2 &= ~SCSMR_CHR;
			break;
		case MDD_LCR_CHARLEN_7:
			SCSMR2 |= SCSMR_CHR;
			break;
		}
		lanScifReg = SCSMR2;
		switch( dcb.StopBit ){
		case MDD_LCR_STOPBIT_1B:
			SCSMR2 &= ~SCSMR_STOP;
			break;
		case MDD_LCR_STOPBIT_2B:
			SCSMR2 |= SCSMR_STOP;
			break;
		}
		lanScifReg = SCSMR2;
		switch( dcb.Parity ){
		case MDD_LCR_PARITY_NONE:
			SCSMR2 &= ~SCSMR_PE;
			break;
		case MDD_LCR_PARITY_EVEN:
			SCSMR2 |= SCSMR_PE;
			SCSMR2 &= ~SCSMR_OE;
			break;
		case MDD_LCR_PARITY_ODD:
			SCSMR2 |= SCSMR_PE;
			SCSMR2 |= SCSMR_OE;
			lanScifReg = SCSMR2;
			break;
		}
		lanScifReg = SCSMR2;
		if( !dcb.Dtr ){
			if( lanDtr == 1 ){
				lanHangUp( h );
				lanDtr = 0;
			}
		}else
			lanDtr = 1;
		lanSetSpeed( dcb.LineSpeed );
		set_imask( imask );
	}
}

/* sets the port's speed from the dcb's code for it */
void lanSetSpeed( unsigned long speed )
{
	lanDdalLineSpeed = speed;
	switch( speed ){
	case MDD_LINESPEED_300:
		speed = 300;
		break;
	case MDD_LINESPEED_1200:
		speed = 1200;
		break;
	case MDD_LINESPEED_2400:
		speed = 2400;
		break;
	case MDD_LINESPEED_4800:
		speed = 4800;
		break;
	case MDD_LINESPEED_9600:
		speed = 9600;
		break;
	case MDD_LINESPEED_14400:
		speed = 14400;
		break;
	case MDD_LINESPEED_19200:
		speed = 19200;
		break;
	case MDD_LINESPEED_38400:
		speed = 38400;
		break;
	case MDD_LINESPEED_57600:
		speed = 57600;
		break;
	case MDD_LINESPEED_115200:
		speed = 115200;
		break;
	case MDD_LINESPEED_230400:
		speed = 230400;
		break;
	case MDD_LINESPEED_460800:
		speed = 460800;
		break;
	}
	lanDdalSetBaudRate( speed );
}

void lanGetCommState2( long h, MDS_DCB *dcb )
{
	short imask;
	char smr;

	imask = get_imask();
	set_imask( 15 );
	dcb->Ri = 1;
	dcb->Cts = 1;
	dcb->Dsr = 1;
	dcb->Dtr = MDD_MCR_DTR_ON;
	dcb->Rts = MDD_MCR_RTS_ON;
	smr = SCSMR2;
	if( smr & SCSMR_CHR )
		dcb->CharLen = MDD_LCR_CHARLEN_7;
	else
		dcb->CharLen = MDD_LCR_CHARLEN_8;
	if( !( smr & SCSMR_PE ) )
		dcb->Parity = MDD_LCR_PARITY_NONE;
	else if( !( smr & SCSMR_OE ) )
		dcb->Parity = MDD_LCR_PARITY_EVEN;
	else
		dcb->Parity = MDD_LCR_PARITY_ODD;
	if( !( smr & SCSMR_STOP ) )
		dcb->StopBit = MDD_LCR_STOPBIT_1B;
	else
		dcb->StopBit = MDD_LCR_STOPBIT_2B;
	dcb->SetBreak = ( SCFSR2 & SCFSR_BRK ) >> 4;
	dcb->LineSpeed = lanDdalLineSpeed;
	dcb->Dcd = 1;
	dcb->Dtr = lanDtr;
	dcb->Brk = 0;
	set_imask( imask );
}

void lanGetCommState( MDS_DCB *dcb )
{
	short imask;
	char smr;

	imask = get_imask();
	set_imask( 15 );
	dcb->Ri = 1;
	dcb->Cts = 1;
	dcb->Dsr = 1;
	dcb->Dtr = MDD_MCR_DTR_ON;
	dcb->Rts = MDD_MCR_RTS_ON;
	smr = SCSMR2;
	if( smr & SCSMR_CHR )
		dcb->CharLen = MDD_LCR_CHARLEN_7;
	else
		dcb->CharLen = MDD_LCR_CHARLEN_8;
	if( !( smr & SCSMR_PE ) )
		dcb->Parity = MDD_LCR_PARITY_NONE;
	else if( !( smr & SCSMR_OE ) )
		dcb->Parity = MDD_LCR_PARITY_EVEN;
	else
		dcb->Parity = MDD_LCR_PARITY_ODD;
	if( !( smr & SCSMR_STOP ) )
		dcb->StopBit = MDD_LCR_STOPBIT_1B;
	else
		dcb->StopBit = MDD_LCR_STOPBIT_2B;
	dcb->SetBreak = ( SCFSR2 & SCFSR_BRK ) >> 4;
	dcb->LineSpeed = lanDdalLineSpeed;
	dcb->Dcd = 1;
	dcb->Dtr = lanDtr;
	dcb->Brk = 0;
	set_imask( imask );
}

void lanPurgeTxBuffer( long h )
{
	short imask;

	if( lanOpenStatus != 0 ){
		imask = get_imask();
		set_imask( 15 );
		lanDdalTxBufferReadPtr = lanDdalTxBufferWritePtr = lanDdalTxBuffer;
		lanDdalTxLeastSize = lanDdalTxBufferSize;
		set_imask( imask );
	}
}

void lanPurgeRxBuffer( long h )
{
	short imask;

	if( lanOpenStatus != 0 ){
		imask = get_imask();
		set_imask( 15 );
		lanDdalRxBufferReadPtr = lanDdalRxBufferWritePtr = lanDdalRxBuffer;
		lanDdalRxLeastSize = lanDdalRxBufferSize;
		set_imask( imask );
	}
}

void lanClose( long h )
{
	lanDdalClose();
	lanTxStop = 0;
	lanRxStop = 0;
	if( lanOpenStatus ){
		lanOpenStatus = 0;
		lanHangUp( h );
	}
}

void lanFinish( void )
{
}

/* hangs the modem up: "AT", then "+++" and "ATH" if it is on line, each waiting for its answer */
void lanHangUp( long h )
{
	volatile char dummy;		/* what the port reads back */
	unsigned long start;
	unsigned long t;
	short imask;
	char buf[4];			/* the last four characters received */

	imask = get_imask();
	set_imask( 15 );
	lanPurgeTxBuffer( h );
	lanPurgeRxBuffer( h );
	SCFTDR2 = 'A';
	dummy = SCFTDR2;
	SCFTDR2 = 'T';
	dummy = SCFTDR2;
	SCFTDR2 = '\r';
	dummy = SCFTDR2;
	buf[0] = buf[1] = buf[2] = buf[3] = 0;
	start = syTmrGetCount();
	while( syTmrCountToMicro( syTmrDiffCount( start, syTmrGetCount() ) ) < 500000 ){
		if( ( unsigned char )SCFDR2 ){
			buf[0] = buf[1];
			buf[1] = buf[2];
			buf[2] = buf[3];
			buf[3] = SCFRDR2;
		}
		if( buf[3] == '\n' && buf[0] == 'O' && buf[1] == 'K' && buf[2] == '\r' )
			return;
	}
	lanWait( 2000 );
	SCFTDR2 = '+';
	dummy = SCFTDR2;
	SCFTDR2 = '+';
	dummy = SCFTDR2;
	SCFTDR2 = '+';
	dummy = SCFTDR2;
	buf[0] = buf[1] = buf[2] = buf[3] = 0;
	start = syTmrGetCount();
	while( ( t = syTmrCountToMicro( syTmrDiffCount( start, syTmrGetCount() ) ) ) < 3000000 ){
		if( ( unsigned char )SCFDR2 ){
			buf[0] = buf[1];
			buf[1] = buf[2];
			buf[2] = buf[3];
			buf[3] = SCFRDR2;
		}
		if( buf[3] == '\n' && buf[0] == 'O' && buf[1] == 'K' && buf[2] == '\r' ){
			lanWait( 500 );
			SCFTDR2 = 'A';
			dummy = SCFTDR2;
			SCFTDR2 = 'T';
			dummy = SCFTDR2;
			SCFTDR2 = 'H';
			dummy = SCFTDR2;
			SCFTDR2 = '\r';
			dummy = SCFTDR2;
			break;
		}
	}
	if( t >= 3000000 ){
		SCFTDR2 = '\r';
		dummy = SCFTDR2;
		SCFTDR2 = '\r';
		dummy = SCFTDR2;
		return;
	}
	buf[0] = buf[1] = buf[2] = buf[3] = 0;
	start = syTmrGetCount();
	while( syTmrCountToMicro( syTmrDiffCount( start, syTmrGetCount() ) ) < 2000000 ){
		if( ( unsigned char )SCFDR2 ){
			buf[0] = buf[1];
			buf[1] = buf[2];
			buf[2] = buf[3];
			buf[3] = SCFRDR2;
		}
		if( buf[3] == '\n' && ( buf[0] == 'O' && buf[1] == 'K' && buf[2] == '\r'
		 || buf[0] == 'E' && buf[1] == 'R' && buf[2] == '\r' ) )
			break;
	}
	set_imask( imask );
}

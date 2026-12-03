/* The modem, as the network game opens it: its port set from the game's settings, its lines read
   and set, and the strings that set it up. */
#include "dc.h"
#include "shinobi.h"

/* the modem's port, as mdmAPI.h has it */
typedef struct MDS_DCB {
	char	Dtr;
	char	Rts;
	char	CharLen;	/* 002 */
	char	Parity;		/* 003 */
	char	StopBit;	/* 004 */
	char	SetBreak;
	char	LineSpeed;	/* 006 */
	char	Cts;
	char	Dsr;
	char	Ri;
	char	Dcd;		/* 00a: a call is connected */
	char	Brk;
} MDS_DCB;

/* the serial library over the modem and the port */
extern void mdmInit( char *tx, char *rx, Sint32 tx_size, Sint32 rx_size ) ;
extern Sint32 mdmOpen( Sint32 dev ) ;
extern Sint32 mdmRxAvailSize( Sint32 hn ) ;	/* the bytes waiting */
extern Sint32 mdmRead( Sint32 hn, char *buf, Sint32 size ) ;	/* read */
extern Sint32 mdmWrite( Sint32 hn, char *buf, Sint32 size ) ;	/* written */
extern void mdmSetCommState2( Sint32 hn, MDS_DCB dcb ) ;
extern void mdmGetCommState2( Sint32 hn, MDS_DCB *dcb ) ;
extern void mdmClose( Sint32 hn ) ;
extern void mdmFinish( void ) ;

extern char *net_mdm_scripts[3] ;	/* the modem's set-up strings */

void mdm_dcb_set( MDS_DCB *dcb, MDM_PRM *prm ) ;

static Sint32 mdm_hn ;		/* the modem's handle */
static MDS_DCB mdm_dcb ;
static char mdm_rx_buf[256] ;
static char mdm_tx_buf[256] ;

static char mdm_str0[] = "s AT\ns AT&F0\ns ATM1\ns ATN3+MS=V34,1,14400,28800,14400,28800\ns AT%C0\ns ATX4\nxx\n" ;
static char mdm_str1[] = "s AT\ns AT&F0\ns ATM1\ns ATN3+MS=V34,1,14400,28800,14400,28800\ns AT%C0\ns ATX3\nxx\n" ;
static char mdm_str2[] = "s AT\ns AT&F0\ns ATM1\ns ATN3+MS=V34,1,14400,28800,14400,28800\ns AT%C0\ns ATX4\nxx\n" ;

/* the library's buffers given */
Sint32 mdm_init( void )
{
	mdmInit( mdm_tx_buf, mdm_rx_buf, 256, 256 ) ;
	return 0 ;
}

/* the modem opened with the game's settings: its handle, or -1 */
Sint32 mdm_open( MDM_PRM *prm )
{
	mdm_hn = mdmOpen( 1 ) ;
	if( mdm_hn == -1 ) return -1 ;
	else {
		mdmGetCommState2( mdm_hn, &mdm_dcb ) ;
		mdm_dcb_set( &mdm_dcb, prm ) ;
		mdmSetCommState2( mdm_hn, mdm_dcb ) ;
		return mdm_hn ;
	}
}

Sint32 mdm_exec( Sint32 hn )
{
	return 0 ;
}

/* bytes read from the modem: how many */
Sint32 mdm_read( Sint32 hn, char *buf, Sint32 size )
{
	Sint32 ret ;

	ret = mdmRead( mdm_hn, buf, size ) ;
	return ret ;
}

/* bytes sent to the modem: how many */
Sint32 mdm_write( Sint32 hn, char *buf, Sint32 size )
{
	Sint32 ret ;

	ret = mdmWrite( mdm_hn, buf, size ) ;
	return ret ;
}

/* the bytes received and not read */
Sint32 mdm_rx_size( Sint32 hn )
{
	Sint32 ret ;

	ret = mdmRxAvailSize( mdm_hn ) ;
	return ret ;
}

/* a call is connected */
Sint32 mdm_dcd( Sint32 hn )
{
	mdmGetCommState2( mdm_hn, &mdm_dcb ) ;
	return mdm_dcb.Dcd ;
}

/* the modem hung up and closed */
Sint32 net_close( Sint32 hn )
{
	mdmGetCommState2( mdm_hn, &mdm_dcb ) ;
	mdm_dcb.Dtr = 0 ;
	mdmSetCommState2( mdm_hn, mdm_dcb ) ;
	mdmClose( mdm_hn ) ;
	return 0 ;
}

Sint32 net_finish( void )
{
	mdmFinish() ;
	return 0 ;
}

Sint32 mdm_str_set( Sint32 hn )
{
	net_mdm_scripts[0] = mdm_str0 ;
	net_mdm_scripts[1] = mdm_str1 ;
	net_mdm_scripts[2] = mdm_str2 ;
	return 0 ;
}

/* what is in the first port: 0 no pad, 1 a pad, 2 one with six buttons */
Sint32 pad_kind( void )
{
	Sint32 ret ;

	if( port_peri[0]->info->type & 1 ){
		if( CS_PadInfo[0].six_button == 1 ) ret = 2 ;
		else ret = 1 ;
	} else {
		ret = 0 ;
	}
	return ret ;
}

/* the port's settings from the game's */
void mdm_dcb_set( MDS_DCB *dcb, MDM_PRM *prm )
{
	switch( prm->len ){
	case 0 :
		dcb->CharLen = 2 ;
		break ;
	case 1 :
	default :
		dcb->CharLen = 3 ;
		break ;
	}
	switch( prm->parity ){
	case 1 :
		dcb->Parity = 8 ;
		break ;
	case 2 :
		dcb->Parity = 24 ;
		break ;
	case 0 :
	default :
		dcb->Parity = 0 ;
		break ;
	}
	switch( prm->stop ){
	case 1 :
		dcb->StopBit = 4 ;
		break ;
	case 0 :
	default :
		dcb->StopBit = 0 ;
		break ;
	}
	switch( prm->speed ){
	case 0 :
		dcb->LineSpeed = 3 ;
		break ;
	case 1 :
		dcb->LineSpeed = 4 ;
		break ;
	case 2 :
		dcb->LineSpeed = 6 ;
		break ;
	case 3 :
		dcb->LineSpeed = 10 ;
		break ;
	case 4 :
		dcb->LineSpeed = 27 ;
		break ;
	case 5 :
		dcb->LineSpeed = 46 ;
		break ;
	case 6 :
	default :
		dcb->LineSpeed = 51 ;
		break ;
	}
}

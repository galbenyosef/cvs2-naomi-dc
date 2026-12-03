/* The vibration packs in the Dreamcast pads' expansion sockets: their requests, their start and
   their stop. */
#include "system.h"
#include "work.h"
#include "pl_work.h"

#define VIB_POW_MAX	10000	/* the power the pads and packs of a side may draw */

/* a kind of vibration and its frames */
typedef struct VIB_DATA {
	PDS_VIBPARAM	param ;
	Sint32	time ;
} VIB_DATA ;

/* the kinds of vibration: the pack's unit, flags, power, frequency and steps, and the frames */
static VIB_DATA vib_tbl[10] = {
	{ { 1, 0x81, 0, 15, 1 }, 0 },
	{ { 1, 0x81, -7, 15, 1 }, 30 },
	{ { 1, 0x81, -7, 15, 1 }, 4 },
	{ { 1, 0x81, -7, 15, 1 }, 8 },
	{ { 1, 0x81, -7, 15, 1 }, 12 },
	{ { 1, 0x81, -7, 15, 1 }, 16 },
	{ { 1, 0x81, -7, 15, 1 }, 8 },
	{ { 1, 0x09, 2, 18, 1 }, 30 },
	{ { 1, 0x01, 4, 20, 1 }, 80 },
	{ { 1, 0x01, 5, 15, 1 }, 80 }
} ;
/* each side's two expansion sockets */
#ifdef TARGET_DC
static Sint32 vib_port[2][2] = { { 1, 2 }, { 7, 8 } } ;
#else
static Sint32 vib_port[2][2] = { { 7, 8 }, { 13, 14 } } ;
#endif

static Uint8 vib_ok[2] ;	/* the side's packs may vibrate: no more than four of them */
static Uint8 vib_unit[2][2] ;	/* each socket's pack may vibrate: within the power */
static Sint32 vib_pow ;
static Sint32 vib_num ;
#ifdef TARGET_DC
extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
#endif

/****************************************************************/
/*			No vibration, and every pack free to vibrate		*/
/****************************************************************/
void vib_init( void )
{
	int i ;

	for( i = 0 ; i < 2 ; i ++ ){
		vib_w[i].vib_kind = vib_w[i].vib_timer = 0 ;
		vib_unit[i][0] = 1 ;
		vib_unit[i][1] = 1 ;
		vib_ok[i] = 1 ;
	}
}

/****************************************************************/
/*			Ask for vibration kind on side plid, unless a	*/
/*			lower one is running								*/
/****************************************************************/
#ifdef TARGET_DC
/* The home game's: none in mode 7, in the training only the sides it is set to, in the network
   game only this console's pad, and no side whose packs are switched off. */
void Vib_req( int plid, int kind )
{
	if( Sys->cs_mode_flag == HOME_REPLAY ) return ;
	if( !CS_Pause_Work.pause_flag ){
		if( Sys->cs_mode_flag == HOME_TRAINING ){
			if( !( CS_Pause_Work.player & ( 1 << plid ) ) ){
				if( CS_Train_Work.dummy[2] != 4 ) return ;
			}
		}
	}
	if( Sys->cs_mode_flag == HOME_NETWORK ){
		if( USER_PL_ID != plid ) return ;
		plid = 0 ;
	}
	if( ( !vib_w[plid].vib_timer || vib_w[plid].vib_kind >= kind ) && ( CS_Option_Work.purupuru & ( 1 << plid ) ) ){
		vib_w[plid].vib_timer = -1 ;
		vib_w[plid].vib_kind = kind ;
	}
}
#else
void Vib_req( int plid, int kind )
{
	if( !vib_w[plid].vib_timer || vib_w[plid].vib_kind >= kind ){
		vib_w[plid].vib_timer = -1 ;
		vib_w[plid].vib_kind = kind ;
	}
}
#endif

/****************************************************************/
/*			Stop every pack										*/
/****************************************************************/
void Vib_stop( void )
{
	int i, j ;

	for( i = 0 ; i < 2 ; i ++ ){
		for( j = 0 ; j < 2 ; j ++ ){
			if( pdVibMxIsReady( vib_port[i][j] ) ) pdVibMxStop( vib_port[i][j] ) ;
		}
		vib_w[i].vib_timer = 0 ;
		vib_w[i].vib_kind = 0 ;
	}
}

/****************************************************************/
/*			Each frame: which packs may vibrate, then start		*/
/*			the vibrations asked for and stop the ones whose	*/
/*			time is up											*/
/****************************************************************/
void vib_move( void )
{
	PDS_PERIPHERALINFO *info ;
	int i, j ;
	int no ;

#ifndef TARGET_DC
	if( conf_vms_mode != 2 ) return ;
#endif
	vib_num = vib_pow = 0 ;
	for( i = 0 ; i < 2 ; i ++ ){
#ifdef TARGET_DC
		vib_pow += port_peri[i]->info->max_pow ;
#else
		vib_pow += pad_peri[i]->info->max_pow ;
#endif
		for( j = 0 ; j < 2 ; j ++ ){
			info = pdGetPeripheralInfo( vib_port[i][j] ) ;
			vib_pow += info->max_pow ;
			if( vib_pow < VIB_POW_MAX ) vib_unit[i][j] = 1 ;
			else vib_unit[i][j] = 0 ;
			if( info->type & PDD_DEVTYPE_VIBRATION ) vib_num ++ ;
		}
#ifdef TARGET_DC
		/* the fifth socket of the side's port */
		info = pdGetPeripheralInfo( i * 6 + 5 ) ;
		if( info->type & PDD_DEVTYPE_VIBRATION ) vib_num += 2 ;
#endif
		if( vib_num > 4 ) vib_ok[i] = 0 ;
		else vib_ok[i] = 1 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		if( vib_w[i].vib_timer < 0 ){
#ifdef TARGET_DC
			if( ( Sys->r_no_0 == 2 && !player_work[i].pl_enemy_flag ) || Sys->r_no_0 == 3 || CS_Pause_Work.pause_flag ){
#else
#ifndef TARGET_US
			/* no is still unset here */
			vib_w[i].vib_timer = vib_tbl[no].time ;
#endif
			if( ( Sys->r_no_0 == 2 && !player_work[i].pl_enemy_flag ) || Sys->r_no_0 == 3 ){
#endif
				for( j = 0 ; j < 2 ; j ++ ){
					if( pdVibMxIsReady( vib_port[i][j] ) && vib_unit[i][j] && vib_ok[i] ){
						no = vib_w[i].vib_kind ;
						vib_w[i].vib_timer = vib_tbl[no].time ;
						pdVibMxStart( vib_port[i][j], &vib_tbl[no].param ) ;
					}
				}
			}
#ifdef CVS2_REV2
			/* none started: forgotten */
			if( vib_w[i].vib_timer < 0 ){
				vib_w[i].vib_timer = 0 ;
				vib_w[i].vib_kind = 0 ;
			}
#endif
		}
		if( vib_w[i].vib_timer > 0 ){
			vib_w[i].vib_timer -- ;
			if( !vib_w[i].vib_timer ){
				for( j = 0 ; j < 2 ; j ++ ){
					if( pdVibMxIsReady( vib_port[i][j] ) ) pdVibMxStop( vib_port[i][j] ) ;
				}
			}
		}
	}
}

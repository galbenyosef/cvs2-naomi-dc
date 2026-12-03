/* A chosen room's page put up, with the two arrows of its help. */
#include "dc.h"
#include "net_wk.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void nwSetEff_AutoSelectMark( Sint8 no ) ;
extern void net_time_disp( void ) ;
extern void net_room_name_disp( PLAYER_WORK *w ) ;
extern void net_vs_room01_mv( PLAYER_WORK *w ) ;
extern void net_vs_room02_mv( PLAYER_WORK *w ) ;
extern void net_vs_room03_mv( PLAYER_WORK *w ) ;
extern void net_vs_room04_mv( PLAYER_WORK *w ) ;
extern void net_entry_mark( PLAYER_WORK *w ) ;

extern Uint8 net_panel_in ;
extern Sint16 CHAT_LOG_VIEW ;	/* the help shown */

void nwSetEff_ChatExplain( Uint8 flag ) ;

/* the help page put up */
void net_vs_room_set( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 1, 17, net_room_name_disp ) ;
	tk_eff_set( 1, 161, tk_eff_dummy ) ;
	tk_eff_set( 1, 26, net_vs_room01_mv ) ;
	tk_eff_set( 1, 54, net_vs_room02_mv ) ;
	tk_eff_set( 1, 169, net_vs_room02_mv ) ;
	tk_eff_set( 1, 184, net_vs_room03_mv ) ;
	w = tk_eff_set( 1, 142, net_entry_mark ) ;
	w->in_screen = 0 ;
	nwSetEff_ChatExplain( 0 ) ;
	nwSetEff_AutoSelectMark( 0 ) ;
	net_time_disp() ;
	disp_1line_set( 0 ) ;
	net_panel_in = 0 ;
}

/* the two arrows, hidden and lower down when flag is set */
void nwSetEff_ChatExplain( Uint8 flag )
{
	PLAYER_WORK *w ;

	w = tk_eff_set( 1, 68 - ( CHAT_LOG_VIEW ? 1 : 0 ), net_vs_room04_mv ) ;
	w->pl_no = CHAT_LOG_VIEW ;	/* char_side: here the work's own number */
	w->type = flag ;
	w->dir = 0 ;
	if( flag ){
		w->in_screen = 0 ;
		w->pos.y = -40.0f ;
	}
	w = tk_eff_set( 1, 176 - ( CHAT_LOG_VIEW ? 1 : 0 ), net_vs_room04_mv ) ;
	w->pl_no = CHAT_LOG_VIEW ;
	w->type = flag ;
	w->dir = 1 ;
	if( flag ){
		w->in_screen = 0 ;
		w->pos.y = -40.0f ;
	}
}

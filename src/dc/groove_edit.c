/* The home game's groove edit: two grooves of its own, each a gauge and the system's and sub system's
   abilities bought with points, saved, loaded, and checked against the network game's limit; and the
   pages' works: titles, choices, marks and moves, each run by edit_obj_main. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "call.h"
#include "font.h"

extern char *strcpy( char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern void home_win_disp( VEC3 pos, VEC2 cen ) ;	/* the warnings' window */
extern void home_menu_return( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */

/* the pages' works, at the end */
void gr_menu_set01( void ) ;
void gr_menu_set02( void ) ;
void gr_menu_set03( void ) ;
void gr_menu_set04( void ) ;


void groove_edit( void ) ;
static void groove_edit00( void ) ;
static void groove_edit00_sub( void ) ;
static void groove_edit01( void ) ;
static void groove_edit02( void ) ;
static void mode_edit( void ) ;
static void mode_edit_0000( void ) ;
static void mode_edit_0001( void ) ;
static void mode_edit_0002( void ) ;
static void mode_edit_0003( void ) ;
static void mode_edit_0004( void ) ;
static void mode_edit_0005( void ) ;
static void subsystem_check( void ) ;
static void mode_edit_0006( void ) ;
static void mode_edit_0007( void ) ;
static void edit_win_set( void ) ;
static void ge_warning_disp( char **msg ) ;
static void mode_edit_0008( void ) ;
static void edit_page_end( void ) ;
static void mode_save( void ) ;
static void mode_load( void ) ;
static void groove_edit03( void ) ;
static void groove_edit04( void ) ;
static void groove_edit05( void ) ;
static void edit_get( Sint8 no ) ;
static void copy_groove_work( Sint8 no ) ;
static void edit_put( Sint8 from, Sint8 to ) ;
static void restore_groove_work( Sint8 no ) ;
static void edit_put_one( Sint16 from, Sint8 to ) ;
static void edit_copy( Sint8 from, Sint8 to ) ;
static Sint8 possibility_buy_goods( Sint8 page, Sint8 dir ) ;
static void edit_point_ck( void ) ;
int groove_net_ck( EDIT_GROOVE *gr ) ;
void edit_obj_main( PLAYER_WORK *w ) ;
void ge_model_000( PLAYER_WORK *w ) ;
void ge_model_001( PLAYER_WORK *w ) ;
void ge_model_002( PLAYER_WORK *w ) ;
void ge_model_003( PLAYER_WORK *w ) ;
static int ex_sel_dead_check( PLAYER_WORK *w ) ;
void ge_model_004( PLAYER_WORK *w ) ;
void ge_model_005( PLAYER_WORK *w ) ;
void ge_model_006( PLAYER_WORK *w ) ;
void ge_model_007( PLAYER_WORK *w ) ;
static int edit_dead_check( PLAYER_WORK *w ) ;
void ge_model_008( PLAYER_WORK *w ) ;
void ge_model_009( PLAYER_WORK *w ) ;
static void ge_model_009_sub( PLAYER_WORK *w ) ;
static void edit_obj_9_blink( PLAYER_WORK *w ) ;
void ge_model_010( PLAYER_WORK *w ) ;
void ge_model_011( PLAYER_WORK *w ) ;
static void edit_obj_system_col( PLAYER_WORK *w ) ;
void ge_model_012( PLAYER_WORK *w ) ;
static void edit_obj_sub_col( PLAYER_WORK *w ) ;
void ge_model_013( PLAYER_WORK *w ) ;
void ge_model_014( PLAYER_WORK *w ) ;
void ge_model_015( PLAYER_WORK *w ) ;
void ge_model_016( PLAYER_WORK *w ) ;
static void ge_model_017_sub( PLAYER_WORK *w ) ;
void ge_model_018( PLAYER_WORK *w ) ;
void ge_model_019( PLAYER_WORK *w ) ;
void ge_model_020( PLAYER_WORK *w ) ;
static void edit_obj_20_col( PLAYER_WORK *w ) ;
static void ge_mes_disp( Sint8 page ) ;
static void gr_menu_set00( void ) ;

/* the edit's works' places and sizes */
VEC3 edit_pos[16] = {
	{ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -39.27f }, { 0.0f, 0.0f, -9.9175f },
	{ 0.0f, 0.0f, -9.92f }, { 0.0f, 0.0f, -113.2f }, { 0.0f, 0.0f, -9.955f }, { 0.0f, 0.0f, -9.96f },
	{ 0.0f, 0.0f, -14.01f }, { 0.0f, -3.0f, -14.051f }, { 0.0f, 0.0f, -113.4f }, { 0.0f, 0.0f, -113.9f },
	{ 0.0f, 0.0f, -14.0f }, { 0.0f, 0.0f, -11.1f }, { 0.0f, 0.0f, -113.0f }, { 0.0f, 0.0f, -9.935f },
} ;

/* the points each gauge, system ability and sub system ability costs */
static Sint16 gauge_cost[7] = { 1800, 2200, 800, 1600, 1200, 1000, 0 } ;
static Sint16 system_cost[6] = { 1600, 1400, 800, 700, 1000, 1000 } ;
static Sint16 sub_cost[10] = { 200, 300, 400, 600, 400, 300, 500, 600, 200, 300 } ;
static Sint16 *edit_cost[3] = { gauge_cost, system_cost, sub_cost } ;

/* each page's choices, before its three moves */
static Sint8 page_max[4] = { 7, 6, 10, 0 } ;

static char *edit_str[] = {
	"\x81\x40",
	"\x81\x40",
	/* the gauges: the super combo level gauge (C) */
	"\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x83\x8c\x83\x78\x83\x8b\x83\x51\x81\x5b\x83\x57\x09",
	/* the original combo gauge (A) */
	"\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x52\x83\x93\x83\x7b\x83\x51\x81\x5b\x83\x57",
	/* the super combo gauge (P) */
	"\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x83\x51\x81\x5b\x83\x57",
	/* the extra gauge (S) */
	"\x83\x47\x83\x4c\x83\x58\x83\x67\x83\x89\x83\x51\x81\x5b\x83\x57",
	/* the advanced power gauge (N) */
	"\x83\x41\x83\x68\x83\x94\x83\x40\x83\x93\x83\x58\x83\x67\x83\x70\x83\x8f\x81\x5b\x83\x51\x81\x5b\x83\x57",
	/* the rage gauge (K) */
	"\x93\x7b\x82\xe8\x83\x51\x81\x5b\x83\x57",
	/* no gauge */
	"\x47\x52\x4f\x4f\x56\x45\x83\x51\x81\x5b\x83\x57\x96\xb3\x82\xb5",
	/* back to the menu, to the sub system, to the system */
	"\x83\x81\x83\x6a\x83\x85\x81\x5b\x82\xc9\x96\xdf\x82\xe8\x82\xdc\x82\xb7",
	"\x83\x54\x83\x75\x83\x56\x83\x58\x83\x65\x83\x80\x91\x49\x91\xf0\x82\xc9\x8d\x73\x82\xab\x82\xdc\x82\xb7",
	"\x83\x56\x83\x58\x83\x65\x83\x80\x91\x49\x91\xf0\x82\xc9\x8d\x73\x82\xab\x82\xdc\x82\xb7",
	/* the system: blocking, just defence, chain combos, air chain combos */
	"\x83\x75\x83\x8d\x83\x62\x83\x4c\x83\x93\x83\x4f\x89\xc2\x94\x5c",
	"\x83\x57\x83\x83\x83\x58\x83\x67\x83\x66\x83\x42\x83\x74\x83\x46\x83\x93\x83\x58\x89\xc2\x94\x5c",
	"\x83\x60\x83\x46\x81\x5b\x83\x93\x83\x52\x83\x93\x83\x7b\x89\xc2\x94\x5c",
	"\x8b\xf3\x92\x86\x83\x60\x83\x46\x81\x5b\x83\x93\x83\x52\x83\x93\x83\x7b\x89\xc2\x94\x5c",
	/* specials cancelled by supers, any normal cancelled by specials and supers */
	"\x95\x4b\x8e\x45\x8b\x5a\x82\xf0\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x82\xc5\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x89\xc2\x94\x5c",
	"\x82\xc7\x82\xcc\x92\xca\x8f\xed\x8b\x5a\x82\xe0\x95\x4b\x8e\x45\x8b\x5a\xa5\x83\x58\x81\x5b\x83\x70\x81\x5b\x83\x52\x83\x93\x83\x7b\x82\xc5\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x89\xc2\x94\x5c",
	/* to the gauges */
	"\x83\x51\x81\x5b\x83\x57\x91\x49\x91\xf0\x82\xc9\x8d\x73\x82\xab\x82\xdc\x82\xb7",
	/* the sub system: step, run, roll, dodge */
	"\x83\x58\x83\x65\x83\x62\x83\x76\x89\xc2\x94\x5c",
	"\x91\x96\x82\xe8\x89\xc2\x94\x5c",
	"\x89\xf1\x82\xe8\x8d\x9e\x82\xdd\x89\xc2\x94\x5c",
	"\x94\xf0\x82\xaf\x89\xc2\x94\x5c",
	/* guard cancel attack and move, air guard, small jump, late get up, down recovery */
	"\x83\x4b\x81\x5b\x83\x68\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x8d\x55\x8c\x82\x89\xc2\x94\x5c",
	"\x83\x4b\x81\x5b\x83\x68\x83\x4c\x83\x83\x83\x93\x83\x5a\x83\x8b\x88\xda\x93\xae\x89\xc2\x94\x5c",
	"\x8b\xf3\x92\x86\x83\x4b\x81\x5b\x83\x68\x89\xc2\x94\x5c",
	"\x8f\xac\x83\x57\x83\x83\x83\x93\x83\x76\x89\xc2\x94\x5c",
	"\x8e\x9e\x8a\xd4\x8d\xb7\x8b\x4e\x82\xab\x82\xa0\x82\xaa\x82\xe8\x89\xc2\x94\x5c",
	"\x83\x5f\x83\x45\x83\x93\x89\xf1\x94\xf0\x89\xc2\x94\x5c",
	/* the points are over the limit: it can't be used in a network game; go on? */
	"\x8c\xbb\x8d\xdd\x82\xcc\x83\x7c\x83\x43\x83\x93\x83\x67\x82\xaa\x8f\xe3\x8c\xc0\x92\x6c\x82\xf0\x92\xb4\x82\xa6\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x82\xb1\x82\xcc\x82\xdc\x82\xdc\x82\xc5\x82\xcd\x81\x41\x92\xca\x90\x4d\x91\xce\x90\xed\x82\xc9\x8e\x67\x97\x70\x82\xb7\x82\xe9\x82\xb1\x82\xc6\x82\xaa",
	"\x8f\x6f\x97\x88\x82\xdc\x82\xb9\x82\xf1\x81\x42\x82\xbb\x82\xea\x82\xc5\x82\xe0\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48",
	/* the points are over the limit: bring the total to 4000 or less */
	"\x8c\xbb\x8d\xdd\x82\xcc\x83\x7c\x83\x43\x83\x93\x83\x67\x82\xaa\x8f\xe3\x8c\xc0\x92\x6c\x82\xf0\x92\xb4\x82\xa6\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x8d\x87\x8c\x76\x82\xaa\x34\x30\x30\x30\x83\x7c\x83\x43\x83\x93\x83\x67\x88\xc8\x89\xba\x82\xc9\x82\xc8\x82\xe9\x82\xe6\x82\xa4\x82\xc9",
	"\x90\xdd\x92\xe8\x82\xb5\x82\xc4\x89\xba\x82\xb3\x82\xa2\x81\x42",
	/* the data was changed: back to the menu without saving? */
	"\x83\x66\x81\x5b\x83\x5e\x82\xaa\x8d\x58\x90\x56\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x83\x5a\x81\x5b\x83\x75\x82\xf0\x82\xb9\x82\xb8\x82\xc9\x83\x81\x83\x6a\x83\x85\x81\x5b\x82\xc9\x96\xdf\x82\xe8\x82\xdc\x82\xb7\x82\xaa",
	"\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48",
	/* saving to another place than the EX.GROOVE edited: go on? */
	"\x83\x47\x83\x66\x83\x42\x83\x62\x83\x67\x82\xb5\x82\xbd\x45\x58\x2e\x47\x52\x4f\x4f\x56\x45\x82\xc6\x82\xcd\x88\xe1\x82\xa4\x8f\xea\x8f\x8a\x82\xc9",
	"\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xe6\x82\xa4\x82\xc6\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42",
	"\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81\x48",
} ;

/* the help of each page's choices */
static char **edit_help[3][13] = {
	{
		&edit_str[2], &edit_str[3], &edit_str[4], &edit_str[5], &edit_str[6], &edit_str[7], &edit_str[8],
		&edit_str[9], &edit_str[10], &edit_str[11], &edit_str[0], &edit_str[0], &edit_str[0],
	}, {
		&edit_str[12], &edit_str[13], &edit_str[14], &edit_str[15], &edit_str[16], &edit_str[17], &edit_str[9],
		&edit_str[18], &edit_str[10], &edit_str[0], &edit_str[0], &edit_str[0], &edit_str[0],
	}, {
		&edit_str[19], &edit_str[20], &edit_str[21], &edit_str[22], &edit_str[23], &edit_str[24], &edit_str[25],
		&edit_str[26], &edit_str[27], &edit_str[28], &edit_str[9], &edit_str[11], &edit_str[18],
	},
} ;

/* the warnings, three lines each */
static char **edit_msg[4] = { &edit_str[29], &edit_str[32], &edit_str[35], &edit_str[38] } ;

Sint8 edit_no ;			/* the groove edited, 0 or 1 */
Sint8 edit_cursor ;	/* the page's choice the cursor is on */
Sint8 edit_back ;	/* set once the background is set */
Sint16 edit_point[2] ;	/* each groove's points */
Sint8 edit_gauge[2] ;		/* each groove's gauge, 6 none */
Sint8 edit_system[4][7] ;	/* each groove's system abilities, 0 each it has, and its gauge; [2] and [3] a copy */
Sint8 edit_sub[4][10] ;	/* and its sub system's */
Sint8 edit_flag ;	/* set when the edit changed */
Sint8 edit_ret ;		/* the step the warning goes back to */
Sint8 edit_yes ;		/* the warning's choice: 0 yes */
EDIT_GROOVE edit_old[2] ;	/* the grooves as they were read */

/****************************************************************/
/*			The groove edit, each frame							*/
/****************************************************************/
void groove_edit( void )
{
	static void ( *groove_edit_jmp[] )( void ) = {
		groove_edit00, groove_edit01, groove_edit02, groove_edit03, groove_edit04, groove_edit05,
	} ;

	groove_edit_jmp[Sys->routine_0]() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	SysTransSet( scene_disp_c ) ;
}

/* started once the files are read */
static void groove_edit00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->routine_0 ++ ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	edit_no = 0 ;
	Sys->routine_3 = edit_no ;
	edit_back = 0 ;
	groove_edit00_sub() ;
	copy_groove_work( 2 ) ;
	edit_old[0] = edit_groove[0] ;
	edit_old[1] = edit_groove[1] ;
}

static void groove_edit00_sub( void )
{
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	cam_init( 3 ) ;
	back_color_set( 0 ) ;
	fog_init( 0 ) ;
	light_set( 0 ) ;
	nfInit( 0 ) ;
	scene_file_set( SCENE_GROOVE_EDIT ) ;
	scene_file_set( SCENE_COMMON ) ;
}

/* the menu: edit, save or load a groove, or leave */
static void groove_edit01( void )
{
	Uint16 sw ;

	switch( Sys->routine_1 ){
	case 0:
		Sys->routine_1 ++ ;
		Sys->timer0 = 30 ;
		fade_set( -1, Sys->timer0, 0 ) ;
		Sys->timer3 = 0 ;
		gr_menu_set00() ;
		break ;
	case 1:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_1 ++ ;
		Sys->timer0 = 0 ;
	case 2:
		if( menu_cancel() ){
			if( Sys->routine_2 != 3 ){
				menu_se_cancel( 0 ) ;
				Sys->routine_2 = 3 ;
			}
		} else if( menu_decide_se() ){
			switch( Sys->routine_2 ){
			case 0:
			case 1:
			case 2:
				gr_menu_set01() ;
				Sys->routine_1 = 3 ;
				Sys->timer0 = 8 ;
				return ;
				break ;
			case 3:
				Sys->timer0 = 1 ;
				Sys->routine_1 = 8 ;
				return ;
			}
		} else if( !Sys->timer0 ){
			sw = menu_sw() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				if( sw & KEY_UP ) Sys->routine_2 -- ;
				if( sw & KEY_DOWN ) Sys->routine_2 ++ ;
				Sys->routine_2 = ( Sys->routine_2 + 4 ) % 4 ;
			}
		} else Sys->timer0 -- ;
		break ;
	case 3:
		if( menu_cancel_se() ){
			Sys->routine_1 = 2 ;
			return ;
		}
		if( menu_decide_se() ){
			if( Sys->routine_2 == 1 ){
				if( ( edit_point[0] > 4000 || edit_point[1] > 4000 ) && !OPTION_OPEN( point_free ) ) Sys->routine_1 = 5 ;
				else if( Sys->routine_3 != edit_no ){
					Sys->routine_1 = 4 ;
					edit_yes = 1 ;
				} else Sys->routine_1 = 6 ;
			} else Sys->routine_1 = 6 ;
		} else if( !Sys->timer0 ){
			sw = menu_sw() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				if( sw & KEY_UP ) edit_no -- ;
				if( sw & KEY_DOWN ) edit_no ++ ;
				edit_no &= 1 ;
			}
		} else Sys->timer0 -- ;
		break ;
	case 4:
		if( menu_decide_se() ){
			if( edit_yes ) Sys->routine_1 = 2 ;
			else Sys->routine_1 = 6 ;
		} else if( menu_cancel() ){
			menu_se_cancel( 0 ) ;
			Sys->routine_1 = 2 ;
		} else {
			sw = menu_sw() ;
			if( 0 ) sw = 6 ;	/* left out of the build */
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				menu_se_cursor( 0 ) ;
				if( sw & KEY_LEFT ) edit_yes -- ;
				if( sw & KEY_RIGHT ) edit_yes ++ ;
				edit_yes &= 1 ;
			}
		}
		ge_warning_disp( edit_msg[3] ) ;
		yes_no_disp( edit_yes, 292 ) ;
		break ;
	case 5:
		if( menu_decide() || menu_cancel() ){
			menu_se_cancel( 0 ) ;
			Sys->routine_1 = 2 ;
		}
		ge_warning_disp( edit_msg[1] ) ;
		break ;
	case 7:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->timer3 = 1 ;
		Sys->routine_0 = 2 ;
		Sys->routine_1 = 0 ;
		Sys->timer1 = 0 ;
		break ;
	case 6:
		Sys->routine_1 ++ ;
		Sys->timer0 = 21 ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 8:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_0 = 3 ;
		Sys->routine_1 = 0 ;
		break ;
	}
}

/* the menu's choice: edit, save or load */
static void groove_edit02( void )
{
	static void ( *edit_mode_jmp[] )( void ) = { mode_edit, mode_save, mode_load } ;

	edit_mode_jmp[Sys->routine_2]() ;
}

/* the edit's pages */
static void mode_edit( void )
{
	static void ( *edit_page_jmp[] )( void ) = {
		mode_edit_0000, mode_edit_0001, mode_edit_0002, mode_edit_0003, mode_edit_0004, mode_edit_0005,
		mode_edit_0006, mode_edit_0007, mode_edit_0008, edit_page_end,
	} ;

	edit_page_jmp[Sys->routine_1]() ;
}

/* the gauges' page */
static void mode_edit_0000( void )
{
	Sys->routine_3 = edit_no ;
	if( Sys->timer1 ) Sys->timer1 -- ;
	else {
		Sys->routine_1 ++ ;
		Sys->timer1 = 21 ;
		fade_set( -1, Sys->timer1, 0 ) ;
		Sys->timer3 = 0 ;
		if( edit_gauge[edit_no] < 0 ) edit_gauge[edit_no] = 6 ;
		edit_cursor = 0 ;
		gr_menu_set02() ;
	}
}

static void mode_edit_0001( void )
{
	Uint16 sw ;

	ge_mes_disp( 0 ) ;
	if( Sys->timer1 ){
		Sys->timer1 -- ;
		return ;
	}
	if( menu_cancel() ){
		if( edit_cursor == edit_gauge[edit_no] ){
			menu_se_cancel( 0 ) ;
			edit_point[edit_no] -= gauge_cost[edit_cursor] ;
			edit_point_ck() ;
			edit_gauge[edit_no] = 6 ;
			return ;
		}
		if( edit_cursor == 7 ) return ;
		edit_cursor = 7 ;
		menu_se_cancel( 0 ) ;
		return ;
	}
	if( menu_decide_se() ){
		switch( edit_cursor ){
		case 7:
			edit_ret = Sys->routine_1 ;
			Sys->routine_1 = 6 ;
			break ;
		case 8:
			Sys->routine_1 = 4 ;
			Sys->timer1 = 21 ;
			fade_set( -1, 20, 1 ) ;
			break ;
		case 9:
			Sys->routine_1 = 2 ;
			Sys->timer1 = 21 ;
			fade_set( -1, 20, 1 ) ;
			break ;
		default:
			if( ( edit_flag = possibility_buy_goods( 0, 0 ) ) ) edit_gauge[edit_no] = edit_cursor ;
			break ;
		}
		return ;
	}
	if( !Sys->timer0 ){
		sw = menu_sw() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			if( edit_cursor > 7 ) return ;
			Sys->timer0 = 8 ;
			menu_se_cursor( 0 ) ;
			if( sw & KEY_UP ) edit_cursor -- ;
			if( sw & KEY_DOWN ) edit_cursor ++ ;
			edit_cursor = ( edit_cursor + 8 ) % 8 ;
			edit_flag = 1 ;
		} else if( sw & KEY_LEFT ){
			switch( edit_cursor ){
			case 7:
				menu_se_chg( 0 ) ;
				edit_cursor = 8 ;
				break ;
			case 8:
				menu_se_chg( 0 ) ;
				edit_cursor = 9 ;
				break ;
			case 9:
				menu_se_chg( 0 ) ;
				edit_cursor = 7 ;
				break ;
			}
		} else if( sw & KEY_RIGHT ){
			switch( edit_cursor ){
			case 7:
				menu_se_chg( 0 ) ;
				edit_cursor = 9 ;
				break ;
			case 8:
				menu_se_chg( 0 ) ;
				edit_cursor = 7 ;
				break ;
			case 9:
				menu_se_chg( 0 ) ;
				edit_cursor = 8 ;
				break ;
			}
		}
	} else Sys->timer0 -- ;
}

/* the system's page */
static void mode_edit_0002( void )
{
	if( Sys->timer1 ){
		Sys->timer1 -- ;
		return ;
	}
	Sys->routine_1 ++ ;
	Sys->timer1 = 21 ;
	fade_set( -1, Sys->timer1, 0 ) ;
	edit_cursor = 0 ;
	gr_menu_set03() ;
}

static void mode_edit_0003( void )
{
	Uint16 sw ;

	ge_mes_disp( 1 ) ;
	if( Sys->timer1 ){
		Sys->timer1 -- ;
		return ;
	}
	if( menu_cancel() ){
		if( edit_cursor == 6 ) return ;
		edit_cursor = 6 ;
		menu_se_cancel( 0 ) ;
		return ;
	}
	if( menu_decide() ){
		switch( edit_cursor ){
		case 6:
			menu_se_decide( 0 ) ;
			edit_ret = Sys->routine_1 ;
			Sys->routine_1 = 6 ;
			break ;
		case 7:
			menu_se_decide( 0 ) ;
			Sys->routine_1 = 0 ;
			Sys->timer1 = 21 ;
			fade_set( -1, 20, 1 ) ;
			break ;
		case 8:
			menu_se_decide( 0 ) ;
			Sys->routine_1 = 4 ;
			Sys->timer1 = 21 ;
			fade_set( -1, 20, 1 ) ;
			break ;
		default:
			if( edit_system[edit_no][edit_cursor] ){
				if( ( edit_flag = possibility_buy_goods( 1, -1 ) ) ) edit_system[edit_no][edit_cursor] -- ;
			} else {
				if( ( edit_flag = possibility_buy_goods( 1, 1 ) ) ) edit_system[edit_no][edit_cursor] ++ ;
			}
			edit_system[edit_no][edit_cursor] &= 1 ;
			break ;
		}
		return ;
	}
	if( !Sys->timer0 ){
		sw = menu_sw() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			if( edit_cursor > 6 ) return ;
			Sys->timer0 = 8 ;
			menu_se_cursor( 0 ) ;
			if( sw & KEY_UP ) edit_cursor -- ;
			if( sw & KEY_DOWN ) edit_cursor ++ ;
			edit_cursor = ( edit_cursor + 7 ) % 7 ;
			edit_flag = 1 ;
		} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			if( edit_cursor >= 6 ){
				if( sw & KEY_LEFT ){
					menu_se_chg( 0 ) ;
					switch( edit_cursor ){
					case 6:
						edit_cursor = 7 ;
						break ;
					case 7:
						edit_cursor = 8 ;
						break ;
					case 8:
						edit_cursor = 6 ;
						break ;
					}
				} else if( sw & KEY_RIGHT ){
					menu_se_chg( 0 ) ;
					switch( edit_cursor ){
					case 6:
						edit_cursor = 8 ;
						break ;
					case 7:
						edit_cursor = 6 ;
						break ;
					case 8:
						edit_cursor = 7 ;
						break ;
					}
				}
			} else {
				if( sw & KEY_LEFT ){
					if( ( edit_flag = possibility_buy_goods( 1, -1 ) ) ) edit_system[edit_no][edit_cursor] -- ;
				}
				if( sw & KEY_RIGHT ){
					if( ( edit_flag = possibility_buy_goods( 1, 1 ) ) ) edit_system[edit_no][edit_cursor] ++ ;
				}
				edit_system[edit_no][edit_cursor] &= 1 ;
			}
		}
	} else Sys->timer0 -- ;
}

/* the sub system's page */
static void mode_edit_0004( void )
{
	if( Sys->timer1 ){
		Sys->timer1 -- ;
		return ;
	}
	Sys->routine_1 ++ ;
	Sys->timer1 = 21 ;
	fade_set( -1, Sys->timer1, 0 ) ;
	Sys->timer3 = 0 ;
	edit_cursor = 0 ;
	gr_menu_set04() ;
}

static void mode_edit_0005( void )
{
	Uint16 sw ;

	ge_mes_disp( 2 ) ;
	if( Sys->timer1 ){
		Sys->timer1 -- ;
		return ;
	}
	if( menu_cancel() ){
		if( edit_cursor != 10 ){
			menu_se_cancel( 0 ) ;
			edit_cursor = 10 ;
		}
		return ;
	}
	if( menu_decide() ){
		switch( edit_cursor ){
		case 10:
			menu_se_decide( 0 ) ;
			edit_ret = Sys->routine_1 ;
			Sys->routine_1 = 6 ;
			break ;
		case 11:
			menu_se_decide( 0 ) ;
			Sys->routine_1 = 2 ;
			Sys->timer1 = 21 ;
			fade_set( -1, 20, 1 ) ;
			break ;
		case 12:
			menu_se_decide( 0 ) ;
			Sys->routine_1 = 0 ;
			Sys->timer1 = 21 ;
			fade_set( -1, 20, 1 ) ;
			break ;
		default:
			if( edit_sub[edit_no][edit_cursor] ){
				if( ( edit_flag = possibility_buy_goods( 2, -1 ) ) ) edit_sub[edit_no][edit_cursor] -- ;
			} else {
				if( ( edit_flag = possibility_buy_goods( 2, 1 ) ) ) edit_sub[edit_no][edit_cursor] ++ ;
			}
			edit_sub[edit_no][edit_cursor] &= 1 ;
			subsystem_check() ;
			break ;
		}
		return ;
	}
	if( !Sys->timer0 ){
		sw = menu_sw() ;
		if( sw & ( KEY_UP | KEY_DOWN ) ){
			if( edit_cursor > 10 ) return ;
			Sys->timer0 = 8 ;
			menu_se_cursor( 0 ) ;
			if( sw & KEY_UP ) edit_cursor -- ;
			if( sw & KEY_DOWN ) edit_cursor ++ ;
			edit_cursor = ( edit_cursor + 11 ) % 11 ;
			edit_flag = 1 ;
		} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
			if( edit_cursor >= 10 ){
				if( sw & KEY_LEFT ){
					menu_se_chg( 0 ) ;
					switch( edit_cursor ){
					case 10:
						edit_cursor = 11 ;
						break ;
					case 11:
						edit_cursor = 12 ;
						break ;
					case 12:
						edit_cursor = 10 ;
						break ;
					}
				} else if( sw & KEY_RIGHT ){
					menu_se_chg( 0 ) ;
					switch( edit_cursor ){
					case 10:
						edit_cursor = 12 ;
						break ;
					case 11:
						edit_cursor = 10 ;
						break ;
					case 12:
						edit_cursor = 11 ;
						break ;
					}
				}
				return ;
			}
			if( sw & KEY_LEFT ){
				if( ( edit_flag = possibility_buy_goods( 2, -1 ) ) ) edit_sub[edit_no][edit_cursor] -- ;
			}
			if( sw & KEY_RIGHT ){
				if( ( edit_flag = possibility_buy_goods( 2, 1 ) ) ) edit_sub[edit_no][edit_cursor] ++ ;
			}
			edit_sub[edit_no][edit_cursor] &= 1 ;
			subsystem_check() ;
		}
	} else Sys->timer0 -- ;
}

/* the step and the run, and the roll and the dodge, can't both be had: the other one is let go */
static void subsystem_check( void )
{
	switch( edit_cursor ){
	case 0:
		if( !edit_sub[edit_no][0] && !edit_sub[edit_no][1] ){
			edit_sub[edit_no][1] = 1 ;
			edit_point[edit_no] -= sub_cost[1] ;
		}
		break ;
	case 1:
		if( !edit_sub[edit_no][0] && !edit_sub[edit_no][1] ){
			edit_sub[edit_no][0] = 1 ;
			edit_point[edit_no] -= sub_cost[0] ;
		}
		break ;
	case 2:
		if( !edit_sub[edit_no][2] && !edit_sub[edit_no][3] ){
			edit_sub[edit_no][3] = 1 ;
			edit_point[edit_no] -= sub_cost[3] ;
		}
		break ;
	case 3:
		if( !edit_sub[edit_no][2] && !edit_sub[edit_no][3] ){
			edit_sub[edit_no][2] = 1 ;
			edit_point[edit_no] -= sub_cost[2] ;
		}
		break ;
	}
	edit_point_ck() ;
}

/* back to the menu: warned first when the points are over the network game's limit */
static void mode_edit_0006( void )
{
	if( edit_point[edit_no] > 4000 ){
		edit_yes = 1 ;
		Sys->routine_1 = 7 ;
	} else Sys->routine_1 = 8 ;
}

static void mode_edit_0007( void )
{
	char str[128] ;
	char **msg ;

	font_scale_set( 1.0f ) ;
	if( edit_groove[edit_no].point_free ){
		if( menu_decide_se() ){
			if( edit_yes ) Sys->routine_1 = edit_ret ;
			else Sys->routine_1 = 8 ;
		} else {
			Uint16 sw ;

			sw = menu_sw() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( sw & KEY_LEFT ) edit_yes -- ;
				if( sw & KEY_RIGHT ) edit_yes ++ ;
				edit_yes &= 1 ;
			}
		}
		yes_no_disp( edit_yes, 298 ) ;
		msg = edit_msg[0] ;
	} else {
		msg = edit_msg[1] ;
		if( menu_decide() || menu_cancel() ) Sys->routine_1 = edit_ret ;
	}
	ge_warning_disp( msg ) ;
}

/* the warnings' window */
static void edit_win_set( void )
{
	VEC3 pos ;
	VEC2 cen ;

	pos.x = 110.0f ;
	pos.y = 110.0f ;
	pos.z = 9.7f ;
	cen.x = 320.0f ;
	cen.y = 240.0f ;
	home_win_disp( pos, cen ) ;
}

/* a warning's three lines, each centred */
static void ge_warning_disp( char **msg )
{
	char str[128] ;

	font_scale_set( 1.0f ) ;
	font_col_set( FONT_WHITE ) ;
	strcpy( str, msg[0] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 180.0f, 9.7f, str ) ;
	strcpy( str, msg[1] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 208.0f, 9.7f, str ) ;
	strcpy( str, msg[2] ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 236.0f, 9.7f, str ) ;
	edit_win_set() ;
}

/* the pages left for the menu */
static void mode_edit_0008( void )
{
	Sys->routine_1 ++ ;
	Sys->timer1 = 21 ;
	fade_set( -1, 20, 1 ) ;
}

static void edit_page_end( void )
{
	Sys->timer1 -- ;
	if( Sys->timer1 > 0 ) return ;
	Sys->routine_0 = 1 ;
	Sys->timer3 = 1 ;
	Sys->routine_1 = 0 ;
}

/* a groove saved to the memory card */
static void mode_save( void )
{
	switch( Sys->routine_1 ){
	case 0:
		Sys->routine_1 ++ ;
		if( Sys->routine_3 != edit_no ){
			edit_copy( edit_no, edit_no + 2 ) ;
			edit_put_one( Sys->routine_3, edit_no ) ;
		} else restore_groove_work( edit_no ) ;
		memory_card_move_init() ;
		break ;
	case 1:
		if( !memory_card_move( CARD_GROOVE | CARD_SAVE ) ) break ;
		else {
			Sys->routine_1 ++ ;
			if( card_w.result > 0 ){
				copy_groove_work( edit_no ) ;
				edit_old[edit_no] = edit_groove[edit_no] ;
			} else if( Sys->routine_3 != edit_no ) edit_copy( edit_no + 2, edit_no ) ;
			break ;
		}
	case 2:
		Sys->routine_1 ++ ;
		groove_edit00_sub() ;
		break ;
	case 3:
		if( LoadBusyCheck() ) break ;
		else {
			Sys->routine_0 = 1 ;
			Sys->routine_1 = 0 ;
			edit_back = 0 ;
			break ;
		}
	}
}

/* a groove loaded from the memory card */
static void mode_load( void )
{
	switch( Sys->routine_1 ){
	case 0:
		Sys->routine_1 ++ ;
		memory_card_move_init() ;
	case 1:
		if( !memory_card_move( CARD_GROOVE | CARD_LOAD ) ) break ;
		else {
			Sys->routine_1 ++ ;
			if( card_w.result > 0 ){
				copy_groove_work( edit_no ) ;
				edit_old[edit_no] = edit_groove[edit_no] ;
			}
			break ;
		}
	case 2:
		Sys->routine_1 ++ ;
		groove_edit00_sub() ;
		break ;
	case 3:
		if( LoadBusyCheck() ) break ;
		else {
			Sys->routine_1 ++ ;
			Sys->routine_0 = 1 ;
			Sys->routine_1 = 0 ;
			edit_back = 0 ;
			break ;
		}
	}
}

/* leaving: warned first if a groove changed since it was read */
static void groove_edit03( void )
{
	char str[128] ;
	Sint8 flag ;
	Sint8 i ;
	Uint16 sw ;

	switch( Sys->routine_1 ){
	case 0:
		for( flag = 0, i = 0 ; i < 2 ; i ++ ){
			if( edit_groove[i].gauge != edit_old[i].gauge ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].block != edit_old[i].block ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].just != edit_old[i].just ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].chain != edit_old[i].chain ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].air_chain != edit_old[i].air_chain ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].sp_cancel != edit_old[i].sp_cancel ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].nm_cancel != edit_old[i].nm_cancel ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].step != edit_old[i].step ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].run != edit_old[i].run ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].roll != edit_old[i].roll ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].dodge != edit_old[i].dodge ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].gc_attack != edit_old[i].gc_attack ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].gc_move != edit_old[i].gc_move ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].air_guard != edit_old[i].air_guard ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].small_jump != edit_old[i].small_jump ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].late_up != edit_old[i].late_up ){
				flag = 1 ;
				break ;
			}
			if( edit_groove[i].down_recover != edit_old[i].down_recover ){
				flag = 1 ;
				break ;
			}
		}
		if( flag ){
			Sys->routine_1 ++ ;
			edit_yes = 1 ;
			if( 0 ) edit_yes = 1 ;	/* left out of the build */
			if( 0 ) edit_yes = 2 ;	/* left out of the build */
		} else Sys->routine_1 = 2 ;
		break ;
	case 1:
		font_scale_set( 1.0f ) ;
		if( menu_decide_se() ){
			if( edit_yes ){
				Sys->routine_0 = 1 ;
				Sys->routine_1 = 2 ;
				Sys->timer0 = 0 ;
			} else Sys->routine_1 ++ ;
		} else {
			sw = menu_sw() ;
			if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( sw & KEY_LEFT ) edit_yes -- ;
				if( sw & KEY_RIGHT ) edit_yes ++ ;
				edit_yes &= 1 ;
			}
		}
		yes_no_disp( edit_yes, 298 ) ;
		ge_warning_disp( edit_msg[2] ) ;
		break ;
	case 2:
		Sys->routine_0 = 4 ;
		Sys->timer0 = 60 ;
		Sys->routine_1 = 0 ;
		break ;
	}
}

static void groove_edit04( void )
{
	if( Sys->timer0 == 31 ){
		fade_set( -1, 30, 1 ) ;
		Sys->routine_0 = 5 ;
	}
	Sys->timer0 -- ;
}

/* back to the mode menu */
static void groove_edit05( void )
{
	Sys->timer0 -- ;
	if( Sys->timer0 > 0 ) return ;
	Sys->task_step = 0 ;
	Work_chain_init( 5 ) ;
	restore_groove_work( 2 ) ;
	home_menu_return() ;
}

/* a groove read into the edit */
static void edit_get( Sint8 no )
{
	edit_gauge[no] = edit_groove[no].gauge ;
	edit_point[no] = edit_groove[no].point ;
	edit_system[no][0] = edit_groove[no].block ^ 1 ;
	edit_system[no][1] = edit_groove[no].just ^ 1 ;
	edit_system[no][2] = edit_groove[no].chain ^ 1 ;
	edit_system[no][3] = edit_groove[no].air_chain ^ 1 ;
	edit_system[no][4] = edit_groove[no].sp_cancel ^ 1 ;
	edit_system[no][5] = edit_groove[no].nm_cancel ^ 1 ;
	edit_system[no][6] = edit_groove[no].gauge ;
	edit_sub[no][0] = edit_groove[no].step ^ 1 ;
	edit_sub[no][1] = edit_groove[no].run ^ 1 ;
	edit_sub[no][2] = edit_groove[no].roll ^ 1 ;
	edit_sub[no][3] = edit_groove[no].dodge ^ 1 ;
	edit_sub[no][4] = edit_groove[no].gc_attack ^ 1 ;
	edit_sub[no][5] = edit_groove[no].gc_move ^ 1 ;
	edit_sub[no][6] = edit_groove[no].air_guard ^ 1 ;
	edit_sub[no][7] = edit_groove[no].small_jump ^ 1 ;
	edit_sub[no][8] = edit_groove[no].late_up ^ 1 ;
	edit_sub[no][9] = edit_groove[no].down_recover ^ 1 ;
	if( option_w.point_free ) edit_groove[no].point_free = 1 ;
	else edit_groove[no].point_free = 0 ;
}

/* a groove, or with 2 both */
static void copy_groove_work( Sint8 no )
{
	edit_flag = 1 ;
	switch( no ){
	case 0:
	case 1:
		edit_get( no ) ;
		break ;
	case 2:
		edit_get( 0 ) ;
		edit_get( 1 ) ;
		break ;
	}
}

/* the edit written back to a groove */
static void edit_put( Sint8 from, Sint8 to )
{
	edit_groove[to].gauge = edit_gauge[from] ;
	edit_groove[to].point = edit_point[from] ;
	edit_groove[to].block = edit_system[from][0] ^ 1 ;
	edit_groove[to].just = edit_system[from][1] ^ 1 ;
	edit_groove[to].chain = edit_system[from][2] ^ 1 ;
	edit_groove[to].air_chain = edit_system[from][3] ^ 1 ;
	edit_groove[to].sp_cancel = edit_system[from][4] ^ 1 ;
	edit_groove[to].nm_cancel = edit_system[from][5] ^ 1 ;
	edit_groove[to].step = edit_sub[from][0] ^ 1 ;
	edit_groove[to].run = edit_sub[from][1] ^ 1 ;
	edit_groove[to].roll = edit_sub[from][2] ^ 1 ;
	edit_groove[to].dodge = edit_sub[from][3] ^ 1 ;
	edit_groove[to].gc_attack = edit_sub[from][4] ^ 1 ;
	edit_groove[to].gc_move = edit_sub[from][5] ^ 1 ;
	edit_groove[to].air_guard = edit_sub[from][6] ^ 1 ;
	edit_groove[to].small_jump = edit_sub[from][7] ^ 1 ;
	edit_groove[to].late_up = edit_sub[from][8] ^ 1 ;
	edit_groove[to].down_recover = edit_sub[from][9] ^ 1 ;
	if( option_w.point_free ) edit_groove[to].point_free = 1 ;
	else edit_groove[to].point_free = 0 ;
}

/* a groove's edit written back, or with 2 both */
static void restore_groove_work( Sint8 no )
{
	edit_flag = 1 ;
	switch( no ){
	case 0:
	case 1:
		edit_put( no, no ) ;
		break ;
	case 2:
		edit_put( 0, 0 ) ;
		edit_put( 1, 1 ) ;
		break ;
	}
}

static void edit_put_one( Sint16 from, Sint8 to )
{
	edit_flag = 1 ;
	edit_put( from, to ) ;
}

/* a groove's abilities copied to another's */
static void edit_copy( Sint8 from, Sint8 to )
{
	int i ;

	for( i = 0 ; i < 7 ; i ++ ) edit_system[to][i] = edit_system[from][i] ;
	for( i = 0 ; i < 10 ; i ++ ) edit_sub[to][i] = edit_sub[from][i] ;
}

/* the choice the cursor is on bought, or let go, on a page: 1 if done */
static Sint8 possibility_buy_goods( Sint8 page, Sint8 dir )
{
	Sint16 *cost ;
	Sint16 point ;
	Sint8 flag ;
	Sint8 done ;

	done = 0 ;
	cost = &edit_cost[page][edit_cursor] ;
	switch( page ){
	case 0:
		flag = edit_cursor ;
		break ;
	case 1:
		flag = edit_system[edit_no][edit_cursor] + dir ;
		flag &= 1 ;
		break ;
	case 2:
		flag = edit_sub[edit_no][edit_cursor] + dir ;
		flag &= 1 ;
		break ;
	}
	point = edit_point[edit_no] + *cost ;
	if( !page ){
		if( edit_cursor == edit_gauge[edit_no] ){
			edit_point[edit_no] -= gauge_cost[edit_gauge[edit_no]] ;
			edit_gauge[edit_no] = 6 ;
		} else {
			edit_point[edit_no] = point ;
			if( edit_gauge[edit_no] >= 0 ) edit_point[edit_no] -= gauge_cost[edit_gauge[edit_no]] ;
			done = 1 ;
		}
	} else {
		if( !flag ) edit_point[edit_no] = point ;
		else edit_point[edit_no] -= *cost ;
		done = 1 ;
		if( 0 ) done = 1 ;	/* left out of the build */
	}
	if( done ){
		if( page ) menu_se_chg( 0 ) ;
		else menu_se_decide( 0 ) ;
	}
	edit_point_ck() ;
	return done ;
}

/* the points kept from 0 to 29999 */
static void edit_point_ck( void )
{
	if( edit_point[edit_no] > 30000 ) edit_point[edit_no] = 29999 ;
	else if( edit_point[edit_no] < 0 ) edit_point[edit_no] = 0 ;
}

/* 1 when a groove's points let it be used in a network game */
int groove_net_ck( EDIT_GROOVE *gr )
{
	if( gr->point > 4000 ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			The edit's works									*/
/****************************************************************/
void edit_obj_main( PLAYER_WORK *w )
{
	static void ( *edit_obj_jmp[] )( PLAYER_WORK *w ) = {
		ge_model_000, ge_model_001, ge_model_002, ge_model_003, ge_model_004, ge_model_005, ge_model_006, ge_model_007,
		ge_model_008, ge_model_009, ge_model_010, ge_model_011, ge_model_012, ge_model_013, ge_model_014, ge_model_015,
		ge_model_016, ge_model_016, ge_model_018, ge_model_019, ge_model_020,
	} ;

	edit_obj_jmp[MENU_WK( w )->type]( w ) ;
}

/* shown until the menu is done */
void ge_model_000( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		opt_obj_end_ck( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a choice of the menu (item), lit while the cursor is on it */
void ge_model_001( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->routine_2 ;
		if( MENU_WK( w )->item == Sys->routine_2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no == Sys->routine_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->routine_2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == Sys->routine_2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu's cursor */
void ge_model_002( PLAYER_WORK *w )
{
	static Float pos_y[4] = { 0.0f, -30.0f, -60.0f, -90.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = Sys->routine_2 ;
		w->pos.x = 0.0f ;
		w->pos.y = pos_y[Sys->routine_2] ;
		w->pos.z = 0.0f ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( MENU_WK( w )->no == Sys->routine_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = Sys->routine_2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[Sys->routine_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu's choice spun in beside it, then turning */
void ge_model_003( PLAYER_WORK *w )
{
	static Float pos_y[4] = { 35.0f, 9.0f, -18.0f, -44.0f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -70.0f ;
		w->spd.y = pos_y[Sys->routine_2] ;
		w->spd.z = -100.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -100.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[Sys->routine_2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* 1, with the work ended, once the menu has left the choice of groove */
static int ex_sel_dead_check( PLAYER_WORK *w )
{
	if( Sys->routine_1 != 3 ){
		w->routine_0 = 99 ;
		w->disp_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* a groove to choose (item), lit while the cursor is on it */
void ge_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = edit_no ;
		if( MENU_WK( w )->item == edit_no ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
	case 1:
		if( ex_sel_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == edit_no ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = edit_no ;
		break ;
	case 2:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == edit_no ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the grooves' cursor */
void ge_model_005( PLAYER_WORK *w )
{
	static Float pos_y[2] = { 0.0f, -3.5f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = edit_no ;
		w->pos.y = pos_y[edit_no] ;
	case 1:
		if( ex_sel_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == edit_no ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = edit_no ;
		break ;
	case 2:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = pos_y[edit_no] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the groove chosen spun in beside them, then turning */
void ge_model_006( PLAYER_WORK *w )
{
	static Float pos_y[2] = { -1.2f, -4.5f } ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y ;
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = -6.5f ;
		w->spd.y = pos_y[edit_no] ;
		w->spd.z = -13.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -13.0f ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( ex_sel_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = pos_y[edit_no] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* shown while the grooves are chosen */
void ge_model_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		ex_sel_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* 1, with the work ended, once the menu is done or has gone to one of the page's ends, the steps rate_gx and rate_gy */
static int edit_dead_check( PLAYER_WORK *w )
{
	if( opt_obj_end_ck( w ) ) return 1 ;
	if( Sys->routine_1 == ( Sint8 )w->rate_gx || Sys->routine_1 == ( Sint8 )w->rate_gy ){	/* steps, Sint8 like routine_1 */
		w->routine_0 = 99 ;
		w->disp_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* shown while its page is */
void ge_model_008( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		edit_dead_check( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the page's cursor (timer2 the page): on a choice, or on the moves under them */
void ge_model_009( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = edit_cursor ;
		w->obj_flag |= OBJ_SCALE | OBJ_TRNSL ;
		w->scale.x = 1.0f ;
		w->col.a = 1.0f ;
		w->rate_y = 0 ;
		if( !w->timer2 ) w->scale.y = 0.95f ;
		else w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
		ge_model_009_sub( w ) ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != edit_cursor ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = edit_cursor ;
			break ;
		}
		edit_obj_9_blink( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		ge_model_009_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the cursor's model, size and place for the choice it is on */
static void ge_model_009_sub( PLAYER_WORK *w )
{
	static VEC2 pos_tbl[3][13] = {
		{
			{ 0.0f, 7.7f }, { 0.0f, -4.08f }, { 0.0f, -15.87f }, { 0.0f, -27.65f }, { 0.0f, -39.43f },
			{ 0.0f, -51.22f }, { 0.0f, -63.0f }, { 2.7777f, 2.05f }, { 0.0f, 0.0f }, { 8.54f, 0.0f },
			{ 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
		}, {
			{ 0.0f, 0.0f }, { 0.0f, -12.5f }, { 0.0f, -25.0f }, { 0.0f, -37.5f }, { 0.0f, -50.0f },
			{ 0.0f, -62.5f }, { 2.7777f, 2.05f }, { 0.0f, 0.0f }, { 8.54f, 0.0f }, { 0.0f, 0.0f },
			{ 0.0f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
		}, {
			{ 0.0f, 0.0f }, { 0.0f, -7.76f }, { 0.0f, -15.52f }, { 0.0f, -23.28f }, { 0.0f, -31.04f },
			{ 0.0f, -38.8f }, { 0.0f, -46.56f }, { 0.0f, -54.32f }, { 0.0f, -62.08f }, { 0.0f, -69.84f },
			{ 2.7777f, 2.05f }, { 0.0f, 0.0f }, { 8.54f, 0.0f },
		},
	} ;
	Sint8 n ;

	if( edit_cursor >= page_max[w->timer2] ) n = edit_cursor - page_max[w->timer2] + 1 ;
	else n = 0 ;
	if( n ){
		if( w->rate_x != 17 ){
			w->rate_x = 17 ;
			w->obj_no = w->rate_x ;
			w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		}
		if( n == 1 ){
			w->scale.x = 0.65f ;
			w->scale.y = 1.5f ;
		} else {
			w->scale.x = 1.0f ;
			w->scale.y = 1.0f ;
		}
		w->pos.z = 0.0f ;
	} else {
		switch( w->timer2 ){
		case 0:
		case 1:
			if( w->rate_x != 23 ){
				w->rate_x = 23 ;
				w->obj_no = w->rate_x ;
				w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			}
			w->pos.z = -113.4f ;
			break ;
		case 2:
			if( w->rate_x != 37 ){
				w->rate_x = 37 ;
				w->obj_no = w->rate_x ;
				w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
			}
			w->pos.z = -113.0f ;
			break ;
		}
		w->scale.x = 1.0f ;
		if( !w->timer2 ) w->scale.y = 0.95f ;
		else w->scale.y = 1.0f ;
		w->col.a = 1.0f ;
	}
	w->pos.x = pos_tbl[w->timer2][edit_cursor].x ;
	w->pos.y = pos_tbl[w->timer2][edit_cursor].y ;
}

/* the cursor flashed while on the moves: slowly once its page is chosen */
static void edit_obj_9_blink( PLAYER_WORK *w )
{
	static Sint8 sel_step[4] = { 1, 3, 5, 0 } ;
	int time ;

	if( edit_cursor >= page_max[w->timer2] ){
		w->rate_y ++ ;
		if( Sys->routine_1 != sel_step[w->timer2] ) time = 10 ;
		else time = 30 ;
		if( w->rate_y < time ) w->col.a = nlSin( DEG_ANG( 180.0f / time * w->rate_y ) ) ;
		else w->rate_y = 0 ;
	} else w->rate_y = 0 ;
}

/* the page's title spun in, then turning */
void ge_model_010( PLAYER_WORK *w )
{
	static Float to_tbl[3][2] = { { -75.0f, -100.0f }, { -79.5f, -100.0f }, { -71.0f, -90.0f } } ;
	static Float y_tbl[3][13] = {
		{ 46.2f, 35.83f, 25.47f, 15.1f, 4.73f, -5.63f, -16.0f, 100.0f, 100.0f, 100.0f, 0.0f, 0.0f, 0.0f },
		{ 41.8f, 31.0f, 19.8f, 8.8f, -2.0f, -13.0f, 100.0f, 100.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f },
		{ 42.2f, 36.0f, 29.8f, 23.6f, 17.4f, 11.2f, 5.0f, -1.2f, -7.4f, -13.6f, 100.0f, 100.0f, 100.0f },
	} ;

	Float s ;	/* the size, by the kind of page */

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_ROT_X | OBJ_ROT_Y ;
		switch( w->timer2 ){
		case 0:
			w->obj_flag |= OBJ_SCALE ;
			s = 0.95f ;
			w->scale.y = w->scale.x = s ;
			break ;
		case 1:
			w->obj_flag |= OBJ_SCALE ;
			s = 0.8f ;
			w->scale.y = w->scale.x = s ;
			break ;
		case 2:
			s = 1.0f ;
			w->scale.y = w->scale.x = s ;
			break ;
		}
		w->rot.x = 360.0f ;
		w->rot.y = 360.0f ;
		w->timer0 = 10 ;
		w->acc.x = w->rot.x / w->timer0 ;
		w->acc.y = w->rot.y / w->timer0 ;
		w->pos.x = 50.0f ;
		w->pos.y = 30.0f ;
		w->pos.z = 150.0f ;
		w->spd.x = to_tbl[w->timer2][0] ;
		w->spd.y = y_tbl[w->timer2][edit_cursor] ;
		w->spd.z = to_tbl[w->timer2][1] ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			break ;
		}
		w->rot.x = w->rot.x - w->acc.x ;
		w->rot.y = w->rot.y - w->acc.y ;
		w->pos.x = w->pos.x + w->spd.x ;
		w->pos.y = w->pos.y + w->spd.y ;
		w->pos.z = w->pos.z + w->spd.z ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer1 += 4 ;
		if( w->timer1 > 360 ) w->timer1 = 0 ;
		w->rot.x = w->timer1 * 2 ;
		w->rot.y = w->timer1 ;
		w->pos.y = y_tbl[w->timer2][edit_cursor] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a choice of a page (item): lit under the cursor; on the gauges', the gauge had shown too */
void ge_model_011( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = edit_cursor ;
		w->routine_1 = 0 ;
		if( MENU_WK( w )->item == edit_cursor ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		switch( w->timer2 ){
		case 0:
			if( MENU_WK( w )->item == 9 ) w->pos.x = 8.54f ;
			break ;
		case 1:
			if( MENU_WK( w )->item == 8 ) w->pos.x = 8.54f ;
			break ;
		case 2:
			if( MENU_WK( w )->item == 12 ) w->pos.x = 8.54f ;
			break ;
		}
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != edit_cursor ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = edit_cursor ;
			break ;
		}
		if( !w->timer2 ){
			if( MENU_WK( w )->item == edit_cursor ){
				if( edit_gauge[edit_no] == MENU_WK( w )->item ) obj_col_blink( w ) ;
				else w->col = menu_col_tbl[7] ;
			} else if( edit_gauge[edit_no] == MENU_WK( w )->item ) w->col = menu_col_tbl[8] ;
			else w->col = menu_col_tbl[5] ;
		}
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( !w->timer2 ){
			if( MENU_WK( w )->item == edit_cursor ){
				if( edit_gauge[edit_no] == MENU_WK( w )->item ) obj_col_blink( w ) ;
				else w->col = menu_col_tbl[7] ;
			} else if( edit_gauge[edit_no] == MENU_WK( w )->item ) w->col = menu_col_tbl[8] ;
			else w->col = menu_col_tbl[5] ;
		} else if( MENU_WK( w )->item == edit_cursor ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a system ability's on or off (unk_00) for its choice (item): lit under the cursor, and as had */
static void edit_obj_system_col( PLAYER_WORK *w )
{
	if( MENU_WK( w )->item == edit_cursor ){
		if( edit_system[edit_no][edit_cursor] == MENU_WK( w )->no ) obj_col_blink( w ) ;
		else w->col = menu_col_tbl[7] ;
	} else if( edit_system[edit_no][MENU_WK( w )->item] == MENU_WK( w )->no ) w->col = menu_col_tbl[8] ;
	else w->col = menu_col_tbl[5] ;
}

void ge_model_012( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->sub = edit_cursor ;
		w->routine_1 = 0 ;
		w->timer1 = 0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( ( Sint8 )MENU_WK( w )->sub != edit_cursor ){	/* the cursor it last saw */
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = edit_cursor ;
			break ;
		}
		edit_obj_system_col( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		edit_obj_system_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a sub system ability's on or off, the same */
static void edit_obj_sub_col( PLAYER_WORK *w )
{
	if( MENU_WK( w )->item == edit_cursor ){
		if( edit_sub[edit_no][edit_cursor] == MENU_WK( w )->no ) obj_col_blink( w ) ;
		else w->col = menu_col_tbl[7] ;
	} else if( edit_sub[edit_no][MENU_WK( w )->item] == MENU_WK( w )->no ) w->col = menu_col_tbl[8] ;
	else w->col = menu_col_tbl[5] ;
}

void ge_model_013( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->sub = edit_cursor ;
		w->routine_1 = 0 ;
		w->timer1 = 0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( ( Sint8 )MENU_WK( w )->sub != edit_cursor ){	/* the cursor it last saw */
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->sub = edit_cursor ;
			break ;
		}
		edit_obj_sub_col( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		edit_obj_sub_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a sub system ability's mark, opened while it is had */
void ge_model_014( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->sub = edit_cursor ;
		w->obj_flag |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 0.0f ;
		w->scale.z = 1.0f ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( edit_sub[edit_no][MENU_WK( w )->item] ) break ;
		else {
			w->routine_0 ++ ;
			w->timer0 = 10 ;
			w->spd.y = 1.0f / w->timer0 ;
			break ;
		}
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			break ;
		}
		w->scale.y = w->scale.y + w->spd.y ;
		break ;
	case 3:
		if( edit_dead_check( w ) ) break ;
		if( edit_sub[edit_no][MENU_WK( w )->item] ){
			w->routine_0 ++ ;
			w->timer0 = 10 ;
			w->spd.y = -1.0f / w->timer0 ;
		}
		break ;
	case 4:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 = 1 ;
			break ;
		}
		w->scale.y = w->scale.y + w->spd.y ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a gauge (item): lit under the cursor, and marked while it is the groove's */
void ge_model_015( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		MENU_WK( w )->no = edit_cursor ;
		if( MENU_WK( w )->item == edit_cursor ) w->col = menu_col_tbl[7] ;
		else if( edit_gauge[edit_no] == MENU_WK( w )->item ) w->col = menu_col_tbl[13] ;
		else w->col = menu_col_tbl[5] ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no == edit_cursor ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		MENU_WK( w )->no = edit_cursor ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		if( MENU_WK( w )->item == edit_cursor ) w->col = menu_col_tbl[7] ;
		else if( edit_gauge[edit_no] == MENU_WK( w )->item ) w->col = menu_col_tbl[13] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a gauge's picture, shown under the cursor; with kind 17 it moves */
void ge_model_016( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 0 ;
		MENU_WK( w )->no = edit_cursor ;
		if( MENU_WK( w )->item == edit_cursor ) w->disp_flag = 1 ;
		else w->disp_flag = 0 ;
		w->timer1 = 0 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( MENU_WK( w )->no != edit_cursor ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			MENU_WK( w )->no = edit_cursor ;
		}
		if( MENU_WK( w )->type == 17 ) ge_model_017_sub( w ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 = 1 ;
			if( MENU_WK( w )->item == edit_cursor ) w->disp_flag = 1 ;
			else w->disp_flag = 0 ;
		}
		if( MENU_WK( w )->type == 17 ) ge_model_017_sub( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void ge_model_017_sub( PLAYER_WORK *w )
{
	static Sint16 anim_tbl[6] = { 0, 1, 2, 3, 4, 5 } ;

	Sint16 no ;

	if( ++ w->timer1 >= 48 ) w->timer1 = 0 ;
	else {
		no = key_get( anim_tbl, 48, w->timer1, 6 ) ;
		w->obj_no = no = no + w->rate_x ;
		w->obj = scene_head->obj[no] ;
	}
}

/* the moves under a page's choices, lit while the cursor is on one */
void ge_model_018( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		if( edit_cursor >= page_max[w->timer2] ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a move's arrow (model 18 or 19), lit while the cursor is on its move */
void ge_model_019( PLAYER_WORK *w )
{
	Float a ;
	Sint8 max ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = 1 ;
		w->disp_flag = 1 ;
		w->obj_flag |= OBJ_TRNSL ;
		w->spd.x = w->pos.x ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		max = page_max[w->timer2] ;
		if( edit_cursor >= max ){
			a = w->col.a ;
			w->col = menu_col_tbl[7] ;
			w->col.a = a ;
			if( w->rate_x == 18 ){
				if( edit_cursor == max + 1 ) w->routine_3 = 0 ;
				else w->routine_3 = 1 ;
			} else if( edit_cursor == max + 2 ) w->routine_3 = 0 ;
			else w->routine_3 = 1 ;
		} else {
			a = w->col.a ;
			w->col = menu_col_tbl[5] ;
			w->col.a = a ;
			w->routine_3 = 1 ;
		}
		obj_slide_x( w, w->rate_x - 18 ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the groove's points out of 4000, slid in */
void ge_model_020( PLAYER_WORK *w )
{
	char str[80] ;
	float y ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->acc = w->pos ;
		w->pos.x = 12.0f ;
		w->timer0 = 30 ;
		dm09_sp_calc_us( &w->spd, &w->acc, dm09_dist_calc( w->pos, w->acc ), w->timer0 ) ;
		edit_obj_20_col( w ) ;
	case 1:
		if( edit_dead_check( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->routine_0 ++ ;
			break ;
		}
		dm09_pos_add( &w->pos, &w->spd, &w->acc ) ;
		break ;
	case 2:
		if( edit_dead_check( w ) ) break ;
		edit_obj_20_col( w ) ;
		font_scale_set( 1.2f ) ;
		font_col_set( FONT_GREY ) ;
		y = 334.0f ;
		font_print( 470.0f, y, 11.0f, "/" ) ;
		sprintf( str, "%4d", 4000 ) ;
		font_print( 490.0f, y, 11.0f, str ) ;
		sprintf( str, "%4d", edit_point[edit_no] ) ;
		if( edit_point[edit_no] > 4000 ) font_col_set( FONT_RED ) ;
		font_print( 410.0f, y, 11.0f, str ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

static void edit_obj_20_col( PLAYER_WORK *w )
{
	w->col.r = 1.0f ;
	w->col.g = 0.784f ;
	w->col.b = 0.0f ;
}

/* the help of the choice the cursor is on, and its cost */
static void ge_mes_disp( Sint8 page )
{
	char **help ;
	char str[128] ;
	Sint8 kind ;

	font_col_set( FONT_WHITE ) ;
	font_scale_set( 1.0f ) ;
	help = edit_help[page][edit_cursor] ;
	strcpy( str, *help ) ;
	font_print( 320 - ( int )strlen( str ) / 2 * 10, 368.0f, 11.91f, str ) ;
	switch( Sys->routine_1 ){
	case 1:
		if( edit_cursor >= 7 ) return ;
		kind = 0 ;
		break ;
	case 3:
		if( edit_cursor >= 6 ) return ;
		kind = 1 ;
		break ;
	case 5:
		if( edit_cursor >= 10 ) return ;
		kind = 2 ;
		break ;
	default:
		return ;
	}
	sprintf( str, "%4d", edit_cost[kind][edit_cursor] ) ;
	font_print( 280 - ( int )strlen( str ) / 2 * 10, 396.0f, 11.91f, str ) ;
	font_print( 280 - ( int )strlen( str ) / 2 * 10, 396.0f, 11.91f, "     Points" ) ;
}

/* the menu's works */
static void gr_menu_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} obj_tbl[4] = { { 7, 2, 0 }, { 8, 3, 0 }, { 0, 0, 0 }, { 2, 0, 3 } } ;
	/* the choices: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} menu_tbl[4] = { { 3, 0 }, { 4, 1 }, { 5, 2 }, { 6, 3 } } ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( obj_tbl ) / sizeof( obj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->disp_flag = 0 ;
		w->rate_x = obj_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = obj_tbl[i].kind ;
		if( w->rate_x == 2 ) w->pos = edit_pos[5] ;
		else w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		w->col = menu_col_tbl[obj_tbl[i].col] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( menu_tbl ) / sizeof( menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = menu_tbl[i].model ;
		MENU_WK( w )->item = menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 1 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == Sys->routine_2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	if( !edit_back ){
		sel_item00_set() ;
		edit_back = 1 ;
	}
}

/* the mode's page: its pieces, and the choices of what to edit */
void gr_menu_set01( void )
{
	/* the model, the kind, the colour and the place */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
		Sint8	pos;
	} mode_tbl[4] = { { 13, 5, 0, 8 }, { 14, 6, 0, 0 }, { 9, 7, 0, 9 }, { 10, 7, 0, 0 } } ;
	/* the choices: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} mode_menu_tbl[2] = { { 11, 0 }, { 12, 1 } } ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( mode_tbl ) / sizeof( mode_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->disp_flag = 0 ;
		w->rate_x = mode_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = mode_tbl[i].kind ;
		w->pos = edit_pos[mode_tbl[i].pos] ;
		w->rot = edit_pos[1] ;
		w->col = menu_col_tbl[mode_tbl[i].col] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		MENU_WK( w )->item = 0 ;
	}
	for( i = 0 ; i < sizeof( mode_menu_tbl ) / sizeof( mode_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = mode_menu_tbl[i].model ;
		MENU_WK( w )->item = mode_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 4 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == Sys->routine_2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
}

/* the gauge's page: its pieces, the gauges to choose from and each one's parts */
void gr_menu_set02( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} gauge_tbl[10] = {
		{ 23, 9, 0 }, { 24, 10, 0 }, { 26, 8, 3 }, { 62, 8, 0 }, { 1, 8, 0 },
		{ 18, 19, 0 }, { 19, 19, 0 }, { 18, 18, 0 }, { 19, 18, 0 }, { 15, 20, 0 },
	} ;
	/* the gauges: the model and the gauge */
	static struct {
		Sint32	model;
		Sint8	no;
	} gauge_menu_tbl[10] = {
		{ 63, 0 }, { 64, 1 }, { 65, 2 }, { 66, 3 }, { 67, 4 },
		{ 68, 5 }, { 69, 6 }, { 16, 7 }, { 22, 8 }, { 21, 9 },
	} ;
	/* the gauges' parts: the model, the kind and the gauge */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	no;
	} gauge_part_tbl[9] = {
		{ 70, 15, 0 }, { 71, 15, 1 }, { 72, 15, 2 }, { 73, 15, 3 }, { 74, 15, 4 },
		{ 75, 16, 4 }, { 76, 16, 4 }, { 77, 15, 5 }, { 78, 17, 5 },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( gauge_tbl ) / sizeof( gauge_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->disp_flag = 0 ;
		w->rate_x = gauge_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = gauge_tbl[i].kind ;
		switch( w->rate_x ){
		case 1:
			w->pos = edit_pos[12] ;
			break ;
		case 15:
			w->pos = edit_pos[13] ;
			break ;
		case 23:
			w->pos = edit_pos[10] ;
			break ;
		case 26:
			w->pos = edit_pos[11] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		w->col = menu_col_tbl[gauge_tbl[i].col] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 0 ;
		w->rate_gx = 3 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( gauge_menu_tbl ) / sizeof( gauge_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = gauge_menu_tbl[i].model ;
		MENU_WK( w )->item = gauge_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 11 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == edit_gauge[edit_no] ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 0 ;
		w->rate_gx = 3 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( gauge_part_tbl ) / sizeof( gauge_part_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = gauge_part_tbl[i].model ;
		MENU_WK( w )->item = gauge_part_tbl[i].no ;
		MENU_WK( w )->type = gauge_part_tbl[i].kind ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		switch( w->rate_x ){
		case 74:
			w->pos = edit_pos[6] ;
			break ;
		case 75:
			w->pos = edit_pos[15] ;
			break ;
		case 76:
			w->pos = edit_pos[3] ;
			break ;
		case 77:
			w->pos = edit_pos[7] ;
			break ;
		case 78:
			w->pos = edit_pos[4] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == edit_gauge[edit_no] ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 0 ;
		w->rate_gx = 3 ;
		w->rate_gy = 5 ;
	}
}

/* the system's page: its pieces, the abilities and their marks, on or off */
void gr_menu_set03( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} system_tbl[10] = {
		{ 23, 9, 0 }, { 24, 10, 0 }, { 26, 8, 3 }, { 25, 8, 0 }, { 1, 8, 0 },
		{ 18, 19, 0 }, { 19, 19, 0 }, { 18, 18, 0 }, { 19, 18, 0 }, { 15, 20, 0 },
	} ;
	/* the abilities: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} system_menu_tbl[9] = {
		{ 27, 0 }, { 28, 1 }, { 29, 2 }, { 30, 3 }, { 31, 4 },
		{ 32, 5 }, { 16, 6 }, { 20, 7 }, { 22, 8 },
	} ;
	/* the marks: the model, on or off, and the ability */
	static struct {
		Sint32	model;
		Sint8	on;
		Sint8	no;
	} system_mark_tbl[12] = {
		{ 34, 0, 0 }, { 35, 1, 0 }, { 34, 0, 1 }, { 35, 1, 1 }, { 34, 0, 2 }, { 35, 1, 2 },
		{ 34, 0, 3 }, { 35, 1, 3 }, { 34, 0, 4 }, { 35, 1, 4 }, { 34, 0, 5 }, { 35, 1, 5 },
	} ;
	static Float system_mark_y[12] = {
		0.0f, 0.0f, -12.5f, -12.5f, -25.0f, -25.0f, -37.5f, -37.5f, -50.0f, -50.0f, -62.5f, -62.5f,
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( system_tbl ) / sizeof( system_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->disp_flag = 0 ;
		w->rate_x = system_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = system_tbl[i].kind ;
		switch( w->rate_x ){
		case 1:
			w->pos = edit_pos[12] ;
			break ;
		case 15:
			w->pos = edit_pos[13] ;
			break ;
		case 23:
			w->pos = edit_pos[10] ;
			break ;
		case 26:
			w->pos = edit_pos[11] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		w->col = menu_col_tbl[system_tbl[i].col] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 1 ;
		w->rate_gx = 1 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( system_menu_tbl ) / sizeof( system_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = system_menu_tbl[i].model ;
		MENU_WK( w )->item = system_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 11 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 1 ;
		w->rate_gx = 1 ;
		w->rate_gy = 5 ;
	}
	for( i = 0 ; i < sizeof( system_mark_tbl ) / sizeof( system_mark_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = system_mark_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = system_mark_tbl[i].on ;
		MENU_WK( w )->item = system_mark_tbl[i].no ;
		MENU_WK( w )->type = 12 ;
		w->pos.x = 0.0f ;
		w->pos.y = system_mark_y[i] ;
		w->pos.z = 0.0f ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 1 ;
		w->rate_gx = 1 ;
		w->rate_gy = 5 ;
	}
}

/* the sub system's page: its pieces, the abilities, their marks and the moves they give */
void gr_menu_set04( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} sub_tbl[11] = {
		{ 37, 9, 0 }, { 38, 10, 0 }, { 26, 8, 3 }, { 36, 8, 0 }, { 39, 8, 0 }, { 1, 8, 0 },
		{ 18, 19, 0 }, { 19, 19, 0 }, { 18, 18, 0 }, { 19, 18, 0 }, { 15, 20, 0 },
	} ;
	/* the abilities: the model and the choice */
	static struct {
		Sint32	model;
		Sint8	no;
	} sub_menu_tbl[13] = {
		{ 50, 0 }, { 51, 1 }, { 52, 2 }, { 53, 3 }, { 54, 4 }, { 55, 5 }, { 56, 6 },
		{ 57, 7 }, { 58, 8 }, { 59, 9 }, { 16, 10 }, { 21, 11 }, { 20, 12 },
	} ;
	/* the marks: the model, on or off, and the ability */
	static struct {
		Sint32	model;
		Sint8	on;
		Sint8	no;
	} sub_mark_tbl[20] = {
		{ 60, 0, 0 }, { 61, 1, 0 }, { 60, 0, 1 }, { 61, 1, 1 }, { 60, 0, 2 },
		{ 61, 1, 2 }, { 60, 0, 3 }, { 61, 1, 3 }, { 60, 0, 4 }, { 61, 1, 4 },
		{ 60, 0, 5 }, { 61, 1, 5 }, { 60, 0, 6 }, { 61, 1, 6 }, { 60, 0, 7 },
		{ 61, 1, 7 }, { 60, 0, 8 }, { 61, 1, 8 }, { 60, 0, 9 }, { 61, 1, 9 },
	} ;
	static Float sub_mark_y[20] = {
		0.0f, 0.0f, -7.55f, -7.55f, -15.1f, -15.1f, -22.65f, -22.65f, -30.2f, -30.2f,
		-37.75f, -37.75f, -45.3f, -45.3f, -52.85f, -52.85f, -60.4f, -60.4f, -67.95f, -67.95f,
	} ;
	/* the moves: the model and the ability */
	static struct {
		Sint32	model;
		Sint8	no;
	} sub_move_tbl[10] = {
		{ 43, 0 }, { 47, 1 }, { 45, 2 }, { 42, 3 }, { 41, 4 },
		{ 48, 5 }, { 40, 6 }, { 44, 7 }, { 49, 8 }, { 46, 9 },
	} ;
	static VEC2 sub_move_pos[10] = {
		{ 28.597f, 20.898f }, { 33.314f, 16.182f }, { 28.597f, 2.034f }, { 23.881f, -2.682f },
		{ 23.881f, 6.75f }, { 33.314f, 6.75f }, { 23.881f, 16.182f }, { 28.597f, 11.466f },
		{ 33.314f, -2.682f }, { 28.597f, -7.398f },
	} ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( sub_tbl ) / sizeof( sub_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->disp_flag = 0 ;
		w->rate_x = sub_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = sub_tbl[i].kind ;
		switch( w->rate_x ){
		case 1:
			w->pos = edit_pos[12] ;
			break ;
		case 15:
			w->pos = edit_pos[13] ;
			break ;
		case 26:
			w->pos = edit_pos[11] ;
			break ;
		case 37:
			w->pos = edit_pos[14] ;
			break ;
		case 39:
			w->pos = edit_pos[2] ;
			break ;
		default:
			w->pos = edit_pos[0] ;
			break ;
		}
		w->rot = edit_pos[1] ;
		w->col = menu_col_tbl[sub_tbl[i].col] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
	for( i = 0 ; i < sizeof( sub_menu_tbl ) / sizeof( sub_menu_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = sub_menu_tbl[i].model ;
		MENU_WK( w )->item = sub_menu_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 11 ;
		w->pos = edit_pos[0] ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
	for( i = 0 ; i < sizeof( sub_mark_tbl ) / sizeof( sub_mark_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = sub_mark_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->no = sub_mark_tbl[i].on ;
		MENU_WK( w )->item = sub_mark_tbl[i].no ;
		MENU_WK( w )->type = 13 ;
		w->pos.x = 0.0f ;
		w->pos.y = sub_mark_y[i] ;
		w->pos.z = 0.0f ;
		w->rot = edit_pos[1] ;
		if( MENU_WK( w )->item == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
	for( i = 0 ; i < sizeof( sub_move_tbl ) / sizeof( sub_move_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 5, 0 ) ) == 0 ) return ;
		w->work_func = edit_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = sub_move_tbl[i].model ;
		MENU_WK( w )->item = sub_move_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		MENU_WK( w )->type = 14 ;
		w->pos.x = sub_move_pos[i].x ;
		w->pos.y = sub_move_pos[i].y ;
		w->pos.z = -39.24f ;
		w->rot = edit_pos[1] ;
		w->col = menu_col_tbl[0] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->timer2 = 2 ;
		w->rate_gx = 1 ;
		w->rate_gy = 3 ;
	}
}

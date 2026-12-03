/* The player's own page in the network's menu: the title and name, the place in the ranking, the
   games, wins and losses in all and in the tournaments, and the money. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_rank_set( Sint8 no, Float x, Float y ) ;	/* the mode's name put up */
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern void tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_time_disp( void ) ;
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcpy( char *s1, const char *s2 ) ;

extern Uint8 net_mes_state ;
extern Uint8 Shot_ptr ;
extern Uint16 net_total_win, net_total_lose, net_total_draw ;	/* the totals kept */
extern char net_my_id[8] ;
extern char net_my_handle[18] ;
extern Uint32 USER_MONEY ;	/* the player's money */
extern Uint8 USER_RANK ;
extern Uint32 net_my_place ;	/* the player's place in the ranking */
extern Uint32 net_ranked_cnt ;	/* the players ranked */
extern Uint16 net_my_win, net_my_lose, net_my_draw ;
extern Sint8 net_menu3_state ;

void tk_status_mv( PLAYER_WORK *w ) ;
void net_prof_cursor( PLAYER_WORK *w ) ;

/* the page put up */
void Set_DispPrivateStatus( void )
{
	tk_bg_set() ;
	tk_eff_set( 1, 19, tk_status_mv ) ;
	tk_eff_set( 1, 0xa3, tk_eff_dummy ) ;
	tk_eff_set( 1, 26, net_prof_cursor ) ;
	tk_rank_set( USER_RANK, 200.0f, 45.0f ) ;
	net_time_disp() ;
}

/* the page's lines */
void tk_status_mv( PLAYER_WORK *w )
{
	char zen[32] ;
	char str[32] ;
	register Uint16 len ;

	/* each buffer is passed as the address of its first byte */
	font_col_set( 17 ) ;
	len = strlen( net_my_handle ) ;
	font_print( ( Float )( 195 - len * 12 / 2 ), 115.0f, 858.0f, net_my_handle ) ;
	font_col_set( 17 ) ;
	font_str_zen( net_my_id, &zen[0] ) ;
	font_print( 405.0f, 115.0f, 858.0f, &zen[0] ) ;
	font_col_set( 16 ) ;
	sprintf( &str[0], "%10u", net_my_place ) ;
	font_print( 55.0f, 198.0f, 858.0f, &str[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 175.0f, 198.0f, 858.0f, "à Å^" ) ;
	sprintf( &str[0], "%10u", net_ranked_cnt ) ;
	font_print( 223.0f, 198.0f, 858.0f, &str[0] ) ;
	font_print( 343.0f, 198.0f, 858.0f, "êlíÜ" ) ;

	/* each count is passed as unsigned, as it is tested */
	if( net_my_win + net_my_lose + net_my_draw < 100000U ){
		sprintf( &str[0], "%5d", ( Uint32 )( net_my_win + net_my_lose + net_my_draw ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
	}
	else strcpy( &zen[0], "ÇXÇXÇXÇXÇX" ) ;
	font_col_set( 16 ) ;
	font_print( 135.0f, 238.0f, 858.0f, &zen[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 255.0f, 238.0f, 858.0f, "êÌ" ) ;
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", net_my_win ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_print( 288.0f, 238.0f, 858.0f, &zen[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 408.0f, 238.0f, 858.0f, "èü" ) ;
	if( net_my_lose + net_my_draw < 100000U ){
		sprintf( &str[0], "%5d", ( Uint32 )( net_my_lose + net_my_draw ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
	}
	else strcpy( &zen[0], "ÇXÇXÇXÇXÇX" ) ;
	font_col_set( 16 ) ;
	font_print( 441.0f, 238.0f, 858.0f, &zen[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 561.0f, 238.0f, 858.0f, "îs" ) ;

	if( net_total_win + net_total_lose + net_total_draw < 100000U ){
		sprintf( &str[0], "%5d", ( Uint32 )( net_total_win + net_total_lose + net_total_draw ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
	}
	else strcpy( &zen[0], "ÇXÇXÇXÇXÇX" ) ;
	font_col_set( 16 ) ;
	font_print( 135.0f, 278.0f, 858.0f, &zen[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 255.0f, 278.0f, 858.0f, "êÌ" ) ;
	font_col_set( 16 ) ;
	sprintf( &str[0], "%5d", net_total_win ) ;
	font_str_zen( &str[0], &zen[0] ) ;
	font_print( 288.0f, 278.0f, 858.0f, &zen[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 408.0f, 278.0f, 858.0f, "èü" ) ;
	if( net_total_lose + net_total_draw < 100000U ){
		sprintf( &str[0], "%5d", ( Uint32 )( net_total_lose + net_total_draw ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
	}
	else strcpy( &zen[0], "ÇXÇXÇXÇXÇX" ) ;
	font_col_set( 16 ) ;
	font_print( 441.0f, 278.0f, 858.0f, &zen[0] ) ;
	font_col_set( FONT_GREY ) ;
	font_print( 561.0f, 278.0f, 858.0f, "îs" ) ;

	font_col_set( FONT_GREY ) ;
	if( USER_MONEY > 99999999 ) strcpy( &str[0], "99999999" ) ;
	else sprintf( &str[0], "%8u", USER_MONEY ) ;
	font_print( 463.0f, 358.0f, 858.0f, &str[0] ) ;
	font_print( 559.0f, 358.0f, 858.0f, "â~" ) ;
}

/* the cursor on the page, taken away once the server's answer is in */
void net_prof_cursor( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = 140.0f ;
		w->pos.y = -190.0f ;
		break ;
	case 1 :
	case 2 :
		tk_bright_sub( w ) ;
		if( Shot_ptr && !net_menu3_state && !net_mes_state ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 3 :
		tk_kettei_sub( w ) ;
		break ;
	}
}

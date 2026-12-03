/* The pages after a network game: the choice to play again or end with the seconds left, the note
   that the match can be saved, the blinking mark on the player's side, and both players' names,
   titles, ranks and records, this match's and in all. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"
#include "nl.h"

extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint8 tk_kettei_sub( PLAYER_WORK *w ) ;
extern void tk_bg_set( void ) ;
extern void net_char_load( Uint8 no ) ;
extern void font_zoom_set( Float x, Float y ) ;	/* the letters' scale, times the font's own */
extern int sprintf( char *s, const char *format, ... ) ;
extern unsigned long strlen( const char *s ) ;

extern Sint16 rank_set_tbl[] ;	/* the works' pictures, by the network's mode */
extern Sint8 net_mes_ans ;	/* the server's answer to the search */
extern Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
extern Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
extern Sint16 net_cont_timer ;	/* the frames left to choose */
extern Uint8 MAX_REBATTLE ;	/* the games played before the match ends */
extern char net_my_id[8] ;
extern char net_my_handle[18] ;
extern Uint16 BATTLE_CNT ;	/* the games played */
extern Uint16 net_win_cnt, net_lose_cnt, net_draw_cnt ;	/* won, lost and drawn */
extern Uint8 USER_RANK ;
extern Uint16 net_my_win, net_my_lose, net_my_draw ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern Uint16 net_riv_rank, net_riv_win, net_riv_lose, net_riv_draw ;
extern Uint8 net_choice_done ;

Float net_result_cursor_x[4] = { 0.0f, -149.0f, 149.0f, 0.0f } ;	/* the cursor's x on each choice */

Float net_result_pos[10][2][2] = {	/* the works' places on each side */
	{ { -155.0f, 70.0f }, { 155.0f, 70.0f } },	/* the records */
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { -80.0f, 127.0f }, { 240.0f, 127.0f } },	/* the ranks, after a game */
	{ { -80.0f, 127.0f }, { 240.0f, 127.0f } },	/* and after the match */
	{ { 151.0f, 186.0f }, { 484.0f, 186.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { 57.0f, 234.0f }, { 390.0f, 234.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
	{ { 45.0f, 281.0f }, { 378.0f, 281.0f } },
	{ { 0.0f, 0.0f }, { 0.0f, 0.0f } },
} ;
Float net_side_lines_pos[2][10] = {	/* each side's lines, x and y: the title, this match's record, the word, the record in all, the name */
	{ 65.0f, 175.0f, 44.0f, 205.0f, 44.0f, 235.0f, 44.0f, 265.0f, 124.0f, 150.0f },
	{ 383.0f, 175.0f, 380.0f, 205.0f, 380.0f, 235.0f, 380.0f, 265.0f, 442.0f, 150.0f },
} ;
Float net_side_cursor_x[2][2] = { { -224.0f, -95.0f }, { 95.0f, 224.0f } } ;	/* each side's cursor on each choice */

void net_result_cursor( PLAYER_WORK *w ) ;
void tk_plate_re( PLAYER_WORK *w ) ;

/* the choice put up */
void tk_disp_dialog5( Sint8 *p )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 1, 65, tk_eff_dummy ) ;
	tk_eff_set( 1, 0xae, tk_eff_dummy ) ;
	w = tk_eff_set( 1, 27, net_result_cursor ) ;
	w->ef_w = ( PLAYER_WORK * )p ;
}

/* the cursor, and the seconds left to choose */
void net_result_cursor( PLAYER_WORK *w )
{
	Uint8 *no = ( Uint8 * )w->ef_w ;
	char zen[8] ;
	char str[8] ;
	Sint16 t ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_FADE ;
		w->pos.x = net_result_cursor_x[*no] ;
		w->pos.y = -6.0f ;
		netInit_Cursor( w ) ;
	case 1 :
		w->routine_0 ++ ;
	case 2 :
		w->pos.x = net_result_cursor_x[*no] ;
		tk_bright_sub( w ) ;
		if( net_choice_done ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 3 :
		if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
		if( net_mes_ans != w->pl_no ) break ;	/* char_side: here the work's own number */
		tk_eff_release( w ) ;
		return ;
	default :
		tk_kettei_sub( w ) ;
		if( net_mes_ans != w->pl_no ) break ;
		tk_eff_release( w ) ;
		return ;
	}
	if( w->pl_no == 0 && w->routine_0 < 3 ){
		t = dcon_tk_w.timer[0] ;
		if( t < 0 ) t = 0 ;
		font_col_set( FONT_YELLOW ) ;
		sprintf( &str[0], "%2d", ( Uint16 )( t / 60 ) ) ;
		font_str_zen( &str[0], &zen[0] ) ;
		font_print( 288.0f, 164.0f, 2.0f, &zen[0] ) ;
	}
}

/* the note that the match can be saved */
void tk_disp_user03( PLAYER_WORK *w )
{
	font_col_set( FONT_WHITE ) ;
	font_print( 30.0f, 402.0f, 2.0f, "「対戦終了」で今の試合データがセーブ可能！！" ) ;
}

/* the mark on the player's side, blinking */
void tk_side_vs( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_TRNSL ;
		w->pos.y = 0.0f ;
	case 1 :
		if( USER_PL_ID == 0 ) w->pos.x = -160.0f ;
		else w->pos.x = 160.0f ;
		w->timer0 ++ ;
		w->col.a = 0.5f + 0.5f * nlSin( ( int )( ( Float )( w->timer0 * 2048 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		break ;
	}
}

/* a side's rank on the page of the game's result */
void vs_rank_set( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	/* the rival's rank for the side that isn't ours, side taken as a truth value */
	if( !USER_PL_ID ? !!side : side == 0 ) n = net_riv_rank ;
	else n = USER_RANK ;
	if( n >= 20 ) n = 19 ;
	w = tk_eff_set( 2, rank_set_tbl[n], tk_eff_dummy ) ;
	w->pos.x = net_result_pos[2][side][0] ;
	w->pos.y = net_result_pos[2][side][1] ;
	w->pl_no = side ;
	w->type = 0 ;
}

/* a side's rank on the page after the match */
void re_rank_set( Sint8 side )
{
	PLAYER_WORK *w ;
	Sint8 n ;

	/* the rival's rank for the side that isn't ours, side taken as a truth value */
	if( !USER_PL_ID ? !!side : side == 0 ) n = net_riv_rank ;
	else n = USER_RANK ;
	if( n >= 20 ) n = 19 ;
	w = tk_eff_set( 2, rank_set_tbl[n], tk_eff_dummy ) ;
	w->pos.x = net_result_pos[3][side][0] ;
	w->pos.y = net_result_pos[3][side][1] ;
	w->pl_no = side ;
	w->type = 0 ;
}

/* the page of the game's result put up */
void vs_char_set( void )
{
	PLAYER_WORK *w ;

	net_char_load( 2 ) ;
	tk_bg_set() ;
	tk_eff_set( 2, Play_Junle + 4, tk_eff_dummy ) ;
	tk_eff_set( 2, 12, tk_eff_dummy ) ;
	w = tk_eff_set( 2, 0, tk_plate_re ) ;
	w->pl_no = 0 ;
	w->type = 0 ;
	w->in_screen = 0 ;
	w = tk_eff_set( 2, 0, tk_plate_re ) ;
	w->pl_no = 1 ;
	w->type = 0 ;
	w->in_screen = 0 ;
	vs_rank_set( 0 ) ;
	vs_rank_set( 1 ) ;
	tk_eff_set( 2, 11, tk_side_vs ) ;
}

/* the mark of the game's winner or loser on a side */
void tk_WinLose_re( PLAYER_WORK *w )
{
	static const Float pos_tbl[2][2] = { { -160.0f, -75.0f }, { 160.0f, -75.0f } } ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->pos.x = pos_tbl[w->pl_no][0] ;
		w->pos.y = pos_tbl[w->pl_no][1] ;
	case 1 :
		break ;
	}
}

/* a side's cursor on playing again or ending, and the seconds left to choose */
void tk_cursor_re( PLAYER_WORK *w )
{
	char zen[8] ;
	char str[8] ;
	Sint16 t ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		w->pos.y = -121.0f ;
		w->pos.z = 0.0f ;
	case 1 :
		if( !w->routine_1 ){
			if( w->type == USER_PL_ID ){
				t = net_cont_timer ;
				if( t < 0 ) t = 0 ;
				font_col_set( FONT_YELLOW ) ;
				sprintf( &str[0], "%2d", ( Uint16 )( t / 60 ) ) ;
				font_str_zen( &str[0], &zen[0] ) ;
				font_print( 554.0f, 402.0f, 858.0f, &zen[0] ) ;
			}
			if( net_cont_ans[w->type] == 0 ){
				w->pos.x = net_side_cursor_x[w->pl_no][net_cont_cur[w->type]] ;
				tk_bright_sub( w ) ;
			}
			else {
				w->routine_1 ++ ;
				w->pos.x = net_side_cursor_x[w->pl_no][net_cont_cur[w->type]] ;
				netInit_Cursor( w ) ;
			}
		}
		else {
			w->pos.x = net_side_cursor_x[w->pl_no][net_cont_cur[w->type]] ;
			if( tk_kettei_sub( w ) ) w->routine_0 ++ ;
		}
		break ;
	case 2 :
		w->pos.x = net_side_cursor_x[w->pl_no][net_cont_cur[w->type]] ;
		tk_kettei_sub( w ) ;
		break ;
	}
}

/* a side's name, title and records: this match's and in all, or in all before it */
void tk_plate_re( PLAYER_WORK *w )
{
	char *name[2] ;
	char *title[2] ;
	Uint16 win[4] ;
	Uint16 lose[4] ;
	Uint16 game[4] ;
	char str[48] ;
	Sint8 i ;
	Uint16 len ;

	if( !USER_PL_ID ){
		name[0] = net_my_id ;
		name[1] = net_riv_id ;
		title[0] = net_my_handle ;
		title[1] = net_riv_handle ;
		win[0] = net_my_win ;
		win[1] = net_riv_win ;
		win[2] = net_win_cnt ;
		win[3] = net_lose_cnt ;
		if( net_my_lose + net_my_draw < 10000U ) lose[0] = net_my_lose + net_my_draw ;
		else lose[0] = 9999 ;
		if( net_riv_lose + net_riv_draw < 10000U ) lose[1] = net_riv_lose + net_riv_draw ;
		else lose[1] = 9999 ;
		lose[2] = net_lose_cnt + net_draw_cnt ;
		lose[3] = net_win_cnt + net_draw_cnt ;
	}
	else {
		name[1] = net_my_id ;
		name[0] = net_riv_id ;
		title[1] = net_my_handle ;
		title[0] = net_riv_handle ;
		win[1] = net_my_win ;
		win[0] = net_riv_win ;
		win[3] = net_win_cnt ;
		win[2] = net_lose_cnt ;
		if( net_my_lose + net_my_draw < 10000U ) lose[1] = net_my_lose + net_my_draw ;
		else lose[1] = 9999 ;
		if( net_riv_lose + net_riv_draw < 10000U ) lose[0] = net_riv_lose + net_riv_draw ;
		else lose[0] = 9999 ;
		lose[3] = net_lose_cnt + net_draw_cnt ;
		lose[2] = net_win_cnt + net_draw_cnt ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		if( win[i] + lose[i] < 10000U ) game[i] = win[i] + lose[i] ;
		else game[i] = 9999 ;
		if( win[i] > 9999 ) win[i] = 9999 ;
		if( lose[i] > 9999 ) lose[i] = 9999 ;
	}
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = net_result_pos[0][w->pl_no][0] ;
		if( 0 ) ;	/* left out of the build */
		w->pos.y = net_result_pos[0][w->pl_no][1] ;
		if( w->type ){
			PLAYER_WORK *mark ;
			Sint16 no ;
			Sint32 winner ;

			winner = win_player_ck() ;
			if( w->pl_no == winner ) no = 13 ;
			else no = 14 ;
			mark = tk_eff_set( 2, no, tk_WinLose_re ) ;
			mark->pl_no = w->pl_no ;
			mark->type = no ;
		}
	case 1 :
		switch( w->pl_no ){
		case 0 :
		case 1 :
			font_zoom_set( 1.0f, 1.0f ) ;
			font_col_set( FONT_CYAN ) ;
			font_print( net_side_lines_pos[w->pl_no][8], net_side_lines_pos[w->pl_no][9], 858.0f, name[w->pl_no] ) ;
			font_col_set( FONT_YELLOW ) ;
			len = ( int )strlen( title[w->pl_no] ) / 2 ;
			font_print( net_side_lines_pos[w->pl_no][0] + ( Float )( ( 8 - len ) * 24 / 2 ), net_side_lines_pos[w->pl_no][1], 858.0f, title[w->pl_no] ) ;
			if( !Play_Junle && w->type ){
				font_col_set( FONT_WHITE ) ;
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->pl_no + 2], win[w->pl_no + 2], lose[w->pl_no + 2] ) ;
				font_print( net_side_lines_pos[w->pl_no][2], net_side_lines_pos[w->pl_no][3], 858.0f, str ) ;
			}
			font_col_set( FONT_WHITE ) ;
			font_print( net_side_lines_pos[w->pl_no][4], net_side_lines_pos[w->pl_no][5], 858.0f, "累計" ) ;
			if( Play_Junle != 0 ){
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->pl_no] - game[w->pl_no + 2], win[w->pl_no] - win[w->pl_no + 2], lose[w->pl_no] - lose[w->pl_no + 2] ) ;
				font_print( net_side_lines_pos[w->pl_no][6], net_side_lines_pos[w->pl_no][7], 858.0f, str ) ;
			}
			else {
				sprintf( str, "%4d戦%4d勝%4d敗", game[w->pl_no], win[w->pl_no], lose[w->pl_no] ) ;
				font_print( net_side_lines_pos[w->pl_no][6], net_side_lines_pos[w->pl_no][7], 858.0f, str ) ;
			}
			break ;
		}
		break ;
	}
}

/* the page after the match put up */
void result_char_set( void )
{
	PLAYER_WORK *w ;

	tk_bg_set() ;
	tk_eff_set( 2, 15, tk_disp_user03 ) ;
	tk_eff_set( 2, 16, tk_eff_dummy ) ;
	if( BATTLE_CNT >= MAX_REBATTLE || Play_Junle ){
		w = tk_eff_set( 2, 28, tk_eff_dummy ) ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.05f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_side_cursor_x[0][0] ;
		w->pos.y = -120.0f ;
		w = tk_eff_set( 2, 28, tk_eff_dummy ) ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.05f ;
		w->scale.z = 1.0f ;
		w->pos.x = net_side_cursor_x[1][0] ;
		w->pos.y = -120.0f ;
	}
	tk_eff_set( 2, 11, tk_side_vs ) ;
	w = tk_eff_set( 2, 0, tk_plate_re ) ;
	w->pl_no = 0 ;
	w->type = 1 ;
	w->in_screen = 0 ;
	w = tk_eff_set( 2, 0, tk_plate_re ) ;
	w->pl_no = 1 ;
	w->type = 1 ;
	w->in_screen = 0 ;
	re_rank_set( 0 ) ;
	re_rank_set( 1 ) ;
	w = tk_eff_set( 2, 27, tk_cursor_re ) ;
	w->pl_no = 0 ;
	w->type = 0 ;
	w = tk_eff_set( 2, 27, tk_cursor_re ) ;
	w->pl_no = 1 ;
	w->type = 1 ;
}

/* The network game over the modem alone: the modem opened and closed, its set-up script sent, a
   number dialled or a call answered, the line's delay measured by PING and PONG, and both sides
   made ready to start. */
#include "dc.h"
#include "system.h"
#include "scr.h"
#include "font.h"
#include "key.h"

/* SHC's built-in */
#define strcpy( s1, s2 )	_builtin_strcpy( s1, s2 )
#define strcmp( s1, s2 )	_builtin_strcmp( s1, s2 )

extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern Uint32 Rnd( void ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strcat( char *s1, const char *s2 ) ;
extern int strncmp( const char *s1, const char *s2, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern int sprintf( char *s, const char *fmt, ... ) ;

extern Uint16 net_frame ;	/* the frame both sides play */
extern Uint16 net_frame_recv[2] ;	/* each side's next frame received */
extern Uint8 net_key_wait_cnt ;
extern Uint8 net_key_waiting ;
extern Sint16 net_wait_timer ;
extern Sint8 net_outside_flag ;	/* an outside line is dialled first */
extern char net_outside_no[] ;	/* its number */
extern Sint8 net_dial_type ;	/* the dial type: 0 tone, 1 pulse */
extern Sint8 net_redial_cnt ;	/* the redials left */
extern Uint8 net_line_up ;	/* the line is open */
extern Uint8 COM_R_No_0 ;	/* the connection's step */
extern Uint8 COM_R_No_1 ;	/* the step within it */
extern Uint8 COM_R_No_2 ;
extern Uint8 COM_R_No_3 ;
extern Uint8 COM_R_No_4 ;
extern Uint8 COM_R_No_5 ;
extern Uint8 net_redial_step ;	/* the redial's step */
extern Uint8 net_close_step ;	/* the modem's closing step */
extern Sint8 COM_RET ;	/* how the connection went: below 0 why it failed */
extern Sint8 net_start_step ;	/* the start's step: 5 both sides ready */
extern Sint16 net_step_timer ;	/* the step's timer */
extern Sint16 unk_8C269E94 ;
extern Sint8 net_dial_mode ;	/* 1 this side dials, 2 it answers */
extern Sint32 net_hn ;		/* the network's handle */
extern Uint8 tsgModemFound ;	/* the modem is open */
extern Uint8 net_connected ;	/* a call is connected */
extern Uint8 net_mes_recv_len ;
extern Sint8 net_first_side ;	/* this side is the first */
extern Uint8 net_side_flag[2] ;
extern char net_dial_no[] ;	/* the number dialled */
extern char *net_script_p ;	/* where the modem's set-up script has been read to */
extern char net_cmd_echo[] ;	/* the last command sent, as the modem echoes it */
extern char net_rx_part[64] ;	/* the bytes read from the modem, not yet a line */
extern Sint8 net_rx_part_len ;	/* the bytes in net_rx_part */
extern char net_rx_line[] ;	/* the line received */
extern Uint8 net_rx_line_len ;	/* its length */
extern char *net_mdm_scripts[3] ;	/* the modem's set-up scripts */
extern Uint8 net_mdm_kind ;
extern Uint16 *net_word_send_p ;	/* the words to send with the keys */
extern Uint16 *net_word_recv_p ;	/* where the words received go */
extern Uint8 net_word_left ;	/* the bytes left to send */
extern Uint8 net_no_outside ;	/* the outside line's number is not dialled */
extern Uint8 net_answered ;	/* the call was answered */
extern Uint16 net_ping_time[8] ;	/* the PINGs' times, then their mean in the first three: [0] counted down by
					   modem_connect_70, [1] the frames before the start, [2] the frames the keys are sent ahead */
extern Uint8 net_ping_cnt ;	/* the PINGs made */
extern Uint8 unk_8C26A12E ;
extern Uint16 net_mes_recv[10] ;	/* the message received */
extern Uint16 net_mes_send[10] ;	/* the message sent */
extern SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
extern SW_WORK net_game_sw2[2] ;	/* and their second set */
extern NET_KEY net_key_buf[2][64] ;	/* each side's keys of the last 64 frames */
extern Sint8 NET_FLAG ;
extern char net_fight_time[] ;
extern void internet_lobby_act( void ) ;
extern void internet_connect_00( void ) ;
extern void internet_connect_10( void ) ;
extern void internet_to_modem( void ) ;
extern void internet_disconnect( void ) ;
extern Uint8 net_line_lost ;	/* the line was lost */
extern Sint16 Vs_Cnt_0 ;	/* the end's timer */
extern Sint16 net_dial_left ;
extern Sint16 net_timer2 ;
extern Uint8 net_pad_kind[2] ;	/* each side's pad's kind */
extern Uint8 net_my_pad_kind ;	/* this side's pad's kind */
extern char net_rx_buf[256] ;	/* the bytes read from the modem */
extern char *net_rx_p ;	/* the next of them */
extern Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
extern Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
extern Sint16 net_cont_timer ;	/* the frames left to choose */
extern Uint8 MAX_REBATTLE ;	/* the games played before the match ends */
extern Sint8 net_cursor ;
extern Uint16 net_total_games, net_total_win, net_total_lose, net_total_draw ;	/* the totals kept */
extern Uint16 BATTLE_CNT ;	/* the games played */
extern Uint16 net_win_cnt, net_lose_cnt, net_draw_cnt ;	/* won, lost and drawn */
extern Uint16 net_my_win, net_my_lose, net_my_draw, net_my_games ;
extern Uint16 net_riv_win, net_riv_lose, net_riv_draw ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_riv_handle[] ;
extern Sint8 net_mdm_loaded, net_sys_port, net_sys_slot ;
extern Uint8 dialog_signal ;
extern Uint8 net_kbd_open ;

extern void tk_sw_set( void ) ;
extern void net_char_load( Uint8 no ) ;
extern void Set_DirectModemError( Sint8 mes ) ;
extern void Dcon_Work_Init( void ) ;
extern void tk_bg_set( void ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern void CpSnd_BGM_fade_out2( int a, int b ) ;
extern void CpSnd_BGM_fade_in( int a, int b ) ;
extern void Sound_Heart_SYSTEM( int a, int b ) ;
extern void tk_lever_ck( Sint8 *p, int a, int b ) ;
extern void result_char_set( void ) ;
extern Sint32 replay_save_move( void ) ;

static Uint8 net_cont_ret ;	/* what the game's end gives back */
static Uint8 net_mdm_wait ;	/* frames before the modem's work is run */
static Sint8 net_lost_cnt ;	/* frames the lost line is waited for */
static NET_REC net_rec_keep[50] ;	/* the rivals as they were */

void call_init( void ) ;
void call_select( void ) ;
void dial_select( void ) ;
void modem_initialize( void ) ;
Sint32 modem_finish( void ) ;
void net_mdm_cut( void ) ;
Sint8 modem_connect_init( void ) ;
void net_ppp_start( void ) ;
void modem_connect_00( void ) ;
void modem_connect_00R( void ) ;
void modem_connect_10( void ) ;
void atcom_reopen_check( void ) ;
void modem_connect_20( void ) ;
void modem_connect_30( void ) ;
void modem_connect_40( void ) ;
void modem_connect_50( void ) ;
void modem_connect_60( void ) ;
void modem_connect_70( void ) ;
void modem_connect_wait( void ) ;
void modem_connect_err_10( void ) ;
void dummy_function( void ) ;
Sint8 modem_connect( void ) ;
void modem_IO_sync_init( void ) ;
Sint8 match_IO_sync( void ) ;
void match_IO_read_out( Uint16 sw0, Uint16 sw1 ) ;
Sint32 match_IO_read_in( void ) ;
Sint32 get_modem_one( void ) ;

void call_init( void )
{
	COM_R_No_0 = 17 ;
	COM_R_No_5 = 0 ;
}

void call_select( void )
{
}

void dial_select( void )
{
}

/* the modem opened: eight bits, no parity, one stop bit, 115200 */
void modem_initialize( void )
{
	MDM_PRM prm ;
	Sint32 hn ;

	if( mdm_init() == -2 ){
		tsgModemFound = 0 ;
		return ;
	}
	prm.len = 1 ;
	prm.parity = 0 ;
	prm.stop = 0 ;
	prm.speed = 6 ;
	prm.unk_00 = 0 ;
	hn = mdm_open( &prm ) ;
	if( hn == -1 || hn == -2 ) tsgModemFound = 0 ;
	else tsgModemFound = 1 ;
}

/* the modem closed a step at a time: the line still open while it is */
Sint32 modem_finish( void )
{
	if( !tsgModemFound ) return 0 ;
	switch( net_close_step ){
	case 0 :
		if( net_close( net_hn ) != -2 ) net_close_step ++ ;
		else break ;
	case 1 :
		if( net_finish() != -2 ) net_close_step ++ ;
		else break ;
	case 2 :
		tsgModemFound = net_line_up = net_connected = 0 ;
	}
	return net_line_up ;
}

/* the modem closed at once */
void net_mdm_cut( void )
{
	if( tsgModemFound ){
		net_close( net_hn ) ;
		net_finish() ;
		tsgModemFound = net_line_up = net_connected = 0 ;
	}
}

/* the connection's work cleared */
Sint8 modem_connect_init( void )
{
	Sint32 i, j ;

	COM_R_No_0 = 0 ;
	COM_R_No_1 = 0 ;
	COM_R_No_2 = 0 ;
	COM_R_No_3 = 0 ;
	COM_R_No_4 = 0 ;
	net_close_step = 0 ;
	COM_R_No_5 = 0 ;
	COM_RET = 0 ;
	net_start_step = 0 ;
	unk_8C269E94 = 0 ;
	net_wait_timer = 0 ;
	unk_8C26A12E = 0 ;
	net_mes_recv_len = 0 ;
	net_key_wait_cnt = 1 ;
	net_key_waiting = 0 ;
	net_line_up = 0 ;
	net_connected = 0 ;
	net_frame = 1 ;
	for( i = 0 ; i < 2 ; i ++ ) net_frame_recv[i] = 1 ;
	for( i = 0 ; i < 8 ; i ++ ){
		net_mes_send[i] = net_mes_recv[i] = 0 ;
	}
	for( i = 0 ; i < 2 ; i ++ ){
		net_game_sw[i].off = 0 ;
		net_game_sw[i].on = 0 ;
		net_game_sw[i].new = 0 ;
		net_game_sw[i].old = 0 ;
		net_side_flag[i] = net_game_sw[i].repeat = net_game_sw[i].repeat_count = 0 ;
		for( j = 0 ; j < 64 ; j ++ ){
			net_key_buf[i][j].sw = 0xffff ;
			net_key_buf[i][j].sw2 = 0xffff ;
		}
	}
	net_word_recv_p = NULL ;
	net_word_send_p = NULL ;
	net_word_left = 0 ;
	return 0 ;
}

void net_ppp_start( void )
{
	COM_R_No_0 = 1 ;
}

/* the modem opened, closing it first if it was, and its set-up script chosen */
void modem_connect_00( void )
{
	if( tsgModemFound ){
		if( modem_finish() ) return ;
		else net_close_step = 0 ;
	}
	modem_initialize() ;
	if( !tsgModemFound ){
		COM_R_No_0 = 21 ;
		COM_RET = -1 ;
		return ;
	}
	net_redial_cnt = 5 ;
	mdm_str_set( net_mdm_kind ) ;
	if( net_dial_mode == 1 ){
		if( net_outside_flag && net_outside_no[0] ) net_script_p = net_mdm_scripts[1] ;
		else net_script_p = net_mdm_scripts[0] ;
	} else {
		net_script_p = net_mdm_scripts[2] ;
	}
	net_rx_line_len = 0 ;
	net_rx_line[0] = 0 ;
	net_rx_part_len = 0 ;
	net_rx_part[0] = 0 ;
	COM_R_No_0 ++ ;
	COM_R_No_1 = 0 ;
	COM_RET = 0 ;
	net_mdm_wait = 0 ;
}

/* the modem closed, a wait, and opened again to dial again */
void modem_connect_00R( void )
{
	switch( net_redial_step ){
	case 0 :
		if( tsgModemFound ){
			if( !modem_finish() ){
				net_redial_step ++ ;
				net_close_step = 0 ;
				net_step_timer = 180 ;
			}
		} else {
			net_redial_step ++ ;
			net_close_step = 0 ;
			net_step_timer = 20 ;
		}
		break ;
	case 1 :
		if( -- net_step_timer <= 0 ) net_redial_step ++ ;
		break ;
	case 2 :
		modem_initialize() ;
		if( !tsgModemFound ){
			COM_R_No_0 = 21 ;
			COM_RET = -1 ;
			return ;
		}
		mdm_str_set( net_mdm_kind ) ;
		if( net_dial_mode == 1 ){
			if( net_outside_flag && net_outside_no[0] ) net_script_p = net_mdm_scripts[1] ;
			else net_script_p = net_mdm_scripts[0] ;
		} else {
			net_script_p = net_mdm_scripts[2] ;
		}
		COM_R_No_0 = 9 ;
		COM_R_No_1 = 0 ;
		COM_RET = 0 ;
		net_mdm_wait = 0 ;
		break ;
	}
}

void modem_connect_10( void )
{
	if( net_mdm_wait ) net_mdm_wait -- ;
	else if( mdm_exec( net_hn ) == 0 ) COM_R_No_0 ++ ;
}

/* dialled again, or given up when the redials are spent */
void atcom_reopen_check( void )
{
	if( -- net_redial_cnt < 0 ){
		COM_RET = -10 ;
		COM_R_No_0 = 21 ;
		return ;
	} else {
		COM_R_No_0 = 19 ;
		net_redial_step = 0 ;
	}
}

/* the set-up script: each "s" line sent and its OK waited for, then the number dialled at "xx" */
void modem_connect_20( void )
{
	char buf[64] ;
	Sint32 sent[1] ;	/* set and never read */
	char *p ;
	Sint32 i, len, n ;

	if( COM_R_No_1 == 0 ){
		if( strncmp( net_script_p, "s ", 2 ) == 0 ){
			net_script_p += 2 ;
			i = 0 ;
			while( *net_script_p != '\n' ){
				buf[i ++] = *net_script_p ;
				net_script_p ++ ;
			}
			net_script_p ++ ;
			buf[i] = 0 ;
			strcpy( net_cmd_echo, buf ) ;
			strcat( buf, "\r\n" ) ;
			sent[0] = 0 ;
			len = strlen( buf ) ;
			p = buf ;
			if( len ){
				do {
					n = mdm_write( net_hn, p, len ) ;
					if( n == -1 || n == -2 ) atcom_reopen_check() ;
					len -= n ;
					p += n ;
				} while( n != len ) ;
			}
			if( 0 ) buf[net_hn] = 0 ;	/* left out of the build */
		} else if( strncmp( net_script_p, "xx", 2 ) == 0 ){
			if( net_dial_mode == 1 ){
				if( net_dial_type ) strcpy( buf, "ATDP" ) ;
				else strcpy( buf, "ATDT" ) ;
				if( net_outside_flag && net_outside_no[0] && net_no_outside == 0 ){
					strcat( buf, net_outside_no ) ;
					strcat( buf, "," ) ;
				}
				strcat( buf, net_dial_no ) ;
				strcat( buf, "\r\n" ) ;
				sent[0] = 0 ;
				len = strlen( buf ) ;
				p = buf ;
				if( len ){
					if( 0 ) len = 2 ;	/* left out of the build */
					do {
						n = mdm_write( net_hn, p, len ) ;
						if( n == -1 || n == -2 ) atcom_reopen_check() ;
						len -= n ;
						p += n ;
					} while( n != len ) ;
				}
				if( 0 ) buf[0] = 1 ;	/* left out of the build */
				if( 0 ) ;	/* left out of the build */
			}
			COM_R_No_0 ++ ;
			COM_R_No_1 = 0 ;
			net_step_timer = 3600 ;
			net_rx_line_len = 0 ;
			if( 0 ) { ; } else { ; }	/* left out of the build */
			return ;
		}
		COM_R_No_1 = 1 ;
		net_step_timer = 300 ;
	} else {
		if( -- net_step_timer <= 0 ) atcom_reopen_check() ;
		if( get_modem_one() == 1 ){
			net_rx_line_len = 0 ;
			if( strncmp( net_rx_line, "OK", 2 ) == 0 ) COM_R_No_1 = 0 ;
			else if( strncmp( net_rx_line, net_cmd_echo, strlen( net_rx_line ) ) ) atcom_reopen_check() ;
		}
	}
}

/* the modem's answer to the dial waited for */
void modem_connect_30( void )
{
	char buf[12] ;
	Sint32 n ;

	if( -- net_step_timer < 0 ){
		COM_R_No_0 = 21 ;
		strcpy( net_rx_line, "NO CARRIER" ) ;
		if( net_dial_mode == 2 ) COM_RET = -16 ;
		else COM_RET = -2 ;
		return ;
	}
	if( get_modem_one() != 1 ) return ;
	net_rx_line_len = 0 ;
	if( strncmp( net_rx_line, "CONNECT", 7 ) == 0 ){
		COM_R_No_0 ++ ;
		COM_RET = 1 ;
		net_step_timer = 60 ;
	} else if( strncmp( net_rx_line, "NO CARRIER", 10 ) == 0 ){
		COM_RET = -2 ;
		COM_R_No_0 = 21 ;
	} else if( strncmp( net_rx_line, "BUSY", 4 ) == 0 ){
		COM_RET = -3 ;
		COM_R_No_0 = 21 ;
	} else if( strncmp( net_rx_line, "LINE IN USE", 11 ) == 0 ){
		COM_RET = -20 ;
		COM_R_No_0 = 21 ;
	} else if( strncmp( net_rx_line, "DELAYED", 7 ) == 0 ){
		COM_RET = -4 ;
		COM_R_No_0 = 21 ;
	} else if( strncmp( net_rx_line, "NO DIALTONE", 11 ) == 0 ){
		COM_RET = -5 ;
		COM_R_No_0 = 21 ;
	} else if( strncmp( net_rx_line, "RING", 4 ) == 0 ){
		strcpy( buf, "ATA\r\n" ) ;
		n = mdm_write( net_hn, buf, strlen( buf ) ) ;
		if( n == -1 || n == -2 ){
			COM_RET = -10 ;
			COM_R_No_0 = 21 ;
		} else {
			COM_RET = 2 ;
			net_step_timer = 6000 ;
			net_answered = 1 ;
		}
	}
}

/* the call connected: the dialling side sends the first PING */
void modem_connect_40( void )
{
	char buf[8] ;
	Sint32 i ;
	Sint32 n ;

	if( mdm_dcd( net_hn ) ){
		net_line_up = net_connected = 1 ;
		net_ping_cnt = 0 ;
		if( net_dial_mode == 1 ){
			strcpy( buf, "\nPING\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ){
				COM_RET = -18 ;
				COM_R_No_0 = 21 ;
				return ;
			}
			for( i = 0 ; i < 8 ; i ++ ) net_ping_time[i] = 0 ;
			COM_R_No_0 ++ ;
		} else {
			net_step_timer = 2400 ;
			COM_R_No_0 += 2 ;
		}
	} else {
		net_step_timer -- ;
		if( net_step_timer <= 0 ){
			COM_RET = -16 ;
			COM_R_No_0 = 21 ;
			return ;
		}
	}
	COM_RET = 0 ;
	net_rx_line_len = 0 ;
}

/* PING sent and PONG waited for, eight times, the frames each took kept: then START */
void modem_connect_50( void )
{
	char buf[12] ;
	Sint32 n ;

	net_ping_time[net_ping_cnt] ++ ;
	if( mdm_dcd( net_hn ) == 0 || net_ping_time[net_ping_cnt] > 240 ){
		COM_R_No_0 = 21 ;
		COM_RET = -6 ;
		return ;
	}
	if( get_modem_one() == 1 ){
		net_rx_line_len = 0 ;
		if( strncmp( net_rx_line, "PONG", 4 ) ) return ;
		if( ++ net_ping_cnt < 8 ){
			strcpy( buf, "PING\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ){
				COM_RET = -18 ;
				COM_R_No_0 = 21 ;
				return ;
			}
		} else {
			net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4]
				+ net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
			strcpy( buf, "START\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ){
				COM_RET = -18 ;
				COM_R_No_0 = 21 ;
				return ;
			}
			else COM_R_No_0 += 2 ;
		}
	}
	COM_RET = 0 ;
}

/* each PING answered with PONG, the timer kept: at START the times from them */
void modem_connect_60( void )
{
	char buf[12] ;
	Sint32 n ;
	Sint8 i ;

	if( net_step_timer ) net_step_timer -- ;
	if( mdm_dcd( net_hn ) == 0 || !net_step_timer ){
		COM_R_No_0 = 21 ;
		COM_RET = -6 ;
		return ;
	}
	if( get_modem_one() == 1 ){
		net_rx_line_len = 0 ;
		if( strncmp( net_rx_line, "PING", 4 ) == 0 ){
			strcpy( buf, "PONG\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 ){
				COM_RET = -18 ;
				COM_R_No_0 = 21 ;
				return ;
			} else if( n == -2 ){
				COM_RET = -18 ;
				COM_R_No_0 = 21 ;
				return ;
			}
			net_ping_time[net_ping_cnt] = net_step_timer ;
			net_ping_cnt ++ ;
			COM_RET = 0 ;
		} else if( strncmp( net_rx_line, "START", 5 ) == 0 ){
			COM_R_No_0 = 16 ;
			COM_RET = 3 ;
			for( i = 7 ; i >= 1 ; i -- ) net_ping_time[i] = net_ping_time[i - 1] - net_ping_time[i] ;
			net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4]
				+ net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
			return ;
		}
	} else COM_RET = 0 ;
}

/* the dialling side waits the line's delay before the game starts */
void modem_connect_70( void )
{
	if( -- net_ping_time[0] <= 0 ){
		COM_R_No_0 = 16 ;
		COM_RET = 3 ;
	}
}

void modem_connect_wait( void )
{
}

/* the modem closed after an error, and the network game left */
void modem_connect_err_10( void )
{
	if( modem_finish() == 0 ){
		COM_R_No_0 = 0 ;
		NET_FLAG = 3 ;
	}
}

/* the connection's step and result shown, for debugging */
void dummy_function( void )
{
	GTrPrint( 160, 256, 5, "COM_R_No_0: %d", COM_R_No_0 ) ;
	GTrPrint( 160, 272, 5, "COM_RET   : %d", COM_RET ) ;
}

/* the connection run a step: how it went */
Sint8 modem_connect( void )
{
	static void ( *net_step_tbl[] )( void ) = {
		net_ppp_start, internet_connect_00, internet_connect_10, internet_lobby_act,
		internet_to_modem, internet_disconnect, dummy_function, call_init,
		modem_connect_00, modem_connect_10, modem_connect_20, modem_connect_30,
		modem_connect_40, modem_connect_50, modem_connect_60, modem_connect_70,
		modem_connect_wait, call_select, dial_select, modem_connect_00R,
		dummy_function, modem_connect_err_10, dummy_function,
	} ;

	net_step_tbl[COM_R_No_0]() ;
	return COM_RET ;
}

/* the network game's start: which side is first, and the random numbers drawn the same on both */
void modem_IO_sync_init( void )
{
	Sint8 i, n ;

	if( USER_PL_ID == 0 ) net_first_side = 1 ;
	else net_first_side = 0 ;
	RndInit() ;
	Sys->start_char[0] = -1 ;
	Sys->start_char[1] = -1 ;
	if( net_no_outside == 0 ){
		n = net_fight_time[13] - '0' ;
		n += net_fight_time[12] - '0' ;
		n += ( net_fight_time[8] - '0' ) * 2 ;
		for( i = 0 ; i < n ; i ++ ) Rnd() ;
	}
}

/* both sides made ready: READY, OK and START sent and answered, then the start: the step, or -1 */
Sint8 match_IO_sync( void )
{
	char buf[16] ;
	Sint32 n ;

	if( net_start_step < 5 ) net_wait_timer ++ ;
	if( net_wait_timer > 1200 ){
		COM_RET = 0 ;
		net_start_step = 0 ;
		return -1 ;
	}
	switch( net_start_step ){
	case 0 :
		if( net_dial_mode == 1 ){
			strcpy( buf, "\nREADY\n" ) ;
			n = mdm_write( net_hn, buf, strlen( buf ) ) ;
			if( n == -1 || n == -2 ) goto err ;
			else net_start_step = 2 ;
		} else {
			net_start_step = 1 ;
		}
		net_rx_line_len = 0 ;
		break ;
	case 1 :
	case 3 :
		if( get_modem_one() == 1 ){
			net_rx_line_len = 0 ;
			if( strncmp( net_rx_line, "READY", 5 ) == 0 ){
				strcpy( buf, "\nOK\n" ) ;
				n = mdm_write( net_hn, buf, strlen( buf ) ) ;
				if( n == -1 || n == -2 ) goto err ;
				net_wait_timer = 0 ;
				net_start_step = 3 ;
			} else if( strncmp( net_rx_line, "START", 5 ) == 0 ){
				net_wait_timer = 0 ;
				net_start_step = 5 ;
			}
		}
		break ;
	case 2 :
		if( get_modem_one() == 1 ){
			net_rx_line_len = 0 ;
			if( strncmp( net_rx_line, "OK", 2 ) == 0 ){
				strcpy( buf, "START\n" ) ;
				n = mdm_write( net_hn, buf, strlen( buf ) ) ;
				if( n == -1 || n == -2 ){
err :
					COM_RET = -6 ;
					net_start_step = -1 ;
					COM_R_No_0 = 21 ;
					return -1 ;
				}
				net_wait_timer = 0 ;
				net_start_step = 4 ;
			}
		}
		break ;
	case 4 :
		if( -- net_ping_time[1] <= 0 ){
			net_start_step = 5 ;
			net_wait_timer = 0 ;
		}
		break ;
	}
	return net_start_step ;
}

/* this side's keys of the frame kept and sent, ahead of the frame played */
void match_IO_read_out( Uint16 sw0, Uint16 sw1 )
{
	NET_KEY key ;
	Uint16 *p, *q ;
	Sint32 no, i, size, ofs, n ;

	no = net_frame_recv[USER_PL_ID] ;
	key.sw = sw0 ;
	key.sw2 = sw1 ;
	key.pad = net_my_pad_kind ;
	key.flag = net_side_flag[USER_PL_ID] ;
	key.no = no ;
	p = ( Uint16 * )&key ;	/* sent as 16-bit words */
	if( ( ( no - net_frame ) & 63 ) < net_ping_time[2] + 2 ){
		if( net_word_send_p && net_word_left ){
			q = net_word_send_p ;
			net_mes_send[8] = *q ;
			net_word_send_p = q + 1 ;
			key.pad |= NET_KEY_WORD ;
			net_word_left -= 2 ;
		}
		net_key_buf[USER_PL_ID][no] = key ;
		i = 0 ;
		for( q = net_mes_send ; i < sizeof( NET_KEY ) ; i += 2 ){
			*q = *p ++ ;
			q += 2 ;
		}
		no ++ ;
		no &= 63 ;
		net_frame_recv[USER_PL_ID] = no ;
		size = 20 ;
		ofs = 0 ;
		do {
			n = mdm_write( net_hn, ( char * )net_mes_send + ofs, size ) ;
			if( n == -1 || n == -2 ){
				net_line_lost = 1 ;
				return ;
			}
			size -= n ;
			ofs += n ;
		} while( size ) ;
	}
}

/* the other side's keys read as they come: 0 still waited for or the line lost, 1 read */
Sint32 match_IO_read_in( void )
{
	Sint32 size ;
	Sint32 i, no ;
	Uint16 *p, *q ;
	NET_KEY *key ;
	Sint32 time ;

	net_answered = 0 ;
	size = mdm_read( net_hn, net_rx_buf, 256 ) ;
	net_answered = size ;
	net_rx_p = net_rx_buf ;
	if( size == -1 || size == -2 ){
		net_line_lost = 1 ;
		return 0 ;
	}
	do {
		while( net_mes_recv_len < sizeof( net_mes_recv ) ){
			if( size == 0 ) break ;
			memcpy( ( char * )net_mes_recv + net_mes_recv_len, net_rx_p, 1 ) ;
			net_rx_p ++ ;
			size -- ;
			net_mes_recv_len ++ ;
		}
		if( net_mes_recv_len == sizeof( net_mes_recv ) ){
			no = net_frame_recv[net_first_side] ;
			p = ( Uint16 * )&net_key_buf[net_first_side][no] ;	/* read as 16-bit words */
			for( i = 0 ; i < sizeof( NET_KEY ) ; i += 2 ){
				*p ++ = net_mes_recv[i] ;
			}
			key = &net_key_buf[net_first_side][no] ;
			if( key->pad & NET_KEY_WORD ){
				if( ( q = net_word_recv_p ) != NULL ){
					*q ++ = net_mes_recv[8] ;
					net_word_recv_p = q ;
				}
				key->pad &= ~NET_KEY_WORD ;
			}
			if( key->no != no ){
				net_line_lost = 1 ;
				return 0 ;
			}
			no ++ ;
			no &= 63 ;
			net_frame_recv[net_first_side] = no ;
			net_wait_timer = 0 ;
			net_mes_recv_len = 0 ;
			if( net_key_wait_cnt ) net_key_wait_cnt -- ;
		} else if( net_frame == net_frame_recv[net_first_side] ){
			if( net_key_wait_cnt == 0 ) net_key_waiting = 1 ;
			if( net_side_flag[net_first_side] & 1 ) time = 2100 ;
			else time = 900 ;
			if( ++ net_wait_timer > time ) net_line_lost = 1 ;
			return 0 ;
		}
	} while( size ) ;
	return 1 ;
}

/* the keys sent and read: 1 both sides' frame is here, 0 waited for, -1 the line lost */
Sint32 match_IO_read( void )
{
	if( mdm_dcd( net_hn ) == 0 || !tsgModemFound ){
		net_line_lost = 1 ;
		return -1 ;
	}
	net_my_pad_kind = pad_kind() ;
	match_IO_read_out( Psw[0].new, Csw[0].new ) ;
	net_key_waiting = 0 ;
	match_IO_read_in() ;
	if( net_line_lost ) return -1 ;
	if( net_frame != net_frame_recv[USER_PL_ID] && net_frame != net_frame_recv[net_first_side] && net_key_wait_cnt == 0 ) return 1 ;
	return 0 ;
}

/* both sides' keys of the frame played given to the players */
void match_IO_get( void )
{
	NET_KEY *key ;
	Sint32 i ;
	Uint16 sw0, sw1 ;

	for( i = 0 ; i < 2 ; i ++ ){
		key = &net_key_buf[i][net_frame] ;
		sw0 = key->sw ;
		sw1 = key->sw2 ;
		net_game_sw[i].old = net_game_sw[i].new ;
		net_game_sw[i].new = sw0 ;
		net_game_sw[i].on = ~net_game_sw[i].old & net_game_sw[i].new ;
		net_game_sw[i].off = net_game_sw[i].old & ~net_game_sw[i].new ;
		net_game_sw2[i].old = net_game_sw2[i].new ;
		net_game_sw2[i].new = sw1 ;
		net_game_sw2[i].on = ~net_game_sw2[i].old & net_game_sw2[i].new ;
		net_game_sw2[i].off = net_game_sw2[i].old & ~net_game_sw2[i].new ;
		net_pad_kind[i] = key->pad ;
		CS_key_repeat( &net_game_sw[i] ) ;
		if( i == net_first_side ) net_side_flag[i] = key->flag ;
	}
	net_frame ++ ;
	net_frame &= 63 ;
	player_work[0].sys_sw_buff = &net_game_sw[0] ;
	player_work[1].sys_sw_buff = &net_game_sw[1] ;
	player_work[0].sw_buff = &net_game_sw2[0] ;
	player_work[1].sw_buff = &net_game_sw2[1] ;
}

/* the game's result counted */
void Add_BattleCount( void )
{
	Sint32 win ;

	BATTLE_CNT ++ ;
	if( !CS_net_rule->net_no_record ) net_my_games ++ ;
	win = win_player_ck() ;
	if( win != -1 ){
		if( win == USER_PL_ID ){
			net_win_cnt ++ ;
			if( !CS_net_rule->net_no_record ){
				net_my_win ++ ;
				net_riv_lose ++ ;
			}
		} else {
			net_lose_cnt ++ ;
			if( !CS_net_rule->net_no_record ){
				net_my_lose ++ ;
				net_riv_win ++ ;
			}
		}
	} else {
		net_draw_cnt ++ ;
		if( !CS_net_rule->net_no_record ){
			net_my_draw ++ ;
			net_riv_draw ++ ;
		}
	}
}

/* in a match, the game's result counted when more games are to come: 1 if so */
Sint32 ReBattle_Rule_Check( void )
{
	NET_RULE *rule ;

	rule = CS_net_rule ;
	if( rule->net_single ) return 0 ;
	if( rule->game_max == 0 || rule->game_max > 10 ) return 0 ;
	if( ( Sint8 )( BATTLE_CNT + 1 ) >= rule->game_max ) return 0 ;
	Add_BattleCount() ;
	return 1 ;
}

/* the games played before the match ends */
void ReBattle_Max_Set( void )
{
	if( CS_net_rule->net_single ) MAX_REBATTLE = 1 ;
	else MAX_REBATTLE = 10 ;
}

/* the game's end: the result counted, and both sides asked to play again */
void rebattle_check00( void )
{
	COM_R_No_5 ++ ;
	screen_fade_set( 0, 0, SCREEN_WIPE_IN_A ) ;
	Add_BattleCount() ;
	net_cont_ans[1] = 0 ;
	net_cont_ans[0] = 0 ;
	net_dial_left = 16 ;
	net_lost_cnt = 30 ;
	if( BATTLE_CNT >= MAX_REBATTLE || Play_Junle ){
		net_cont_cur[0] = net_cont_cur[1] = 1 ;
	} else {
		net_cont_cur[0] = net_cont_cur[1] = 0 ;
	}
	net_cont_timer = 1800 ;
	Dcon_Work_Init() ;
	net_char_load( 3 ) ;
	result_char_set() ;
	bgm_load( BGM_MENU ) ;
	CpSnd_BGM_fade_in( 30, 0 ) ;
	com_load_set( 0 ) ;
}

/* the keys of a side's choice, by its pad's kind: 1 chosen, 2 cancelled */
Sint32 rebattle_button_ck( Uint16 sw, Uint8 pad )
{
	Sint32 ret ;

	ret = 0 ;
	switch( pad ){
	case 2 :
		if( sw & KEY_LK ) ret = 1 ;
		if( sw & KEY_HK ) ret |= 1 ;
		if( sw & KEY_MK ) ret |= 2 ;
		break ;
	case 1 :
		if( sw & KEY_LK ) ret = 1 ;
		if( sw & KEY_MK ) ret |= 2 ;
		break ;
	case 3 :
		if( sw & KEY_MK ) ret = 1 ;
		if( sw & KEY_LK ) ret |= 2 ;
		break ;
	}
	return ret ;
}

/* each side's cursor moved and its choice made */
void rebattle_select_sub( void )
{
	Sint32 i, ret ;
	Uint16 sw ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( !net_cont_ans[i] ){
			sw = net_game_sw[i].on ;
			ret = rebattle_button_ck( sw, net_pad_kind[i] ) ;
			if( ret & 1 ){
				net_cont_ans[i] = net_cont_cur[i] + 1 ;
				Vs_Cnt_0 = 30 ;
				Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_DECIDE ) ;
			} else if( ret & 2 ){
				net_cont_cur[i] = 1 ;
			}
			if( BATTLE_CNT >= MAX_REBATTLE || Play_Junle ){
				net_cont_cur[i] = 1 ;
			} else if( sw & 8 ){
				if( net_cont_cur[i] < 1 ){
					net_cont_cur[i] ++ ;
					Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_CURSOR ) ;
				}
			} else if( sw & 4 ){
				if( net_cont_cur[i] > 0 ){
					net_cont_cur[i] -- ;
					Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_CURSOR ) ;
				}
			}
		}
	}
}

/* both sides choose to play again or end */
void rebattle_check01( void )
{
	if( screen_fade_ck() ) return ;
	switch( match_IO_read() ){
	case 1 :
		match_IO_get() ;
		if( !net_dial_left ){
			rebattle_select_sub() ;
		} else {
			net_dial_left -- ;
			return ;
		}
		if( net_cont_timer ){
			if( -- net_cont_timer == 0 ){
				net_cont_cur[0] = net_cont_cur[1] = 1 ;
				net_cont_ans[0] = net_cont_ans[1] = 2 ;
				Vs_Cnt_0 = 30 ;
			}
		}
		if( net_cont_ans[0] == 1 && net_cont_ans[1] == 1 ){
			net_cont_timer = 0 ;
			com_load_set( 1 ) ;
			if( -- Vs_Cnt_0 == 0 ){
				net_cont_ret = 1 ;
				net_ping_time[0] = net_ping_time[1] = net_ping_time[2] = ( net_ping_time[3] + net_ping_time[4] + net_ping_time[5] + net_ping_time[6] + net_ping_time[7] + 5 ) / 10 ;
			} else if( Vs_Cnt_0 == 16 ){
				screen_fade_set( 0, 0, SCREEN_WIPE_OUT_A ) ;
			}
		} else if( net_cont_ans[0] == 2 || net_cont_ans[1] == 2 ){
			net_cont_timer = 0 ;
			if( -- Vs_Cnt_0 == 0 ){
				COM_R_No_5 ++ ;
				net_cont_cur[0] = net_cont_cur[1] = 1 ;
				net_cont_ans[0] = net_cont_ans[1] = 2 ;
			}
		}
		break ;
	case -1 :
		if( -- net_lost_cnt == 0 ){
			COM_R_No_5 ++ ;
			net_line_lost = 0 ;
		}
		net_cont_cur[0] = net_cont_cur[1] = 1 ;
		net_cont_ans[0] = net_cont_ans[1] = 2 ;
		break ;
	case 0 :
		break ;
	}
}

/* the modem closed */
void rebattle_check02( void )
{
	if( modem_finish() == 0 ){
		NET_FLAG = 2 ;
		COM_R_No_5 ++ ;
		net_redial_step = 0 ;
	}
}

/* the rival entered in the memory card's list, if the player wants */
void bookmark( void )
{
	NET_REC *rec ;
	Uint16 i, ret ;
	Sint16 time ;
	char str[8], buf[8] ;
	Sint32 n ;

	rec = net_rival_rec ;
	switch( net_redial_step ){
	case 0 :
		net_redial_step ++ ;
		net_cursor = 0 ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		Vs_Cnt_0 = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
		net_dial_left = 0 ;
		ret = 0 ;
		net_timer2 = 1200 ;
		if( 0 ) { if( net_redial_step ) if( net_redial_step ) ; }	/* left out of the build */
		for( i = 0 ; i < 50 ; i ++, rec ++ ){
			if( strcmp( rec->name, net_riv_id ) == 0 ){
				ret = 1 ;
				break ;
			}
		}
		if( ret == 0 ){
			Vs_Cnt_0 = 34 ;
			tk_disp_dialog2( 32, &net_cursor ) ;
			break ;
		}
		net_redial_step = 5 ;
		Vs_Cnt_0 = 1 ;
		net_dial_left = 1 ;
		break ;
	case 2 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
		break ;
	case 3 :
		time = net_timer2 ;
		if( time < 0 ) time = 0 ;
		font_col_set( FONT_YELLOW ) ;
		sprintf( &buf[0], "%2d", ( Uint16 )( time / 60 ) ) ;
		font_str_zen( &buf[0], &str[0] ) ;
		font_print( 296.0f, 368.0f, 2.0f, &str[0] ) ;
		if( tk_sw_on_ck( 0x1010 ) ){
			if( !net_cursor ) net_dial_left = 1 ;
			else net_dial_left = 2 ;
			if( 0 ) Vs_Cnt_0 = 0xff000000 ;	/* left out of the build */
			dialog_signal = 1 ;
			net_redial_step ++ ;
			Vs_Cnt_0 = 16 ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_DECIDE ) ;
			break ;
		}
		if( tk_sw_on_ck( KEY_MK ) || -- net_timer2 == 0 ){
			net_dial_left = 2 ;
			net_redial_step ++ ;
			Vs_Cnt_0 = 2 ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_CANCEL ) ;
			break ;
		}
		tk_lever_ck( &net_cursor, 1, SEL_UD_STOP ) ;
		break ;
	case 4 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
		Vs_Cnt_0 = 14 ;
		tk_erase_dialog( 32 ) ;
	case 5 :
		if( -- Vs_Cnt_0 ) break ;
		memcpy( net_rec_keep, rec, sizeof( net_rec_keep ) ) ;
		if( net_dial_left == 1 ){
			ret = 0 ;
			i = 0 ;
			do {
				if( rec[i].name[0] == 0 ){
					ret = 1 ;
					strcpy( rec[i].name, net_riv_id ) ;
					strcpy( rec[i].handle, net_riv_handle ) ;
					rec[i].cnt = 1 ;
					break ;
				}
				if( strncmp( rec[i].name, net_riv_id, 6 ) == 0 ){
					ret = 2 ;
					strcpy( rec[i].handle, net_riv_handle ) ;
					if( rec[i].cnt != -1 ) rec[i].cnt ++ ;
					break ;
				}
				i ++ ;
			} while( i < 50 ) ;
			if( ret != 0 ){
				if( 0 ) ret = 1200 ;	/* left out of the build */
				if( net_mdm_loaded ){
					net_redial_step = 6 ;
					netfile_save_sub_init() ;
					memcpy( CS_net_Tomodachi, rec, sizeof( CS_net_Tomodachi ) ) ;
				}
				else if( ret == 1 ){
					net_redial_step = 7 ;
					Vs_Cnt_0 = 34 ;
					tk_disp_dialog( 21 ) ;
					net_timer2 = 21 ;
				}
				else net_redial_step = 10 ;
			}
			else {
				net_redial_step = 7 ;
				Vs_Cnt_0 = 34 ;
				net_dial_left = 3 ;
				tk_disp_dialog( 22 ) ;
				net_timer2 = 22 ;
			}
		} else {
			net_redial_step = 7 ;
			Vs_Cnt_0 = 34 ;
			tk_disp_dialog( 66 ) ;
			net_timer2 = 66 ;
		}
		break ;
	case 6 :
		if( ( n = netfile_save_sub( net_sys_port, net_sys_slot ) ) != 0 ) net_redial_step = 10 ;
		if( n < 0 ){
			memcpy( rec, net_rec_keep, sizeof( net_rec_keep ) ) ;
			memcpy( CS_net_Tomodachi, net_rec_keep, sizeof( net_rec_keep ) ) ;
		}
		break ;
	case 7 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
		Vs_Cnt_0 = 180 ;
		break ;
	case 8 :
		if( -- Vs_Cnt_0 > 120 ) break ;
		if( !Vs_Cnt_0 ){
			net_redial_step = 9 ;
			tk_erase_dialog( net_timer2 ) ;
			Vs_Cnt_0 = 14 ;
		}
		if( tk_sw_on_ck( 0x1030 ) ){
			net_redial_step = 9 ;
			tk_erase_dialog( net_timer2 ) ;
			Vs_Cnt_0 = 14 ;
		}
		break ;
	case 9 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step = 10 ;
	case 10 :
		break ;
	}
}

/* the rival entered, then the next step */
void rebattle_check03( void )
{
	tk_sw_set() ;
	bookmark() ;
	if( net_redial_step == 10 ){
		COM_R_No_5 ++ ;
		net_redial_step = 2 ;
		Vs_Cnt_0 = 32 ;
	}
}

/* the player asked to save, and the save made: 1 done */
Sint32 tk_replay_save( void )
{
	switch( net_redial_step ){
	case 0 :
		net_redial_step ++ ;
		Dcon_Work_Init() ;
		tk_bg_set() ;
		Vs_Cnt_0 = 20 ;
		screen_fade_set( 0xff000000, 20, SCREEN_FADE_IN ) ;
		break ;
	case 1 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
	case 2 :
		net_redial_step ++ ;
		net_cursor = 0 ;
		net_dial_left = 0 ;
		Vs_Cnt_0 = 34 ;
		tk_disp_dialog2( 84, &net_cursor ) ;
	case 3 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
		break ;
	case 4 :
		if( tk_sw_on_ck( 0x1010 ) ){
			net_redial_step ++ ;
			Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_DECIDE ) ;
			dialog_signal = 1 ;
			net_dial_left = net_cursor ;
			Vs_Cnt_0 = 16 ;
			break ;
		}
		if( tk_sw_on_ck( KEY_MK ) ){
			Sound_Heart_SYSTEM( USER_PL_ID * 2, NET_SE_CANCEL ) ;
			net_redial_step ++ ;
			net_dial_left = 1 ;
			Vs_Cnt_0 = 0 ;
			break ;
		}
		tk_lever_ck( &net_cursor, 1, SEL_UD_STOP ) ;
		break ;
	case 5 :
		Vs_Cnt_0 -- ;
		if( Vs_Cnt_0 < 0 ){
			net_redial_step ++ ;
			Vs_Cnt_0 = 14 ;
			tk_erase_dialog( 84 ) ;
		}
		break ;
	case 6 :
		if( -- Vs_Cnt_0 ) break ;
		if( !net_dial_left ){
			net_redial_step = 7 ;
			Vs_Cnt_0 = 20 ;
			screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		} else {
			screen_fade_set( 0xff000000, 20, SCREEN_FADE_OUT ) ;
			Vs_Cnt_0 = 20 ;
			net_redial_step = 10 ;
		}
		break ;
	case 7 :
		if( -- Vs_Cnt_0 ) break ;
		net_redial_step ++ ;
		Sys->r_no_5 = 0 ;
	case 8 :
		net_cont_ret = 3 ;
		if( replay_save_move() ) net_redial_step ++ ;
		break ;
	case 9 :
		return 1 ;
	case 10 :
		if( -- Vs_Cnt_0 ) break ;
		return 1 ;
	}
	return 0 ;
}

/* the save, then the next step */
void rebattle_check04( void )
{
	tk_sw_set() ;
	if( tk_replay_save() ){
		COM_R_No_5 ++ ;
		net_redial_step = 0 ;
		Vs_Cnt_0 = 32 ;
		CpSnd_BGM_fade_out2( 30, 0 ) ;
		net_bgm_on = 0 ;
	}
}

/* the totals kept, and the network game ended */
void rebattle_check06( void )
{
	if( Play_Junle == 0 ){
		net_total_games += BATTLE_CNT ;
		net_total_win += net_win_cnt ;
		net_total_lose += net_lose_cnt ;
		net_total_draw += net_draw_cnt ;
	}
	ret_lobby_init( 1 ) ;
	net_cont_ret = 4 ;
}

/* the network game's end run a frame: 1 both play again, 3 saved, 4 ended */
Sint32 rebattle_check( void )
{
	static void ( *net_cont_tbl[] )( void ) = {
		rebattle_check00, rebattle_check01, rebattle_check02, rebattle_check03, rebattle_check04, rebattle_check06,
	} ;

	net_cont_ret = 0 ;
	net_cont_tbl[COM_R_No_5]() ;
	return net_cont_ret ;
}

/* a line read from the modem into net_rx_line: 1 read, 0 none yet, -1 the buffer full */
Sint32 get_modem_one( void )
{
	Sint32 size, i, len, n ;
	char c ;
	Sint32 hit ;
	Sint32 pos ;	/* where the bytes read go */

	size = 64 ;
	size -= net_rx_part_len ;
	pos = net_rx_part_len ;
	if( 0 ) COM_RET = size + size ;	/* left out of the build */
	if( size == 0 ) return -1 ;
	else n = mdm_read( net_hn, &net_rx_part[pos], size ) ;
	if( n == -1 || n == -2 ){
		COM_RET = -18 ;
		COM_R_No_0 = 21 ;
		return 0 ;
	}
	net_rx_part_len += n ;
	hit = 0 ;
	for( i = 0 ; i < net_rx_part_len ; i ++ ){
		c = net_rx_part[i] ;
		if( c == '\n' || c == '\r' ){
			hit = 1 ;
			len = i ;
			break ;
		}
	}
	if( hit == 0 ) return 0 ;
	else {
		for( i = 0 ; i < len ; i ++ ){
			c = net_rx_part[i] ;
			net_rx_line[i] = c ;
			net_rx_line_len ++ ;
		}
	}
	net_rx_line[i] = 0 ;
	if( 1 ) i = len ;	/* always run */
	do {
		i ++ ;
		c = net_rx_part[i] ;
	} while( c == '\n' || c == '\r' ) ;
	for( n = 0 ; n < net_rx_part_len ; n ++ ) net_rx_part[n] = net_rx_part[i + n] ;
	net_rx_part_len -= i ;
	if( net_rx_line_len ) return 1 ;
	return 0 ;
}

void com_load_set( Sint32 flag )
{
	net_side_flag[USER_PL_ID] = flag ;
}

/* the network game ended: back to the network menu, or to its error */
void ret_lobby_init( Sint32 a )
{
	sdStreamStopN() ;
	sound_all_off() ;
	Dcon_Work_Init() ;
	modem_connect_init() ;
	Sys->game_status = PLAY_TEST ;
	Sys->r_no_0 = 3 ;
	Sys->r_no_1 = 7 ;
	Sys->r_no_3 = 2 ;
	Sys->r_no_4 = 2 ;
	Sys->r_no_5 = 0 ;
	Sys->r_no_6 = 0 ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	dcon_tk_w.r_no[0] = 0 ;
	dcon_tk_w.r_no[1] = 5 ;
	dcon_tk_w.r_no[2] = 3 ;
	dcon_tk_w.r_no[3] = 1 ;
	dcon_tk_w.r_no[4] = 0 ;
	dcon_tk_w.r_no[5] = 0 ;
	net_kbd_open = 0 ;
	if( net_line_lost ){
		replay_net_end() ;
		net_char_load( 0 ) ;
		dcon_tk_w.r_no[4] = 3 ;
		Set_DirectModemError( 43 ) ;
	}
}

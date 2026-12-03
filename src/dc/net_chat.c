/* The lobby's chat: its lines kept, scrolled by the pad or the keyboard, and drawn in their colours. */
#include "dc.h"
#include "font.h"
#include "shinobi.h"

extern void *memset( void *s, int c, unsigned long n ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern int strcmp( const char *s1, const char *s2 ) ;
extern unsigned long strlen( const char *s ) ;
extern int isdigit( int c ) ;

extern KEYBOARD net_kbd ;
extern char net_my_id[8] ;	/* the player's own name */
extern Sint16 CHAT_LOG_VIEW ;	/* the help shown: the chat is scrolled by hand */
extern Sint8 net_menu3_state ;

/* nothing */
void nfExit( void )
{
}

/* a line added: the oldest dropped when the ring is full */
void line_up( void )
{
	Sint32 old ;

	net_chat_p->new_no ++ ;
	if( net_chat_p->new_no >= 50 ) net_chat_p->new_no -= 50 ;
	if( net_chat_p->new_no == net_chat_p->old_no ){
		old = net_chat_p->old_no ;
		net_chat_p->old_no ++ ;
		if( net_chat_p->old_no >= 50 ) net_chat_p->old_no -= 50 ;
		if( CHAT_LOG_VIEW && old == net_chat_p->disp_no ) net_chat_p->disp_no = net_chat_p->old_no ;
	}
}

/* scrolled up: 1 a line, 5 a page (page up), 0 not; held, it repeats */
Sint16 chat_lever_up_ck( void )
{
	static Uint8 up_rep = 0 ;

	if( net_pad[0].trg & 1 ){
		up_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_UP ){
		up_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_PGUP ){
		up_rep = 20 ;
		return 5 ;
	}
	if( up_rep ){
		up_rep -- ;
		return 0 ;
	}
	if( net_pad[0].on & 1 ){
		up_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x52 ){
		up_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x4b ){
		up_rep = 4 ;
		return 5 ;
	}
	return 0 ;
}

/* and down (page down) */
Sint16 chat_lever_down_ck( void )
{
	static Uint8 down_rep = 0 ;

	if( net_pad[0].trg & 2 ){
		down_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_DOWN ){
		down_rep = 20 ;
		return 1 ;
	}
	if( net_kbd.key == PDD_KEYUS_PGDN ){
		down_rep = 20 ;
		return 5 ;
	}
	if( down_rep ){
		down_rep -- ;
		return 0 ;
	}
	if( net_pad[0].on & 2 ){
		down_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x51 ){
		down_rep = 4 ;
		return 1 ;
	}
	if( net_kbd.now == 0x4e ){
		down_rep = 4 ;
		return 5 ;
	}
	return 0 ;
}

/* a line said: one too long is broken over two */
void chat_msg_add( char *name, char *title, char *text, Uint8 col0, Uint8 col1, Uint8 col2, Uint8 col3 )
{
	char buf[44] ;
	int len ;
	int max ;
	int i ;
	int n ;	/* the copy's bound, set from max */

	strcpy( net_chat_p->name[net_chat_p->new_no], name ) ;
	strcpy( net_chat_p->handle[net_chat_p->new_no], title ) ;
	net_chat_p->col0[net_chat_p->new_no] = col0 ;
	net_chat_p->name_col[net_chat_p->new_no] = col1 ;
	net_chat_p->handle_col[net_chat_p->new_no] = col2 ;
	net_chat_p->text_col[net_chat_p->new_no] = col3 ;
	if( *name != 0 ){
		len = strlen( title ) + strlen( text ) + 13 ;
		max = 51 - strlen( title ) ;
	}
	else {
		len = strlen( title ) + strlen( text ) + 1 ;
		max = 63 - strlen( title ) ;
	}
	if( len > 64 ){
		i = 0 ;
		n = max ;
loop :
		do {	/* a once-through block, left early by the goto */
			if( !font_han_ck( *text ) ){
				if( i + 1 >= n ) goto end ;
				buf[i] = *text ;
				i ++ ;
				text ++ ;
			}
			buf[i ++] = *text ++ ;
			break ;
		} while( 0 ) ;
		if( i < n ) goto loop ;
end :
		buf[i] = 0 ;
		strcpy( net_chat_p->text[net_chat_p->new_no], buf ) ;
		line_up() ;
		net_chat_p->handle[net_chat_p->new_no][0] = 0 ;
	}
	strcpy( net_chat_p->text[net_chat_p->new_no], text ) ;
	line_up() ;
}

/* the chat cleared */
void chat_msg_clean( void )
{
	memset( net_chat_p, 0, sizeof( NET_CHAT ) ) ;
}

/* a line's colour: for its name (kind 0), its handle (1) or its text (2) */
void Set_ChatMessageColor( int i, Uint8 kind )
{
	static char sys_name[] = "CAPCOM" ;
	static Uint8 col_tbl[8] = { 0x1f, 0x02, 0x18, 0x04, 0x15, 0x19, 0x03, 0x00 } ;
	Uint8 sys ;

	if( !strcmp( net_chat_p->name[i], sys_name ) ) sys = 1 ;
	else sys = 0 ;
	switch( kind ){
	case 0 :
		if( !( kind = net_chat_p->name_col[i] ) || !isdigit( kind ) ){
			if( !sys ) font_col_set( FONT_YELLOW ) ;
			else font_col_set( 28 ) ;
		}
		else font_col_set( col_tbl[( net_chat_p->name_col[i] - '0' ) & 7] ) ;
		break ;
	case 1 :
		if( !( kind = net_chat_p->handle_col[i] ) || !isdigit( kind ) ){
			if( !sys ){
				if( !strcmp( net_chat_p->name[i], net_my_id ) ) font_col_set( 30 ) ;
				else font_col_set( 24 ) ;
			}
			else font_col_set( 28 ) ;
		}
		else font_col_set( col_tbl[( net_chat_p->handle_col[i] - '0' ) & 7] ) ;
		break ;
	case 2 :
		if( !( kind = net_chat_p->text_col[i] ) || !isdigit( kind ) ){
			if( !sys ){
				if( !CHAT_LOG_VIEW ) font_col_set( FONT_WHITE ) ;
				else font_col_set( FONT_CYAN ) ;
			}
			else font_col_set( 28 ) ;
		}
		else font_col_set( col_tbl[( net_chat_p->text_col[i] - '0' ) & 7] ) ;
		break ;
	}
}

/* the chat drawn, from the first line shown, scrolled by hand while the help is shown */
void chat_msg_disp( void )
{
	char buf[128] ;
	Float kana_w ;
	Float line_h ;
	Float z ;
	Float y0 ;
	Float x ;
	Float len ;
	int lines ;
	int n ;
	int i ;
	int l ;
	int no ;

	font_zoom_set( 0.75f, 0.75f ) ;
	kana_w = 17.8f ;
	line_h = 18.2f ;
	z = 858.0f ;
	if( !Play_Junle ){
		lines = 10 ;
		y0 = 103.0f ;
	}
	else {
		y0 = 91.0f ;
		lines = 13 ;
	}
	if( CHAT_LOG_VIEW ){
		if( !net_menu3_state ){
			if( ( n = chat_lever_up_ck() ) ){
				for( i = 0 ; i < n ; i ++ ){
					if( net_chat_p->old_no != net_chat_p->disp_no ){
						no = net_chat_p->disp_no - 1 ;
						if( no < 0 ){
							no += 50 ;
							net_chat_p->disp_no = no ;
						}
						else net_chat_p->disp_no = no ;
					}
				}
			}
			else {
				if( ( n = chat_lever_down_ck() ) ){
					for( i = 0 ; i < n ; i ++ ){
						no = net_chat_p->new_no - net_chat_p->disp_no ;
						if( no < 0 ) no += 50 ;
						if( no > lines ){
							net_chat_p->disp_no ++ ;
							if( net_chat_p->disp_no == 50 ) net_chat_p->disp_no = 0 ;
						}
					}
				}
			}
		}
	}
	else {
		no = net_chat_p->new_no - net_chat_p->old_no ;
		if( no < 0 ) no += 50 ;
		if( no < lines ) net_chat_p->disp_no = net_chat_p->old_no ;
		else {
			no = net_chat_p->new_no - lines ;
			if( no < 0 ) no += 50 ;
			net_chat_p->disp_no = no ;
		}
	}
	no = net_chat_p->disp_no ;
	/* the line count starts from a zero of its own (+0) */
	for( l = +0 ; l < lines ; l ++ ){
		x = 40.0f ;
		if( net_chat_p->handle[no][0] && net_chat_p->name[no][0] ){
			Set_ChatMessageColor( no, 0 ) ;
			font_str_zen( net_chat_p->name[no], buf ) ;
			font_print( x, l * line_h + y0, z, buf ) ;
			x = 40.0f + 6 * 17.8f ;	/* past six full-width characters */
			Set_ChatMessageColor( no, 1 ) ;
			font_print( x, l * line_h + y0, z, net_chat_p->handle[no] ) ;
			len = strlen( net_chat_p->handle[no] ) ;
			x += len / 2.0f * kana_w ;
		}
		font_col_set( FONT_WHITE ) ;
		font_print( x, l * line_h + y0, z, " " ) ;
		x += 8.9f ;
		net_chat_p->text[no][40] = 0 ;
		Set_ChatMessageColor( no, 2 ) ;
		font_print( x, l * line_h + y0, z, net_chat_p->text[no] ) ;
		no ++ ;
		if( no >= 50 ) no = 0 ;
	}
	font_zoom_set( 1.0f, 1.0f ) ;
}

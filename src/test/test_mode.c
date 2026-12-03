/* The test program's menus ("GAME TEST MODE"): the input test, the game data, the game
   configuration and the password that opens its battle types. */
#include "work.h"
#include "test.h"

/* SHC's built-ins, as its smachine.h names them */
#define set_imask( mask )	_builtin_set_imask( mask )
#define get_imask()	_builtin_get_imask()

#define TEST_SW_TEST	0x10	/* test_sw: the test switch */
#define TEST_SW_SERVICE	0x20	/* and the service switch */

#define COL_WHITE	0xffffffff
#define COL_RED		0xffff0000

/* a line of a menu; a list of them ends with one whose x is below 0 */
typedef struct TEST_MES {
	Sint32	x, y ;		/* the place, in characters */
	Uint32	col ;
	char	*str ;
} TEST_MES;

extern int strcmp( const char *s1, const char *s2 ) ;

#define MENU_EXIT	4	/* the menu's last line, EXIT */
#define CONFIG_EXIT	12	/* and the game configuration's, SAVE & EXIT */
#define PASS_LEN	8	/* a password's letters */
#define PASS_CHR	36	/* the letters and digits it is made of */

static int set_change ;		/* the settings are not the country's own */
static SYS_SET set_work ;	/* the settings while the menu changes them */
static SW_WORK test_sw ;	/* the board's switches, with the I/O board's test and service */
static int cmd_end ;		/* nothing uses these */
static int cmd_cnt ;
static Uint16 rom_sum_byte[16] ;
static Uint16 rom_sum_word[16] ;
static Uint8 rom_ck_flag[16] ;
static char pass_buf[PASS_LEN + 1] ;	/* the password entered */

/* the menu, and each page's lines */
static TEST_MES menu_mes[] = {
	{ 13, 2, COL_WHITE, "GAME TEST MODE" },
	{ 15, 6, COL_WHITE, "INPUT TEST" },
	{ 15, 8, COL_WHITE, "GAME DATA" },
	{ 15, 10, COL_WHITE, "GAME CONFIGURATION" },
	{ 15, 12, COL_WHITE, "PASSWORD" },
	{ 15, 14, COL_WHITE, "EXIT" },
	{ -1 },
} ;

static TEST_MES input_mes[] = {
	{ 10, 2, COL_WHITE, "I N P U T   T E S T" },
	{ -1 },
} ;

static TEST_MES data_mes[] = {
	{ 11, 2, COL_WHITE, "G A M E   D A T A" },
	{ 11, 4, COL_WHITE, "- ACCUMULATAED DATA -" },
	{ 11, 6, COL_WHITE, "COIN COUNTER" },
	{ 11, 7, COL_WHITE, "SERVICE COUNTER" },
	{ 11, 8, COL_WHITE, "FREEPLAY COUNTER" },
	{ 11, 11, COL_WHITE, "- RESETABLE DATA -" },
	{ 11, 13, COL_WHITE, "COIN COUNTER" },
	{ 11, 14, COL_WHITE, "SERVICE COUNTER" },
	{ 11, 15, COL_WHITE, "FREEPLAY COUNTER" },
	{ 10, 17, COL_WHITE, "RESETABLE DATA CLEAR" },
	{ 19, 19, COL_WHITE, "YES" },
	{ 19, 20, COL_WHITE, "NO" },
	{ 8, 23, COL_WHITE, "SELECT WITH 1P UP or DOWN" },
	{ 8, 24, COL_WHITE, "     AND PRESS SHOT1" },
	{ 8, 26, COL_WHITE, "EXIT  = 1P START & SHOT1" },
	{ -1 },
} ;

static TEST_MES config_mes[] = {
	{ 11, 2, COL_WHITE, "GAME CONFIGRATION" },
	{ 4, 5, COL_WHITE, "SOUND MODE" },
	{ 4, 6, COL_WHITE, "DEMO SOUND HALF" },
	{ 4, 7, COL_WHITE, "CONTINUE" },
	{ 4, 8, COL_WHITE, "DIFFICULTY" },
	{ 4, 9, COL_WHITE, "DAMAGE LEVEL" },
	{ 4, 10, COL_WHITE, "TIMER SPEED" },
	{ 4, 11, COL_WHITE, "GAME SPEED" },
	{ 4, 12, COL_WHITE, "C-PANEL USE" },
	{ 4, 13, COL_WHITE, "EVENT" },
	{ 4, 14, COL_WHITE, "JOIN-IN" },
	{ 4, 15, COL_WHITE, "BATTLE TYPE" },
	{ 4, 18, COL_WHITE, "DEFAULT" },
	{ 4, 19, COL_WHITE, "SAVE & EXIT" },
	{ -1 },
} ;

/* the keys' lines: of a setting, of SAVE & EXIT, of DEFAULT, of the menu's tests and of its EXIT */
static TEST_MES help_mes[] = {
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "MODIFY SETTING = 1P LEFT or RIGHT" },
	{ 4, 27, COL_WHITE, "               = 1P SHOT1 or SHOT2" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "RETURN TO GAME TEST MODE" },
	{ 4, 27, COL_WHITE, "               = 1P SHOT1" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "RESET          = 1P SHOT1 & SHOT2" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "START          = 1P SHOT1" },
	{ -1 },
	{ 4, 25, COL_WHITE, "SELECT OPTION  = 1P UP or DOWN" },
	{ 4, 26, COL_WHITE, "RETURN TO SYSTEM MODE" },
	{ 4, 27, COL_WHITE, "               = SHOT1" },
	{ -1 },
} ;

static TEST_MES pass_mes[] = {
	{ 12, 2, COL_WHITE, "P A S S W O R D" },
	{ 14, 10, COL_WHITE, "[        ]" },
	{ 4, 22, COL_WHITE, "SELECT OPTION = 1P LEFT or RIGHT" },
	{ 4, 23, COL_WHITE, "MODIFY SELECT = 1P UP or DOWN" },
	{ 4, 24, COL_WHITE, "ENTER = 1P SHOT1" },
	{ 4, 25, COL_WHITE, "EXIT  = 1P START & SHOT1" },
	{ -1 },
} ;

/* the letters of a password, and the passwords: each opens its number of battle types */
static char pass_chr[PASS_CHR] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" ;
static char *pass_tbl[4] = { "KURAYANA", "HARAOKAD", "YAMAOOUT", "MORIKAWA" } ;

static void test_init( void ) ;
static void test_menu( void ) ;
static void menu_main( void ) ;
static void input_test( void ) ;
static void jamma_disp( void ) ;
static void pad_disp( void ) ;
static void jamma_sw_disp( int x, int y, int side ) ;
static void pad_sw_disp( int x, int y, int side ) ;
static void exit_ck( void ) ;
static void next_ck( void ) ;
static void game_data( void ) ;
static void sound_mode_set( void ) ;
static void demo_sound_set( void ) ;
static void continue_set( void ) ;
static void difficulty_set( void ) ;
static void damage_level_set( void ) ;
static void timer_speed_set( void ) ;
static void game_speed_set( void ) ;
static void vm_kit_set( void ) ;
static void event_set( void ) ;
static void join_in_set( void ) ;
static void battle_type_set( void ) ;
static void default_set( void ) ;
static int save_exit( void ) ;
static void game_config( void ) ;
static void level_disp( int lv, int now, int max ) ;
static void test_exit( void ) ;
static void sys_set_read( SYS_SET *set ) ;
static void sys_set_write( SYS_SET *set ) ;
static void pass_disp( void ) ;
static void password( void ) ;

/* the settings the menu changes, copied a member at a time */
#define SET_COPY( dst, src )	\
	( dst )->id = ( src )->id ; ( dst )->country = ( src )->country ;	\
	( dst )->stereo = ( src )->stereo ; ( dst )->demo_sound_half = ( src )->demo_sound_half ;	\
	( dst )->cont_enable = ( src )->cont_enable ; ( dst )->difficulty = ( src )->difficulty ;	\
	( dst )->damage_level = ( src )->damage_level ; ( dst )->time_speed = ( src )->time_speed ;	\
	( dst )->game_speed = ( src )->game_speed ; ( dst )->vms_mode = ( src )->vms_mode ;	\
	( dst )->event_flag = ( src )->event_flag ; ( dst )->no_challenge_flag = ( src )->no_challenge_flag ;	\
	( dst )->pass_lv = ( src )->pass_lv ; ( dst )->battle_type = ( src )->battle_type ;

/*==============================================================*/
/*			Print a list of lines								*/
/*==============================================================*/
static void mes_disp( TEST_MES *mes )
{
	while( 1 ){
		if( mes->x < 0 ) break ;
		nlLocate( mes->x, mes->y ) ;
		nlPrintColor( mes->col ) ;
		nlPuts( mes->str ) ;
		mes ++ ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			The cursor, left of a line							*/
/*==============================================================*/
static void cursor_disp( TEST_MES *mes )
{
	nlLocate( mes->x - 3, mes->y ) ;
	nlPrintf( "->" ) ;
}

/*==============================================================*/
/*			Do the settings differ from the country's own?		*/
/*==============================================================*/
static int sys_set_ck( SYS_SET *set )
{
	const SYS_SET *tbl = &sys_set_tbl[sys_flag->Country] ;
	int ret = 0 ;

	if( tbl->stereo != set->stereo ) ret = 1 ;
	if( tbl->demo_sound_half != set->demo_sound_half ) ret = 1 ;
	if( tbl->cont_enable != set->cont_enable ) ret = 1 ;
	if( tbl->difficulty != set->difficulty ) ret = 1 ;
	if( tbl->damage_level != set->damage_level ) ret = 1 ;
	if( tbl->time_speed != set->time_speed ) ret = 1 ;
	if( tbl->game_speed != set->game_speed ) ret = 1 ;
	if( tbl->vms_mode != set->vms_mode ) ret = 1 ;
	if( tbl->event_flag != set->event_flag ) ret = 1 ;
	if( tbl->no_challenge_flag != set->no_challenge_flag ) ret = 1 ;
	if( tbl->battle_type != set->battle_type ) ret = 1 ;
	return ret ;
}

/*==============================================================*/
/*			The board's switches, with the I/O board's test		*/
/*			and service switches, and their repeat				*/
/*==============================================================*/
static void test_sw_get( SW_WORK *sw )
{
	sw->old = board_sw.old ;
	sw->new = board_sw.new ;
	sw->on = board_sw.on ;
	sw->off = board_sw.off ;
	if( sys_sw.old & 0x80 ) sw->old |= TEST_SW_TEST ;
	if( sys_sw.new & 0x80 ) sw->new |= TEST_SW_TEST ;
	if( sys_sw.on & 0x80 ) sw->on |= TEST_SW_TEST ;
	if( sys_sw.off & 0x80 ) sw->off |= TEST_SW_TEST ;
	if( Psw[0].old & KEY_SERVICE ) sw->old |= TEST_SW_SERVICE ;
	if( Psw[0].new & KEY_SERVICE ) sw->new |= TEST_SW_SERVICE ;
	if( Psw[0].on & KEY_SERVICE ) sw->on |= TEST_SW_SERVICE ;
	if( Psw[0].off & KEY_SERVICE ) sw->off |= TEST_SW_SERVICE ;
	if( Psw[1].old & KEY_SERVICE ) sw->old |= TEST_SW_SERVICE ;
	if( Psw[1].new & KEY_SERVICE ) sw->new |= TEST_SW_SERVICE ;
	if( Psw[1].on & KEY_SERVICE ) sw->on |= TEST_SW_SERVICE ;
	if( Psw[1].off & KEY_SERVICE ) sw->off |= TEST_SW_SERVICE ;
	sw->repeat = 0 ;
	if( sw->old == sw->new ){
		sw->repeat_count ++ ;
		if( sw->repeat_count > 30 ){
			if( sw->repeat_count > 35 ){
				sw->repeat_count = 30 ;
				sw->repeat = sw->new ;
			}
		}
	} else sw->repeat_count = 0 ;
}

/****************************************************************/
/*			The test menus, each frame							*/
/****************************************************************/
void test_main( void )
{
	test_sw_get( &test_sw ) ;
	switch( Sys->r_no_0 ){
	case 0 :
		test_init() ;
		break ;
	case 1 :
		test_menu() ;
		break ;
	}
}

/*==============================================================*/
static void test_init( void )
{
	nlSetFontSize( 16, 16 ) ;
	Sys->r_no_0 = 1 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->cnt_0 = 0 ;
	Sys->cnt_1 = 0 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_3 = 0 ;
	set_change = 0 ;
	if( sys_set_ck( &sys_set ) ){
		menu_mes[3].col = COL_RED ;
		config_mes[12].col = COL_RED ;
		menu_mes[3].col = COL_RED ;
	} else {
		menu_mes[3].col = COL_WHITE ;
		config_mes[12].col = COL_WHITE ;
		menu_mes[3].col = COL_WHITE ;
	}
}

/*==============================================================*/
static void test_menu( void )
{
	switch( Sys->r_no_1 ){
	case 0 :
		menu_main() ;
		break ;
	case 1 :
		switch( Sys->cnt_1 ){
		case 0 :
			input_test() ;
			break ;
		case 1 :
			game_data() ;
			break ;
		case 2 :
			game_config() ;
			break ;
		case 3 :
			password() ;
			break ;
		case MENU_EXIT :
			test_exit() ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*			The menu: pick a test								*/
/*==============================================================*/
static void menu_main( void )
{
	if( Psw[0].on & KEY_UP ){
		Sys->cnt_1 -- ;
		if( Sys->cnt_1 < 0 ) Sys->cnt_1 = MENU_EXIT ;
	}
	if( Psw[0].on & KEY_DOWN ){
		Sys->cnt_1 ++ ;
		if( Sys->cnt_1 > MENU_EXIT ) Sys->cnt_1 = 0 ;
	}
	if( test_sw.on & TEST_SW_SERVICE ){
		Sys->cnt_1 ++ ;
		if( Sys->cnt_1 > MENU_EXIT ) Sys->cnt_1 = 0 ;
	}
	if( ( Psw[0].on & KEY_LP ) || ( test_sw.on & TEST_SW_TEST ) ){
		Sys->r_no_1 = 1 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		sys_set_read( &set_work ) ;
	}
	switch( Sys->cnt_1 ){
	case 0 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case 1 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case 2 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case 3 :
		mes_disp( &help_mes[11] ) ;
		break ;
	case MENU_EXIT :
		mes_disp( &help_mes[14] ) ;
		break ;
	}
	mes_disp( menu_mes ) ;
	cursor_disp( menu_mes + 1 + Sys->cnt_1 ) ;
}

/*==============================================================*/
/*			The input test: the I/O board's switches, then		*/
/*			the controllers of the kit							*/
/*==============================================================*/
static void input_test( void )
{
	mes_disp( input_mes ) ;
	switch( sys_set.vms_mode ){
	default :
	case 0 :
		jamma_disp() ;
		exit_ck() ;
		break ;
	case 2 :
		switch( Sys->r_no_2 ){
		case 0 :
			nlLocate( 12, 4 ) ;
			nlPrintf( "1/2 JAMMA TEST" ) ;
			jamma_disp() ;
			next_ck() ;
			break ;
		case 1 :
			pad_disp() ;
			exit_ck() ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
static void jamma_disp( void )
{
	nlLocate( 4, 7 ) ;
	nlPrintf( "TEST        " ) ;
	if( test_sw.new & TEST_SW_TEST ) nlPrintf( "1" ) ;
	else nlPrintf( "0" ) ;
	nlLocate( 4, 10 ) ;
	nlPrintf( "SERVICE\n" ) ;
	nlPrintf( "START\n\n" ) ;
	nlPrintf( "LEVER\n\n\n\n" ) ;
	nlPrintf( "SHOT1\n" ) ;
	nlPrintf( "SHOT2\n" ) ;
	nlPrintf( "SHOT3\n" ) ;
	nlPrintf( "SHOT4\n" ) ;
	nlPrintf( "SHOT5\n" ) ;
	nlPrintf( "SHOT6\n" ) ;
	jamma_sw_disp( 14, 9, 0 ) ;
	jamma_sw_disp( 24, 9, 1 ) ;
}

/*==============================================================*/
static void pad_disp( void )
{
	nlLocate( 10, 4 ) ;
	nlPrintf( "2/2 CONTROLLER TEST" ) ;
	nlLocate( 4, 11 ) ;
	nlPrintf( "START\n\n" ) ;
	nlPrintf( "LEVER\n\n\n\n" ) ;
	nlPrintf( "SHOTXY\n" ) ;
	nlPrintf( "SHOTAB\n" ) ;
	nlPrintf( "TRIGGER L\n" ) ;
	nlPrintf( "TRIGGER R\n" ) ;
	nlPrintf( "ANALOG X\n" ) ;
	nlPrintf( "ANALOG Y\n" ) ;
	pad_sw_disp( 14, 7, 0 ) ;
	pad_sw_disp( 25, 7, 1 ) ;
}

/*==============================================================*/
/*			A side's switches of the I/O board					*/
/*==============================================================*/
static void jamma_sw_disp( int x, int y, int side )
{
	nlLocate( x, y ) ;
	nlPrintf( "%dP\n", side + 1 ) ;
	if( Psw[side].new & KEY_SERVICE ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_START ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	nlPrintf( "\n" ) ;
	switch( Psw[side].new & KEY_LEVER ){
	case KEY_UP | KEY_LEFT :
		nlPrintf( "100\n0 0\n000\n" ) ;
		break ;
	case KEY_UP :
		nlPrintf( "010\n0 0\n000\n" ) ;
		break ;
	case KEY_UP | KEY_RIGHT :
		nlPrintf( "001\n0 0\n000\n" ) ;
		break ;
	case KEY_LEFT :
		nlPrintf( "000\n1 0\n000\n" ) ;
		break ;
	case KEY_RIGHT :
		nlPrintf( "000\n0 1\n000\n" ) ;
		break ;
	case KEY_DOWN | KEY_LEFT :
		nlPrintf( "000\n0 0\n100\n" ) ;
		break ;
	case KEY_DOWN :
		nlPrintf( "000\n0 0\n010\n" ) ;
		break ;
	case KEY_DOWN | KEY_RIGHT :
		nlPrintf( "000\n0 0\n001\n" ) ;
		break ;
	default :
		nlPrintf( "000\n0 0\n000\n" ) ;
		break ;
	}
	nlPrintf( "\n" ) ;
	if( Psw[side].new & KEY_LP ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_MP ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_HP ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_LK ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_MK ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
	if( Psw[side].new & KEY_HK ) nlPrintf( "  1\n" ) ;
	else nlPrintf( "  0\n" ) ;
}

/*==============================================================*/
/*			A side's controller									*/
/*==============================================================*/
static void pad_sw_disp( int x, int y, int side )
{
	nlLocate( x, y ) ;
	nlPrintf( "%dP\n", side + 1 ) ;
	nlLocate( x - 2, y + 1 ) ;
	nlPrintf( "CONTROLLER\n" ) ;
	nlLocate( x, y + 3 ) ;
	if( peri_bit & ( 1 << side ) ) nlPrintf( "ON\n" ) ;
	else nlPrintf( "OFF\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_ST ) nlPrintf( "1\n\n" ) ;
	else nlPrintf( "0\n\n" ) ;
	switch( pad_peri[side]->on & ( PDD_DGT_KU | PDD_DGT_KD | PDD_DGT_KL | PDD_DGT_KR ) ){
	case PDD_DGT_KU | PDD_DGT_KL :
		nlPrintf( "100\n0 0\n000\n" ) ;
		break ;
	case PDD_DGT_KU :
		nlPrintf( "010\n0 0\n000\n" ) ;
		break ;
	case PDD_DGT_KU | PDD_DGT_KR :
		nlPrintf( "001\n0 0\n000\n" ) ;
		break ;
	case PDD_DGT_KL :
		nlPrintf( "000\n1 0\n000\n" ) ;
		break ;
	case PDD_DGT_KR :
		nlPrintf( "000\n0 1\n000\n" ) ;
		break ;
	case PDD_DGT_KD | PDD_DGT_KL :
		nlPrintf( "000\n0 0\n100\n" ) ;
		break ;
	case PDD_DGT_KD :
		nlPrintf( "000\n0 0\n010\n" ) ;
		break ;
	case PDD_DGT_KD | PDD_DGT_KR :
		nlPrintf( "000\n0 0\n001\n" ) ;
		break ;
	default :
		nlPrintf( "000\n0 0\n000\n" ) ;
		break ;
	}
	nlPrintf( "\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_TX ) nlPrintf( "1" ) ;
	else nlPrintf( "0" ) ;
	if( pad_peri[side]->on & PDD_DGT_TY ) nlPrintf( " 1\n" ) ;
	else nlPrintf( " 0\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_TA ) nlPrintf( "1" ) ;
	else nlPrintf( "0" ) ;
	if( pad_peri[side]->on & PDD_DGT_TB ) nlPrintf( " 1\n" ) ;
	else nlPrintf( " 0\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_TL ) nlPrintf( "1\n" ) ;
	else nlPrintf( "0\n" ) ;
	if( pad_peri[side]->on & PDD_DGT_TR ) nlPrintf( "1\n" ) ;
	else nlPrintf( "0\n" ) ;
	nlPrintf( "%d\n", pad_peri[side]->x1 ) ;
	nlPrintf( "%d\n", pad_peri[side]->y1 ) ;
}

/*==============================================================*/
/*			Back to the menu with the first side's start and	*/
/*			first button, or service and test					*/
/*==============================================================*/
static void exit_ck( void )
{
	nlLocate( 8, 25 ) ;
	nlPrintf( "EXIT = 1P START & SHOT1" ) ;
	if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
	 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
		Sys->r_no_1 = 0 ;
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
	}
}

/*==============================================================*/
/*			And on to the next page								*/
/*==============================================================*/
static void next_ck( void )
{
	nlLocate( 8, 25 ) ;
	nlPrintf( "NEXT = 1P START & SHOT1" ) ;
	if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
	 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
		Sys->r_no_2 ++ ;
	}
}

/*==============================================================*/
/*			The game data: the book-keeping, and its clear		*/
/*==============================================================*/
static void game_data( void )
{
	BOOK_WORK *bk ;

	if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 1 - Sys->cnt_2 ;
	if( Psw[0].on & KEY_DOWN ) Sys->cnt_2 = 1 - Sys->cnt_2 ;
	if( test_sw.on & TEST_SW_SERVICE ) Sys->cnt_2 = 1 - Sys->cnt_2 ;
	if( ( ( test_sw.on & TEST_SW_TEST ) || ( Psw[0].on & KEY_LP ) ) && Sys->cnt_2 == 1 ) book_count_clear() ;
	bk = &book ;
	nlLocate( 27, 6 ) ;
	nlPrintf( " %d\n", bk->coin_all ) ;
	nlPrintf( " %d\n", bk->service_all ) ;
	nlPrintf( " %d\n", bk->play_all ) ;
	nlLocate( 27, 13 ) ;
	nlPrintf( " %d\n", bk->coin ) ;
	nlPrintf( " %d\n", bk->service ) ;
	nlPrintf( " %d\n", bk->play ) ;
	mes_disp( data_mes ) ;
	if( Sys->cnt_2 == 0 ) cursor_disp( &data_mes[11] ) ;
	else cursor_disp( &data_mes[10] ) ;
	if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
	 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
		Sys->r_no_1 = 0 ;
		Sys->cnt_2 = 0 ;
	}
}

/* a setting's keys: one step up or down, around its range */
#define SET_UP( m, max )	{ set->m ++ ; if( set->m > max ) set->m = 0 ; }
#define SET_DOWN( m, max )	{ set->m -- ; if( set->m < 0 ) set->m = max ; }
#define SET_UP2( m, max )	{ set->m += 2 ; if( set->m > max ) set->m = 0 ; }	/* two steps */
#define SET_DOWN2( m, max )	{ set->m -= 2 ; if( set->m < 0 ) set->m = max ; }

/*==============================================================*/
/*			The game configuration's lines: SOUND MODE			*/
/*==============================================================*/
static void sound_mode_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 0 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( stereo, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( stereo, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( stereo, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( stereo, 1 )
		if( Psw[0].on & KEY_MP ) SET_DOWN( stereo, 1 )
	}
	nlLocate( 20, config_mes[1].y ) ;
	if( set->stereo != now->stereo ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->stereo ){
	case 0 :
		nlPrintf( "MONAURAL" ) ;
		break ;
	case 1 :
		nlPrintf( "STEREO" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DEMO SOUND HALF										*/
/*==============================================================*/
static void demo_sound_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 1 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( demo_sound_half, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( demo_sound_half, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( demo_sound_half, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( demo_sound_half, 1 )
		if( Psw[0].on & KEY_MP ) SET_DOWN( demo_sound_half, 1 )
	}
	nlLocate( 20, config_mes[2].y ) ;
	if( set->demo_sound_half != now->demo_sound_half ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->demo_sound_half ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			CONTINUE: off in an event							*/
/*==============================================================*/
static void continue_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 2 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_UP( cont_enable, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( cont_enable, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_DOWN( cont_enable, 1 )
		if( Psw[0].on & KEY_LP ) SET_UP( cont_enable, 1 )
		if( Psw[0].on & KEY_MP ) SET_DOWN( cont_enable, 1 )
	}
	if( set_work.event_flag ) set->cont_enable = 0 ;
	nlLocate( 20, config_mes[3].y ) ;
	if( set->cont_enable != now->cont_enable ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->cont_enable ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DIFFICULTY											*/
/*==============================================================*/
static void difficulty_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 3 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( difficulty, 7 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( difficulty, 7 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( difficulty, 7 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( difficulty, 7 )
		if( Psw[0].on & KEY_MP ) SET_UP( difficulty, 7 )
	}
	nlLocate( 20, config_mes[4].y ) ;
	nlPrintf( "EASY[" ) ;
	level_disp( set->difficulty, now->difficulty, 7 ) ;
	nlPrintf( "]HARD" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DAMAGE LEVEL										*/
/*==============================================================*/
static void damage_level_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 4 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( damage_level, 3 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( damage_level, 3 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( damage_level, 3 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( damage_level, 3 )
		if( Psw[0].on & KEY_MP ) SET_UP( damage_level, 3 )
	}
	nlLocate( 20, config_mes[5].y ) ;
	nlPrintf( "LOW [" ) ;
	level_disp( set->damage_level, now->damage_level, 3 ) ;
	nlPrintf( "]HIGH" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			TIMER SPEED											*/
/*==============================================================*/
static void timer_speed_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 5 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( time_speed, 3 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( time_speed, 3 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( time_speed, 3 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( time_speed, 3 )
		if( Psw[0].on & KEY_MP ) SET_UP( time_speed, 3 )
	}
	nlLocate( 20, config_mes[6].y ) ;
	nlPrintf( "SLOW[" ) ;
	level_disp( set->time_speed, now->time_speed, 3 ) ;
	nlPrintf( "]HIGH" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			GAME SPEED											*/
/*==============================================================*/
static void game_speed_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 6 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( game_speed, 4 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( game_speed, 4 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( game_speed, 4 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( game_speed, 4 )
		if( Psw[0].on & KEY_MP ) SET_UP( game_speed, 4 )
	}
	nlLocate( 20, config_mes[7].y ) ;
	nlPrintf( "SLOW[" ) ;
	level_disp( set->game_speed, now->game_speed, 4 ) ;
	nlPrintf( "]HIGH" ) ;
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			C-PANEL USE: the kit's controllers, in Japan		*/
/*==============================================================*/
static void vm_kit_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 7 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN2( vms_mode, 2 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP2( vms_mode, 2 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP2( vms_mode, 2 )
		if( Psw[0].on & KEY_LP ) SET_DOWN2( vms_mode, 2 )
		if( Psw[0].on & KEY_MP ) SET_UP2( vms_mode, 2 )
	}
	nlLocate( 20, config_mes[8].y ) ;
	if( set->vms_mode != now->vms_mode ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->vms_mode ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 2 :
		nlPrintf( "ON " ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			EVENT												*/
/*==============================================================*/
static void event_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 8 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( event_flag, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( event_flag, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( event_flag, 1 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( event_flag, 1 )
		if( Psw[0].on & KEY_MP ) SET_UP( event_flag, 1 )
	}
	nlLocate( 20, config_mes[9].y ) ;
	if( set->event_flag != now->event_flag ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->event_flag ){
	case 0 :
		nlPrintf( "OFF" ) ;
		break ;
	case 1 :
		nlPrintf( "ON " ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			JOIN-IN												*/
/*==============================================================*/
static void join_in_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	if( Sys->cnt_2 == 9 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( no_challenge_flag, 1 )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( no_challenge_flag, 1 )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( no_challenge_flag, 1 )
		if( Psw[0].on & KEY_LP ) SET_DOWN( no_challenge_flag, 1 )
		if( Psw[0].on & KEY_MP ) SET_UP( no_challenge_flag, 1 )
	}
	nlLocate( 20, config_mes[10].y ) ;
	if( set->no_challenge_flag != now->no_challenge_flag ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->no_challenge_flag ){
	case 0 :
		nlPrintf( "ON " ) ;
		break ;
	case 1 :
		nlPrintf( "OFF" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			BATTLE TYPE: as many as the password opened			*/
/*==============================================================*/
static void battle_type_set( void )
{
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;
	int max ;

	switch( set->pass_lv ){
	case 0 :
		return ;
	case 1 :
		max = 1 ;
		break ;
	case 2 :
	case 3 :
		max = 2 ;
		break ;
	}
	if( Sys->cnt_2 == 10 ){
		mes_disp( &help_mes[0] ) ;
		if( Psw[0].on & KEY_LEFT ) SET_DOWN( battle_type, max )
		if( test_sw.on & TEST_SW_TEST ) SET_UP( battle_type, max )
		if( Psw[0].on & KEY_RIGHT ) SET_UP( battle_type, max )
		if( Psw[0].on & KEY_LP ) SET_DOWN( battle_type, max )
		if( Psw[0].on & KEY_MP ) SET_UP( battle_type, max )
	}
	nlLocate( 20, config_mes[11].y ) ;
	if( set->battle_type != now->battle_type ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	switch( set->battle_type ){
	case 0 :
		nlPrintf( "RATIO MATCH" ) ;
		break ;
	case 1 :
		nlPrintf( "3 ON 3 MATCH" ) ;
		break ;
	case 2 :
		nlPrintf( "SINGLE MATCH" ) ;
		break ;
	}
	nlPrintColor( COL_WHITE ) ;
}

/*==============================================================*/
/*			DEFAULT: the country's own settings					*/
/*==============================================================*/
static void default_set( void )
{
	SYS_SET *set = &set_work ;

	if( Sys->cnt_2 == 11 ){
		mes_disp( &help_mes[8] ) ;
		if( ( ( Psw[0].new & KEY_LP ) && ( Psw[0].new & KEY_MP ) ) || ( test_sw.on & TEST_SW_TEST ) ){
			sys_set_get( set ) ;
			set_change = 1 ;
		}
	}
}

/*==============================================================*/
/*			SAVE & EXIT: write the settings to the EEPROM,		*/
/*			and the boot ROM's too if DEFAULT was taken			*/
/*==============================================================*/
static int save_exit( void )
{
	volatile int i ;
	int mask ;
	SYS_SET *set = &set_work ;

	if( Sys->cnt_2 == CONFIG_EXIT ){
		if( ( Psw[0].on & KEY_LP ) || ( test_sw.on & TEST_SW_TEST ) ){
			nlLocate( 5, 10 ) ;
			nlPrintColor( COL_WHITE ) ;
			nlPrintf( "SAVING NEW CONFIGURATION\n\n" ) ;
			nlPrintf( "                  IN EEPROM ...\n" ) ;
			nlWaitVSync() ;
			nlWaitVSync() ;
			sys_set_write( set ) ;
			nlSetIntrFunction( 1, NULL ) ;
			if( set_change ){
				mask = get_imask() ;
				set_imask( 14 ) ;
				nlaUpdateEEPROMBootDefault() ;
				i = 20000000 ;
				while( i -- ) ;
				set_imask( mask ) ;
				set_change = 0 ;
				mask = get_imask() ;
				set_imask( 14 ) ;
				nlaUpdateUserEEPROM() ;
				i = 20000000 ;
				while( i -- ) ;
				set_imask( mask ) ;
				book.play_time = 0 ;
				book_save = 1 ;
			} else {
				mask = get_imask() ;
				set_imask( 14 ) ;
				nlaUpdateUserEEPROM() ;
				i = 20000000 ;
				while( i -- ) ;
				set_imask( mask ) ;
			}
			nlSetIntrFunction( 1, VBlankInIrq ) ;
			Sys->r_no_1 = 0 ;
			Sys->cnt_2 = 0 ;
			return 1 ;
		}
		mes_disp( &help_mes[4] ) ;
	}
	return 0 ;
}

/*==============================================================*/
/*			The game configuration								*/
/*==============================================================*/
static void game_config( void )
{
	SYS_SET *set = &set_work ;

	if( Psw[0].on & KEY_UP ){
		Sys->cnt_2 -- ;
		if( Sys->cnt_2 < 0 ) Sys->cnt_2 = CONFIG_EXIT ;
	}
	if( Psw[0].on & KEY_DOWN ){
		Sys->cnt_2 ++ ;
		if( Sys->cnt_2 > CONFIG_EXIT ) Sys->cnt_2 = 0 ;
	}
	if( test_sw.on & TEST_SW_SERVICE ){
		Sys->cnt_2 ++ ;
		if( Sys->cnt_2 > CONFIG_EXIT ) Sys->cnt_2 = 0 ;
	}
	if( sys_set_ck( set ) ){
		menu_mes[3].col = COL_RED ;
		config_mes[12].col = COL_RED ;
		menu_mes[3].col = COL_RED ;
	} else {
		menu_mes[3].col = COL_WHITE ;
		config_mes[12].col = COL_WHITE ;
		menu_mes[3].col = COL_WHITE ;
	}
	if( set_work.event_flag ){
		if( Sys->cnt_2 == 2 ){
			if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 1 ;
			if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 3 ;
		}
	}
	config_mes[11].col = COL_WHITE ;
	if( !set_work.pass_lv ){
		config_mes[11].col = 0 ;
		if( Sys->cnt_2 == 10 ){
			if( Psw[0].on & KEY_UP ) Sys->cnt_2 = 9 ;
			if( ( Psw[0].on & KEY_DOWN ) || ( test_sw.on & TEST_SW_SERVICE ) ) Sys->cnt_2 = 11 ;
		}
	}
	if( save_exit() ) return ;
	sound_mode_set() ;
	demo_sound_set() ;
	continue_set() ;
	difficulty_set() ;
	damage_level_set() ;
	timer_speed_set() ;
	game_speed_set() ;
	if( !sys_flag->Country ) vm_kit_set() ;
	event_set() ;
	join_in_set() ;
	battle_type_set() ;
	default_set() ;
	mes_disp( config_mes ) ;
	cursor_disp( config_mes + 1 + Sys->cnt_2 ) ;
}

/*==============================================================*/
/*			A level as a row of stars with its number in		*/
/*			its place											*/
/*==============================================================*/
static void level_disp( int lv, int now, int max )
{
	int i ;

	i = 0 ;
	while( i ++ != lv ) nlPrintf( "*" ) ;
	if( now != lv ) nlPrintColor( COL_RED ) ;
	else nlPrintColor( COL_WHITE ) ;
	nlPrintf( "%d", lv + 1 ) ;
	nlPrintColor( COL_WHITE ) ;
	while( i ++ <= max ) nlPrintf( "*" ) ;
}

/*==============================================================*/
/*			EXIT: back to the boot ROM's test menu				*/
/*==============================================================*/
static void test_exit( void )
{
	volatile int i ;

	nlSetFontSize( 16, 16 ) ;
	nlLocate( 8, 10 ) ;
	nlPrintf( "LOADING TEST MODE NOW...\n" ) ;
	nlWaitVSync() ;
	nlWaitVSync() ;
	nlInitInterrupt() ;
	nlSetIntrFunction( 1, NULL ) ;
	i = 16500000 ;
	while( i -- ) ;
	nlaJumpTestMode() ;
}

/*==============================================================*/
/*			The settings in use, for the menu to change			*/
/*==============================================================*/
static void sys_set_read( SYS_SET *set )
{
	SET_COPY( set, &sys_set )
}

/*==============================================================*/
/*			And the menu's, taken into use						*/
/*==============================================================*/
static void sys_set_write( SYS_SET *set )
{
	SET_COPY( &sys_set, set )
}

/*==============================================================*/
/*			The password's page and the letters entered			*/
/*==============================================================*/
static void pass_disp( void )
{
	int i ;

	mes_disp( pass_mes ) ;
	for( i = 0 ; i < Sys->r_no_3 ; i ++ ){
		nlLocate( i + 15, 10 ) ;
		nlPrintf( "%c", pass_buf[i] ) ;
	}
}

/*==============================================================*/
/*			PASSWORD: eight letters, picked with the lever		*/
/*==============================================================*/
static void password( void )
{
	unsigned int i ;
	SYS_SET *set = &set_work ;
	SYS_SET *now = &sys_set ;

	switch( Sys->r_no_2 ){
	case 0 :
		Sys->r_no_2 ++ ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_2 = 0 ;
		Sys->cnt_3 = 0 ;
		for( i = 0 ; i < sizeof( pass_buf ) ; i ++ ) pass_buf[i] = 0 ;
	case 1 :
		pass_disp() ;
		if( ( ( Psw[0].new & KEY_START ) && ( Psw[0].on & KEY_LP ) )
		 || ( ( test_sw.new & TEST_SW_SERVICE ) && ( test_sw.on & TEST_SW_TEST ) ) ){
			Sys->r_no_1 = 0 ;
			Sys->r_no_2 = 0 ;
			Sys->r_no_3 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			break ;
		}
		if( ( Psw[0].on | Psw[0].repeat ) & KEY_LEFT ){
			Sys->cnt_3 -- ;
			if( Sys->cnt_3 < 0 ) Sys->cnt_3 = PASS_CHR - 1 ;
		}
		if( ( Psw[0].on | Psw[0].repeat ) & KEY_RIGHT ){
			Sys->cnt_3 ++ ;
			if( Sys->cnt_3 > PASS_CHR - 1 ) Sys->cnt_3 = 0 ;
		}
		if( test_sw.on & TEST_SW_SERVICE ){
			Sys->cnt_3 ++ ;
			if( Sys->cnt_3 > PASS_CHR - 1 ) Sys->cnt_3 = 0 ;
		}
		if( Sys->cnt_2 ++ & 0x20 ){
			nlLocate( Sys->r_no_3 + 15, 10 ) ;
			nlPrintf( "%c", pass_chr[Sys->cnt_3] ) ;
		}
		if( ( Psw[0].on & KEY_LP ) || ( test_sw.on & TEST_SW_TEST ) ){
			pass_buf[Sys->r_no_3] = pass_chr[Sys->cnt_3] ;
			Sys->r_no_3 ++ ;
			Sys->cnt_3 = 0 ;
			if( Sys->r_no_3 >= PASS_LEN ){
				Sys->r_no_2 ++ ;
				Sys->cnt_2 = 180 ;
				for( i = 0 ; i < sizeof( pass_tbl ) / sizeof( pass_tbl[0] ) ; i ++ ){
					if( !strcmp( pass_tbl[i], pass_buf ) ) set->pass_lv = i ;
				}
			}
		}
		break ;
	case 2 :
		pass_disp() ;
		nlLocate( 13, 13 ) ;
		nlPrintf( "PASSWORD" ) ;
		nlLocate( 23, 13 ) ;
		if( set->pass_lv == now->pass_lv ) nlPrintf( "NG" ) ;
		else nlPrintf( "OK" ) ;
		if( !-- Sys->cnt_2 ) Sys->r_no_2 ++ ;
		break ;
	case 3 :
		if( set->pass_lv == now->pass_lv ){
			Sys->r_no_1 = 0 ;
			Sys->r_no_2 = 0 ;
			Sys->r_no_3 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			break ;
		}
		/* saved as SAVE & EXIT saves */
		Sys->r_no_2 = 0 ;
		Sys->r_no_3 = 0 ;
		Sys->cnt_2 = CONFIG_EXIT ;
		Sys->cnt_3 = 0 ;
		Psw[0].on = KEY_LP ;
		set_change = 0 ;
		if( !set->pass_lv ) set->battle_type = 0 ;
		save_exit() ;
		if( set->pass_lv == 0 ){
			book.play_time = 0 ;
			book_save = 1 ;
		}
		break ;
	}
}

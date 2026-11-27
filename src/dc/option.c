/* The home game's options: the menu of pages, the game settings' page, and the menus' keys and sounds
   the other home modes share; and the pages' works: a page's panel, and the game settings' and the menu
   of pages' pieces, each run by opt_obj_main. */
#include "dc.h"
#include "scr.h"
#include "player.h"
#include "font.h"

extern int sw_decide_ck( Sint8 side ) ;	/* the side pressed its decide button */
extern int sw_cancel_ck( Sint8 side ) ;	/* or its cancel button */
extern void button_config_move( void ) ;
extern void home_menu_return( void ) ;
extern void sel_item00_set( void ) ;	/* the select's background */

void option_menu( void ) ;
void cs_option_init_sub( void ) ;
static void cs_option_00( void ) ;
static void cs_option_01( void ) ;
static void cs_option_02( void ) ;
void opt_return( void ) ;
static void game_option_move( void ) ;
static void opt_game_set( void ) ;
static void cs_option_03( void ) ;
static void cs_option_04( void ) ;
static void cs_option_05( void ) ;
int menu_decide_se( void ) ;
int menu_decide( void ) ;
int menu_cancel_se( void ) ;
int menu_cancel( void ) ;
Uint16 menu_sw( void ) ;
void menu_se_cursor( int side ) ;
void menu_se_chg( int side ) ;
void menu_se_cursor_side( int side ) ;
void menu_se_chg_side( int side ) ;
void menu_se_decide( int side ) ;
void menu_se_decide_side( int side ) ;
void menu_se_ng( int side ) ;
void menu_se_cancel( int side ) ;
void menu_se_9a( void ) ;
void opt_obj_main( PLAYER_WORK *w ) ;
int opt_obj_end_ck( PLAYER_WORK *w ) ;
static void opt_obj_0( PLAYER_WORK *w ) ;
static void opt_obj_1( PLAYER_WORK *w ) ;
static void opt_obj_2( PLAYER_WORK *w ) ;
static void op_model_003( PLAYER_WORK *w ) ;
static void opt_obj_4_col( PLAYER_WORK *w ) ;
static void op_model_004( PLAYER_WORK *w ) ;
static void opt_obj_5_col( PLAYER_WORK *w ) ;
static void op_model_005( PLAYER_WORK *w ) ;
static void opt_obj_6_col( PLAYER_WORK *w ) ;
static void op_model_006( PLAYER_WORK *w ) ;
static void op_model_007( PLAYER_WORK *w ) ;
static void op_model_008( PLAYER_WORK *w ) ;
void option_set_common( void ) ;
void option_set_common_sub( void ) ;

/* the game settings' choices, each one's count */
static Sint8 opt_game_max[13] = { 8, 4, 3, 3, 4, 5, 2, 2, 2, 2, 2, 1, 1 } ;

VEC3 menu_vec_tbl[4] = {
	{ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, -940.0f }, { 0.0f, 0.0f, -930.0f },
} ;
NLCOLOR menu_col_tbl[14] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.168f, 0.0f }, { 1.0f, 1.0f, 0.788f, 0.047f },
	{ 0.7f, 0.149f, 0.066f, 0.0f }, { 1.0f, 0.078f, 0.294f, 1.0f }, { 1.0f, 0.35f, 0.35f, 0.35f },
	{ 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 0.78f, 0.0f },
	{ 0.5f, 0.0f, 0.0f, 0.0f }, { 0.5f, 0.2f, 0.2f, 0.2f }, { 1.0f, 1.0f, 1.0f, 0.0f },
	{ 1.0f, 1.0f, 0.78f, 0.0f }, { 1.0f, 0.6f, 0.6f, 0.6f },
} ;

OPTION_WORK opt_old_w ;	/* the options as the menu opened */
Sint8 opt_game_w[11] ;	/* the game settings as edited */
Sint8 opt_chg_flag ;	/* set when what the options save changed elsewhere (the ranking cleared) */
Uint8 rp_from_end ;	/* the replay mode's list came from a replay's end, and goes back to it */

/****************************************************************/
/*			The options, each frame								*/
/****************************************************************/
void option_menu( void )
{
	static void ( *option_jmp[] )( void ) = {
		cs_option_00, cs_option_01, cs_option_02, cs_option_03, cs_option_04, cs_option_05,
	} ;

	option_jmp[Sys->routine_0]() ;
	Work_move( 5 ) ;
	Work_move( 3 ) ;
	SysTransSet( scene_disp_c ) ;
}

/* the scene emptied for a page */
void cs_option_init_sub( void )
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
}

/* once the mode menu's files are in, the options started */
static void cs_option_00( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->routine_0 ++ ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	opt_old_set() ;
}

/* the menu of pages: routine_2 the page, 7 leave; the sixth only once opened */
static void cs_option_01( void )
{
	Uint16 sw ;

	switch( Sys->routine_1 ){
	case 0:
		Sys->routine_1 ++ ;
		Sys->timer7 = 0 ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_SEL ) ;
		scene_file_set( SCENE_COMMON ) ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->routine_1 ++ ;
		Sys->timer0 = 20 ;
		Sys->timer3 = 0 ;
		option_set_common() ;
		op_menu_set00() ;
		fade_set( -1, Sys->timer0, 0 ) ;
		break ;
	case 2:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_1 += 1 ;
		return ;
	case 3:
		if( menu_decide_se() ){
			if( Sys->routine_2 == 7 ){
				if( opt_chg_ck() ){
					card_sv_init() ;
					Sys->routine_0 = 3 ;
					break ;
				}
				Sys->timer0 = 60 ;
				Sys->routine_0 = 4 ;
				break ; break ;
			}
			Sys->routine_1 ++ ;
		} else if( !Sys->timer0 ){
			if( menu_cancel() ){
				if( Sys->routine_2 == 7 ) return ;
				Sys->timer0 = 8 ;
				Sys->routine_2 = 7 ;
				menu_se_cancel( 0 ) ;
				break ;
			}
			sw = menu_sw() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				if( sw & KEY_UP ){
					Sys->routine_2 -- ;
					if( Sys->routine_2 == 6 && !OPTION_OPEN( side_open ) ) Sys->routine_2 -- ;
				}
				if( sw & KEY_DOWN ){
					Sys->routine_2 ++ ;
					if( Sys->routine_2 == 6 && !OPTION_OPEN( side_open ) ) Sys->routine_2 ++ ;
				}
				Sys->routine_2 = ( Sys->routine_2 + 8 ) % 8 ;
			}
		} else Sys->timer0 -- ;
		break ;
	case 4:
		Sys->routine_1 ++ ;
		Sys->timer0 = 21 ;
		fade_set( -1, 20, 1 ) ;
		break ;
	case 5:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_0 = 2 ;
		Sys->routine_3 = 0 ;
		break ;
	}
}

/* the page chosen */
static void cs_option_02( void )
{
	static void ( *opt_page_jmp[] )( void ) = {
		game_option_move, button_config_move, sound_option_move, display_adjust_move, memorycard_option_move, history_option_move, extra_option_move,
	} ;

	opt_page_jmp[Sys->routine_2]() ;
}

/* a page left: back to the menu of pages */
void opt_return( void )
{
	Sys->timer3 = 1 ;
	Sys->routine_0 = 1 ;
	Sys->routine_1 = 0 ;
	Sys->timer2 = 0 ;
}

/* the game settings: timer2 the cursor, 11 the defaults, 12 leave; the eleventh only once opened */
static void game_option_move( void )
{
	Uint16 sw ;

	switch( Sys->routine_3 ){
	case 0:
		Sys->routine_3 ++ ;
		cs_option_init_sub() ;
		scene_file_set( SCENE_OPT_GAME ) ;
		scene_file_set( SCENE_COMMON ) ;
		opt_game_w[0] = option_w.difficulty ;
		opt_game_w[1] = option_w.round_time_no ;
		opt_game_w[2] = option_w.arcade_round ;
		opt_game_w[3] = option_w.vs_round ;
		opt_game_w[4] = option_w.damage_level ;
		opt_game_w[5] = option_w.game_speed ;
		opt_game_w[6] = option_w.home_select ;
		opt_game_w[7] = option_w.cont_select ;
		opt_game_w[8] = option_w.vs_cpu_1p ;
		opt_game_w[9] = option_w.vs_cpu_2p ;
		opt_game_w[10] = option_w.edit_groove_flag ;
		break ;
	case 1:
		if( LoadBusyCheck() ) return ;
		Sys->routine_3 ++ ;
		Sys->timer3 = 0 ;
		option_set_common() ;
		option_set00() ;
		Sys->timer0 = 20 ;
		fade_set( -1, Sys->timer0, 0 ) ;
		break ;
	case 2:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		Sys->routine_3 ++ ;
		Sys->timer2 = 0 ;
		Sys->timer0 = 0 ;
		break ;
	case 3:
		if( menu_decide() ){
			if( Sys->timer2 == 12 ){
				menu_se_decide( 0 ) ;
				opt_game_set() ;
				Sys->routine_3 = 4 ;
				break ;
			}
			if( Sys->timer2 == 11 ){
				menu_se_decide( 0 ) ;
				opt_game_w[0] = option_def.difficulty ;
				opt_game_w[1] = option_def.round_time_no ;
				opt_game_w[2] = option_def.arcade_round ;
				opt_game_w[3] = option_def.vs_round ;
				opt_game_w[4] = option_def.damage_level ;
				opt_game_w[5] = option_def.game_speed ;
				opt_game_w[6] = option_def.home_select ;
				opt_game_w[7] = option_def.cont_select ;
				opt_game_w[8] = option_def.vs_cpu_1p ;
				opt_game_w[9] = option_def.vs_cpu_2p ;
				opt_game_w[10] = option_def.edit_groove_flag ;
				opt_game_set() ;
				break ;
			}
		}
		if( !Sys->timer0 ){
			if( menu_cancel() ){
				if( Sys->timer2 == 12 ) return ;
				Sys->timer0 = 8 ;
				Sys->timer2 = 12 ;
				menu_se_cancel( 0 ) ;
				break ;
			}
			sw = menu_sw() ;
			if( sw & ( KEY_UP | KEY_DOWN ) ){
				Sys->timer0 = 8 ;
				menu_se_cursor( 0 ) ;
				if( sw & KEY_UP ){
					Sys->timer2 -- ;
					if( Sys->timer2 == 10 && !OPTION_OPEN( edit_open ) ) Sys->timer2 -- ;
				} else if( sw & KEY_DOWN ){
					Sys->timer2 ++ ;
					if( Sys->timer2 == 10 && !OPTION_OPEN( edit_open ) ) Sys->timer2 ++ ;
				}
				Sys->timer2 = ( Sys->timer2 + 13 ) % 13 ;
			} else if( sw & ( KEY_LEFT | KEY_RIGHT ) ){
				if( Sys->timer2 < 11 ) menu_se_chg( 0 ) ;
				if( sw & KEY_LEFT ) opt_game_w[Sys->timer2] -- ;
				if( sw & KEY_RIGHT ) opt_game_w[Sys->timer2] ++ ;
				opt_game_w[Sys->timer2] = ( opt_game_w[Sys->timer2] + opt_game_max[Sys->timer2] ) % opt_game_max[Sys->timer2] ;
				opt_game_set() ;
			}
		} else Sys->timer0 -- ;
		break ;
	case 4:
		Sys->routine_3 ++ ;
		Sys->timer0 = 21 ;
		fade_set( -1, 20, 1 ) ;
		opt_game_set() ;
		break ;
	case 5:
		Sys->timer0 -- ;
		if( Sys->timer0 > 0 ) break ;
		opt_return() ;
		break ;
	}
}

/* the game settings as edited, kept in the options */
static void opt_game_set( void )
{
	option_w.difficulty = opt_game_w[0] ;
	option_w.round_time_no = opt_game_w[1] ;
	option_w.arcade_round = opt_game_w[2] ;
	option_w.vs_round = opt_game_w[3] ;
	option_w.damage_level = opt_game_w[4] ;
	option_w.game_speed = opt_game_w[5] ;
	option_w.home_select = opt_game_w[6] ;
	option_w.cont_select = opt_game_w[7] ;
	option_w.vs_cpu_1p = opt_game_w[8] ;
	option_w.vs_cpu_2p = opt_game_w[9] ;
	option_w.edit_groove_flag = opt_game_w[10] ;
}

/* the changed options saved */
static void cs_option_03( void )
{
	if( card_sv_main() ) return ;
	Sys->timer0 = 60 ;
	Sys->routine_0 ++ ;
}

/* a wait, then the fade out */
static void cs_option_04( void )
{
	if( Sys->timer0 == 31 ){
		fade_set( -1, 30, 1 ) ;
		Sys->routine_0 ++ ;
	}
	Sys->timer0 -- ;
}

/* once faded out, back to the mode menu */
static void cs_option_05( void )
{
	Sys->timer0 -- ;
	if( Sys->timer0 > 0 ) return ;
	Sys->task_step = 0 ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 3 ) ;
	home_menu_return() ;
}

/****************************************************************/
/*			The home menus' keys and sounds						*/
/****************************************************************/
/* decide pressed on a side that may, with its sound */
int menu_decide_se( void )
{
	int ret = 0 ;

	if( ( Sys->pause_side & 1 ) && sw_decide_ck( 0 ) ){
		menu_se_decide( 0 ) ;
		ret = 1 ;
	}
	if( ( Sys->pause_side & 2 ) && sw_decide_ck( 1 ) ){
		menu_se_decide( 0 ) ;
		ret = 1 ;
	}
	return ret ;
}

/* decide pressed on a side that may */
int menu_decide( void )
{
	int ret = 0 ;

	if( ( Sys->pause_side & 1 ) && sw_decide_ck( 0 ) ) ret = 1 ;
	if( ( Sys->pause_side & 2 ) && sw_decide_ck( 1 ) ) ret = 1 ;
	return ret ;
}

/* cancel pressed on a side that may, with its sound */
int menu_cancel_se( void )
{
	int ret = 0 ;

	if( ( Sys->pause_side & 1 ) && sw_cancel_ck( 0 ) ){
		menu_se_cancel( 0 ) ;
		ret = 1 ;
	}
	if( ( Sys->pause_side & 2 ) && sw_cancel_ck( 1 ) ){
		menu_se_cancel( 0 ) ;
		ret = 1 ;
	}
	return ret ;
}

/* cancel pressed on a side that may */
int menu_cancel( void )
{
	int ret = 0 ;

	if( ( Sys->pause_side & 1 ) && sw_cancel_ck( 0 ) ) ret = 1 ;
	if( ( Sys->pause_side & 2 ) && sw_cancel_ck( 1 ) ) ret = 1 ;
	return ret ;
}

/* the keys pressed or repeated on the sides that may */
Uint16 menu_sw( void )
{
	Uint16 sw = 0 ;

	if( Sys->pause_side & 1 ) sw |= sw_work[0].rep | sw_work[0].on ;
	if( Sys->pause_side & 2 ) sw |= sw_work[1].rep | sw_work[1].on ;
	return sw ;
}

/* the sounds: the cursor moved, a choice changed, decided, refused and cancelled, each in two sets;
   the _side ones from the side's speaker */
void menu_se_cursor( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x95, 8 ) ;
	else CpSnd_cm_sd_Req( 0x90, 8 ) ;
}

void menu_se_chg( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x96, 8 ) ;
	else CpSnd_cm_sd_Req( 0x91, 8 ) ;
}

void menu_se_cursor_side( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x95, 14 ) ;
	else CpSnd_cm_sd_Req( 0x90, 1 ) ;
}

void menu_se_chg_side( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x96, 14 ) ;
	else CpSnd_cm_sd_Req( 0x91, 1 ) ;
}

void menu_se_decide( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x97, 8 ) ;
	else CpSnd_cm_sd_Req( 0x92, 8 ) ;
}

void menu_se_decide_side( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x97, 14 ) ;
	else CpSnd_cm_sd_Req( 0x92, 1 ) ;
}

void menu_se_ng( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x99, 8 ) ;
	else CpSnd_cm_sd_Req( 0x94, 8 ) ;
}

void menu_se_cancel( int side )
{
	if( side ) CpSnd_cm_sd_Req( 0x98, 8 ) ;
	else CpSnd_cm_sd_Req( 0x93, 8 ) ;
}

/* sound 0x9a, which no menu plays */
void menu_se_9a( void )
{
	CpSnd_cm_sd_Req( 0x9a, 8 ) ;
}

/****************************************************************/
/*			The options' works									*/
/****************************************************************/
void opt_obj_main( PLAYER_WORK *w )
{
	static void ( *opt_obj_jmp[] )( PLAYER_WORK *w ) = {
		opt_obj_0, opt_obj_1, opt_obj_2, op_model_003, op_model_004, op_model_005, op_model_006, op_model_007, op_model_008,
	} ;

	/* a model's bytes: sub_no its routine (opt_obj_jmp); type, sub_type and dir the line or page it stands for */
	opt_obj_jmp[w->sub_no]( w ) ;
}

/* 1, with the work ended, once a page is left */
int opt_obj_end_ck( PLAYER_WORK *w )
{
	if( Sys->timer3 ){
		w->routine_0 = 99 ;
		w->disp_flag = 0 ;
		return 1 ;
	}
	return 0 ;
}

/* shown until the page is left */
static void opt_obj_0( PLAYER_WORK *w )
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

/* a model played through its type frames, sub_type each, from model rate_x (of the first scene, with dir) */
static void opt_obj_1( PLAYER_WORK *w )
{
	static Sint16 opt_anim_tbl[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 } ;
	Sint16 no ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->timer1 = w->sub_type * w->type ;
		w->timer0 = 0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( ++ w->timer0 >= w->timer1 ) w->timer0 = 0 ;
		no = key_get( opt_anim_tbl, w->timer1, w->timer0, w->type ) ;
		no += ( Sint16 )w->rate_x ;
		if( w->dir ){
			w->obj_no = no ;
			w->obj = common_head->obj[no] ;
		} else {
			w->obj_no = no ;
			w->obj = scene_head->obj[no] ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the game settings' cursor */
static void opt_obj_2( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->type = Sys->timer2 ;
		w->pos.y = -( Sys->timer2 * 80.5f ) ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( w->type == Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->pos.y = -( Sys->timer2 * 80.5f ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the game settings' mark spun in beside the cursor, then turning */
static void op_model_003( PLAYER_WORK *w )
{
	static Float pos_y[13] = {
		430.0f, 354.0f, 278.6f, 202.6f, 126.8f, 51.0f, -24.5f, -100.0f, -176.0f, -251.5f, -327.0f, -403.0f,
		-478.5f,
	} ;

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
		w->spd.x = -750.0f ;
		w->spd.y = 426.0f ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.x = -750.0f ;
			w->pos.z = -880.0f ;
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
		w->pos.y = pos_y[Sys->timer2] ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a game setting's name (dir), lit under the cursor */
static void opt_obj_4_col( PLAYER_WORK *w )
{
	if( w->dir == Sys->timer2 ) w->col = menu_col_tbl[7] ;
	else w->col = menu_col_tbl[5] ;
}

static void op_model_004( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->type = Sys->timer2 ;
		opt_obj_4_col( w ) ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( w->type == Sys->timer2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->timer2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		opt_obj_4_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a game setting's value (type of setting dir): flashing when it is set and under the cursor,
   lit under the cursor, marked when set */
static void opt_obj_5_col( PLAYER_WORK *w )
{
	if( w->dir == Sys->timer2 ){
		if( w->type == opt_game_w[Sys->timer2] ) obj_col_blink( w ) ;
		else w->col = menu_col_tbl[7] ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	} else {
		if( w->type == opt_game_w[w->dir] ) w->col = menu_col_tbl[8] ;
		else w->col = menu_col_tbl[5] ;
		w->scale.x = 1.0f ;
		w->scale.y = 1.0f ;
	}
}

static void op_model_005( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->sub_type = Sys->timer2 ;
		w->routine_1 = 0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( w->sub_type != ( Uint8 )Sys->timer2 ){
			w->routine_0 ++ ;
			w->timer0 = 6 ;
			w->sub_type = Sys->timer2 ;
			break ;
		}
		opt_obj_5_col( w ) ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		w->routine_1 = 0 ;
		opt_obj_5_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a page's name (dir) in the menu of pages, lit under the cursor */
static void opt_obj_6_col( PLAYER_WORK *w )
{
	if( w->dir == Sys->routine_2 ) w->col = menu_col_tbl[7] ;
	else w->col = menu_col_tbl[5] ;
}

static void op_model_006( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->type = Sys->routine_2 ;
		opt_obj_6_col( w ) ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( w->type == Sys->routine_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->routine_2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 > 0 ) break ;
		w->routine_0 = 1 ;
		opt_obj_6_col( w ) ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu of pages' cursor */
static void op_model_007( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->disp_flag = 1 ;
		w->type = Sys->routine_2 ;
		w->pos.y = -( Sys->routine_2 * 122 ) ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		if( w->type == Sys->routine_2 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 6 ;
		w->type = Sys->routine_2 ;
		break ;
	case 2:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 = 1 ;
			w->pos.y = -( Sys->routine_2 * 122 ) ;
		}
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* the menu of pages' mark spun in beside the cursor, then turning */
static void op_model_008( PLAYER_WORK *w )
{
	static VEC2 pos_xy[8] = {
		{ -420.0f, 390.0f }, { -610.0f, 276.0f }, { -460.0f, 162.0f }, { -480.0f, 48.0f },
		{ -420.0f, -68.0f }, { -300.0f, -180.0f }, { -440.0f, -296.0f }, { -220.0f, -410.0f },
	} ;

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
		w->spd.x = pos_xy[Sys->routine_2].x ;
		w->spd.y = pos_xy[Sys->routine_2].y ;
		w->spd.z = -880.0f ;
		w->spd.x = ( w->spd.x - w->pos.x ) / w->timer0 ;
		w->spd.y = ( w->spd.y - w->pos.y ) / w->timer0 ;
		w->spd.z = ( w->spd.z - w->pos.z ) / w->timer0 ;
	case 1:
		if( opt_obj_end_ck( w ) ) break ;
		w->timer0 -- ;
		if( w->timer0 <= 0 ){
			w->routine_0 ++ ;
			w->rot.x = w->rot.y = 0.0f ;
			w->timer1 = 0 ;
			w->pos.z = -880.0f ;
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
		w->pos.x = pos_xy[Sys->routine_2].x ;
		w->pos.y = pos_xy[Sys->routine_2].y ;
		break ;
	case 99:
		Push_work( w ) ;
		break ;
	}
}

/* a page's screen: its works, and the select's background */
void option_set_common( void )
{
	option_set_common_sub() ;
	sel_item00_set() ;
}

/* the pieces every page has */
void option_set_common_sub( void )
{
	/* the model and the colour */
	static struct {
		Sint32	model;
		Sint8	col;
	} obj_tbl[3] = { { 2, 0 }, { 3, 4 }, { 4, 0 } } ;
	PLAYER_WORK *w ;
	int i ;

	for( i = 0 ; i < sizeof( obj_tbl ) / sizeof( obj_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_obj_main ;
		w->obj_flag = OBJ_POS ;
		w->disp_flag = 0 ;
		w->rate_x = obj_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->sub_no = 0 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[obj_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->obj_flag |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->dir = 0 ;
	}
}

/* a page's see-through panel */
void option_bg_set( Sint32 model )
{
	PLAYER_WORK *w ;

	if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
	w->work_func = opt_obj_main ;
	w->obj_flag = OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
	w->disp_flag = 0 ;
	w->rate_x = model ;
	w->obj_no = w->rate_x ;
	w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
	w->sub_no = 0 ;
	w->pos = menu_vec_tbl[2] ;
	w->rot = menu_vec_tbl[1] ;
	w->col = menu_col_tbl[3] ;
	w->timer1 = w->timer0 = 0 ;
}

/* the game settings' page: the cursor and its mark, the settings' names and their values (the
   eleventh setting's once opened) */
void option_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} game_tbl[2] = { { 0, 2, 1 }, { 1, 3, 2 } } ;
	/* the names: the model and the setting */
	static struct {
		Sint32	model;
		Sint8	no;
	} game_name_tbl[19] = {
		{ 5, 0 }, { 6, 0 }, { 15, 0 }, { 16, 1 }, { 21, 2 }, { 25, 3 }, { 29, 4 }, { 30, 4 }, { 35, 4 },
		{ 36, 5 }, { 37, 5 }, { 43, 5 }, { 44, 6 }, { 47, 7 }, { 50, 8 }, { 53, 9 }, { 59, 11 },
		{ 60, 12 }, { 56, 10 },
	} ;
	/* the values: the model, the value and the setting */
	static struct {
		Sint32	model;
		Sint8	val;
		Sint8	no;
	} game_val_tbl[37] = {
		{ 7, 0, 0 }, { 8, 1, 0 }, { 9, 2, 0 }, { 10, 3, 0 }, { 11, 4, 0 }, { 12, 5, 0 }, { 13, 6, 0 },
		{ 14, 7, 0 }, { 17, 0, 1 }, { 18, 1, 1 }, { 19, 2, 1 }, { 20, 3, 1 }, { 22, 0, 2 }, { 23, 1, 2 },
		{ 24, 2, 2 }, { 26, 0, 3 }, { 27, 1, 3 }, { 28, 2, 3 }, { 31, 0, 4 }, { 32, 1, 4 }, { 33, 2, 4 },
		{ 34, 3, 4 }, { 38, 0, 5 }, { 39, 1, 5 }, { 40, 2, 5 }, { 41, 3, 5 }, { 42, 4, 5 }, { 45, 0, 6 },
		{ 46, 1, 6 }, { 48, 0, 7 }, { 49, 1, 7 }, { 51, 0, 8 }, { 52, 1, 8 }, { 54, 0, 9 }, { 55, 1, 9 },
		{ 57, 0, 10 }, { 58, 1, 10 },
	} ;
	PLAYER_WORK *w ;
	int i, n ;

	for( i = 0 ; i < sizeof( game_tbl ) / sizeof( game_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_obj_main ;
		w->obj_flag = OBJ_POS ;
		w->disp_flag = 0 ;
		w->rate_x = game_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->sub_no = game_tbl[i].kind ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[game_tbl[i].col] ;
		if( w->col.r != 1.0f || w->col.g != 1.0f || w->col.b != 1.0f ) w->obj_flag |= OBJ_FADE ;
		if( w->col.a != 1.0f ) w->obj_flag |= OBJ_TRNSL ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->dir = 0 ;
	}
	n = 19 ;
	if( !OPTION_OPEN( edit_open ) ) n -- ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = game_name_tbl[i].model ;
		w->dir = game_name_tbl[i].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->sub_no = 4 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( w->dir == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	n = 37 ;
	if( !OPTION_OPEN( edit_open ) ) n = 35 ;
	for( i = 0 ; i < n ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = game_val_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->type = game_val_tbl[i].val ;
		w->dir = game_val_tbl[i].no ;
		w->sub_no = 5 ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		if( w->dir == 0 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 61 ) ;
}

/* the menu of pages: the cursor and its mark, and the pages' names (the sixth's once opened) */
void op_menu_set00( void )
{
	/* the model, the kind and the colour */
	static struct {
		Sint32	model;
		Sint8	kind;
		Sint8	col;
	} sel_tbl[2] = { { 0, 7, 1 }, { 1, 8, 2 } } ;
	/* the names: the model and the page */
	static struct {
		Sint32	model;
		Sint8	no;
	} sel_name_tbl[8] = {
		{ 5, 0 }, { 7, 1 }, { 8, 2 }, { 9, 3 }, { 10, 4 }, { 11, 5 }, { 12, 7 }, { 6, 6 },
	} ;
	PLAYER_WORK *w ;
	int i, j, n ;

	for( i = 0 ; i < sizeof( sel_tbl ) / sizeof( sel_tbl[0] ) ; i ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_obj_main ;
		w->disp_flag = 0 ;
		w->rate_x = sel_tbl[i].model ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->sub_no = sel_tbl[i].kind ;
		w->pos = menu_vec_tbl[0] ;
		w->rot = menu_vec_tbl[1] ;
		w->col = menu_col_tbl[sel_tbl[i].col] ;
		w->obj_flag |= OBJ_POS | OBJ_FADE ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
		w->dir = 0 ;
	}
	n = 8 ;
	if( !OPTION_OPEN( side_open ) ) n -- ;
	for( j = 0 ; j < n ; j ++ ){
		if( ( w = Pull_work( 0, 3, 0 ) ) == 0 ) return ;
		w->work_func = opt_obj_main ;
		w->obj_flag = OBJ_POS | OBJ_FADE ;
		w->disp_flag = 0 ;
		w->rate_x = sel_name_tbl[j].model ;
		w->dir = sel_name_tbl[j].no ;
		w->obj_no = w->rate_x ;
		w->obj = scene_head->obj[( Sint16 )w->rate_x] ;
		w->sub_no = 6 ;
		w->pos = menu_vec_tbl[0] ;
		if( w->rate_x == 6 ) w->pos.y = -2.0f ;
		w->rot = menu_vec_tbl[1] ;
		if( w->dir == Sys->routine_2 ) w->col = menu_col_tbl[7] ;
		else w->col = menu_col_tbl[5] ;
		w->timer0 = 0 ;
		w->timer1 = 0 ;
	}
	option_bg_set( 13 ) ;
}

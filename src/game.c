/* Task 2, the game: its set-up and its scenes, and the computer's teams. */
#include "player.h"
#include "scr.h"
#include "key.h"

extern void *memset( void *s, int c, unsigned long n ) ;
#ifdef TARGET_DC
extern int soft_reset_ck( int game ) ;
extern void pause_init( void ) ;
extern void EasySelectMainMove( void ) ;	/* the home modes' select */
extern void replay_conf_set( void ) ;	/* the match's settings from the replay's */
#endif

static void game_root_init( void ) ;
static void game_root_main( void ) ;
static void game_start( void ) ;
static void game_select( void ) ;
static void game_main( void ) ;
static void continue_main( void ) ;
static void game_over_main( void ) ;
static void ending_main( void ) ;
static void game_exit( void ) ;
static void make_enemy_tbl( void ) ;
static void make_enemy_tbl_sub( PLAYER_WORK *pl ) ;
static Sint8 com_member_ck( Sint8 no, Sint8 side, Sint8 kind ) ;

/****************************************************************/
/*			Task 2: the game									*/
/****************************************************************/
void task_game( void )
{
	static void ( *game_jmp[] )( void ) = {
		game_root_init,
		game_root_main,
	} ;

	entry_main() ;
#ifdef TARGET_DC
	if( !pause_work.pause_flag ) sw_set() ;
	if( !soft_reset_ck( 1 ) ) game_jmp[Sys->task_step]() ;
#else
	sw_set() ;
	game_jmp[Sys->task_step]() ;
	test_sw_ck() ;
#endif
}

/*==============================================================*/
/*			The game's set-up									*/
/*==============================================================*/
static void game_root_init( void )
{
	int i ;

#ifdef TARGET_DC
	unk_8C29B8E0 = 0 ;
#endif
	Sys->task_step ++ ;
	Sys->entry_stop = 1 ;
	Sys->attract_load = 0 ;
	load_init() ;
	memset( &sys_work.stage_cnt, 0, SYS_HALF ) ;
	Work_init_all() ;
	Sys->disp_line = 8 ;
#ifdef TARGET_DC
	if( Sys->cable_type == 1 ) Sys->disp_line = 20 ;
#endif
	Sys->new_side = Sys->entry_side ;
	Sys->demo_no = 0 ;
	Sys->rank_kind = 0 ;
#ifdef CVS2_REV2
	Sys->rank_turn = 0 ;
#endif
	match_conf_set() ;
	Palette_Init() ;
	Texture_Init() ;
	back_color_set( 0 ) ;
	sdStreamStopN() ;
#ifdef CVS2_REV2
	sound_all_off() ;
#endif
	Player_work_init( 0 ) ;
	Player_work_init( 1 ) ;
	if( Sys->entry_side & 1 ) BossModeCk( &pl_work[0] ) ;
	if( Sys->entry_side & 2 ) BossModeCk( &pl_work[1] ) ;
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_TRAINING ) Sys->no_death_flag = 1 ;
#endif
	for( i = 0 ; i < 2 ; i ++ ){
		pl_work[i].route_no = Rnd() & 7 ;
		pl_work[i].unk_53d = Rnd() & 7 ;
		pl_work[i].com_team_no = Rnd() & 7 ;
		if( Sys->entry_side & ( 1 << i ) ) to_game_init( &pl_work[i] ) ;
	}
	make_enemy_tbl() ;
	nando_init() ;
#ifdef TARGET_DC
	if( Sys->home_mode != HOME_ARCADE ) Sys->home_select = 1 ;
#endif
}

/*==============================================================*/
/*			The game's scenes									*/
/*==============================================================*/
static void game_root_main( void )
{
	static void ( *game_move_jmp[] )( void ) = {
		game_start,
		game_select,
		game_main,
		continue_main,
		ending_main,
		game_over_main,
		game_exit,
	} ;

	game_move_jmp[Sys->scene_no]() ;
}

/*==============================================================*/
static void game_start( void )
{
	Sys->scene_no = 1 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->entry_stop = 1 ;
	Sys->name_stop = 0 ;
	Sys->pl_stop = 0 ;
	Sys->finish_timer = 0 ;
	Sys->join_flag = 0 ;
	Sys->join_step = 0 ;
	Sys->surv_time = 0 ;
	Sys->boss_flag = 0 ;
	Sys->code_flag = 0 ;
	stage_no = 0 ;
	pl_work[0].team_order[0] = 0 ;
	pl_work[0].team_order[1] = 1 ;
	pl_work[0].team_order[2] = 2 ;
	pl_work[0].team_order[3] = -1 ;
	pl_work[1].team_order[0] = 0 ;
	pl_work[1].team_order[1] = 1 ;
	pl_work[1].team_order[2] = 2 ;
	pl_work[1].team_order[3] = -1 ;
#ifdef CVS2_REV2
	Work_init_all() ;
#endif
	Palette_Init() ;
	Texture_Init() ;
#ifdef TARGET_DC
	Sys->no_pause = 0 ;
	if( Sys->home_mode == HOME_NETWORK ) Sys->no_pause = 1 ;
	pause_init() ;
	if( Sys->home_mode == HOME_TRAINING ) stage_no = 10 ;
	if( Sys->home_mode == HOME_REPLAY ){
		/* a replay: straight to the fight, with its sides and settings */
		Sys->scene_no = 2 ;
		replay_conf_set() ;
		Sys->entry_stop = 1 ;
		pl_work[0].pl_index = 0 ;
		pl_work[0].side_bit = 1 ;
		pl_work[1].pl_index = 1 ;
		pl_work[1].side_bit = 2 ;
		Sys->new_side = 0 ;
		scene_file_load( SCENE_STAGE ) ;
		scene_file_load( SCENE_EFFECT ) ;
		scene_file_load( SCENE_FIGHT_1 ) ;
		scene_file_load( SCENE_FIGHT_2 ) ;
		scene_file_load( SCENE_VS ) ;
		load_player_face( 3 ) ;
	}
	if( Sys->home_mode == HOME_ARCADE ) Sys->cpu_difficulty = Sys->difficulty ;
#else
	Sys->cpu_difficulty = Sys->difficulty ;
#endif
	nando_init() ;
	back_color_set( 0 ) ;
}

/*==============================================================*/
static void game_select( void )
{
#ifdef TARGET_DC
	if( Sys->home_select ) EasySelectMainMove() ;
	else task_select() ;
#else
	task_select() ;
#endif
}

/*==============================================================*/
static void game_main( void )
{
	GameMainMove() ;
}

/*==============================================================*/
static void continue_main( void )
{
	ContinueMainMove() ;
}

/*==============================================================*/
static void game_over_main( void )
{
	GameoverMainMove() ;
}

/*==============================================================*/
static void ending_main( void )
{
	EndingMainMove() ;
}

/*==============================================================*/
/*			Back to the attract									*/
/*==============================================================*/
static void game_exit( void )
{
	Sys->play_mode = PLAY_DEMO ;
	Sys->task_no = 1 ;
	Sys->task_step = 0 ;
	Sys->scene_no = 0 ;
	Sys->routine_0 = 0 ;
	Sys->routine_1 = 0 ;
	Sys->routine_2 = 0 ;
	Sys->routine_3 = 0 ;
	Sys->exit_flag = 0 ;
	Sys->timer0 = 0 ;
	Sys->timer1 = 0 ;
	Sys->timer2 = 0 ;
	Sys->timer3 = 0 ;
#ifdef CVS2_REV2
	Sys->attract_load = 0 ;
#endif
	Work_init_all() ;
	back_color_set( 0 ) ;
}

/*==============================================================*/
/*			The computer's teams for both sides					*/
/*==============================================================*/
static void make_enemy_tbl( void )
{
	make_enemy_tbl_sub( &pl_work[0] ) ;
	make_enemy_tbl_sub( &pl_work[1] ) ;
}

/*==============================================================*/
/*			A side's computer teams: the members of each, 64	*/
/*			for one still to pick, and their grooves			*/
/*==============================================================*/
static void make_enemy_tbl_sub( PLAYER_WORK *pl )
{
	/* the characters the computer's teams are drawn from: members, and the last of a team */
	static Sint8 com_member_tbl[40] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0b, 0x0c, 0x0e, 0x10, 0x11, 0x12,
		0x13, 0x14, 0x15, 0x17, 0x18, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
		0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2f,
	} ;
	static Sint8 com_boss_tbl[40] = {
		0x0f, 0x1f, 0x0d, 0x19, 0x16, 0x0a, 0x2d, 0x2e, 0x0f, 0x19, 0x16, 0x0a, 0x2d, 0x16, 0x0a, 0x2d,
		0x1f, 0x0d, 0x0a, 0x16, 0x2e, 0x0a, 0x16, 0x2e, 0x0d, 0x19, 0x1f, 0x0a, 0x2d, 0x1f, 0x0a, 0x2d,
		0x19, 0x0f, 0x0a, 0x16, 0x2e, 0x0a, 0x16, 0x2e,
	} ;

	int i, j ;
	int no ;

	for( i = 0 ; i < 15 ; i ++ ){
		com_team[pl->pl_index][i] = com_team_tbl[pl->com_team_no * 15 + i] ;
		com_code_team[pl->pl_index][i] = com_team_tbl[pl->com_team_no * 15 + i] ;
	}
	if( Sys->battle_type == BATTLE_3ON3 ){
		for( i = 0 ; i < 15 ; i ++ ) com_code_team[pl->pl_index][i] = 64 ;
		for( i = 0 ; i < 5 ; i ++ ){
			for( j = 0 ; j < 3 ; j ++ ){
				if( com_code_team[pl->pl_index][i * 3 + j] != -1 ){
					if( j == 2 ){
						if( i == 4 ){
							no = ( pl->com_team_no & 1 ) ? PL_SHIN_GOUKI : PL_GOD_RUGAL ;
						}
						else no = com_boss_tbl[Rnd() % 6] ;
					}
					else no = com_member_tbl[Rnd() % 40] ;
					com_code_team[pl->pl_index][i * 3 + j] = no ;
				}
			}
		}
	}
	else {
		for( i = 0 ; i < 15 ; i ++ ){
			if( i % 3 ) com_code_team[pl->pl_index][i] = -1 ;
			else com_code_team[pl->pl_index][i] = 64 ;
		}
		com_code_team[pl->pl_index][12] = ( pl->com_team_no & 1 ) ? PL_GOD_RUGAL : PL_SHIN_GOUKI ;
		for( i = 0 ; i < 12 ; i ++ ){
			if( com_code_team[pl->pl_index][i] != -1 ){
				do {
					no = com_boss_tbl[Rnd() % 6] ;
				} while( ( no = com_member_ck( no, pl->pl_index, 1 ) ) < 0 ) ;
				com_code_team[pl->pl_index][i] = no ;
			}
		}
	}
	if( Sys->battle_type == BATTLE_RATIO ){
		for( i = 0 ; i < 15 ; i ++ ){
			if( com_team[pl->pl_index][i] != -1 ) com_team[pl->pl_index][i] = 64 ;
		}
	}
	else if( Sys->battle_type == BATTLE_SINGLE ){
		for( i = 0 ; i < 15 ; i ++ ){
			if( i % 3 ) com_team[pl->pl_index][i] = -1 ;
			else com_team[pl->pl_index][i] = 64 ;
		}
	}
	else {
		for( i = 0 ; i < 15 ; i ++ ) com_team[pl->pl_index][i] = 64 ;
	}
	for( i = 0 ; i < 15 ; i ++ ){
		if( com_team[pl->pl_index][i] != -1 ){
			do {
				no = com_member_tbl[Rnd() % 40] ;
				no = com_member_ck( no, pl->pl_index, 0 ) ;
			} while( no < 0 ) ;
			com_team[pl->pl_index][i] = no ;
		}
	}
	for( i = 0 ; i < 5 ; i ++ ) com_groove[pl->pl_index][i] = Rnd() % 6 ;
	for( i = 0 ; i < 5 ; i ++ ) com_code_groove[pl->pl_index][i] = Rnd() % 6 ;
}

/*==============================================================*/
/*			no, or -1 if a side's teams already have it			*/
/*==============================================================*/
static Sint8 com_member_ck( Sint8 no, Sint8 side, Sint8 kind )
{
	int i ;

	for( i = 0 ; i < 15 ; i ++ ){
		if( !kind ){
			if( com_team[side][i] == no ) return -1 ;
		}
		else if( com_code_team[side][i] == no ) return -1 ;
	}
	return no ;
}

/****************************************************************/
/*			Medium punch and kick held alone as a side starts,	*/
/*			where Sys->pass_open is 3 (on the Dreamcast, light and	*/
/*			medium punch, where the secret is open, in the		*/
/*			arcade mode)										*/
/****************************************************************/
void BossModeCk( PLAYER_WORK *pl )
{
#ifdef TARGET_DC
	if( OPTION_OPEN( code_open ) ){
		if( ( sw_work[pl->pl_index].now & KEY_BUTTON ) == ( KEY_LP | KEY_MP ) ) pl->code_flag = 1 ;
	}
	if( Sys->home_mode != HOME_ARCADE ) pl->code_flag = 0 ;
#else
	if( Sys->pass_open == 3 ){
		if( ( sw_work[pl->pl_index].now & KEY_BUTTON ) == ( KEY_MP | KEY_MK ) ) pl->code_flag = 1 ;
	}
#endif
}

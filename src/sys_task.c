/* The system's work set up, and its frame: the system task Sys->r_no_0 picks, unless it is held
   this frame, then the palettes and the font. */
#include "system.h"
#include "work.h"
#include "scr.h"

extern void *memset( void *s, int c, unsigned long n ) ;
#ifdef TARGET_DC
extern void MainMenu( void ) ;
#endif

static void sys_task( void ) ;

/****************************************************************/
/*			Sys cleared, and the system's work started			*/
/****************************************************************/
void System_Init( void )
{
	Sys = &SystemWork ;
	memset( &SystemWork, 0, SYS_HALF ) ;
	Sys->game_status = PLAY_INIT ;
	Sys->monitor_31k = 0 ;
	Sys->monitor_type = 1 ;
	Sys->next_demo_no = 0 ;
#ifdef TARGET_DC
	Sys->back_load_flag = 1 ;
#else
	Sys->back_load_flag = 0 ;
#endif
#ifdef CVS2_REV2
	memset( patch_buf, 0, sizeof( patch_buf ) ) ;
#endif
	Pal_timer = 6 ;
	Pal_flag = 0 ;
	Pal_turbo = 0 ;
	SystemSleep = 3 ;
	Debug_type = 0 ;
	Debug_in = 0 ;
	stage_type = 0 ;
	fog_type = 0 ;
	reload_flag = 0 ;
	FontON = 0 ;
	Sys->unk_23 = 0 ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	light_set( 0 ) ;
	fog_init( 0 ) ;
	softdip_init() ;
	Sys->test_test_flag = 0 ;
	Rank_work_init() ;
	Work_init_all_all() ;
}

/****************************************************************/
/*			The system's frame									*/
/****************************************************************/
void System_Main( void )
{
	if( !Sys->stop_flag ) sys_task() ;
	Sys->stop_flag = 0 ;
	col_send() ;
	if( FontON ) font_tex_send() ;
}

/*==============================================================*/
static void sys_task( void )
{
	static void ( *sys_task_jmp[] )( void ) = {
		task_init,
		MainDemo,
		MainGame,
#ifdef TARGET_DC
		MainMenu,
#else
		test_mode_jump,
#endif
	} ;

#ifdef CVS2_REV2
	GameTransReset() ;
	if( !SystemSleep ){
#else
	if( !SystemSleep ){
		GameTransReset() ;
#endif
		sys_task_jmp[Sys->r_no_0]() ;
		screen_move() ;
	}
	vib_move() ;
}

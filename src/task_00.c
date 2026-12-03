/* Task 0, the start. */
#include "system.h"
#include "work.h"

static void task_init_rnd( void ) ;
static void task_init_end( void ) ;

/****************************************************************/
/*			Task 0: the start									*/
/****************************************************************/
void task_init( void )
{
	static void ( *task_00_jmp[] )( void ) = {
		task_init_rnd,
		task_init_end,
	} ;

	task_00_jmp[Sys->r_no_1]() ;
}

/*==============================================================*/
static void task_init_rnd( void )
{
	Sys->r_no_1 ++ ;
	RndInit() ;
}

/*==============================================================*/
static void task_init_end( void )
{
	Sys->game_status = PLAY_DEMO ;
	Sys->r_no_0 = 1 ;
	Sys->r_no_1 = 0 ;
	Sys->r_no_2 = 0 ;
}

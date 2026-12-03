/* The test program's main(): the set-up, then the test menus once each vertical blank. */
#include "work.h"
#include "test.h"

extern void *memset( void *s, int c, unsigned long n ) ;

/****************************************************************/
void main( void )
{
	system_init( 1 ) ;
	Sys = &SystemWork ;
	memset( Sys, 0, SYS_HALF ) ;
	while( 1 ){
		CS_key_repeat( &Psw[0] ) ;
		CS_key_repeat( &Psw[1] ) ;
		book_coin_ck() ;
		if( !SystemSleep ) test_main() ;
		nlWaitVSync() ;
	}
}

/*==============================================================*/
/*			The vertical blank interrupt's routine				*/
/*==============================================================*/
Sint32 vblank_func( void )
{
	vsync_flag = 1 ;
	return 0 ;
}

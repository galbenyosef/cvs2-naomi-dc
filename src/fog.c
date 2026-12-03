/* The fog: a table that fades the far polygons into a colour, made from fog_work and sent in the
   vertical blank. */
#include "system.h"
#include "nl.h"
#include "scr.h"
#include "work.h"

/****************************************************************/
/*			The fog table, its density and its colour			*/
/****************************************************************/
void fog_table_set( void )
{
	Sint32 i ;

	i = 0 ;
	while( i < fog_work.fogi ){
		fog_work.fog[i] = 1.0f - ( Float )i / fog_work.fogi ;
		i ++ ;
	}
	for( ; i < FOG_TABLE ; i ++ ) fog_work.fog[i] = 0.0f ;
	nlFogDensityF( fog_work.fdensity ) ;
	nlFogTableColor( fog_work.fcol ) ;
}

/****************************************************************/
/*			Send the table, or turn the fog off					*/
/****************************************************************/
void fog_disp( void )
{
	if( fog_work.scrn_flag ) nlFogTableSet( fog_work.fog ) ;
	else nlFogTableOff() ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "fog.c" End of File	*/

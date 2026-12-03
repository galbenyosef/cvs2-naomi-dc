/* Each stage's light. */
#include "system.h"
#include "work.h"
#include "scr.h"

/* each light's direction, its colour and the ambient colour */
VEC3 light_dir_tbl[6] = {
	{ 0.0f, 1.0f, 1.0f },
	{ 0.0f, 1.0f, 1.0f },
	{ 12.75f, 9.75f, 0.5f },
	{ -0.5f, 6.0f, 3.0f },
	{ -0.5f, 2.5f, 2.0f },
	{ 0.0f, 1.0f, 1.0f },
} ;
NLCOLOR light_dif_tbl[6] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.85f, 0.9f, 0.95f },
	{ 1.0f, 1.0f, 0.9f, 0.5f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
} ;
NLCOLOR light_amb_tbl[6] = {
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.8f, 0.8f, 0.8f },
	{ 1.0f, 0.4f, 0.57f, 0.53f },
	{ 1.0f, 0.5f, 0.6f, 0.4f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
} ;

/****************************************************************/
/*			The stage's light									*/
/****************************************************************/
void light_set_stage( void )
{
	int no ;

	no = 0 ;
	if( stage_type == 2 ) no = 2 ;
	if( stage_type == 4 ){
		if( Sys->round == 0 ) no = 3 ;
		if( Sys->round >= 1 ) no = 4 ;
	}
	if( stage_type == 7 ){
		if( Sys->round >= 2 ) no = 5 ;
	}
	light_set( no ) ;
}

/****************************************************************/
/*			Does nothing										*/
/****************************************************************/
void stg_dummy( void )
{
}

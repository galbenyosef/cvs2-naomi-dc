/* The home game's mode menu: the window its warnings are written in. */
#include "dc.h"

extern void win_box_disp( NLVERTEX01 *vt ) ;

void spr_window_set( VEC3 pos, VEC2 cen ) ;

/* a black window from pos, as far again past cen, in a white frame two dots wide */
void spr_window_set( VEC3 pos, VEC2 cen )
{
	NLVERTEX01 vt[2] ;

	vt[0].x = pos.x ;
	vt[0].y = pos.y ;
	vt[1].x = pos.x + ( cen.x - pos.x ) * 2.0f ;
	vt[1].y = pos.y + ( cen.y - pos.y ) * 2.0f ;
	vt[0].z = vt[1].z = pos.z + 0.01f ;
	vt[0].col = vt[1].col = 0xff000000 ;
	win_box_disp( vt ) ;
	vt[0].x = pos.x + -2.0f ;
	vt[0].y = pos.y + -2.0f ;
	vt[1].x = vt[0].x + ( cen.x - vt[0].x ) * 2.0f ;
	vt[1].y = vt[0].y + ( cen.y - vt[0].y ) * 2.0f ;
	vt[0].z = vt[1].z = pos.z + 0.02f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	win_box_disp( vt ) ;
}

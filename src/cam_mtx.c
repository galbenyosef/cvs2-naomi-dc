/* The projection and view matrices: from one of the cameras, from a fixed camera, or the 2D
   screen's. */
#include "system.h"
#include "nl.h"
#include "scr.h"
#include "work.h"

/****************************************************************/
/*			The projection and camera no's view					*/
/****************************************************************/
void cam_matrix_set( int no )
{
	CAM_WORK *cam ;
	VEC3 eye ;
	VEC3 obj ;

	cam = &cam_w[no] ;
	eye.x = cam->pos.x ;
	eye.y = cam->pos.y ;
	eye.z = cam->pos.z ;
	obj.x = cam->tar.x ;
	obj.y = cam->tar.y ;
	obj.z = cam->tar.z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, cam->shift_y ) ;
	nlPerspectiveX( DEG_ANG( cam->ang ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, cam->roll ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The same										*/
/****************************************************************/
void cam_matrix_set2( int no )
{
	CAM_WORK *cam ;
	VEC3 eye ;
	VEC3 obj ;

	cam = &cam_w[no] ;
	eye.x = cam->pos.x ;
	eye.y = cam->pos.y ;
	eye.z = cam->pos.z ;
	obj.x = cam->tar.x ;
	obj.y = cam->tar.y ;
	obj.z = cam->tar.z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, cam->shift_y ) ;
	nlPerspectiveX( DEG_ANG( cam->ang ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, cam->roll ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The same, with the projection not shifted			*/
/****************************************************************/
void cam_matrix_set3( int no )
{
	CAM_WORK *cam ;
	VEC3 eye ;
	VEC3 obj ;

	cam = &cam_w[no] ;
	eye.x = cam->pos.x ;
	eye.y = cam->pos.y ;
	eye.z = cam->pos.z ;
	obj.x = cam->tar.x ;
	obj.y = cam->tar.y ;
	obj.z = cam->tar.z ;
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( DEG_ANG( cam->ang ), 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlLookAt( &eye, &obj, cam->roll ) ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			0: a fixed camera 860 in front of the origin;		*/
/*			else the 2D screen's quarter-turn projection		*/
/****************************************************************/
void scr_fix_matrix_set( int mode )
{
	VEC3 eye ;
	VEC3 obj ;

	if( !mode ){
		eye.x = 0.0f ;
		eye.y = 0.0f ;
		eye.z = 860.0f ;
		obj.x = 0.0f ;
		obj.y = 0.0f ;
		obj.z = 0.0f ;
		nlMatrixMode( 3 ) ;
		nlUnitMatrix() ;
		nlShiftPerspective( 0.0f, 0.0f ) ;
		nlPerspectiveX( 0x1d28, 1.3333334f, 0.1f, 12000.0f ) ;
		nlMatrixMode( 2 ) ;
		nlUnitMatrix() ;
		nlLookAt( &eye, &obj, 0 ) ;
		nlMatrixMode( 1 ) ;
	} else {
		nlMatrixMode( 3 ) ;
		nlUnitMatrix() ;
		nlShiftPerspective( 0.0f, 0.0f ) ;
		nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
		nlMatrixMode( 2 ) ;
		nlUnitMatrix() ;
		nlMatrixMode( 1 ) ;
	}
}

/****************************************************************/
/*			A projection of a quarter turn, with no view		*/
/****************************************************************/
void scr_2d_matrix_set( void )
{
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlMatrixMode( 1 ) ;
}

/****************************************************************/
/*			The same										*/
/****************************************************************/
void scr_2d_matrix_set2( void )
{
	nlMatrixMode( 3 ) ;
	nlUnitMatrix() ;
	nlShiftPerspective( 0.0f, 0.0f ) ;
	nlPerspectiveX( 0x4000, 1.3333334f, 0.1f, 12000.0f ) ;
	nlMatrixMode( 2 ) ;
	nlUnitMatrix() ;
	nlMatrixMode( 1 ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "cam_mtx.c" End of File	*/

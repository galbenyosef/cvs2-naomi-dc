/* The 2D pieces: a work's sprite from its parts, boxes over the screen in a work's colour, and boxes,
   frames and sprites placed by two corners. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "pl_work.h"

#ifdef CVS2_REV2
#define ABS( a )	( ( a ) < 0.0f ? -( a ) : ( a ) )
#endif

/****************************************************************/
/*			Draw a work's sprite, part by part					*/
/****************************************************************/
void spr_tbl_disp( PLAYER_WORK *w )
{
	NLsprarg spr ;
	SPR_TBL *tbl ;
	SPR_PART *p ;
	Uint16 cnt ;
	Float x0, y0, size, ox, oy ;

	nlSetCommonTextureOffset( 0 ) ;
	tbl = &spr_tbl[w->obj_no] ;
	p = tbl->part ;
	cnt = tbl->cnt ;
#ifdef TARGET_DC
	x0 = tbl->x + w->pos.x + CS_Adjust_X ;
	y0 = tbl->y + w->pos.y + CS_Adjust_Y ;
#else
	x0 = tbl->x + w->pos.x ;
	y0 = tbl->y + w->pos.y ;
#endif
	size = 256.0f ;
	if( ( p->attr & 0xc000 ) == 0x8000 ) size = 128.0f ;
	for( ; cnt ; p ++, cnt -- ){
		spr.u0 = p->u / size ;
		spr.v0 = p->v / size ;
		spr.u1 = ( ( Float )p->u + p->w ) / size ;
		spr.v1 = ( ( Float )p->v + p->h ) / size ;
		if( w->draw_type & OBJ_SCALE ){
			spr.zm_x = w->scale.x * ( ( Float )p->dw / p->w ) * ( p->w / size ) ;
			spr.zm_y = w->scale.y * ( ( Float )p->dh / p->h ) * ( p->h / size ) ;
			ox = p->x * w->scale.x ;
			oy = p->y * w->scale.y ;
		} else {
			spr.zm_x = ( ( Float )p->dw / p->w ) * ( p->w / size ) ;
			spr.zm_y = ( ( Float )p->dh / p->h ) * ( p->h / size ) ;
			ox = p->x ;
			oy = p->y ;
		}
		spr.sprno = p->no ;
		spr.x = x0 + ox ;
		spr.y = y0 + oy ;
		spr.z = w->pos.z + ( p->attr & 0x7fff ) ;
		spr.ang = ( w->draw_type & OBJ_ROT_Z ) ? DEG_ANG( w->rot.z ) : 0 ;
		spr.trnsl = ( w->draw_type & OBJ_TRNSL ) ? w->col.a : 1.0f ;
		spr.listType = -1 ;
		spr.attr = 5 ;
		spr.base_color = 0 ;
		spr.offset_color = 0 ;
		nlSprPut( &spr ) ;
	}
}

/****************************************************************/
/*			A box over the screen at a work's depth, in its		*/
/*			alpha and fade colour								*/
/****************************************************************/
void scr_box_disp( PLAYER_WORK *w )
{
	Uint32 col ;
	int i ;

	nlDispStripCoordMode( 0 ) ;
	nlSetTrnslMode( 4, 5 ) ;
	col = 0xff000000 ;
	if( w->draw_type & OBJ_TRNSL ) col = ( Uint8 )( w->col.a * 256.0f ) << 24 ;
	if( w->draw_type & OBJ_FADE ){
		col |= ( Uint8 )( w->col.r * 255.0f ) << 16 ;
		col |= ( Uint8 )( w->col.g * 255.0f ) << 8 ;
		col |= ( Uint8 )( w->col.b * 255.0f ) ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		scr_vtx[i].z = w->pos.z ;
		scr_vtx[i].col = col ;
	}
	nlDispStripTrnsl( 4, scr_vtx ) ;
}

/****************************************************************/
/*			The same, at the work's depth turned round			*/
/****************************************************************/
void scr_box_disp_r( PLAYER_WORK *w )
{
	Uint32 col ;
	int i ;

	nlDispStripCoordMode( 0 ) ;
	nlSetTrnslMode( 4, 5 ) ;
	col = 0xff000000 ;
	if( w->draw_type & OBJ_TRNSL ) col = ( Uint8 )( w->col.a * 256.0f ) << 24 ;
	if( w->draw_type & OBJ_FADE ){
		col |= ( Uint8 )( w->col.r * 255.0f ) << 16 ;
		col |= ( Uint8 )( w->col.g * 255.0f ) << 8 ;
		col |= ( Uint8 )( w->col.b * 255.0f ) ;
	}
	for( i = 0 ; i < 4 ; i ++ ){
		scr_vtx_r[i].z = -w->pos.z ;
		scr_vtx_r[i].col = col ;
	}
	nlDispStripTrnsl( 4, scr_vtx_r ) ;
}

/****************************************************************/
/*			Sprite no from corner vt[0] to vt[1]				*/
/****************************************************************/
void win_spr_put( Sint32 no, NLVERTEX01 *vt )
{
	NLsprarg spr ;

	nlSetCommonTextureOffset( 0 ) ;
	spr.sprno = no ;
	spr.ang = 0 ;
	spr.trnsl = 1.0f ;
	spr.listType = -1 ;
	spr.attr = 5 ;
	spr.base_color = vt[0].col ;
	spr.offset_color = 0 ;
#ifdef TARGET_DC
	spr.x = vt[0].x + CS_Adjust_X ;
	spr.y = vt[0].y + CS_Adjust_Y ;
#else
	spr.x = vt[0].x ;
	spr.y = vt[0].y ;
#endif
	spr.z = vt[0].z ;
	spr.u0 = vt[0].u ;
	spr.v0 = vt[0].v ;
	spr.u1 = vt[1].u ;
	spr.v1 = vt[1].v ;
#ifdef CVS2_REV2
	spr.zm_x = ABS( vt[1].u - vt[0].u ) ;
	spr.zm_y = ABS( vt[1].v - vt[0].v ) ;
#else
	spr.zm_x = vt[1].u - vt[0].u ;
	spr.zm_y = vt[1].v - vt[0].v ;
#endif
	nlSprPut( &spr ) ;
}

/****************************************************************/
/*			A box from corner vt[0] to vt[1], in vt[0]'s colour	*/
/****************************************************************/
void win_box_disp( NLVERTEX01 *vt )
{
	NLVERTEX00 v[4] ;
	int i ;

	nlDispStripCoordMode( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	for( i = 0 ; i < 4 ; i ++ ){
#ifdef TARGET_DC
		v[i].x = vt[i >> 1].x + CS_Adjust_X ;
		v[i].y = vt[i & 1].y + CS_Adjust_Y ;
#else
		v[i].x = vt[i >> 1].x ;
		v[i].y = vt[i & 1].y ;
#endif
		v[i].z = vt[0].z ;
		v[i].col = vt[0].col ;
	}
	nlDispStripTrnsl( 4, v ) ;
}

/****************************************************************/
/*			The same box, with a frame of 8 pieces round it		*/
/****************************************************************/
void win_frame_disp( NLVERTEX01 *vt )
{
	NLVERTEX00 v[4] ;
	NLVERTEX03 t[4] ;
	WIN_PARTS *wp ;
	int i ;

	nlDispStripCoordMode( 0 ) ;
	nlSetCommonTextureOffset( 0 ) ;
	for( i = 0 ; i < 4 ; i ++ ){
#ifdef TARGET_DC
		v[i].x = vt[i >> 1].x + CS_Adjust_X ;
		v[i].y = vt[i & 1].y + CS_Adjust_Y ;
#else
		v[i].x = vt[i >> 1].x ;
		v[i].y = vt[i & 1].y ;
#endif
		v[i].z = vt[0].z ;
		v[i].col = vt[0].col ;
	}
	nlDispStripTrnsl( 4, v ) ;
	wp = win_parts_tbl ;
	for( i = 0 ; i < 4 ; i ++ ){
		t[i].z = vt[0].z ;
		t[i].col = -1 ;
	}
	for( i = 0 ; i < 8 ; i ++ ){
#ifdef TARGET_DC
		t[0].x = t[2].x = vt[wp->x0].x + wp->dx0 + CS_Adjust_X ;
		t[1].x = t[3].x = vt[wp->x1].x + wp->dx1 + CS_Adjust_X ;
		t[0].y = t[1].y = vt[wp->y0].y + wp->dy0 + CS_Adjust_Y ;
		t[2].y = t[3].y = vt[wp->y1].y + wp->dy1 + CS_Adjust_Y ;
#else
		t[0].x = t[2].x = vt[wp->x0].x + wp->dx0 ;
		t[1].x = t[3].x = vt[wp->x1].x + wp->dx1 ;
		t[0].y = t[1].y = vt[wp->y0].y + wp->dy0 ;
		t[2].y = t[3].y = vt[wp->y1].y + wp->dy1 ;
#endif
		t[0].u = t[2].u = wp->u0 / 32.0f ;
		t[1].u = t[3].u = wp->u1 / 32.0f ;
		t[0].v = t[1].v = 1.0f - wp->v0 / 32.0f ;
		t[2].v = t[3].v = 1.0f - wp->v1 / 32.0f ;
		nlDispStripTexTrnsl( 4, t, 0 ) ;
		wp ++ ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "win_disp.c" End of File	*/

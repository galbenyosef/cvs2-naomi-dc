/* The font's textures in the graphics library: the banks' sprite textures loaded and reloaded, a
   line of text drawn as sprites from them, and a palette line sent. */
#include "system.h"
#include "font.h"
#include "work.h"

extern unsigned long strlen( const char *s ) ;

/****************************************************************/
/*			Each bank's first num sprite textures, all from		*/
/*			the picture at adrs									*/
/****************************************************************/
void font_tex_load( int num, void *adrs )
{
	NLthd thd[2] = {
		{ 32, 32, 0x900, NULL, 0 },
		{ -1, -1, -1, ( void * )-1, -1 },
	} ;
	int i ;

	thd[0].address = adrs ;
	for( i = 0 ; i < num ; i ++ ){
		nlSetCommonTextureOffset( FONT_SPR + i ) ;
		nlSpriteLoadTextureOnce( thd, NULL, 0 ) ;
	}
	for( i = 0 ; i < num ; i ++ ){
		nlSetCommonTextureOffset( FONT_SPR + FONT_MAX + i ) ;
		nlSpriteLoadTextureOnce( thd, NULL, 0 ) ;
	}
}

/****************************************************************/
/*			The common textures from the start again			*/
/****************************************************************/
void font_tex_ofs_reset( void )
{
	nlSetCommonTextureOffset( 0 ) ;
}

/****************************************************************/
/*			Sprite texture no sent again from adrs				*/
/****************************************************************/
void font_tex_reload( int no, void *adrs )
{
	cache_purge( adrs, 0x800 ) ;
	nlCommonTextureReloadA( no + FONT_SPR, adrs ) ;
}

/****************************************************************/
/*			A line of text at x, y, z, each letter from its		*/
/*			texture in the bank in use, drawn into a free one	*/
/*			the first time it is met							*/
/****************************************************************/
void font_puts( FONT_WORK *fw, Float x, Float y, Float z, const char *str )
{
	NLsprarg spr ;
	int len ;
	int i ;
	int no ;
	int wide ;
	Sint16 hi, lo ;
	const char *s ;
	char c ;
	Sint16 code ;
	Float size ;

	nlSetTrnslMode( 4, 5 ) ;
#ifdef TARGET_DC
	x += CS_Adjust_X ;
	y += CS_Adjust_Y ;
#endif
	spr.y = y ;
	spr.u0 = spr.v0 = 0.0f ;
	spr.ang = 0 ;
	spr.trnsl = fw->trnsl ;
	spr.listType = -1 ;
	if( fw->zoom_x == 1.0f && fw->zoom_y == 1.0f ) spr.attr = NLSPR_FLIP_V | NLSPR_DISP_LT ;
	else spr.attr = NLSPR_BILINEAR | NLSPR_FLIP_V | NLSPR_DISP_LT ;
	spr.base_color = 0 ;
	spr.offset_color = 0 ;
	len = strlen( s = str ) ;
	for( i = 0 ; i < len ; i ++ ){
		c = *s ++ ;
		if( font_han_ck( c ) ){
			/* a half-width letter, as its full-width Shift JIS code */
			hi = 0 ;
			if( ( Uint8 )c < 0x60 ) lo = ( Uint8 )c + 0x851f ;
			else if( ( Uint8 )c < 0x80 ) lo = ( Uint8 )c + 0x8520 ;
			else if( ( Uint8 )c == 0xa5 ) lo = 0x85a3 ;
			else lo = ( Uint8 )c + 0x84fe ;
			wide = 0 ;
			spr.u1 = fw->size[1] / 2.0f / 32.0f ;
		}
		else {
			hi = ( Uint8 )c << 8 ;
			lo = ( Uint8 )*s ++ ;
			wide = 1 ;
			i ++ ;
			spr.u1 = fw->size[1] / 32.0f ;
		}
		spr.v1 = fw->size[1] / 32.0f ;
		code = hi | lo ;
		no = font_search( code, 1, fw->col_no ) ;
		if( no < 0 ){
			no = font_free_get() ;
			if( no < 0 ) break ;
			fw->code[fw->bank][no] = code ;
			fw->flag[fw->bank][no] |= FONT_DRAW ;
			fw->flag[fw->bank][no] &= ~FONT_FREE ;
			fw->kind[fw->bank][no] = 1 ;
			fw->col[fw->bank][no] = fw->col_no ;
		}
		fw->flag[fw->bank][no] |= FONT_USE ;
		spr.sprno = fw->bank * FONT_MAX + no + FONT_SPR ;
		spr.x = x ;
		spr.z = z ;
		size = fw->size[1] ;
		if( !wide ){
			spr.zm_x = fw->zoom_x * size / 2.0f / 32.0f ;
			x += fw->zoom_x * size / 2.0f ;
		}
		else {
			spr.zm_x = fw->zoom_x * size / 32.0f ;
			x += fw->zoom_x * size ;
		}
		spr.zm_y = fw->zoom_y * size / 32.0f ;
		nlSprPut( &spr ) ;
	}
}

/****************************************************************/
/*			Palette line no's colours sent						*/
/****************************************************************/
void pal_set( Uint32 no, void *col, Sint32 size )
{
	/* the line's place in bytes, in colours */
	nlSetPaletteData( no * 32 / 2, col, size ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "font_sub.c" End of File	*/

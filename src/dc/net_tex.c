/* The server's pages as textures: the lists' buffer set up, a page's pictures and text made into
   the common textures, and the page shown turned over to the one made. */
#include "dc.h"

#define NET_BUF_ADRS	RAM_ADRS( 0x0CA60000 )	/* where the lists' buffer is kept */
#define TEX_NO		16		/* the first common texture of the pages */

extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern NET_BUF *NET_PUB_PTR ;	/* the lists' buffer */
extern Uint8 PUB_CURRENT_NO ;	/* the page shown */
extern Uint8 PUB_DATA_OK ;	/* the pages made, a bit each */
extern Uint8 FONT_MOVE_END ;	/* its text has ended: 1, 0xff to shut it */
static Uint8 net_tex_buf[0x8ca] ;	/* a texture as it is made */
static Uint8 tex_break ;	/* set to 0 at the picture's row 31 and at its pixel 31: a place for a debugger to stop */
static Sint32 tex_src_ofs ;	/* the source pixel's place in the picture */

extern void nwChange_Html2CmString( int no ) ;

static void tex_twiddle( Uint8 *src, Uint8 *dst, Uint16 size ) ;

/* the lists' buffer cleared, and the ten textures of the pages set up */
void data_init_1line( void )
{
	NLthd thd ;
	Sint32 pal ;
	int i ;

	NET_PUB_PTR = ( NET_BUF * )NET_BUF_ADRS ;
	memset( NET_PUB_PTR, 0, sizeof( NET_BUF ) ) ;
	PUB_CURRENT_NO = 0 ;
	PUB_DATA_OK = 0 ;
	FONT_MOVE_END = 0 ;
	thd.width = thd.height = 32 ;
	thd.type = 0x500 ;
	thd.address = &NET_PUB_PTR->list2[0x20] ;
	thd.globl_index = 0 ;
	nlSetCommonTextureOffset( 0 ) ;
	for( i = 0 ; i < 10 ; i ++ ){
		pal = i ;
		nlSetCommonTextureOffset( i + TEX_NO ) ;
		nlSpriteLoadTextureOnce( &thd, &pal, 0 ) ;
		netcpsprpltset( NET_PUB_PTR->list2, i, 1 ) ;
	}
}

/* the page not shown made from the buffer: its four pictures and its mark, its colours and its text */
void data_set_1line( void )
{
	int no, i, tex, n ;
	Uint32 *data ;

	nlSetCommonTextureOffset( 0 ) ;
	if( !PUB_DATA_OK ){
		no = PUB_CURRENT_NO ;
		PUB_DATA_OK |= 1 << PUB_CURRENT_NO ;
	}
	else {
		no = PUB_CURRENT_NO ^ 1 ;
		PUB_DATA_OK |= 1 << no ;
	}
	tex = no * 5 + TEX_NO ;
	for( i = 0x80 ; i < 0x880 ; i += 0x200 ){
		memset( net_tex_buf, 0, sizeof( net_tex_buf ) ) ;
		tex_twiddle( &NET_PUB_PTR->list1[i], net_tex_buf, 32 ) ;
		data = ( Uint32 * )net_tex_buf ;
		cache_purge( data, 0x200 ) ;
		n = tex ;	/* the number set apart from the call */
		nlCommonTextureReloadA( n, data ) ;
		tex = tex + 1 ;
	}
	netcpsprpltset( NET_PUB_PTR->list1, no * 5, 4 ) ;
	memset( net_tex_buf, 0, sizeof( net_tex_buf ) ) ;
	tex_twiddle( &NET_PUB_PTR->list2[0x20], net_tex_buf, 32 ) ;
	data = ( Uint32 * )net_tex_buf ;
	cache_purge( net_tex_buf, 0x200 ) ;
	tex = no * 5 + TEX_NO + 4 ;
	nlCommonTextureReloadA( tex, data ) ;
	if( 0 ) NET_PUB_PTR->list1[i] = no ;	/* left out of the build */
	netcpsprpltset( NET_PUB_PTR->list2, no * 5 + 4, 1 ) ;
	nwChange_Html2CmString( no ) ;
	memset( NET_PUB_PTR->page_head[no], 0, sizeof( NET_PUB_PTR->page_head[no] ) ) ;
	memcpy( NET_PUB_PTR->page_head[no], NET_PUB_PTR->text_head, sizeof( NET_PUB_PTR->page_head[no] ) ) ;
	NET_PUB_PTR->page_frames[no][0] = 1 ;
	NET_PUB_PTR->page_frames[no][1] = 1 ;
	NET_PUB_PTR->page_frames[no][2] = 1 ;
	if( NET_PUB_PTR->page_head[no][2] == 0 ) NET_PUB_PTR->page_head[no][2] = 180 ;
	if( !NET_PUB_PTR->page_head[no][3] ){
		if( NET_PUB_PTR->page_head[no][1] == 0 ) NET_PUB_PTR->page_head[no][3] = 1 ;
		else NET_PUB_PTR->page_head[no][3] = 120 ;
	}
}

/* when the page's text has ended, the page made is shown in its place */
void change_cm_disp( void )
{
	int page, next ;

	if( !FONT_MOVE_END ) return ;
	if( FONT_MOVE_END != 0xff ){
		next = PUB_CURRENT_NO ^ 1 ;
		page = PUB_CURRENT_NO ;
		if( PUB_DATA_OK & ( 1 << next ) ){
			PUB_DATA_OK ^= 1 << page ;
			PUB_CURRENT_NO ^= 1 ;
			FONT_MOVE_END = 0xff ;
			disp_1line_set( 1 ) ;
		}
		else FONT_MOVE_END = 0 ;
	}
	else FONT_MOVE_END = 0 ;
}

/* the bit a power of two has, to 0x400 */
static int tex_bit( int n )
{
	switch( n ){
	case 0x001 : return 0 ;
	case 0x002 : return 1 ;
	case 0x004 : return 2 ;
	case 0x008 : return 3 ;
	case 0x010 : return 4 ;
	case 0x020 : return 5 ;
	case 0x040 : return 6 ;
	case 0x080 : return 7 ;
	case 0x100 : return 8 ;
	case 0x200 : return 9 ;
	case 0x400 : return 10 ;
	}
	return -1 ;
}

/* a 4 bit picture of size by size, a row after another, put in the twiddled order of a texture */
static void tex_twiddle( Uint8 *src, Uint8 *dst, Uint16 size )
{
	int x, y, n, rest, xofs, yofs ;
	int ofs ;
	Uint8 c ;

	for( y = 0 ; y < size ; y ++ ){
		rest = y ;
		yofs = 0 ;
		if( y == 31 ) tex_break = 0 ;
		n = size ;
		while( 1 ){
			n = n / 2 ;
			if( !n ) break ;
			if( rest >= n ){
				rest -= n ;
				yofs += 1 << ( tex_bit( n ) * 2 ) ;
			}
		}
		for( x = 0 ; x < size ; x ++ ){
			n = size ;
			xofs = 0 ;
			rest = x ;
			if( y == 31 && x == 31 ) tex_break = 0 ;
			while( 1 ){
				n = n / 2 ;
				if( !n ) break ;
				if( rest >= n ){
					rest = rest - n ;
					xofs += 1 << ( tex_bit( n ) * 2 + 1 ) ;
				}
			}
			tex_src_ofs = x / 2 + size / 2 * y ;
			c = src[tex_src_ofs] ;
			if( x & 1 ) c &= 15 ;
			else c >>= 4 ;
			ofs = xofs + yofs ;
			dst[ofs / 2] |= ( ofs & 1 ) ? c << 4 : c ;
		}
	}
}

/* The font: its files and work set up, each letter wanted drawn into a sprite texture of its own
   in one of two banks and found there again, the letters' Shift JIS codes, scale, colour and
   opacity, and a page of the font shown for testing. */
#include "system.h"
#include "work.h"
#include "font.h"

extern void *memset( void *s, int c, unsigned long n ) ;

#define FONT_WORK_ADRS	( ( FONT_WORK * )RAM_ADRS( 0x0cdfe000 ) )
#define FONT_TEX_ADRS	( ( Uint8 * )RAM_ADRS( 0x0cdfd800 ) )	/* a blank letter, the textures' first picture */
#define FONT_FILE_ADRS	( ( Uint8 * )RAM_ADRS( 0x0cd20000 ) )

/* a letter's four shades in each colour */
static Uint16 font_col_tbl[] = {
	0x0000, 0xd28c, 0xe314, 0xf39c,
	0x0000, 0xd294, 0xb18c, 0x9084,
	0x0000, 0xd000, 0xe000, 0xf000,
	0x0000, 0x818c, 0x8294, 0x839c,
	0x0000, 0xb180, 0xd280, 0xf380,
	0x0000, 0xb0c0, 0xd140, 0xf1c0,
	0x0000, 0xaa94, 0xb739, 0xc3ff,
	0x0000, 0x8a34, 0x8e99, 0x8f5f,
	0x0000, 0xd220, 0xe6a0, 0xff60,
	0x0000, 0xd180, 0xe5e0, 0xfe80,
	0x0000, 0xa680, 0xb320, 0xbfe0,
	0x0000, 0x828a, 0x832d, 0x83f0,
	0x0000, 0xfcc0, 0xfd86, 0xfe4c,
	0x0000, 0xe980, 0xfe46, 0xff2c,
	0x0000, 0xd28c, 0xe314, 0xf39c,
	0x0000, 0xd28c, 0xe314, 0xf39c,
	0x0000, 0xe294, 0xe14a, 0xe000,
	0x0000, 0xd298, 0xa958, 0x8018,
	0xffff, 0xd294, 0xa94a, 0x8000,
	0xe73e, 0xd294, 0xa94a, 0x8000,
	0x833e, 0xd294, 0xa94a, 0x8000,
	0x0000, 0x800a, 0x8014, 0x801e,
	0x0000, 0x8200, 0x8300, 0x83e0,
	0x0000, 0xc200, 0xe300, 0xffe0,
	0x0000, 0x8140, 0x8280, 0x83c0,
	0x0000, 0xa80a, 0xd014, 0xf81e,
	0x0000, 0xf208, 0xf2b0, 0xf39c,
	0x0000, 0xd110, 0xa094, 0x801f,
	0x0000, 0xe010, 0xf038, 0xfe1f,
	0x0000, 0xd102, 0xb0c0, 0x8000,
	0x0000, 0xed80, 0xfa00, 0xfe82,
	0x0000, 0x8000, 0x8000, 0x8000,
	0x0000, 0xd294, 0xe318, 0xf39c,
#ifdef CVS2_REV2
	0xff00, 0xca52, 0xa529, 0x8000,
	0xff00, 0xd000, 0xe000, 0xf000,
	0x0000, 0x839c, 0x8294, 0x818c,
#endif
} ;

/* the full-width letter for each ASCII code */
static char *font_zen_tbl =
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6\x81\xa6"
	"\x81\x40\x81\x49\x81\x68\x81\x94\x81\x90\x81\x93\x81\x95\x81\x66"
	"\x81\x69\x81\x6a\x81\x96\x81\x7b\x81\x43\x81\x7c\x81\x44\x81\x5e"
	"\x82\x4f\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56"
	"\x82\x57\x82\x58\x81\x46\x81\x47\x81\x83\x81\x81\x81\x84\x81\x48"
	"\x81\x97\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66"
	"\x82\x67\x82\x68\x82\x69\x82\x6a\x82\x6b\x82\x6c\x82\x6d\x82\x6e"
	"\x82\x6f\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76"
	"\x82\x77\x82\x78\x82\x79\x81\x6d\x81\x8f\x81\x6e\x81\x4f\x81\x51"
	"\x81\x65\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87"
	"\x82\x88\x82\x89\x82\x8a\x82\x8b\x82\x8c\x82\x8d\x82\x8e\x82\x8f"
	"\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97"
	"\x82\x98\x82\x99\x82\x9a\x81\x6f\x81\x62\x81\x70\x81\x60\x81\x45" ;

/* each font file's letters' size in dots, and the bytes of a line of their dots */
static Sint8 font_size_tbl[] = { 18, 20, 24, 26 } ;
static Sint8 font_line_tbl[] = { 5, 5, 6, 7 } ;

static void font_data_set( Uint8 *adrs, int type, int no ) ;


/****************************************************************/
/*			The font's work cleared and its file read			*/
/****************************************************************/
void com_data_init( void )
{
	font_w = FONT_WORK_ADRS ;
	memset( font_w, 0, sizeof( FONT_WORK ) ) ;
	font_data_set( FONT_FILE_ADRS, 1, 0 ) ;
	font_w->size[1] = font_w->size[0] ;
	font_w->line[1] = font_w->line[0] ;
	font_w->char_size[1] = font_w->char_size[0] ;
	font_w->data[1] = font_w->data[0] ;
	FontON = 0 ;
}

/*==============================================================*/
/*			Font no read to adrs, from file 4: its letters of	*/
/*			size type											*/
/*==============================================================*/
static void font_data_set( Uint8 *adrs, int type, int no )
{
	font_w->size[no] = font_size_tbl[type] ;
	font_w->line[no] = font_line_tbl[type] ;
	font_w->char_size[no] = font_w->size[no] * font_w->line[no] + 16 ;
	font_w->data[no] = adrs ;
	file_load( FILE_S20RM04, adrs, 1 ) ;
}

/****************************************************************/
/*			The font started in a mode: 0 and 1 with 320 or 64	*/
/*			textures a bank, 2 larger, 3 without its textures	*/
/****************************************************************/
void nfInit( int mode )
{
	FontON = 1 ;
	switch( mode ){
	case 0 :
		font_w->unk_14b4 = 0.9f ;
		font_w->max = FONT_MAX ;
		font_w->zoom = 1.0f ;
		break ;
	case 1 :
		font_w->unk_14b4 = 0.9f ;
		font_w->max = 64 ;
		font_w->zoom = 1.0f ;
		break ;
	case 2 :
		font_w->unk_14b4 = 11.91f ;
		font_w->max = FONT_MAX ;
		font_w->zoom = 1.2f ;
		FontON = 2 ;
		break ;
	case 3 :
		break ;
	}
	memset( font_w, 0, ( Uint32 )&( ( FONT_WORK * )0 )->unk_1480 ) ;
	memset( FONT_TEX_ADRS, 0, 0x800 ) ;
	if( mode != 3 ) font_tex_load( font_w->max, FONT_TEX_ADRS ) ;
	memset( font_w->code, 0, sizeof( font_w->code ) ) ;
	memset( font_w->flag, 0, sizeof( font_w->flag ) ) ;
	font_w->next[0] = 0 ;
	font_w->next[1] = 0 ;
	font_w->bank = 0 ;
	font_w->zoom_x = font_w->zoom ;
	font_w->zoom_y = font_w->zoom ;
	font_w->trnsl = 1.0f ;
	font_w->col_no = 0 ;
	net_chat_p = ( struct NET_CHAT * )RAM_ADRS( 0x0c9a0000 ) ;
}

/****************************************************************/
/*			A letter's number in the font file, from its Shift	*/
/*			JIS code											*/
/****************************************************************/
Uint16 font_code_no( Uint16 code )
{
	Sint16 jis ;
	Uint16 hi, lo ;

	jis = sjis_to_jis( code ) ;
	hi = ( jis >> 8 ) & 0xff ;
	lo = jis & 0xff ;
	return ( hi - 0x21 ) * 94 + lo - 0x21 ;
}

/****************************************************************/
/*			A Shift JIS code's JIS code							*/
/****************************************************************/
Uint16 sjis_to_jis( Uint16 code )
{
	Uint16 hi, lo ;

	hi = ( Uint8 )( code >> 8 ) ;
	lo = ( Uint8 )code ;
	hi -= hi <= 0x9f ? 0x71 : 0xb1 ;
	hi = ( hi << 1 ) + 1 ;
	if( lo > 0x7f ) lo -- ;
	if( lo >= 0x9e ){
		lo -= 0x7d ;
		hi ++ ;
	} else lo -= 0x1f ;
	return ( hi << 8 ) | lo ;
}

/*==============================================================*/
/*			Letter no of font font unpacked into dst, 32 dots	*/
/*			a line, in colour col								*/
/*==============================================================*/
static void font_char_unpack( Sint16 no, Uint16 *dst, int font, Sint32 col )
{
	Uint16 shade[4] ;
	Uint16 *p ;
	Uint8 *src ;
	Uint8 c ;
	int i, j, k ;
	int sft, mask, n ;

	shade[0] = font_col_tbl[col * 4] ;
	shade[1] = font_col_tbl[col * 4 + 1] ;
	shade[2] = font_col_tbl[col * 4 + 2] ;
	shade[3] = font_col_tbl[col * 4 + 3] ;
#ifdef CVS2_REV2
	p = dst ;
	for( i = 0 ; i < 32 * 32 ; i ++ ) *p ++ = shade[0] ;
#endif
	src = font_w->data[font] + font_w->char_size[font] * no + 16 ;
	for( i = 0 ; i < font_w->size[font] ; i ++ ){
		p = dst ;
		for( j = 0 ; j < font_w->line[font] ; j ++ ){
			sft = 6 ;
			mask = 0xc0 ;
			c = *src ++ ;
			for( k = 0 ; k < 4 ; k ++ ){
				n = ( c & mask ) >> sft ;
				if( n-- == 0 ) *p = shade[0] ;	/* n counts down to its shade */
				else if( n-- == 0 ) *p = shade[1] ;
				else if( n-- == 0 ) *p = shade[2] ;
				else *p = shade[3] ;
				p ++ ;
				mask >>= 2 ;
				sft -= 2 ;
			}
		}
		dst += 32 ;
	}
}

/****************************************************************/
/*			Each letter wanted this frame drawn into its		*/
/*			texture, and the banks swapped						*/
/****************************************************************/
void font_tex_send( void )
{
	Sint16 no ;
	int i, n ;

	font_tex_ofs_reset() ;
	for( i = 0 ; i < font_w->max ; i ++ ){
		if( font_w->flag[font_w->bank][i] & FONT_DRAW ){
			no = font_code_no( font_w->code[font_w->bank][i] ) ;
			font_char_unpack( no, font_w->buff, font_w->kind[font_w->bank][i], font_w->col[font_w->bank][i] ) ;
			n = font_w->bank * FONT_MAX + i ;
			font_tex_reload( n, font_w->buff ) ;
			font_w->flag[font_w->bank][i] |= FONT_FREE ;
			font_w->flag[font_w->bank][i] &= ~FONT_DRAW ;
		}
		font_w->flag[font_w->bank][i] &= ~FONT_USE ;
	}
	font_w->bank ^= 1 ;
}

/****************************************************************/
/*			The texture with a letter, or -1					*/
/****************************************************************/
int font_search( Sint16 code, int kind, int col )
{
	int i ;

	for( i = 0 ; i < font_w->max ; i ++ ){
		if( font_w->code[font_w->bank][i] == code && font_w->kind[font_w->bank][i] == kind
		 && font_w->col[font_w->bank][i] == col ) return i ;
	}
	return -1 ;
}

/****************************************************************/
/*			A free texture, or -1								*/
/****************************************************************/
int font_free_get( void )
{
	int i, no ;

	for( i = 0 ; i < font_w->max ; i ++ ){
		no = ( font_w->next[font_w->bank] + i ) % font_w->max ;
		if( !font_w->code[font_w->bank][no]
		 || ( !( font_w->flag[font_w->bank][no] & FONT_USE ) && font_w->flag[font_w->bank][no] & FONT_FREE ) ){
			font_w->next[font_w->bank] ++ ;
			font_w->next[font_w->bank] %= font_w->max ;
			return no ;
		}
	}
	return -1 ;
}

/****************************************************************/
/*			Whether the font was started larger (mode 2)		*/
/****************************************************************/
int font_mode2_ck( void )
{
	return FontON == 2 ? 1 : 0 ;
}

/****************************************************************/
/*			1 for a one-byte (half-width) letter, 0 for the		*/
/*			first byte of two									*/
/****************************************************************/
int font_han_ck( Uint8 c )
{
	if( c >= 0x80 && c <= 0x9f ) return 0 ;
	if( c >= 0xe0 && c <= 0xff ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			A half-width katakana's full-width code				*/
/****************************************************************/
int font_kana_code( Uint8 c )
{
	if( c < 0x60 ) return c + 0x851fU ;
	else if( c < 0x80 ) return c + 0x8520U ;
	else if( c == 0xa5 ) return 0x85a3 ;
	else return c + 0x84feU ;
}

/****************************************************************/
void font_unk_14b4_set( Float f )
{
	font_w->unk_14b4 = f ;
}

/****************************************************************/
/*			The letters' colour									*/
/****************************************************************/
void font_col_set( Uint32 col )
{
	font_w->col_no = col ;
}

/****************************************************************/
/*			The letters' scale, times the font's own			*/
/****************************************************************/
void font_scale_set( Float s )
{
	font_w->zoom_x = s * font_w->zoom ;
	font_w->zoom_y = s * font_w->zoom ;
}

/****************************************************************/
/*			The letters' scale across and down, times the		*/
/*			font's own											*/
/****************************************************************/
void font_zoom_set( Float x, Float y )
{
	font_w->zoom_x = x * font_w->zoom ;
	font_w->zoom_y = y * font_w->zoom ;
}

/****************************************************************/
/*			The letters' opacity								*/
/****************************************************************/
void font_trnsl_set( Float a )
{
	font_w->trnsl = a ;
}

/****************************************************************/
/*			font_puts with font_w								*/
/****************************************************************/
void font_print( Float x, Float y, Float z, const char *str )
{
	font_puts( font_w, x, y, z, str ) ;
}

/****************************************************************/
/*			src copied to dst with its one-byte letters made	*/
/*			full-width											*/
/****************************************************************/
void font_str_zen( char *src, char *dst )
{
	char *p ;

	while( *src != 0 ){
		if( ( ( Uint8 )*src >= 0x80 && ( Uint8 )*src <= 0x9f ) || ( ( Uint8 )*src >= 0xe0 && ( Uint8 )*src <= 0xff ) ){
			*dst ++ = *src ++ ;
			*dst ++ = *src ++ ;
		} else {
			p = &font_zen_tbl[( Uint8 )*src ++ * 2] ;
			*dst ++ = *p ++ ;
			*dst ++ = *p ;
		}
	}
	*dst = 0 ;
}

/****************************************************************/
/*			A page of 128 of the font's letters shown: 0 and 1	*/
/*			the one-byte letters, from 2 the two-byte letters	*/
/*			whose first byte is 0x80 + page / 2 (nothing on		*/
/*			the Dreamcast)										*/
/****************************************************************/
void font_test( int page )
{
#ifndef CVS2_REV2
	char str[4] ;
	char *p ;
	Sint8 top, c ;
	Float y ;
	int i, j ;

	if( page <= 1 ){
		str[1] = 0 ;
		j = 0 ;
		p = &str[0] ;
		top = -( page & 1 ) * 128 ;
		for( ; j < 8 ; j ++ ){
			i = 0 ;
			c = j * 16 - top ;
			y = j * 22 + 160 ;
			for( ; i < 16 ; i ++ ){
				*p = c + i ;
				font_print( i * 20 + 100, y, 0.9f, str ) ;
			}
		}
	} else {
		str[0] = page / 2 - 128 ;
		str[2] = 0 ;
		j = 0 ;
		p = &str[1] ;
		top = -( page & 1 ) * 128 ;
		for( ; j < 8 ; j ++ ){
			i = 0 ;
			c = j * 16 - top ;
			y = j * 22 + 160 ;
			for( ; i < 16 ; i ++ ){
				*p = c + i ;
				font_print( i * 20 + 100, y, 0.9f, str ) ;
			}
		}
	}
#endif
}

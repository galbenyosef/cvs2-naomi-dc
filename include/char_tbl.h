/* The fighters' data (data/plNN_tbl.c, plNN_hit.c): a frame's and a hold's fields as the words that
   hold them. */
#ifndef CHAR_TBL_H
#define CHAR_TBL_H

#include "types.h"

/* four bytes of a frame, as the word that holds them */
#define CG_BYTES( a, b, c, d )	( ( ( a ) & 0xff ) | ( ( b ) & 0xff ) << 8 | ( ( c ) & 0xff ) << 16 | ( Sint32 )( ( d ) & 0xff ) << 24 )
/* two halves of a frame */
#define CG_HALVES( a, b )	( ( ( a ) & 0xffff ) | ( Sint32 )( ( b ) & 0xffff ) << 16 )

/* a fighter's frame (FRAME_DATA, 0x14 bytes): its timer, its flags, the work's cg_prm and cg_type,
   its picture and sound, its body boxes, attack and frame_act, its feet's height, its own number,
   its guard, its fm_no, the held one's sound, the hold, its effects' places, and the parts
   drawn behind and in front */
#define CG_FRAME( timer, flag, prm, type, no, se, hit, atck, act, jphos, own, guard, fm_no, catch_se, catch_pos, ef_pos, back, front ) \
	CG_BYTES( timer, flag, prm, type ), CG_HALVES( no, se ), CG_BYTES( hit, atck, act, jphos ), \
	CG_BYTES( own, guard, fm_no, catch_se ), CG_BYTES( catch_pos, ef_pos, back, front )

/* an effect's short frame (EF_FRAME): the first eight bytes of a fighter's */
#define CG_EF_FRAME( timer, flag, prm, type, no, se )	CG_BYTES( timer, flag, prm, type ), CG_HALVES( no, se )

/* after a frame with FRAME_LOOP: the frame the animation goes on from */
#define CG_NEXT( to )	( Sint32 )( to )

/* where a throw holds the one it throws (CATCH_POS), as four halves: its place from the thrower's,
   whether it is turned, whether it is drawn in front, its picture and its turn */
#define CATCH( x, y, rl, front, no, angle )	( x ), ( y ), ( Sint16 )( ( ( rl ) & 0xff ) | ( front ) << 8 ), \
	( Sint16 )( ( ( no ) & 0xff ) | ( angle ) << 8 )
/* after the last of a list of holds */
#define CATCH_END	( Sint16 )0x9999

#endif

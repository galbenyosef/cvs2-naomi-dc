/* The opening: the attract's 3D scenes, timed to the music (opening.c), and the modules of their
   effects. */
#ifndef OP_H
#define OP_H

#include "types.h"

extern void AdDemoMain( void ) ;
extern Uint32 ck_sec ;	/* the microseconds since the music started */

/* a key of the effects' tables: a time, and the value reached then (two in OP_KEY2, three in
   OP_KEY3, four in OP_KEY4, a turn and a place in OP_KEYTP, a size and a place in OP_KEYSP); a
   table ends with the time 999999999 */
typedef struct OP_KEY {
	Uint32	time ;
	Float	val ;
} OP_KEY ;
typedef struct OP_KEY2 {
	Uint32	time ;
	Float	x, y ;
} OP_KEY2 ;
typedef struct OP_KEY3 {
	Uint32	time ;
	VEC3	val ;
} OP_KEY3 ;
typedef struct OP_KEY4 {
	Uint32	time ;
	Float	x, y, z, w ;
} OP_KEY4 ;
typedef struct OP_KEYTP {
	Uint32	time ;
	Float	rot ;
	VEC3	pos ;
} OP_KEYTP ;
typedef struct OP_KEYSP {
	Uint32	time ;
	VEC3	scale ;
	VEC3	pos ;
} OP_KEYSP ;
/* a model set at a time, with its count and place; a table ends with the time 9999 */
typedef struct OP_SPAWN {
	Uint32	time ;
	Sint32	timer ;
	VEC3	pos ;
} OP_SPAWN ;
/* the same keys timed to a count that may run back, so their time is signed; a table ends with
   the time -1 (9999 in the title's) */
typedef struct OP_TKEY {
	Sint32	time ;
	Float	val ;
} OP_TKEY ;
typedef struct OP_TKEY3 {
	Sint32	time ;
	VEC3	val ;
} OP_TKEY3 ;
typedef struct OP_TKEYAP {
	Sint32	time ;
	Float	alpha ;
	VEC3	pos ;
} OP_TKEYAP ;
typedef struct OP_TKEYAFP {
	Sint32	time ;
	Float	alpha ;
	Float	fade ;
	VEC3	pos ;
} OP_TKEYAFP ;
typedef struct OP_TKEYASP {
	Sint32	time ;
	Float	alpha ;
	VEC3	scale ;
	VEC3	pos ;
} OP_TKEYASP ;
#define OP_KEY_END	999999999

/* each part's effects set up */
extern void ad_demo_set00( void ) ;
extern void ad_demo_set01( void ) ;
extern void ad_demo_set02( void ) ;
#ifdef TARGET_DC
extern void ad_demo_set03( void ) ;
#endif
extern void ad_demo_set10( void ) ;
extern void ad_demo_set11( void ) ;
extern void ad_demo_set20( void ) ;
extern void ad_demo_set21( void ) ;
extern void ad_demo_set30( void ) ;
extern void ad_demo_set31( void ) ;
extern void ad_demo_set32( void ) ;
extern void ad_demo_set40( void ) ;
#ifdef TARGET_DC
extern void ad_demo_set41( void ) ;
#endif
extern void ad_demo_set50( void ) ;
extern void ad_demo_set51( void ) ;

/* the title (title.c): the opening's last scene again, under the attract's title */
extern void TitleLogoDispInit( void ) ;
extern void TitleLogoCamMove( void ) ;

#endif

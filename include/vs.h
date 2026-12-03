/* The versus screen: its models' key frames (vs.c's tables) and their moves (vs_obj.c). */
#ifndef VS_H
#define VS_H

#include "types.h"
#include "pl_work.h"

/* a model's key frames, kept over a fighter's fields from 0a0 */
typedef struct {
	Sint16	*key ;		/* 000: the frames of its keys, ended by 0 (it stays) or -1 (it goes) */
	Sint16	keys ;		/* 004: the keys less one */
	Sint16	start ;		/* 006: the frame it starts at */
	Sint16	fade ;		/* 008: its fade's keys (vs_fade_tbl) */
} VS_LOCAL ;

#define VS_WK( w )	( ( VS_LOCAL * )&( w )->table_bin )

extern VEC3 *vs_pos_tbl[] ;	/* vs.c: the places of each model's keys */
extern VEC3 *vs_rot_tbl[] ;	/* vs.c: the turns or sizes of each model's keys */
extern Float *vs_fade_tbl[] ;	/* vs.c: the fades of each model's keys */
extern VEC3 id0e_pos[] ;	/* vs.c: the stage's name plate, by stage_type */
extern void Dm03_set( void ) ;	/* vs.c: the screen's models */
extern void Dm03_set10( PLAYER_WORK *pl ) ;	/* vs.c: a side's mark on its panel, and its flash */
extern void vs_obj_move( PLAYER_WORK *w ) ;	/* vs_obj.c: a model of the screen, run by its kind */

#endif

/* Rolento (character 47): his own work. */
#ifndef PL2F_DEF_H
#define PL2F_DEF_H

#include "pl_work.h"

/* a button read: its strength, and whether a kick */
typedef struct {
	Sint8	no ;	/* 0 light, 1 medium, 2 heavy */
	Sint8	kick ;
} PL2F_BTN ;

/* the character's own work, from local_work on */
typedef struct {
	Sint32	em_rate_x ;	/* 3c4: the held opponent's speed in x */
	Sint32	em_rate_y ;	/* 3c8: and in y */
	Sint32	em_rate_gx ;	/* 3cc: and their changes */
	Sint32	em_rate_gy ;	/* 3d0 */
	Sint32	dash_x ;	/* 3d4: how far his dash has gone, ahead of his place */
	Sint16	cpu_wait ;	/* 3d8: the computer's frames before its next button */
	Sint8	cpu_btn ;	/* 3da: the computer's next button's strength (or its presses left) */
	Sint8	cpu_kick ;	/* 3db: and set for a kick */
	Sint8	step_no ;	/* 3dc: a throw's step */
	Sint8	unk_3dd ;
	Sint8	unk_3de ;
	Sint8	unk_3df ;
	Uint8	slam_flag ;	/* 3e0: set once the dash's grab has slammed the opponent */
	Sint8	next_flag ;	/* 3e1: set once a move's next button is read (-1 as it is, 1 for an attack) */
	Sint8	win_step ;	/* 3e2: a win pose's step */
	Uint8	voice_cnt ;	/* 3e3: the Patriot Circle's cries still to come */
	Sint8	ef_cnt ;	/* 3e4: counted up by his moves; the dash's dust every eighth */
	Uint8	dive_flag ;	/* 3e5: set as the dive kick starts; never read */
	Uint8	ef_col_flag ;	/* 3e6: his thrown things drawn in their other colours */
} PL2F_LOCAL ;
#define	PL2F_LW( w )	( ( PL2F_LOCAL * )&( w )->local_work[0] )

#endif

/* Rock Howard (character 41): his own work. */
#ifndef PL29_DEF_H
#define PL29_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	pp_flag ;	/* 3c4: set once both punches are pressed as the Shinkuu Nage holds */
	Sint8	hold_result ;	/* 3c5: -1 once they are let go too soon, 1 once kept held long enough for its stronger end */
	Uint8	hold_timer ;	/* 3c6: the frames they have been held, then the frames left to hold them */
	Uint8	rave_cnt ;	/* 3c7: the Deadly Rave's blows so far */
	Uint8	rave_next_flag ;	/* 3c8: set as the Deadly Rave's next button is pressed in time */
	Uint8	knuckle_end_flag ;	/* 3c9: set as the Shine Knuckle's last part starts */
	Uint8	reppu_flag ;	/* 3ca: set once the Reppuken is thrown */
	Uint8	knuckle_hit_cnt ;	/* 3cb: the Shine Knuckle's hits still to come */
	Uint8	win_step ;	/* 3cc: the step of a win pose */
	Uint8	win_sp_kind ;	/* 3cd: the super combo that won the round, for the win pose */
	Uint8	win_ef_end_flag ;	/* 3ce: set by the third win pose's effect as it ends */
	Uint8	nage_ef_flag ;	/* 3cf: set once the Shinkuu Nage's effect is out */
	Uint8	shadow_timer ;	/* 3d0: the frames to the Hard Edge's next shadow */
	Uint8	shadow_cnt ;	/* 3d1: the Hard Edge's shadows still to fade */
} PL29_LOCAL ;
#define	PL29_LW( w )	( ( PL29_LOCAL * )&( w )->local_work[0] )

#endif

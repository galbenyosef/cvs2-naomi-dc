/* Iori's own work (character 17). */
#ifndef PL11_DEF_H
#define PL11_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	next_flag ;	/* 3c4: the Aoi Hana's next blow, once asked for */
	Uint8	hana_cnt ;	/* 3c5: the Aoi Hana's blows made */
	Uint8	move_step ;	/* 3c6: a move's step, as the Aoi Hana's; the medium punch's next, once asked for */
	Uint8	win_step ;	/* 3c7: the step of the win pose */
	Uint8	flame_hold_flag ;	/* 3c8: set while a pillar of the Saika's flame holds the opponent */
	Uint8	saika_flag ;	/* 3c9: set as the Saika starts; never read */
} PL11_LOCAL ;
#define	PL11_LW( w )	( ( PL11_LOCAL * )&( w )->local_work[0] )

#endif

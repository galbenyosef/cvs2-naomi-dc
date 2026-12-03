/* Orochi Iori's own work (character 31). */
#ifndef PL1F_DEF_H
#define PL1F_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint8	aoi_next_flag ;	/* 3c4: the Aoi Hana's next blow, once asked for */
	Uint8	aoi_cnt ;	/* 3c5: the Aoi Hana's blows made */
	Uint8	step_no ;	/* 3c6: the Aoi Hana's step; on the Dreamcast also the medium punch's follow-up asked for */
	Uint8	win_step ;	/* 3c7: the step of the win pose */
} PL1F_LOCAL ;
#define	PL1F_LW( w )	( ( PL1F_LOCAL * )&( w )->local_work[0] )

#endif

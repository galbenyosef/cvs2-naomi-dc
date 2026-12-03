/* Shin Gouki (character 45): his own work. */
#ifndef PL2D_DEF_H
#define PL2D_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	ashura_flag ;	/* 3c4: set as the Ashura Senkuu starts */
	Uint8	ko_mute_flag ;	/* 3c5: while set, its opponent's KO makes no sound */
} PL2D_LOCAL ;
#define	PL2D_LW( w )	( ( PL2D_LOCAL * )&( w )->local_work[0] )

#endif

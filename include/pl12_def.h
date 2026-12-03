/* Terry's own work (character 18). */
#ifndef PL12_DEF_H
#define PL12_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Uint8	geyser_cnt ;	/* 3c4: the Power Geyser's blasts made */
	Uint8	wolf_cnt ;	/* 3c5: the Buster Wolf's blasts made */
} PL12_LOCAL ;
#define	PL12_LW( w )	( ( PL12_LOCAL * )&( w )->local_work[0] )

#endif

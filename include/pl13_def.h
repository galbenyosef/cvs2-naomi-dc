/* Ryo's own work (character 19). */
#ifndef PL13_DEF_H
#define PL13_DEF_H

#include "pl_work.h"

/* the character's own work, in local_work */
typedef struct {
	Sint16	unk_3c4 ;	/* 3c4: cleared by the Haoh Shoukou Ken */
	Sint16	unk_3c6 ;	/* 3c6: the same */
} PL13_LOCAL ;
#define	PL13_LW( w )	( ( PL13_LOCAL * )&( w )->local_work[0] )

#endif

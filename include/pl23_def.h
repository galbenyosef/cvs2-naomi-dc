/* Eagle's own work. */
#ifndef PL23_DEF_H
#define PL23_DEF_H

typedef union {
	struct FRAME_DATA *cg ;	/* 3c4: in his moves with voices, the frame whose voice was played last */
	struct {
		Uint8	cry_flag ;	/* 3c4: set when a move's hit or catch has played its cry */
		Uint8	counter_flag ;	/* 3c5: set when his counter super combo has caught an attack */
	} f ;
} PL23_LOCAL ;
#define	PL23_LW( w )	( ( PL23_LOCAL * )&( w )->local_work[0] )

#endif

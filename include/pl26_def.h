/* Athena's own work. */
#ifndef PL26_DEF_H
#define PL26_DEF_H

typedef struct {
	struct PLAYER_WORK *ball1_w ;	/* 3c4: the first of the two balls circling her in her super combo of balls, while it is out */
	struct PLAYER_WORK *ball2_w ;	/* 3c8: the second */
} PL26_LOCAL ;
#define	PL26_LW( w )	( ( PL26_LOCAL * )&( w )->local_work[0] )

#endif

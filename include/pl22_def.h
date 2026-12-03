/* Joe Higashi's own work. */
#ifndef PL22_DEF_H
#define PL22_DEF_H

typedef struct {
	Uint16	bakuretsu_btn ;	/* 3c4: the Bakuretsu Ken's strength, by its punch's button bit */
	Uint16	punch_on ;	/* 3c6: the punches held */
	Uint8	keep_flag ;	/* 3c8: set when a punch keeps the Bakuretsu Ken going */
	Uint8	keep_cnt ;	/* 3c9: the times it can still be kept going */
} PL22_LOCAL ;
#define	PL22_LW( w )	( ( PL22_LOCAL * )&( w )->local_work[0] )

#endif

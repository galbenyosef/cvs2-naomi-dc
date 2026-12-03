/* The opening's fifth part: its models, set up from a table or by other models, then each placed,
   sized, coloured and moved by keys timed to ck_sec or to its own count. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#include "op.h"

static void ad_item40( PLAYER_WORK *w ) ;
static void ad_item40_00( PLAYER_WORK *w ) ;
static void ad_item40_01( PLAYER_WORK *w ) ;
static void ad_item40_02( PLAYER_WORK *w ) ;
static void ad_item40_03( PLAYER_WORK *w ) ;
static void ad_item40_04( PLAYER_WORK *w ) ;
static void ad_item40_05( PLAYER_WORK *w ) ;
static void ad_item40_06( PLAYER_WORK *w ) ;
static void ad_item40_07( PLAYER_WORK *w ) ;

/* a model's keys in each table */
#define KEY3( w )	op4_key3_tbl[( w )->type0]
#define RISE( w )	op4_rise_tbl[( w )->type0]
#define KEY2( w )	op4_key2_tbl[( w )->type0]
/* ad_item40_05's fade keys (read through the table cast to its own type) and its alpha keys */
#define TONE( w )	( ( const OP_KEY3 ** )op4_tone_tbl )[( w )->type0]
#define ALPHA( w )	( ( const OP_KEY * )op4_tone_tbl[( w )->type0] )
/* a value at the time t between keys no - 1 and no of k */
#define KEY_CALC( k, no, v, t )	( ( k )[( no ) - 1].v + ( ( k )[no].v - ( k )[( no ) - 1].v ) \
	/ ( Float )( ( k )[no].time - ( k )[( no ) - 1].time ) * ( Float )( ( t ) - ( k )[( no ) - 1].time ) )

/*==============================================================*/
/*	The models of the fifth part's list 0, from a table			*/
/*==============================================================*/
void ad_demo_set40( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
#ifdef TARGET_DC
		1, 5, 0, 0, 0, 0, 0, 0,
#endif
		0, 0, 0, 0, 0, 0, 0, 0,
#ifndef TARGET_DC
		0, 1, 0, 0, 0, 0, 0, 0,
		14, 4, 0, 0, 0, 0, 0, 0,
		15, 4, 1, 0, 0, 0, 0, 0,
		16, 4, 2, 0, 0, 0, 0, 0,
		17, 4, 3, 0, 0, 0, 0, 0,
		18, 4, 4, 0, 0, 0, 0, 0,
		19, 4, 5, 0, 0, 0, 0, 0,
		20, 4, 6, 0, 0, 0, 0, 0,
		21, 4, 7, 0, 0, 0, 0, 0,
		22, 4, 8, 0, 0, 0, 0, 0,
		23, 4, 9, 0, 0, 0, 0, 0,
		24, 4, 10, 0, 0, 0, 0, 0,
		25, 4, 11, 0, 0, 0, 0, 0,
		26, 4, 12, 0, 0, 0, 0, 0,
		27, 4, 13, 0, 0, 0, 0, 0,
		28, 4, 14, 0, 0, 0, 0, 0,
		29, 4, 15, 0, 0, 0, 0, 0,
		30, 4, 16, 0, 0, 0, 0, 0,
		31, 4, 17, 0, 0, 0, 0, 0,
		32, 4, 18, 0, 0, 0, 0, 0,
		33, 4, 19, 0, 0, 0, 0, 0,
		34, 4, 20, 0, 0, 0, 0, 0,
		35, 4, 21, 0, 0, 0, 0, 0,
		36, 4, 22, 0, 0, 0, 0, 0,
		37, 4, 23, 0, 0, 0, 0, 0,
		38, 4, 24, 0, 0, 0, 0, 0,
		39, 4, 25, 0, 0, 0, 0, 0,
		40, 4, 26, 0, 0, 0, 0, 0,
		41, 4, 27, 0, 0, 0, 0, 0,
		42, 4, 28, 0, 0, 0, 0, 0,
		43, 4, 29, 0, 0, 0, 0, 0,
		44, 4, 30, 0, 0, 0, 0, 0,
		45, 4, 31, 0, 0, 0, 0, 0,
		46, 4, 32, 0, 0, 0, 0, 0,
		1, 5, 0, 0, 0, 0, 0, 0,
#endif
		5, 5, 1, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
#ifdef TARGET_DC
	for( i = 0 ; i < 3 ; i ++ ){
#else
	for( i = 0 ; i < 37 ; i ++ ){
#endif
		if( ( w = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
		w->jmp_addr = ad_item40 ;
		/* a model's bytes: dir its model, type its routine, type0 its keys */
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->id = *p ++ ;
		w->pl_type = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
	}
}

#ifdef TARGET_DC
/*==============================================================*/
/*	The models of the fifth part's list 1, from a table			*/
/*==============================================================*/
void ad_demo_set41( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
		0, 1, 0, 0, 0, 0, 0, 0,
		14, 4, 0, 0, 0, 0, 0, 0,
		15, 4, 1, 0, 0, 0, 0, 0,
		16, 4, 2, 0, 0, 0, 0, 0,
		17, 4, 3, 0, 0, 0, 0, 0,
		18, 4, 4, 0, 0, 0, 0, 0,
		19, 4, 5, 0, 0, 0, 0, 0,
		20, 4, 6, 0, 0, 0, 0, 0,
		21, 4, 7, 0, 0, 0, 0, 0,
		22, 4, 8, 0, 0, 0, 0, 0,
		23, 4, 9, 0, 0, 0, 0, 0,
		24, 4, 10, 0, 0, 0, 0, 0,
		25, 4, 11, 0, 0, 0, 0, 0,
		26, 4, 12, 0, 0, 0, 0, 0,
		27, 4, 13, 0, 0, 0, 0, 0,
		28, 4, 14, 0, 0, 0, 0, 0,
		29, 4, 15, 0, 0, 0, 0, 0,
		30, 4, 16, 0, 0, 0, 0, 0,
		31, 4, 17, 0, 0, 0, 0, 0,
		32, 4, 18, 0, 0, 0, 0, 0,
		33, 4, 19, 0, 0, 0, 0, 0,
		34, 4, 20, 0, 0, 0, 0, 0,
		35, 4, 21, 0, 0, 0, 0, 0,
		36, 4, 22, 0, 0, 0, 0, 0,
		37, 4, 23, 0, 0, 0, 0, 0,
		38, 4, 24, 0, 0, 0, 0, 0,
		39, 4, 25, 0, 0, 0, 0, 0,
		40, 4, 26, 0, 0, 0, 0, 0,
		41, 4, 27, 0, 0, 0, 0, 0,
		42, 4, 28, 0, 0, 0, 0, 0,
		43, 4, 29, 0, 0, 0, 0, 0,
		44, 4, 30, 0, 0, 0, 0, 0,
		45, 4, 31, 0, 0, 0, 0, 0,
		46, 4, 32, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 34 ; i ++ ){
		if( ( w = Pull_work( NULL, 1, 1 ) ) == NULL ) return ;
		w->jmp_addr = ad_item40 ;
		w->dir = *p ++ ;
		w->obj_no = w->dir ;
		w->obj = scene_head->obj[w->dir] ;
		w->type = *p ++ ;
		w->type0 = *p ++ ;
		w->id = *p ++ ;
		w->pl_type = *p ++ ;
		w->rate_x = *p ++ ;
		w->rate_y = *p ++ ;
		w->rate_gx = *p ++ ;
	}
}
#endif

/*==============================================================*/
/*	A model of the fifth part: the routine it was given			*/
/*==============================================================*/
static void ad_item40( PLAYER_WORK *w )
{
	static void ( *ad_item40_jmp[] )( PLAYER_WORK *w ) = {
		ad_item40_00,
		ad_item40_01,
		ad_item40_02,
		ad_item40_03,
		ad_item40_04,
		ad_item40_05,
		ad_item40_06,
		ad_item40_07,
	} ;

	ad_item40_jmp[w->type]( w ) ;
}

/* the models' sizes, at their keys' times */
static const OP_KEY3 op4_key3_00[6] = {
	{ 1, { 1.0f, 0.0f, 1.0f } },
	{ 3, { 0.8f, 0.7f, 1.0f } },
	{ 4, { 0.8f, 0.8f, 1.0f } },
	{ 6, { 0.85f, 1.1f, 1.0f } },
	{ 7, { 0.85f, 0.0f, 1.0f } },
	{ 999999999, { 0.85f, 0.0f, 1.0f } },
} ;
static const OP_KEY3 op4_key3_01[5] = {
	{ 6, { 1.0f, 0.0f, 1.0f } },
	{ 7, { 1.0f, 1.5f, 1.0f } },
	{ 30, { 1.0f, 1.5f, 1.0f } },
	{ 31, { 1.0f, 0.0f, 1.0f } },
	{ 999999999, { 1.0f, 0.0f, 1.0f } },
} ;
static const OP_KEY3 *op4_key3_tbl[2] = {
	op4_key3_00,
	op4_key3_01,
} ;

/* the sizes and moves of the models ad_item40_03 and ad_item40_07 move */
static const OP_KEYSP op4_keysp[5] = {
	{ 1, { 0.5f, 0.5f, 1.0f }, { 0.0f, 0.0f, 0.0f } },
	{ 15, { 2.3f, 1.2f, 1.0f }, { 0.0f, 788.0f, 0.0f } },
	{ 18, { 2.8f, 1.0f, 1.0f }, { 0.0f, 928.0f, 0.0f } },
	{ 41, { 3.1f, 0.7f, 1.0f }, { 0.0f, 0.0f, 0.0f } },
	{ 999999999, { 1.0f, 1.0f, 1.0f }, { 0.0f, 160.0f, 0.0f } },
} ;

/* the models ad_item40_01 sets, at their times, and their places */
static const OP_KEY3 op4_spawn_tbl[30] = {
	{ 39464827, { -264.95f, -55.0f, 416.7f } },
	{ 39620395, { -341.37f, -55.0f, 352.29f } },
	{ 39653731, { -447.45f, -55.0f, 360.0f } },
	{ 39875971, { -496.57f, -55.0f, 292.17f } },
	{ 39998203, { -406.46f, -55.0f, 200.23f } },
	{ 40087099, { -454.66f, -55.0f, 57.88f } },
	{ 40175995, { -362.06f, -55.0f, -55.45f } },
	{ 40231555, { -257.409f, -55.0f, -131.94f } },
	{ 40287115, { -175.66f, -55.0f, -229.79f } },
	{ 40353787, { -53.44f, -55.0f, -317.39f } },
	{ 40476019, { 70.43f, -55.0f, -398.71f } },
	{ 40564915, { -191.11f, -55.0f, 166.11f } },
	{ 40620475, { -135.93f, -55.0f, 49.56f } },
	{ 40642699, { -102.0f, -55.0f, 6.35f } },
	{ 40698259, { 16.0f, -55.0f, -164.84f } },
	{ 40742707, { 172.29f, -55.0f, -292.72f } },
	{ 40976059, { 339.91f, -55.0f, -406.83f } },
	{ 41098291, { 425.93f, -55.0f, -473.11f } },
	{ 41187187, { 487.13f, -55.0f, -514.44f } },
	{ 41253859, { -56.38f, -55.0f, 308.95f } },
	{ 41298307, { -10.22f, -55.0f, 261.63f } },
	{ 41376091, { 610.14f, -55.0f, -583.32f } },
	{ 41453875, { 73.64f, -55.0f, 155.2f } },
	{ 41498323, { 132.08f, -55.0f, 80.55f } },
	{ 41520547, { 188.44f, -55.0f, 5.11f } },
	{ 41609443, { 263.45f, -55.0f, -78.53f } },
	{ 41653891, { 312.17f, -55.0f, -150.66f } },
	{ 41731675, { 41.84f, -55.0f, -250.9f } },
	{ 41776123, { 481.92f, -55.0f, -322.28f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;

/* the times ad_item40_01 sets the first models at */
static const Uint32 op4_spawn_time[20] = {
	41776231, 41776233, 41776236, 41776238, 41776240,
	41776240, 41776242, 41776245, 41776248, 41776247,
	41776248, 41776249, 41776262, 41776270, 41776277,
	41776281, 41776289, 41776297, 41776306, 999,
} ;

/* when ad_item40_04's models show, and where */
static const OP_KEY3 op4_place_tbl[34] = {
	{ 39464827, { -233.0f, 0.0f, 420.0f } },
	{ 39553723, { -343.0f, 0.0f, 411.0f } },
	{ 39642619, { -480.0f, 0.0f, 340.0f } },
	{ 39764851, { -350.0f, 0.0f, 270.0f } },
	{ 39887083, { -500.0f, 0.0f, 200.0f } },
	{ 40042651, { -340.0f, 0.0f, 130.0f } },
	{ 40075987, { -460.0f, 0.0f, 65.0f } },
	{ 39964867, { -270.0f, 0.0f, 3.0f } },
	{ 40164883, { -360.0f, 0.0f, -75.0f } },
	{ 40209331, { -250.0f, 0.0f, -145.0f } },
	{ 40276003, { -164.0f, 0.0f, -239.0f } },
	{ 40342675, { -70.0f, 0.0f, -310.0f } },
	{ 40387123, { 13.0f, 0.0f, -360.0f } },
	{ 40464907, { 87.0f, 0.0f, -405.0f } },
	{ 40531579, { -200.0f, 0.0f, 200.0f } },
	{ 40587139, { -167.0f, 0.0f, 99.0f } },
	{ 40631587, { -97.0f, 0.0f, -9.0f } },
	{ 40698259, { -40.0f, 0.0f, -108.0f } },
	{ 40776043, { 59.0f, 0.0f, -186.0f } },
	{ 40842715, { 155.0f, 0.0f, -284.0f } },
	{ 40964947, { 260.0f, 0.0f, -366.0f } },
	{ 41064955, { 356.0f, 0.0f, -420.0f } },
	{ 41153851, { 468.0f, 0.0f, -502.0f } },
	{ 41364979, { 608.0f, 0.0f, -585.0f } },
	{ 41142739, { -132.0f, 0.0f, 389.0f } },
	{ 41242747, { -62.0f, 0.0f, 320.0f } },
	{ 41364979, { 17.0f, 0.0f, 235.0f } },
	{ 41453875, { 88.0f, 0.0f, 127.0f } },
	{ 41520547, { 181.0f, 0.0f, 11.0f } },
	{ 41609443, { 264.0f, 0.0f, -90.0f } },
	{ 41765011, { 326.0f, 0.0f, -188.0f } },
	{ 41987251, { 430.0f, 0.0f, -269.0f } },
	{ 42109483, { 494.0f, 0.0f, -335.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;

/* ad_item40_06's models' places, at their keys' times */
static const OP_KEY3 op4_rise00[3] = {
	{ 39564835, { -349.0f, -140.0f, 340.0f } },
	{ 40120435, { -349.0f, 220.0f, 340.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise01[3] = {
	{ 39564835, { -307.0f, -100.0f, 375.0f } },
	{ 40120435, { -307.0f, 260.0f, 375.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise02[3] = {
	{ 39564835, { -260.0f, -140.0f, 355.0f } },
	{ 40120435, { -260.0f, 220.0f, 355.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise03[3] = {
	{ 39564835, { -240.0f, -160.0f, 365.0f } },
	{ 40120435, { -240.0f, 200.0f, 365.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise04[3] = {
	{ 39953755, { -514.0f, -140.0f, 277.0f } },
	{ 40509355, { -514.0f, 220.0f, 277.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise05[3] = {
	{ 39953755, { -490.0f, -100.0f, 248.0f } },
	{ 40509355, { -490.0f, 260.0f, 248.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise06[3] = {
	{ 39953755, { -510.0f, -140.0f, 288.0f } },
	{ 40509355, { -510.0f, 220.0f, 288.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise07[3] = {
	{ 39953755, { -478.0f, -160.0f, 276.0f } },
	{ 40509355, { -478.0f, 200.0f, 276.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise08[3] = {
	{ 40231555, { -488.0f, -140.0f, 275.0f } },
	{ 40787155, { -488.0f, 220.0f, 275.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise09[3] = {
	{ 40231555, { -370.0f, -100.0f, 269.0f } },
	{ 40787155, { -370.0f, 260.0f, 269.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise10[3] = {
	{ 40231555, { -396.0f, -140.0f, 312.0f } },
	{ 40787155, { -396.0f, 220.0f, 312.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise11[3] = {
	{ 40231555, { -434.0f, -160.0f, 271.0f } },
	{ 40787155, { -434.0f, 200.0f, 271.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise12[3] = {
	{ 40309339, { -333.0f, -140.0f, 388.0f } },
	{ 40864939, { -333.0f, 220.0f, 388.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise13[3] = {
	{ 40309339, { -398.0f, -100.0f, 334.0f } },
	{ 40864939, { -398.0f, 260.0f, 334.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise14[3] = {
	{ 40309339, { -318.0f, -140.0f, 336.0f } },
	{ 40864939, { -318.0f, 220.0f, 336.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise15[3] = {
	{ 40309339, { -345.0f, -160.0f, 391.0f } },
	{ 40864939, { -345.0f, 200.0f, 391.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise16[3] = {
	{ 40731595, { -476.0f, -140.0f, 145.0f } },
	{ 41287195, { -476.0f, 220.0f, 145.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise17[3] = {
	{ 40731595, { -425.0f, -100.0f, 125.0f } },
	{ 41287195, { -425.0f, 260.0f, 125.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise18[3] = {
	{ 40731595, { -414.0f, -140.0f, 173.0f } },
	{ 41287195, { -414.0f, 220.0f, 173.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise19[3] = {
	{ 40731595, { -463.0f, -160.0f, 141.0f } },
	{ 41287195, { -463.0f, 200.0f, 141.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise20[3] = {
	{ 40976059, { -223.0f, -140.0f, -165.0f } },
	{ 41531659, { -223.0f, 220.0f, -165.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise21[3] = {
	{ 40976059, { -250.0f, -100.0f, -191.0f } },
	{ 41531659, { -250.0f, 260.0f, -191.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise22[3] = {
	{ 40976059, { -210.0f, -140.0f, -217.0f } },
	{ 41531659, { -210.0f, 220.0f, -217.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise23[3] = {
	{ 40976059, { -151.0f, -160.0f, -216.0f } },
	{ 41531659, { -151.0f, 200.0f, -216.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise24[3] = {
	{ 40453795, { -336.0f, -140.0f, -39.0f } },
	{ 41009395, { -336.0f, 220.0f, -39.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise25[3] = {
	{ 40453795, { -269.0f, -100.0f, -44.0f } },
	{ 41009395, { -269.0f, 260.0f, -44.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise26[3] = {
	{ 40453795, { -325.0f, -140.0f, -67.0f } },
	{ 41009395, { -325.0f, 220.0f, -67.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise27[3] = {
	{ 40453795, { -339.0f, -160.0f, -32.0f } },
	{ 41009395, { -339.0f, 200.0f, -32.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise28[3] = {
	{ 39898195, { -155.0f, -140.0f, 60.0f } },
	{ 40453795, { -155.0f, 220.0f, 60.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise29[3] = {
	{ 39898195, { -115.0f, -100.0f, 80.0f } },
	{ 40453795, { -115.0f, 260.0f, 80.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise30[3] = {
	{ 39898195, { -171.0f, -140.0f, 97.0f } },
	{ 40453795, { -171.0f, 220.0f, 97.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise31[3] = {
	{ 39898195, { -117.0f, -160.0f, 104.0f } },
	{ 40453795, { -117.0f, 200.0f, 104.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise32[3] = {
	{ 40120435, { -466.0f, -140.0f, 240.0f } },
	{ 40676035, { -466.0f, 220.0f, 240.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise33[3] = {
	{ 40120435, { -392.0f, -100.0f, 80.0f } },
	{ 40676035, { -392.0f, 260.0f, 80.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise34[3] = {
	{ 40120435, { -422.0f, -140.0f, 260.0f } },
	{ 40676035, { -422.0f, 220.0f, 260.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise35[3] = {
	{ 40120435, { -476.0f, -160.0f, 230.0f } },
	{ 40676035, { -476.0f, 200.0f, 230.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise36[3] = {
	{ 40175995, { -476.0f, -140.0f, 230.0f } },
	{ 40731595, { -476.0f, 220.0f, 230.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise37[3] = {
	{ 40175995, { -447.0f, -100.0f, 185.0f } },
	{ 40731595, { -447.0f, 260.0f, 185.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise38[3] = {
	{ 40175995, { -382.0f, -140.0f, 195.0f } },
	{ 40731595, { -382.0f, 220.0f, 195.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise39[3] = {
	{ 40175995, { -406.0f, -160.0f, 225.0f } },
	{ 40731595, { -406.0f, 200.0f, 225.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise40[3] = {
	{ 40898275, { -300.0f, -140.0f, 397.0f } },
	{ 41453875, { -300.0f, 220.0f, 397.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise41[3] = {
	{ 40898275, { -283.0f, -100.0f, 425.0f } },
	{ 41453875, { -283.0f, 260.0f, 425.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise42[3] = {
	{ 40898275, { -364.0f, -140.0f, 394.0f } },
	{ 41453875, { -364.0f, 220.0f, 394.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise43[3] = {
	{ 40898275, { -292.0f, -160.0f, 367.0f } },
	{ 41453875, { -292.0f, 200.0f, 367.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise44[3] = {
	{ 40898275, { -171.0f, -140.0f, -221.0f } },
	{ 41453875, { -171.0f, 220.0f, -221.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise45[3] = {
	{ 40898275, { -217.0f, -100.0f, -202.0f } },
	{ 41453875, { -217.0f, 260.0f, -202.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise46[3] = {
	{ 40898275, { -187.0f, -140.0f, -177.0f } },
	{ 41453875, { -187.0f, 220.0f, -177.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 op4_rise47[3] = {
	{ 40898275, { -204.0f, -160.0f, -216.0f } },
	{ 41453875, { -204.0f, 200.0f, -216.0f } },
	{ 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;
static const OP_KEY3 *op4_rise_tbl[48] = {
	op4_rise00,
	op4_rise01,
	op4_rise02,
	op4_rise03,
	op4_rise04,
	op4_rise05,
	op4_rise06,
	op4_rise07,
	op4_rise08,
	op4_rise09,
	op4_rise10,
	op4_rise11,
	op4_rise12,
	op4_rise13,
	op4_rise14,
	op4_rise15,
	op4_rise16,
	op4_rise17,
	op4_rise18,
	op4_rise19,
	op4_rise20,
	op4_rise21,
	op4_rise22,
	op4_rise23,
	op4_rise24,
	op4_rise25,
	op4_rise26,
	op4_rise27,
	op4_rise28,
	op4_rise29,
	op4_rise30,
	op4_rise31,
	op4_rise32,
	op4_rise33,
	op4_rise34,
	op4_rise35,
	op4_rise36,
	op4_rise37,
	op4_rise38,
	op4_rise39,
	op4_rise40,
	op4_rise41,
	op4_rise42,
	op4_rise43,
	op4_rise44,
	op4_rise45,
	op4_rise46,
	op4_rise47,
} ;

/* ad_item40_05's fade colours, and its alphas, at their keys' times */
static const OP_KEY3 op4_tone0[8] = {
	{ 1, { 1.0f, 1.0f, 1.0f } },
	{ 60, { 1.0f, 0.7f, 0.3f } },
	{ 120, { 1.0f, 1.0f, 1.0f } },
	{ 180, { 1.0f, 0.7f, 0.3f } },
	{ 240, { 1.0f, 1.0f, 1.0f } },
	{ 300, { 1.0f, 0.7f, 0.3f } },
	{ 360, { 1.0f, 1.0f, 1.0f } },
	{ 9999, { 1.0f, 1.0f, 1.0f } },
} ;
static const OP_KEY op4_tone1[8] = {
	{ 1, 1.0f },
	{ 60, 0.0f },
	{ 120, 1.0f },
	{ 180, 0.0f },
	{ 240, 1.0f },
	{ 300, 0.0f },
	{ 360, 1.0f },
	{ 9999, 9999.0f },
} ;
static const OP_KEY3 *op4_tone_tbl[2] = {
	op4_tone0,
	( const OP_KEY3 * )op4_tone1,
} ;

/* the texture's scroll, by the step */
static const Float op4_uv_tbl[8][2] = {
	{ 0.0f, 0.0f },
	{ 0.25f, 0.0f },
	{ 0.5f, 0.0f },
	{ 0.75f, 0.0f },
	{ 0.0f, 0.5f },
	{ 0.25f, 0.5f },
	{ 0.5f, 0.5f },
	{ 0.75f, 0.5f },
} ;

/* ad_item40_07's models' alphas and rises, at their keys' times */
static const OP_KEY2 op4_key2_00[4] = {
	{ 1, 1.0f, -32.0f },
	{ 10, 1.0f, 125.0f },
	{ 20, 0.0f, 175.0f },
	{ 999999999, 0.0f, 175.0f },
} ;
static const OP_KEY2 op4_key2_01[4] = {
	{ 1, 1.0f, -36.0f },
	{ 10, 1.0f, 180.0f },
	{ 20, 0.0f, 260.0f },
	{ 999999999, 0.0f, 260.0f },
} ;
static const OP_KEY2 op4_key2_02[4] = {
	{ 1, 1.0f, -36.0f },
	{ 10, 1.0f, 280.0f },
	{ 20, 0.0f, 360.0f },
	{ 999999999, 0.0f, 360.0f },
} ;
static const OP_KEY2 op4_key2_03[4] = {
	{ 1, 1.0f, -50.0f },
	{ 10, 1.0f, 300.0f },
	{ 20, 0.0f, 420.0f },
	{ 999999999, 0.0f, 420.0f },
} ;
static const OP_KEY2 op4_key2_04[4] = {
	{ 1, 1.0f, -135.0f },
	{ 10, 1.0f, 320.0f },
	{ 20, 0.0f, 520.0f },
	{ 999999999, 0.0f, 520.0f },
} ;
static const OP_KEY2 *op4_key2_tbl[5] = {
	op4_key2_00,
	op4_key2_01,
	op4_key2_02,
	op4_key2_03,
	op4_key2_04,
} ;


/*==============================================================*/
/*	Shown as it stands											*/
/*==============================================================*/
static void ad_item40_00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= OBJ_SCALE ;
		break ;
	case 1:
		break ;
	}
}

/*==============================================================*/
/*	Sets two models at each of its keys' times					*/
/*==============================================================*/
static void ad_item40_01( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = 0 ;
		w->routine_2 = 0 ;
		w->in_screen = 0 ;
	case 1:
		if( ck_sec >= op4_spawn_tbl[w->routine_3].time ){
#ifdef TARGET_DC
			if( ( nw = Pull_work( NULL, 1, 1 ) ) == NULL ) return ;
#else
			if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
#endif
			nw->jmp_addr = ad_item40 ;
			if( op4_spawn_time[w->routine_2] == op4_spawn_tbl[w->routine_3].time ) nw->dir = 11 ;
			else nw->dir = 48 ;
			nw->obj_no = nw->dir ;
			nw->obj = scene_head->obj[nw->dir] ;
			nw->type = 2 ;
			nw->type0 = 0 ;
			nw->id = 0 ;
			nw->pl_type = 0 ;
			nw->rate_x = 0 ;
			nw->rate_y = 0 ;
			nw->rate_gx = 0 ;
			nw->timer0 = 0 ;
			nw->pos = op4_spawn_tbl[w->routine_3].val ;
#ifdef TARGET_DC
			if( ( nw = Pull_work( NULL, 1, 1 ) ) == NULL ) return ;
#else
			if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
#endif
			nw->jmp_addr = ad_item40 ;
			if( op4_spawn_time[w->routine_2] == op4_spawn_tbl[w->routine_3].time ) nw->dir = 12 ;
			else nw->dir = 49 ;
			nw->obj_no = nw->dir ;
			nw->obj = scene_head->obj[nw->dir] ;
			nw->type = 2 ;
			nw->type0 = 1 ;
			nw->id = 0 ;
			nw->pl_type = 0 ;
			nw->rate_x = 0 ;
			nw->rate_y = 0 ;
			nw->rate_gx = 0 ;
			nw->timer0 = 0 ;
			nw->pos = op4_spawn_tbl[w->routine_3].val ;
			w->routine_3 ++ ;
			if( op4_spawn_tbl[w->routine_3].time == 9999 ) Push_work( w ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Sized by its keys from its count, which starts as far into	*/
/*	them as it was told; two of them scroll their texture		*/
/*==============================================================*/
static void ad_item40_02( PLAYER_WORK *w )
{
	int i ;

	switch( w->routine_0 ){
	case 0:
		while( w->timer0 > KEY3( w )[w->routine_3].time ) w->routine_3 ++ ;
		w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FACE_Y ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		switch( w->dir ){
		case 11:
		case 12:
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			break ;
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
	case 1:
		if( ++ w->timer0 >= KEY3( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			if( KEY3( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->scale.x = KEY_CALC( KEY3( w ), w->routine_3, val.x, w->timer0 ) ;
		w->scale.y = KEY_CALC( KEY3( w ), w->routine_3, val.y, w->timer0 ) ;
		w->scale.z = KEY_CALC( KEY3( w ), w->routine_3, val.z, w->timer0 ) ;
		w->scale.x *= 10.0f ;
		w->scale.y *= 10.0f ;
		w->scale.z *= 10.0f ;
		switch( w->dir ){
		case 11:
			switch( w->routine_2 ){
			case 0:
				if( w->timer0 >= 5 ){
					w->routine_2 ++ ;
					w->scroll_u = 0.375f ;
				}
				break ;
			}
			break ;
		case 12:
			switch( w->routine_2 ){
			case 0:
				if( w->timer0 >= 7 ) w->routine_2 ++ ;
				break ;
			case 1:
				i = ( ( w->timer0 - 7 ) / 3 ) & 7 ;
				w->scroll_u = op4_uv_tbl[i][0] ;
				w->scroll_v = op4_uv_tbl[i][1] ;
				break ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Sized and moved from where it was set by its keys, from its	*/
/*	count, which starts as far into them as it was told			*/
/*==============================================================*/
static void ad_item40_03( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		while( w->timer0 > op4_keysp[w->routine_3].time ) w->routine_3 ++ ;
		w->acc = w->pos ;
		w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FACE_Y ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( ++ w->timer0 >= op4_keysp[w->routine_3].time ){
			w->routine_3 ++ ;
			if( op4_keysp[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->spd.x = KEY_CALC( op4_keysp, w->routine_3, pos.x, w->timer0 ) ;
		w->spd.y = KEY_CALC( op4_keysp, w->routine_3, pos.y, w->timer0 ) ;
		w->spd.z = KEY_CALC( op4_keysp, w->routine_3, pos.z, w->timer0 ) ;
		w->pos.x = w->acc.x + w->spd.x ;
		w->pos.y = w->acc.y + w->spd.y ;
		w->pos.z = w->acc.z + w->spd.z ;
		w->scale.x = KEY_CALC( op4_keysp, w->routine_3, scale.x, w->timer0 ) ;
		w->scale.y = KEY_CALC( op4_keysp, w->routine_3, scale.y, w->timer0 ) ;
		w->scale.z = KEY_CALC( op4_keysp, w->routine_3, scale.z, w->timer0 ) ;
		w->scale.x *= 10.0f ;
		w->scale.y *= 10.0f ;
		w->scale.z *= 10.0f ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	Grows up at its time, setting five models, then fades out	*/
/*==============================================================*/
static void ad_item40_04( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;
	int i ;

	switch( w->routine_0 ){
	case 0:
		w->pos = op4_place_tbl[w->type0].val ;
		w->scale.x = 1.0f ;
		w->scale.y = 0.0f ;
		w->scale.z = 1.0f ;
		w->draw_type |= OBJ_POS | OBJ_SCALE ;
		w->routine_0 ++ ;
		w->timer0 = 10 ;
		w->in_screen = 1 ;
		w->scale.x *= 10.0f ;
		w->scale.y *= 10.0f ;
		w->scale.z *= 10.0f ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( ck_sec >= op4_place_tbl[w->type0].time ){
				w->routine_1 ++ ;
				for( i = 0 ; i < 5 ; i ++ ){
#ifdef TARGET_DC
					if( ( nw = Pull_work( NULL, 1, 1 ) ) == NULL ) return ;
#else
					if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
#endif
					nw->jmp_addr = ad_item40 ;
					nw->dir = i + 6 ;
					nw->obj_no = nw->dir ;
					nw->obj = scene_head->obj[nw->dir] ;
					nw->type = 7 ;
					nw->type0 = i ;
					nw->id = 0 ;
					nw->pl_type = 0 ;
					nw->rate_x = 0 ;
					nw->rate_y = 0 ;
					nw->rate_gx = 0 ;
					nw->timer0 = 0 ;
					nw->pos = op4_place_tbl[w->type0].val ;
				}
			}
			break ;
		case 1:
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->timer0 = 20 ;
				w->scale.y = 0.7f ;
				w->col.a = 1.0f ;
				w->draw_type |= OBJ_TRNSL ;
			} else {
				w->scale.y += 0.7f / 10.0f ;
			}
			w->scale.y *= 10.0f ;
			break ;
		case 2:
			if( -- w->timer0 <= 0 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			w->scale.y += 0.3f / 20.0f ;
			w->col.a -= 1.0f / 20.0f ;
			w->scale.y *= 10.0f ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Its fade colour and scroll, or its alpha, by its keys from	*/
/*	its own count												*/
/*==============================================================*/
static void ad_item40_05( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( w->type0 == 0 ){
			w->col.r = TONE( w )[0].val.x ;
			w->col.g = TONE( w )[0].val.y ;
			w->col.b = TONE( w )[0].val.z ;
			w->draw_type |= OBJ_FADE ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			w->draw_type |= OBJ_UV_SCROLL ;
		} else {
			w->col.a = ALPHA( w )[0].val ;
			w->draw_type |= OBJ_POS | OBJ_TRNSL ;
			w->pos.x = 0.0f ;
			w->pos.y = -54.95f ;
			w->pos.z = 0.0f ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
		}
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= OBJ_SCALE ;
		w->timer0 = 0 ;
		break ;
	case 1:
		if( w->type0 == 0 ){
			if( ++ w->timer0 >= TONE( w )[w->routine_3].time ){
				w->routine_3 ++ ;
				if( TONE( w )[w->routine_3].time == 9999 ){
					w->in_screen = 0 ;
					Push_work( w ) ;
					return ;
				}
			}
			w->col.r = KEY_CALC( TONE( w ), w->routine_3, val.x, w->timer0 ) ;
			w->col.g = KEY_CALC( TONE( w ), w->routine_3, val.y, w->timer0 ) ;
			w->col.b = KEY_CALC( TONE( w ), w->routine_3, val.z, w->timer0 ) ;
			w->scroll_u += 0.001953125f ;
			if( w->scroll_u >= 1.0f ) w->scroll_u -= 1.0f ;
		} else {
			if( ++ w->timer0 >= ALPHA( w )[w->routine_3].time ){
				w->routine_3 ++ ;
				if( ALPHA( w )[w->routine_3].time == 9999 ){
					w->in_screen = 0 ;
					Push_work( w ) ;
					return ;
				}
			}
			w->col.a = KEY_CALC( ALPHA( w ), w->routine_3, val, w->timer0 ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Rises by its keys, turning, then fades out					*/
/*==============================================================*/
static void ad_item40_06( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= RISE( w )[0].time ){
			w->pos = RISE( w )[0].val ;
			w->rot.z = 0.0f ;
			w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FACE_X | OBJ_FACE_Y ;
			w->timer0 = 40 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		if( ck_sec >= RISE( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			if( RISE( w )[w->routine_3].time == 9999 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->pos.x = KEY_CALC( RISE( w ), w->routine_3, val.x, ck_sec ) ;
		w->pos.y = KEY_CALC( RISE( w ), w->routine_3, val.y, ck_sec ) ;
		w->pos.z = KEY_CALC( RISE( w ), w->routine_3, val.z, ck_sec ) ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		w->rot.z += 1.4f ;
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->timer0 = 10 ;
				w->routine_1 ++ ;
			}
			break ;
		case 1:
			if( -- w->timer0 <= 0 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			} else w->col.a -= 0.1f ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Rises from where it was set and fades by its keys, from its	*/
/*	own count													*/
/*==============================================================*/
static void ad_item40_07( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->acc = w->pos ;
		w->col.a = 1.0f ;
		w->draw_type |= OBJ_POS | OBJ_TRNSL ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= OBJ_SCALE ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
		if( ++ w->timer0 >= KEY2( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			/* the end looked for in the other table */
			if( op4_keysp[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->spd.y = KEY_CALC( KEY2( w ), w->routine_3, y, w->timer0 ) ;
		w->col.a = KEY_CALC( KEY2( w ), w->routine_3, x, w->timer0 ) ;
		w->pos.y = w->acc.y + w->spd.y ;
		w->pos.y *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "op4.c" End of File	*/

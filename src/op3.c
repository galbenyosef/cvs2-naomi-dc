/* The opening's fourth part: its models, set up from tables or by another model, then each placed,
   sized, turned and moved by keys timed to ck_sec or to its own count. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#include "op.h"

static void ad_item30( PLAYER_WORK *w ) ;
static void ad_item30_00( PLAYER_WORK *w ) ;
static void ad_item30_01( PLAYER_WORK *w ) ;
static void ad_item30_02( PLAYER_WORK *w ) ;
static void ad_item30_03( PLAYER_WORK *w ) ;
static void ad_item30_04( PLAYER_WORK *w ) ;
static void ad_item30_05( PLAYER_WORK *w ) ;
static void ad_item30_06( PLAYER_WORK *w ) ;
static void ad_item30_07( PLAYER_WORK *w ) ;
static void ad_item30_08( PLAYER_WORK *w ) ;
static void ad_item30_09( PLAYER_WORK *w ) ;
static void ad_item30_0a( PLAYER_WORK *w ) ;
static void ad_item30_0b( PLAYER_WORK *w ) ;

/* a model's keys in each table */
#define KEY3( w )	op3_key3_tbl[( w )->type0]
#define KEYSP( w )	op3_keysp_tbl[( w )->type0]
#define KEY2( w )	op3_key2_tbl[( w )->type0]
/* a value at the time t between keys no - 1 and no of k */
#define KEY_CALC( k, no, v, t )	( ( k )[( no ) - 1].v + ( ( k )[no].v - ( k )[( no ) - 1].v ) \
	/ ( Float )( ( k )[no].time - ( k )[( no ) - 1].time ) * ( Float )( ( t ) - ( k )[( no ) - 1].time ) )
/* the same, the step multiplied first */
#define KEY_CALC2( k, no, v )	( ( k )[( no ) - 1].v + ( ( k )[no].v - ( k )[( no ) - 1].v ) \
	* ( Float )( ck_sec - ( k )[( no ) - 1].time ) / ( Float )( ( k )[no].time - ( k )[( no ) - 1].time ) )
/* the axis ad_item30_09's models rise and grow along */
#ifdef TARGET_DC
#define RISE	z
#else
#define RISE	y
#endif

/* where the third model is placed */
static const VEC3 op3_place_tbl[1] = {
	{ 0.0f, 0.0f, -30.5f },
} ;

/*==============================================================*/
/*	The models of the fourth part's list 0, from a table			*/
/*==============================================================*/
void ad_demo_set30( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
		0, 0, 0, 0, 0, 0, 0, 0,
		16, 1, 0, 0, 0, 0, 0, 0,
		19, 2, 0, 1, 0, 0, 0, 0,
		22, 3, 1, 0, 0, 0, 0, 0,
		23, 3, 2, 0, 0, 0, 0, 0,
		24, 3, 3, 0, 0, 0, 0, 0,
		25, 3, 4, 0, 0, 0, 0, 0,
		26, 3, 5, 0, 0, 0, 0, 0,
		28, 3, 6, 0, 0, 0, 0, 0,
		29, 3, 7, 0, 0, 0, 0, 0,
		17, 4, 8, 10, 0, 0, 0, 0,
		18, 4, 9, 10, 0, 0, 0, 0,
		30, 5, 0, 0, 0, 0, 0, 0,
		31, 5, 1, 0, 0, 0, 0, 0,
		0, 6, 0, 0, 0, 0, 0, 0,
		27, 4, 8, 10, 0, 0, 0, 0,
		27, 4, 9, 10, 0, 0, 0, 0,
		32, 2, 19, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 18 ; i ++ ){
		if( ( w = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
		w->jmp_addr = ad_item30 ;
		/* a model's bytes: dir its model, type its routine, type0 its keys, id its place (op3_pos_tbl) */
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

/* the first models' turns and places, at their keys' times */
static const OP_KEYTP op3_turn_key[22] = {
	{ 34839549, 70.58f, { 0.0f, 208.64f, 604.57f } },
	{ 35043201, 68.7497f, { 0.0f, 164.0f, 484.84f } },
	{ 35269481, 69.23f, { 0.0f, 115.9f, 354.11f } },
	{ 35382621, 67.96f, { 0.0f, 92.34f, 289.3833f } },
	{ 35495761, 67.9499f, { 0.0f, 68.95f, 224.718f } },
	{ 35608901, 77.97f, { 0.0f, 44.36f, 161.1f } },
	{ 35722041, 91.1f, { 0.0f, 20.0f, 104.93f } },
	{ 35835181, 90.25f, { 0.0f, 18.87f, 49.17f } },
	{ 35948321, 85.94f, { 0.0f, 29.8f, 77.0f } },
	{ 36061461, 90.09f, { 0.0f, 16.67f, 24.44f } },
	{ 36174601, 90.0f, { 0.0f, 15.5f, 20.72f } },
	{ 36287741, 90.0f, { 0.0f, 15.5f, 20.33f } },
	{ 36400881, 90.0f, { 0.0f, 15.5f, 19.95f } },
	{ 36514021, 89.99f, { 0.0f, 15.35f, 18.73f } },
	{ 36627161, 90.0f, { 0.0f, 15.21f, 17.51f } },
	{ 36740301, 90.0f, { 0.0f, 15.53f, 17.25f } },
	{ 36853441, 90.0f, { 0.0f, 15.84f, 16.99f } },
	{ 36966581, 90.0f, { 0.0f, 15.28f, 16.1f } },
	{ 37079721, 90.0f, { 0.0f, 15.31f, 15.28f } },
	{ 37192861, 90.0f, { 0.0f, 15.66f, 14.11f } },
	{ 37306001, 90.0f, { 0.0f, 15.49f, 12.96f } },
	{ 999999999, 90.0f, { 0.0f, 15.49f, 12.96f } },
} ;

/* the models' sizes or places, at their keys' times */
static const OP_KEY3 op3_key3_00[6] = {
	{ 37168040, { 0.0f, 0.0f, 0.0f } },
	{ 37450634, { 5.0f, 5.0f, 5.0f } },
	{ 37694720, { 8.5f, 8.5f, 8.5f } },
	{ 37950410, { 11.2f, 11.2f, 11.2f } },
	{ 39385115, { 11.2f, 11.2f, 11.2f } },
	{ 999999999, { 1.0f, 1.0f, 1.0f } },
} ;
static const OP_KEY3 op3_key3_01[4] = {
	{ 37581080, { 0.0f, -10.0f, -11.0f } },
	{ 37723130, { 0.0f, 10.0f, -11.0f } },
	{ 37893590, { 0.0f, 14.0f, -11.0f } },
	{ 999999999, { 0.0f, 14.0f, -11.0f } },
} ;
static const OP_KEY3 op3_key3_02[4] = {
	{ 37581080, { 0.0f, -8.0f, -11.0f } },
	{ 37723130, { 0.0f, 14.5f, -11.0f } },
	{ 37893590, { 0.0f, 18.5f, -11.0f } },
	{ 999999999, { 0.0f, 18.5f, -11.0f } },
} ;
static const OP_KEY3 op3_key3_03[4] = {
	{ 37581080, { 0.0f, -10.0f, -11.0f } },
	{ 37723130, { 0.0f, 11.0f, -11.0f } },
	{ 37893590, { 0.0f, 15.5f, -11.0f } },
	{ 999999999, { 0.0f, 15.5f, -11.0f } },
} ;
static const OP_KEY3 op3_key3_04[4] = {
	{ 37581080, { 0.0f, -11.0f, -11.0f } },
	{ 37723130, { 0.0f, 19.0f, -11.0f } },
	{ 37893590, { 0.0f, 25.0f, -11.0f } },
	{ 999999999, { 0.0f, 25.0f, -11.0f } },
} ;
static const OP_KEY3 op3_key3_05[4] = {
	{ 37581080, { 0.0f, -9.5f, -11.0f } },
	{ 37723130, { 0.0f, 22.0f, -11.0f } },
	{ 37893590, { 0.0f, 28.0f, -11.0f } },
	{ 999999999, { 0.0f, 28.0f, -11.0f } },
} ;
static const OP_KEY3 op3_key3_06[3] = {
	{ 37723130, { 4.59f, -10.0f, -18.8f } },
	{ 38433380, { 4.59f, 42.0f, -18.8f } },
	{ 999999999, { 4.59f, 42.0f, -18.8f } },
} ;
static const OP_KEY3 op3_key3_07[3] = {
	{ 37723130, { -3.85f, -13.0f, -17.9f } },
	{ 38433380, { -3.85f, 36.0f, -17.9f } },
	{ 999999999, { -3.85f, 36.0f, -17.9f } },
} ;
static const OP_KEY3 op3_key3_08[5] = {
	{ 34834516, { 13.0f, 0.0f, 0.0f } },
	{ 35344771, { 13.0f, 0.0f, 0.0f } },
	{ 36515900, { 10.5f, 0.0f, 0.0f } },
	{ 39342500, { 10.5f, 0.0f, 0.0f } },
	{ 999999999, { 10.5f, 0.0f, 0.0f } },
} ;
static const OP_KEY3 op3_key3_09[5] = {
	{ 34834516, { -13.0f, 0.0f, 0.0f } },
	{ 35344771, { -13.0f, 0.0f, 0.0f } },
	{ 36515900, { -10.5f, 0.0f, 0.0f } },
	{ 39342500, { -10.5f, 0.0f, 0.0f } },
	{ 999999999, { -10.5f, 0.0f, 0.0f } },
} ;
static const OP_KEY3 op3_key3_10[6] = {
	{ 34867206, { 1.0f, 1.0f, 1.0f } },
	{ 37494110, { 1.0f, 1.0f, 1.0f } },
	{ 37581080, { 0.3f, 0.248f, 0.107f } },
	{ 37652105, { 0.0f, 0.0f, 0.0f } },
	{ 39342500, { 0.0f, 0.0f, 0.0f } },
	{ 999999999, { 0.0f, 0.0f, 0.0f } },
} ;
static const OP_KEY3 op3_key3_11[7] = {
	{ 1, { 6.0f, 0.0f, 6.0f } },
	{ 2, { 6.0f, 0.0f, 6.0f } },
	{ 4, { 8.0f, 10.0f, 10.0f } },
	{ 5, { 8.0f, 14.0f, 10.0f } },
	{ 8, { 8.0f, 11.0f, 10.0f } },
	{ 41, { 8.0f, 11.0f, 10.0f } },
	{ 999999999, { 12.5f, 0.0f, 12.5f } },
} ;
static const OP_KEY3 op3_key3_12[6] = {
	{ 2, { 10.0f, 0.0f, 10.0f } },
	{ 4, { 8.0f, 7.0f, 10.0f } },
	{ 5, { 8.0f, 8.0f, 10.0f } },
	{ 7, { 8.5f, 11.0f, 10.0f } },
	{ 8, { 8.5f, 0.0f, 10.0f } },
	{ 999999999, { 12.5f, 0.0f, 12.5f } },
} ;
static const OP_KEY3 op3_key3_13[5] = {
	{ 7, { 10.0f, 0.0f, 10.0f } },
	{ 8, { 10.0f, 15.0f, 10.0f } },
	{ 31, { 10.0f, 15.0f, 10.0f } },
	{ 32, { 10.0f, 0.0f, 10.0f } },
	{ 999999999, { 12.5f, 0.0f, 12.5f } },
} ;
static const OP_KEY3 op3_key3_14[5] = {
	{ 37192861, { 0.0f, 0.0f, 0.0f } },
	{ 37419141, { 3.5f, 5.0f, 5.0f } },
	{ 37871701, { 10.0f, 10.0f, 10.0f } },
	{ 38437401, { 15.0f, 15.0f, 10.0f } },
	{ 999999999, { 15.0f, 15.0f, 10.0f } },
} ;
static const OP_KEY3 op3_key3_15[5] = {
	{ 37192861, { 0.0f, 0.0f, 0.0f } },
	{ 37419141, { 3.5f, 5.0f, 5.0f } },
	{ 37871701, { 10.0f, 10.0f, 10.0f } },
	{ 38437401, { 15.0f, 15.0f, 10.0f } },
	{ 999999999, { 15.0f, 15.0f, 10.0f } },
} ;
static const OP_KEY3 op3_key3_16[5] = {
	{ 37192861, { 0.0f, 0.0f, 0.0f } },
	{ 37419141, { 4.5f, 4.5f, 5.0f } },
	{ 37871701, { 10.0f, 10.0f, 10.0f } },
	{ 38437401, { 15.0f, 12.5f, 10.0f } },
	{ 999999999, { 15.0f, 12.5f, 10.0f } },
} ;
static const OP_KEY3 op3_key3_17[5] = {
	{ 37192861, { 0.0f, 0.0f, 0.0f } },
	{ 37419141, { 4.5f, 4.5f, 5.0f } },
	{ 37871701, { 10.0f, 10.0f, 10.0f } },
	{ 38437401, { 15.0f, 12.5f, 10.0f } },
	{ 999999999, { 15.0f, 12.5f, 10.0f } },
} ;
static const OP_KEY3 op3_key3_18[3] = {
	{ 37192861, { 0.0f, 0.0f, 0.0f } },
	{ 37306001, { 10.0f, 10.0f, 10.0f } },
	{ 999999999, { 10.0f, 10.0f, 10.0f } },
} ;
static const OP_KEY3 op3_key3_19[3] = {
	{ 37168040, { 0.0f, 0.0f, 0.0f } },
	{ 37276730, { 20.0f, 15.0f, 20.0f } },
	{ 999999999, { 20.0f, 15.0f, 20.0f } },
} ;

/* the models' sizes and places, at their keys' times */
static const OP_KEYSP op3_keysp00[5] = {
	{ 37879385, { 0.0f, 0.0f, 0.0f }, { 24.0f, 5.17f, -107.49f } },
	{ 37964615, { 20.0f, 10.0f, 10.0f }, { 24.0f, 5.17f, -107.49f } },
	{ 38120870, { 20.0f, 10.0f, 10.0f }, { 24.0f, 54.96f, -78.74f } },
	{ 39385115, { 20.0f, 10.0f, 10.0f }, { 24.0f, 54.96f, -78.74f } },
	{ 999999999, { 20.0f, 10.0f, 10.0f }, { 24.0f, 54.96f, -78.74f } },
} ;
static const OP_KEYSP op3_keysp01[5] = {
	{ 37879385, { 0.0f, 0.0f, 0.0f }, { -24.0f, 5.17f, -110.49f } },
	{ 37964615, { 20.0f, 10.0f, 10.0f }, { -24.0f, 5.17f, -110.49f } },
	{ 38120870, { 20.0f, 10.0f, 10.0f }, { -24.0f, 54.96f, -81.74f } },
	{ 39385115, { 20.0f, 10.0f, 10.0f }, { -24.0f, 54.96f, -81.74f } },
	{ 999999999, { 20.0f, 10.0f, 10.0f }, { -24.0f, 54.96f, -81.74f } },
} ;
static const OP_KEYSP op3_keysp02[4] = {
	{ 1, { 5.0f, 5.0f, 10.0f }, { 0.0f, 0.0f, 0.0f } },
	{ 15, { 23.0f, 12.0f, 10.0f }, { 0.0f, 157.0f, 0.0f } },
	{ 18, { 28.0f, 10.0f, 10.0f }, { 0.0f, 185.0f, 0.0f } },
	{ 999999999, { 10.0f, 10.0f, 10.0f }, { 0.0f, 160.0f, 0.0f } },
} ;
static const OP_KEYSP op3_keysp03[4] = {
	{ 38233749, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
	{ 38324261, { 5.6f, 5.6f, 5.6f }, { 0.0f, 0.0f, 1.0f } },
	{ 38414773, { 10.0f, 10.0f, 10.0f }, { 0.0f, 0.0f, 1.0f } },
	{ 999999999, { 10.0f, 10.0f, 10.0f }, { 0.0f, 22.0f, -1.0f } },
} ;
static const OP_KEYSP op3_keysp04[3] = {
	{ 37532281, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
	{ 38097981, { 10.0f, 10.0f, 10.0f }, { 0.0f, 0.0f, 3.5f } },
	{ 999999999, { 10.0f, 10.0f, 10.0f }, { 0.0f, 15.5f, 11.0f } },
} ;

/* the models ad_item30_06 sets, at its keys' times: their count and place */
static const OP_SPAWN op3_spawn_tbl[31] = {
	{ 34590641, -10, { 247.54f, 45.0f, -1092.25f } },
	{ 34635897, -8, { -521.65f, 0.0f, -965.78f } },
	{ 34658525, -7, { -257.99f, 0.0f, -210.85f } },
	{ 34658525, -7, { -128.53f, 0.0f, 299.98f } },
	{ 34726409, -4, { 186.19f, 0.0f, 33.33f } },
	{ 34726409, -4, { -24.86f, 0.0f, -181.0f } },
	{ 34749037, -3, { 66.74f, 0.0f, 342.38f } },
	{ 34771665, -2, { -464.12f, 28.0f, -1446.93f } },
	{ 34771665, -2, { 451.1f, 45.0f, -1331.0f } },
	{ 34794293, -1, { -189.15f, 0.0f, -1094.87f } },
	{ 34794293, -1, { 34.57f, 0.0f, 170.18f } },
	{ 34816921, 0, { -112.78f, 0.0f, 76.45f } },
	{ 34862177, 2, { -27.81f, 0.0f, 231.19f } },
	{ 34952689, 6, { 15.1f, 0.0f, -131.85f } },
	{ 34952689, 6, { -453.23f, 32.0f, -1678.42f } },
	{ 34975317, 7, { 23.38f, 0.0f, 57.41f } },
	{ 34997945, 8, { 187.73f, 0.0f, -269.83f } },
	{ 35065829, 11, { 495.55f, 45.0f, -973.0f } },
	{ 35088457, 12, { -19.61f, 0.0f, 126.14f } },
	{ 35224225, 18, { -367.34f, 0.0f, -1037.38f } },
	{ 35337365, 23, { 96.8f, 0.0f, -111.83f } },
	{ 35405249, 26, { -67.43f, 0.0f, -99.04f } },
	{ 35495761, 30, { -33.41f, 0.0f, 32.85f } },
	{ 35563645, 33, { 61.43f, 0.0f, 402.83f } },
	{ 35631529, 36, { 22.82f, 0.0f, -64.67f } },
	{ 35699413, 39, { -94.51f, 0.0f, -269.39f } },
	{ 35722041, 40, { 6.77f, 0.0f, -232.41f } },
	{ 36581905, 78, { -0.77f, 5.0f, -355.402f } },
	{ 36830813, 89, { -35.0f, 0.0f, -79.46f } },
	{ 36876069, 91, { 23.01f, 0.0f, -98.3f } },
	{ 9999, 9999, { 9999.0f, 9999.0f, 9999.0f } },
} ;

/* where a model is placed */
#ifdef TARGET_DC
static const VEC3 op3_pos_tbl[8] = {
	{ 16.5f, 0.2f, 0.2f }, { 11.0f, -0.01f, 0.0f },
	{ 5.5f, -0.02f, 0.0f }, { 0.0f, -0.03f, 0.0f },
	{ -5.5f, -0.04f, 0.0f }, { -11.0f, -0.05f, 0.0f },
	{ -16.5f, -0.06f, 0.0f }, { 16.5f, 0.2f, 0.2f },
} ;
#else
static const VEC3 op3_pos_tbl[7] = {
	{ 16.5f, 0.0f, 0.0f }, { 11.0f, 0.0f, 0.0f },
	{ 5.5f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ -5.5f, 0.0f, 0.0f }, { -11.0f, 0.0f, 0.0f },
	{ -16.5f, 0.0f, 0.0f },
} ;
#endif

/* the models' heights and sizes, at their keys' times */
static const OP_KEY2 op3_key2_00[3] = {
	{ 37151415, 1.0f, 0.0f },
	{ 37195455, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_01[5] = {
	{ 37151415, 0.0f, -4.0f },
	{ 37195455, 1.0f, 0.0f },
	{ 37239495, 1.0f, 0.0f },
	{ 37283535, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_02[5] = {
	{ 37239495, 0.0f, -4.0f },
	{ 37283535, 1.0f, 0.0f },
	{ 37327575, 1.0f, 0.0f },
	{ 37371615, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_03[5] = {
	{ 37327575, 0.0f, -4.0f },
	{ 37371615, 1.0f, 0.0f },
	{ 37415655, 1.0f, 0.0f },
	{ 37470705, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_04[5] = {
	{ 37415655, 0.0f, -4.0f },
	{ 37470705, 1.0f, 0.0f },
	{ 37525755, 1.0f, 0.0f },
	{ 37580805, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_05[5] = {
	{ 37525755, 0.0f, -4.0f },
	{ 37580805, 1.0f, 0.0f },
	{ 37635855, 1.0f, 0.0f },
	{ 37701915, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_06[5] = {
	{ 37635855, 0.0f, -4.0f },
	{ 37701915, 1.0f, 0.0f },
	{ 37767975, 1.0f, 0.0f },
	{ 37845045, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_07[5] = {
	{ 37767975, 0.0f, -4.0f },
	{ 37845045, 1.0f, 0.0f },
	{ 37933125, 1.0f, 0.0f },
	{ 38032215, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_08[5] = {
	{ 37933125, 0.0f, -4.0f },
	{ 38032215, 1.0f, 0.0f },
	{ 38131305, 1.0f, 0.0f },
	{ 38241405, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_09[5] = {
	{ 38131305, 0.0f, -4.0f },
	{ 38241405, 1.0f, 0.0f },
	{ 38384535, 1.0f, 0.0f },
	{ 38461605, 0.0f, 4.0f },
	{ 999999999, 0.0f, 4.0f },
} ;
static const OP_KEY2 op3_key2_10[5] = {
	{ 38384535, 0.0f, -4.0f },
	{ 38461605, 1.0f, 0.0f },
	{ 38968065, 1.0f, 0.0f },
	{ 38979075, 0.0f, 0.0f },
	{ 999999999, 0.0f, 0.0f },
} ;
static const OP_KEY2 op3_key2_11[4] = {
	{ 37151415, 1.0f, 0.0f },
	{ 38384535, 1.0f, 0.0f },
	{ 38461605, 0.0f, 4.0f },
	{ 999999999, 0.0f, 0.0f },
} ;
static const OP_KEY2 op3_key2_12[5] = {
	{ 38384535, 0.0f, -4.0f },
	{ 38461605, 1.0f, 0.0f },
	{ 38957055, 1.0f, 0.0f },
	{ 38968065, 0.0f, 0.0f },
	{ 999999999, 0.0f, 0.0f },
} ;
static const OP_KEY2 op3_key2_13[5] = {
	{ 38384535, 0.0f, -4.0f },
	{ 38461605, 1.0f, 0.0f },
	{ 38924025, 1.0f, 0.0f },
	{ 38935035, 0.0f, 0.0f },
	{ 999999999, 0.0f, 0.0f },
} ;
static const OP_KEY2 op3_key2_14[5] = {
	{ 38384535, 0.0f, -4.0f },
	{ 38461605, 1.0f, 0.0f },
	{ 38890995, 1.0f, 0.0f },
	{ 38902005, 0.0f, 0.0f },
	{ 999999999, 0.0f, 0.0f },
} ;
static const OP_KEY2 op3_key2_15[5] = {
	{ 38384535, 0.0f, -4.0f },
	{ 38461605, 1.0f, 0.0f },
	{ 38902005, 1.0f, 0.0f },
	{ 38913015, 0.0f, 0.0f },
	{ 999999999, 0.0f, 0.0f },
} ;
static const OP_KEY2 op3_key2_16[5] = {
	{ 38384535, 0.0f, -4.0f },
	{ 38461605, 1.0f, 0.0f },
	{ 38935035, 1.0f, 0.0f },
	{ 38946045, 0.0f, 0.0f },
	{ 999999999, 0.0f, 0.0f },
} ;

/* when each of the last models shows */
#ifdef TARGET_DC
static const Sint32 op3_time0[7] = { 38979075, 38968065, 38935035, 38902005, 38913015, 38935035, 38946045 } ;
static const Sint32 op3_time1[7] = { 39034125, 39023115, 38990085, 38957055, 38968065, 38990085, 39001095 } ;
#else
static const Sint32 op3_time0[7] = { 38595797, 38573169, 38505285, 38437401, 38460029, 38505285, 38527913 } ;
static const Sint32 op3_time1[7] = { 38708937, 38686309, 38618425, 38550541, 38573169, 38618425, 38641053 } ;
#endif


/*==============================================================*/
/*	The models of the fourth part's list 1, from a table			*/
/*==============================================================*/
void ad_demo_set31( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
#ifdef TARGET_DC
		9, 9, 11, 5, 0, 0, 0, 0,
		9, 9, 11, 4, 0, 0, 0, 0,
		9, 9, 11, 3, 0, 0, 0, 0,
		9, 9, 11, 2, 0, 0, 0, 0,
		9, 9, 11, 1, 0, 0, 0, 0,
		1, 9, 16, 6, 0, 0, 0, 0,
		10, 9, 13, 5, 0, 0, 0, 0,
		10, 9, 15, 4, 0, 0, 0, 0,
		10, 9, 14, 3, 0, 0, 0, 0,
		10, 9, 13, 2, 0, 0, 0, 0,
		10, 9, 12, 1, 0, 0, 0, 0,
		1, 9, 1, 7, 0, 0, 0, 0,
		2, 9, 2, 7, 0, 0, 0, 0,
		3, 9, 3, 7, 0, 0, 0, 0,
		4, 9, 4, 7, 0, 0, 0, 0,
		5, 9, 5, 7, 0, 0, 0, 0,
		6, 9, 6, 7, 0, 0, 0, 0,
		7, 9, 7, 7, 0, 0, 0, 0,
		8, 9, 8, 7, 0, 0, 0, 0,
		9, 9, 9, 7, 0, 0, 0, 0,
		10, 9, 10, 7, 0, 0, 0, 0,
		14, 10, 0, 6, 0, 0, 0, 0,
		14, 10, 0, 5, 0, 0, 0, 0,
		14, 10, 0, 4, 0, 0, 0, 0,
		14, 10, 0, 3, 0, 0, 0, 0,
		14, 10, 0, 2, 0, 0, 0, 0,
		14, 10, 0, 1, 0, 0, 0, 0,
		14, 10, 0, 0, 0, 0, 0, 0,
		15, 10, 1, 6, 0, 0, 0, 0,
		15, 10, 1, 5, 0, 0, 0, 0,
		15, 10, 1, 4, 0, 0, 0, 0,
		15, 10, 1, 3, 0, 0, 0, 0,
		15, 10, 1, 2, 0, 0, 0, 0,
		15, 10, 1, 1, 0, 0, 0, 0,
		15, 10, 1, 0, 0, 0, 0, 0,
#else
		1, 9, 1, 0, 0, 0, 0, 0,
		2, 9, 2, 0, 0, 0, 0, 0,
		3, 9, 3, 0, 0, 0, 0, 0,
		4, 9, 4, 0, 0, 0, 0, 0,
		5, 9, 5, 0, 0, 0, 0, 0,
		6, 9, 6, 0, 0, 0, 0, 0,
		7, 9, 7, 0, 0, 0, 0, 0,
		8, 9, 8, 0, 0, 0, 0, 0,
		9, 9, 9, 0, 0, 0, 0, 0,
		10, 9, 10, 0, 0, 0, 0, 0,
		9, 9, 11, 1, 0, 0, 0, 0,
		9, 9, 11, 2, 0, 0, 0, 0,
		9, 9, 11, 3, 0, 0, 0, 0,
		9, 9, 11, 4, 0, 0, 0, 0,
		9, 9, 11, 5, 0, 0, 0, 0,
		10, 9, 12, 1, 0, 0, 0, 0,
		10, 9, 13, 2, 0, 0, 0, 0,
		10, 9, 14, 3, 0, 0, 0, 0,
		10, 9, 15, 4, 0, 0, 0, 0,
		10, 9, 13, 5, 0, 0, 0, 0,
		1, 9, 16, 6, 0, 0, 0, 0,
		14, 10, 0, 0, 0, 0, 0, 0,
		14, 10, 0, 1, 0, 0, 0, 0,
		14, 10, 0, 2, 0, 0, 0, 0,
		14, 10, 0, 3, 0, 0, 0, 0,
		14, 10, 0, 4, 0, 0, 0, 0,
		14, 10, 0, 5, 0, 0, 0, 0,
		14, 10, 0, 6, 0, 0, 0, 0,
		15, 10, 1, 0, 0, 0, 0, 0,
		15, 10, 1, 1, 0, 0, 0, 0,
		15, 10, 1, 2, 0, 0, 0, 0,
		15, 10, 1, 3, 0, 0, 0, 0,
		15, 10, 1, 4, 0, 0, 0, 0,
		15, 10, 1, 5, 0, 0, 0, 0,
		15, 10, 1, 6, 0, 0, 0, 0,
#endif
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 35 ; i ++ ){
		if( ( w = Pull_work( NULL, 1, 1 ) ) == NULL ) return ;
		w->jmp_addr = ad_item30 ;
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

/* the texture's scroll, by the step */
static const Float op3_uv_tbl[8][2] = {
	{ 0.0f, 0.0f },
	{ 0.25f, 0.0f },
	{ 0.5f, 0.0f },
	{ 0.75f, 0.0f },
	{ 0.0f, 0.5f },
	{ 0.25f, 0.5f },
	{ 0.5f, 0.5f },
	{ 0.75f, 0.5f },
} ;


/*==============================================================*/
/*	The models of the fourth part's list 3, from a table			*/
/*==============================================================*/
void ad_demo_set32( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
		20, 11, 3, 0, 0, 0, 0, 0,
		21, 11, 4, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 3, 1 ) ) == NULL ) return ;
		w->jmp_addr = ad_item30 ;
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

/*==============================================================*/
/*	A model of the fourth part: the routine it was given			*/
/*==============================================================*/
static void ad_item30( PLAYER_WORK *w )
{
	static void ( *ad_item30_jmp[] )( PLAYER_WORK *w ) = {
		ad_item30_00,
		ad_item30_01,
		ad_item30_02,
		ad_item30_03,
		ad_item30_04,
		ad_item30_05,
		ad_item30_06,
		ad_item30_07,
		ad_item30_08,
		ad_item30_09,
		ad_item30_0a,
		ad_item30_0b,
	} ;

	ad_item30_jmp[w->type]( w ) ;
}

static const OP_KEY3 *op3_key3_tbl[20] = {
	op3_key3_00,
	op3_key3_01,
	op3_key3_02,
	op3_key3_03,
	op3_key3_04,
	op3_key3_05,
	op3_key3_06,
	op3_key3_07,
	op3_key3_08,
	op3_key3_09,
	op3_key3_10,
	op3_key3_11,
	op3_key3_12,
	op3_key3_13,
	op3_key3_14,
	op3_key3_15,
	op3_key3_16,
	op3_key3_17,
	op3_key3_18,
	op3_key3_19,
} ;

static const OP_KEYSP *op3_keysp_tbl[5] = {
	op3_keysp00,
	op3_keysp01,
	op3_keysp02,
	op3_keysp03,
	op3_keysp04,
} ;

static const OP_KEY2 *op3_key2_tbl[17] = {
	op3_key2_00,
	op3_key2_01,
	op3_key2_02,
	op3_key2_03,
	op3_key2_04,
	op3_key2_05,
	op3_key2_06,
	op3_key2_07,
	op3_key2_08,
	op3_key2_09,
	op3_key2_10,
	op3_key2_11,
	op3_key2_12,
	op3_key2_13,
	op3_key2_14,
	op3_key2_15,
	op3_key2_16,
} ;

static const Sint32 *op3_time_tbl[2] = {
	op3_time0,
	op3_time1,
} ;



/*==============================================================*/
/*	Shown where it stands										*/
/*==============================================================*/
static void ad_item30_00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.x = 0.0f ;
		w->pos.y = -1.0f ;
#ifdef TARGET_DC
		w->pos.z = -1700.0f ;
#else
		w->pos.z = -1500.0f ;
#endif
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= OBJ_POS | OBJ_SCALE ;
		break ;
	case 1:
		break ;
	}
}

/*==============================================================*/
/*	Turned and moved by its keys								*/
/*==============================================================*/
static void ad_item30_01( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= op3_turn_key[0].time ){
			w->pos = op3_turn_key[0].pos ;
			w->rot.x = op3_turn_key[0].rot ;
			w->draw_type |= OBJ_POS | OBJ_ROT_X ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= OBJ_SCALE ;
		}
		break ;
	case 1:
		if( ck_sec >= op3_turn_key[w->routine_3].time ){
			w->pos.x = op3_turn_key[w->routine_3].pos.x ;
			w->pos.y = op3_turn_key[w->routine_3].pos.y ;
			w->pos.z = op3_turn_key[w->routine_3].pos.z ;
			w->rot.x = op3_turn_key[w->routine_3].rot ;
			w->routine_3 ++ ;
			if( op3_turn_key[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		} else {
			w->pos.x = KEY_CALC( op3_turn_key, w->routine_3, pos.x, ck_sec ) ;
			w->pos.y = KEY_CALC( op3_turn_key, w->routine_3, pos.y, ck_sec ) ;
			w->pos.z = KEY_CALC( op3_turn_key, w->routine_3, pos.z, ck_sec ) ;
			w->rot.x = KEY_CALC( op3_turn_key, w->routine_3, rot, ck_sec ) ;
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	Sized by its keys where it stands							*/
/*==============================================================*/
static void ad_item30_02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= KEY3( w )[0].time ){
			w->pos = op3_place_tbl[0] ;
			if( w->id == 1 ) w->pos.z = -30.0f ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			w->scale.x = KEY3( w )[0].val.x ;
			w->scale.y = KEY3( w )[0].val.y ;
			w->scale.z = KEY3( w )[0].val.z ;
			w->draw_type |= OBJ_POS | OBJ_SCALE ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		if( ck_sec >= KEY3( w )[w->routine_3].time ){
			w->scale.x = KEY3( w )[w->routine_3].val.x ;
			w->scale.y = KEY3( w )[w->routine_3].val.y ;
			w->scale.z = KEY3( w )[w->routine_3].val.z ;
			w->routine_3 ++ ;
			if( KEY3( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		} else {
			w->scale.x = KEY_CALC( KEY3( w ), w->routine_3, val.x, ck_sec ) ;
			w->scale.y = KEY_CALC( KEY3( w ), w->routine_3, val.y, ck_sec ) ;
			w->scale.z = KEY_CALC( KEY3( w ), w->routine_3, val.z, ck_sec ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Moved by its keys											*/
/*==============================================================*/
static void ad_item30_03( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= KEY3( w )[0].time ){
			w->pos = KEY3( w )[0].val ;
			w->draw_type |= OBJ_POS ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= OBJ_SCALE ;
		}
		break ;
	case 1:
		if( ck_sec >= KEY3( w )[w->routine_3].time ){
			w->pos.x = KEY3( w )[w->routine_3].val.x ;
			w->pos.y = KEY3( w )[w->routine_3].val.y ;
			w->pos.z = KEY3( w )[w->routine_3].val.z ;
			w->routine_3 ++ ;
			if( KEY3( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		} else {
			w->pos.x = KEY_CALC( KEY3( w ), w->routine_3, val.x, ck_sec ) ;
			w->pos.y = KEY_CALC( KEY3( w ), w->routine_3, val.y, ck_sec ) ;
			w->pos.z = KEY_CALC( KEY3( w ), w->routine_3, val.z, ck_sec ) ;
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	Moved by its keys, its fade colour by others				*/
/*==============================================================*/
static void ad_item30_04( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= KEY3( w )[0].time ){
			w->pos = KEY3( w )[0].val ;
			w->draw_type |= OBJ_POS ;
			if( w->obj_no != 27 ){
				w->col.r = op3_key3_tbl[w->id][0].val.x ;
				w->col.g = op3_key3_tbl[w->id][0].val.y ;
				w->col.b = op3_key3_tbl[w->id][0].val.z ;
				w->draw_type |= OBJ_FADE ;
			}
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= OBJ_SCALE ;
		}
		break ;
	case 1:
		if( ck_sec >= KEY3( w )[w->routine_3].time ){
			w->pos.x = KEY3( w )[w->routine_3].val.x ;
			w->pos.y = KEY3( w )[w->routine_3].val.y ;
			w->pos.z = KEY3( w )[w->routine_3].val.z ;
			w->routine_3 ++ ;
			if( KEY3( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		} else {
			w->pos.x = KEY_CALC( KEY3( w ), w->routine_3, val.x, ck_sec ) ;
			w->pos.y = KEY_CALC( KEY3( w ), w->routine_3, val.y, ck_sec ) ;
			w->pos.z = KEY_CALC( KEY3( w ), w->routine_3, val.z, ck_sec ) ;
		}
		if( w->obj_no != 27 ){
			if( ck_sec >= op3_key3_tbl[w->id][w->routine_2].time ){
				w->col.r = op3_key3_tbl[w->id][w->routine_2].val.x ;
				w->col.g = op3_key3_tbl[w->id][w->routine_2].val.y ;
				w->col.b = op3_key3_tbl[w->id][w->routine_2].val.z ;
				w->routine_2 ++ ;
				if( op3_key3_tbl[w->id][w->routine_2].time == OP_KEY_END ){
					w->in_screen = 0 ;
					Push_work( w ) ;
					return ;
				}
			} else {
				w->col.r = KEY_CALC( op3_key3_tbl[w->id], w->routine_2, val.x, ck_sec ) ;
				w->col.g = KEY_CALC( op3_key3_tbl[w->id], w->routine_2, val.y, ck_sec ) ;
				w->col.b = KEY_CALC( op3_key3_tbl[w->id], w->routine_2, val.z, ck_sec ) ;
			}
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	Sized and moved by its keys, tilted							*/
/*==============================================================*/
static void ad_item30_05( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= KEYSP( w )[0].time ){
			w->pos = KEYSP( w )[0].pos ;
			w->scale.x = KEYSP( w )[0].scale.x ;
			w->scale.y = KEYSP( w )[0].scale.y ;
			w->scale.z = KEYSP( w )[0].scale.z ;
			w->rot.x = 15.0f ;
			w->draw_type |= OBJ_POS | OBJ_SCALE ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		if( ck_sec >= KEYSP( w )[w->routine_3].time ){
			w->pos.x = KEYSP( w )[w->routine_3].pos.x ;
			w->pos.y = KEYSP( w )[w->routine_3].pos.y ;
			w->pos.z = KEYSP( w )[w->routine_3].pos.z ;
			w->scale.x = KEYSP( w )[w->routine_3].scale.x ;
			w->scale.y = KEYSP( w )[w->routine_3].scale.y ;
			w->scale.z = KEYSP( w )[w->routine_3].scale.z ;
			w->routine_3 ++ ;
			if( KEYSP( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		} else {
			w->pos.x = KEY_CALC( KEYSP( w ), w->routine_3, pos.x, ck_sec ) ;
			w->pos.y = KEY_CALC( KEYSP( w ), w->routine_3, pos.y, ck_sec ) ;
			w->pos.z = KEY_CALC( KEYSP( w ), w->routine_3, pos.z, ck_sec ) ;
			w->scale.x = KEY_CALC( KEYSP( w ), w->routine_3, scale.x, ck_sec ) ;
			w->scale.y = KEY_CALC( KEYSP( w ), w->routine_3, scale.y, ck_sec ) ;
			w->scale.z = KEY_CALC( KEYSP( w ), w->routine_3, scale.z, ck_sec ) ;
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	Sets four models at each of its keys' times					*/
/*==============================================================*/
static void ad_item30_06( PLAYER_WORK *w )
{
	PLAYER_WORK *nw ;

	switch( w->routine_0 ){
	case 0:
		w->routine_0 ++ ;
		w->routine_3 = 0 ;
		w->in_screen = 0 ;
	case 1:
		if( ck_sec >= op3_spawn_tbl[w->routine_3].time ){
			if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
			nw->jmp_addr = ad_item30 ;
			nw->dir = 32 ;
			nw->obj_no = nw->dir ;
			nw->obj = scene_head->obj[nw->dir] ;
			nw->type = 7 ;
			nw->type0 = 11 ;
			nw->id = 0 ;
			nw->pl_type = 0 ;
			nw->rate_x = 0 ;
			nw->rate_y = 0 ;
			nw->rate_gx = 0 ;
			nw->timer0 = op3_spawn_tbl[w->routine_3].timer ;
			nw->pos = op3_spawn_tbl[w->routine_3].pos ;
			if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
			nw->jmp_addr = ad_item30 ;
			nw->dir = 33 ;
			nw->obj_no = nw->dir ;
			nw->obj = scene_head->obj[nw->dir] ;
			nw->type = 7 ;
			nw->type0 = 12 ;
			nw->id = 0 ;
			nw->pl_type = 0 ;
			nw->rate_x = 0 ;
			nw->rate_y = 0 ;
			nw->rate_gx = 0 ;
			nw->timer0 = op3_spawn_tbl[w->routine_3].timer ;
			nw->pos = op3_spawn_tbl[w->routine_3].pos ;
			if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
			nw->jmp_addr = ad_item30 ;
			nw->dir = 34 ;
			nw->obj_no = nw->dir ;
			nw->obj = scene_head->obj[nw->dir] ;
			nw->type = 7 ;
			nw->type0 = 13 ;
			nw->id = 0 ;
			nw->pl_type = 0 ;
			nw->rate_x = 0 ;
			nw->rate_y = 0 ;
			nw->rate_gx = 0 ;
			nw->timer0 = op3_spawn_tbl[w->routine_3].timer ;
			nw->pos = op3_spawn_tbl[w->routine_3].pos ;
			if( ( nw = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
			nw->jmp_addr = ad_item30 ;
			nw->dir = 35 ;
			nw->obj_no = nw->dir ;
			nw->obj = scene_head->obj[nw->dir] ;
			nw->type = 8 ;
			nw->type0 = 2 ;
			nw->id = 0 ;
			nw->pl_type = 0 ;
			nw->rate_x = 0 ;
			nw->rate_y = 0 ;
			nw->rate_gx = 0 ;
			nw->timer0 = op3_spawn_tbl[w->routine_3].timer ;
			nw->pos = op3_spawn_tbl[w->routine_3].pos ;
			w->routine_3 ++ ;
			if( op3_spawn_tbl[w->routine_3].time == 9999 ) Push_work( w ) ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Sized by its keys from its count, which starts as far into	*/
/*	them as the part has run; two of them scroll their texture	*/
/*==============================================================*/
static void ad_item30_07( PLAYER_WORK *w )
{
	int i ;

	switch( w->routine_0 ){
	case 0:
		w->timer0 = Sys->cnt_2 - w->timer0 ;
#ifdef TARGET_DC
		while( w->timer0 > ( Sint16 )KEY3( w )[w->routine_3].time ){
#else
		while( w->timer0 > KEY3( w )[w->routine_3].time ){
#endif
			w->routine_3 ++ ;
			if( KEY3( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_FACE_Y ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		switch( w->dir ){
		case 33:
		case 34:
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			break ;
		}
	case 1:
#ifdef TARGET_DC
		if( ++ w->timer0 >= ( Sint16 )KEY3( w )[w->routine_3].time ){
#else
		if( ++ w->timer0 >= KEY3( w )[w->routine_3].time ){
#endif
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
		switch( w->dir ){
		case 33:
			switch( w->routine_2 ){
			case 0:
				if( w->timer0 >= 5 ){
					w->routine_2 ++ ;
					w->scroll_u = 0.375f ;
				}
				break ;
			}
			break ;
		case 34:
			switch( w->routine_2 ){
			case 0:
				if( w->timer0 >= 7 ) w->routine_2 ++ ;
				break ;
			case 1:
				i = ( ( w->timer0 - 7 ) / 3 ) & 7 ;
				w->scroll_u = op3_uv_tbl[i][0] ;
				w->scroll_v = op3_uv_tbl[i][1] ;
				break ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Sized and moved from where it was set by its keys, from its	*/
/*	count, which starts as far into them as the part has run	*/
/*==============================================================*/
static void ad_item30_08( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->timer0 = Sys->cnt_2 - w->timer0 ;
#ifdef TARGET_DC
		while( w->timer0 > ( Sint16 )KEYSP( w )[w->routine_3].time ){
#else
		while( w->timer0 > KEYSP( w )[w->routine_3].time ){
#endif
			w->routine_3 ++ ;
			/* the end looked for in the other table */
			if( KEY3( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->acc = w->pos ;
		w->draw_type |= OBJ_POS | OBJ_SCALE ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
	case 1:
#ifdef TARGET_DC
		if( ++ w->timer0 >= ( Sint16 )KEYSP( w )[w->routine_3].time ){
#else
		if( ++ w->timer0 >= KEYSP( w )[w->routine_3].time ){
#endif
			w->routine_3 ++ ;
			if( KEYSP( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->spd.x = KEY_CALC( KEYSP( w ), w->routine_3, pos.x, w->timer0 ) ;
		w->spd.y = KEY_CALC( KEYSP( w ), w->routine_3, pos.y, w->timer0 ) ;
		w->spd.z = KEY_CALC( KEYSP( w ), w->routine_3, pos.z, w->timer0 ) ;
		w->pos.x = w->acc.x + w->spd.x ;
		w->pos.y = w->acc.y + w->spd.y ;
		w->pos.z = w->acc.z + w->spd.z ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		w->scale.x = KEY_CALC( KEYSP( w ), w->routine_3, scale.x, w->timer0 ) ;
		w->scale.y = KEY_CALC( KEYSP( w ), w->routine_3, scale.y, w->timer0 ) ;
		w->scale.z = KEY_CALC( KEYSP( w ), w->routine_3, scale.z, w->timer0 ) ;
		break ;
	}
}

/*==============================================================*/
/*	Its height and size by its keys, kept from passing the next	*/
/*==============================================================*/
static void ad_item30_09( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= KEY2( w )[0].time ){
			w->pos = op3_pos_tbl[w->id] ;
#ifdef TARGET_DC
			w->pos.z = KEY2( w )[0].y ;
			w->scale.x = 1.0f ;
			w->scale.z = KEY2( w )[0].x ;
			w->scale.y = 1.0f ;
#else
			w->pos.y = KEY2( w )[0].y ;
			w->scale.x = 1.0f ;
			w->scale.y = KEY2( w )[0].x ;
			w->scale.z = 1.0f ;
#endif
			w->draw_type |= OBJ_POS | OBJ_SCALE ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		if( ck_sec >= KEY2( w )[w->routine_3].time ){
next:
			w->pos.RISE = KEY2( w )[w->routine_3].y ;
			w->scale.RISE = KEY2( w )[w->routine_3].x ;
			w->routine_3 ++ ;
			if( KEY2( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			if( ck_sec >= KEY2( w )[w->routine_3].time ) goto next ;	/* every key passed */
		} else {
			w->pos.RISE = KEY_CALC2( KEY2( w ), w->routine_3, y ) ;
			w->scale.RISE = KEY_CALC2( KEY2( w ), w->routine_3, x ) ;
			if( KEY2( w )[w->routine_3].y > KEY2( w )[w->routine_3 - 1].y ){
				if( w->pos.RISE > KEY2( w )[w->routine_3].y ) w->pos.RISE = KEY2( w )[w->routine_3].y ;
			} else {
				if( w->pos.RISE < KEY2( w )[w->routine_3].y ) w->pos.RISE = KEY2( w )[w->routine_3].y ;
			}
			if( KEY2( w )[w->routine_3].x > KEY2( w )[w->routine_3 - 1].x ){
				if( w->scale.RISE > KEY2( w )[w->routine_3].x ) w->scale.RISE = KEY2( w )[w->routine_3].x ;
			} else {
				if( w->scale.RISE < KEY2( w )[w->routine_3].x ) w->scale.RISE = KEY2( w )[w->routine_3].x ;
			}
		}
		break ;
	}
}

/*==============================================================*/
/*	Shown at its time, then grown and faded out					*/
/*==============================================================*/
static void ad_item30_0a( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
#ifdef TARGET_DC
		if( ck_sec >= op3_time_tbl[w->type0][w->id] ){
#else
		if( ( Sint32 )ck_sec >= op3_time_tbl[w->type0][w->id] ){
#endif
			w->pos = op3_pos_tbl[w->id] ;
			w->draw_type |= OBJ_POS | OBJ_SCALE ;
			if( w->type0 ){
				w->scale.x = 1.0f ;
				w->scale.y = 1.0f ;
				w->scale.z = 1.0f ;
				w->col.r = 1.0f ;
				w->col.g = 1.0f ;
				w->col.b = 1.0f ;
				w->draw_type |= OBJ_FADE ;
#ifdef TARGET_DC
				w->pos.z -= 0.1f ;
#endif
			} else {
				w->scale.x = 0.8f ;
				w->scale.y = 0.8f ;
				w->scale.z = 0.8f ;
#ifdef TARGET_DC
				w->pos.z += 0.1f ;
#endif
			}
			w->timer0 = 5 ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		switch( w->type0 ){
		case 0:
			if( -- w->timer0 < 0 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
			w->scale.x += 0.04f ;
			w->scale.y += 0.04f ;
			w->scale.z += 0.04f ;
			break ;
		case 1:
			switch( w->routine_2 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->timer0 = 10 ;
					w->routine_2 ++ ;
				}
				break ;
			case 1:
				if( -- w->timer0 < 0 ){
					w->in_screen = 0 ;
					Push_work( w ) ;
					return ;
				}
				w->scale.x += 0.1f ;
				w->scale.y += 0.1f ;
				w->scale.z += 0.1f ;
				w->col.r -= 0.1f ;
				w->col.g = w->col.r ;
				w->col.b = w->col.r ;
				break ;
			}
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Sized and moved by its keys from its own count				*/
/*==============================================================*/
static void ad_item30_0b( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( ck_sec >= KEYSP( w )[0].time ){
			w->pos = KEYSP( w )[0].pos ;
			w->scale = KEYSP( w )[0].scale ;
			w->acc = w->pos ;
			w->draw_type |= OBJ_POS | OBJ_SCALE ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->timer0 = 0 ;
		}
		break ;
	case 1:
#ifdef TARGET_DC
		if( ck_sec >= KEYSP( w )[w->routine_3].time ){
#else
		if( ++ w->timer0 >= KEYSP( w )[w->routine_3].time ){
#endif
			w->pos.x = KEYSP( w )[w->routine_3].pos.x ;
			w->pos.y = KEYSP( w )[w->routine_3].pos.y ;
			w->pos.z = KEYSP( w )[w->routine_3].pos.z ;
			w->scale.x = KEYSP( w )[w->routine_3].scale.x ;
			w->scale.y = KEYSP( w )[w->routine_3].scale.y ;
			w->scale.z = KEYSP( w )[w->routine_3].scale.z ;
			w->routine_3 ++ ;
			if( KEYSP( w )[w->routine_3].time == OP_KEY_END ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		} else {
			w->pos.x = KEY_CALC( KEYSP( w ), w->routine_3, pos.x, w->timer0 ) ;
			w->pos.y = KEY_CALC( KEYSP( w ), w->routine_3, pos.y, w->timer0 ) ;
			w->pos.z = KEY_CALC( KEYSP( w ), w->routine_3, pos.z, w->timer0 ) ;
			w->scale.x = KEY_CALC( KEYSP( w ), w->routine_3, scale.x, w->timer0 ) ;
			w->scale.y = KEY_CALC( KEYSP( w ), w->routine_3, scale.y, w->timer0 ) ;
			w->scale.z = KEY_CALC( KEYSP( w ), w->routine_3, scale.z, w->timer0 ) ;
		}
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "op3.c" End of File	*/

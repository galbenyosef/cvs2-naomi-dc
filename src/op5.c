/* The opening's last part: its models, set up from tables, then each placed, sized, coloured and
   moved by keys timed to the system's count or to its own. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#include "op.h"

static void ad_item50( PLAYER_WORK *w ) ;
static void ad_item50_00( PLAYER_WORK *w ) ;
static void ad_item50_01( PLAYER_WORK *w ) ;
static void ad_item50_02( PLAYER_WORK *w ) ;
static void ad_item50_03( PLAYER_WORK *w ) ;
static void ad_item50_04( PLAYER_WORK *w ) ;
static void ad_item50_05( PLAYER_WORK *w ) ;
static void ad_item50_06( PLAYER_WORK *w ) ;
static void ad_item50_07( PLAYER_WORK *w ) ;
static void ad_item50_08( PLAYER_WORK *w ) ;
static void ad_item50_09( PLAYER_WORK *w ) ;

/* a model's keys in each table */
#define KEYASP( w )	op5_keyasp_tbl[( w )->type0]
#define KEYAFP( w )	op5_keyafp_tbl[( w )->type0]
#define KEYAP( w )	op5_keyap_tbl[( w )->type0]
/* ad_item50_01's fade keys (read through the table cast to its own type) and its alpha keys */
#define TONE( w )	( ( const OP_TKEY3 ** )op5_tone_tbl )[( w )->type0]
#define ALPHA( w )	( ( const OP_TKEY * )op5_tone_tbl[( w )->type0] )
/* a value at the time t between keys no - 1 and no of k */
#define KEY_CALC( k, no, v, t )	( ( k )[( no ) - 1].v + ( ( k )[no].v - ( k )[( no ) - 1].v ) \
	/ ( Float )( ( k )[no].time - ( k )[( no ) - 1].time ) * ( Float )( ( t ) - ( k )[( no ) - 1].time ) )

/*==============================================================*/
/*	The models of the last part's list 0, from a table			*/
/*==============================================================*/
void ad_demo_set50( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
#ifdef TARGET_DC
		1, 1, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0,
#else
		0, 0, 0, 0, 0, 0, 0, 0,
		1, 1, 0, 0, 0, 0, 0, 0,
#endif
		2, 1, 1, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( ( w = Pull_work( NULL, 0, 1 ) ) == NULL ) return ;
		w->jmp_addr = ad_item50 ;
		/* a model's bytes: dir its model, type its routine, type0 its keys and place */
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
/*	The models of the last part's list 1, from a table			*/
/*==============================================================*/
void ad_demo_set51( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and rate_gx */
	static const Uint8 tbl[] = {
		5, 0, 1, 0, 0, 0, 0, 0,
		9, 4, 2, 0, 0, 0, 0, 0,
		21, 9, 1, 0, 0, 0, 0, 0,
		8, 2, 2, 0, 0, 0, 0, 0,
		19, 2, 3, 0, 0, 0, 0, 0,
		20, 2, 4, 0, 0, 0, 0, 0,
		8, 4, 3, 0, 0, 0, 0, 0,
		19, 4, 4, 0, 0, 0, 0, 0,
		20, 4, 5, 0, 0, 0, 0, 0,
		6, 4, 0, 0, 0, 0, 0, 1,
		6, 4, 1, 0, 0, 0, 0, 1,
		10, 6, 0, 0, 0, 0, 0, 0,
		21, 5, 0, 0, 0, 0, 0, 0,
		22, 0, 2, 0, 0, 0, 0, 0,
		4, 7, 3, 0, 0, 0, 0, 0,
		23, 8, 4, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 16 ; i ++ ){
		if( ( w = Pull_work( NULL, 1, 0 ) ) == NULL ) return ;
		w->jmp_addr = ad_item50 ;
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
/*	A model of the last part: the routine it was given			*/
/*==============================================================*/
static void ad_item50( PLAYER_WORK *w )
{
	static void ( *ad_item50_jmp[] )( PLAYER_WORK *w ) = {
		ad_item50_00,
		ad_item50_01,
		ad_item50_02,
		ad_item50_03,
		ad_item50_04,
		ad_item50_05,
		ad_item50_06,
		ad_item50_07,
		ad_item50_08,
		ad_item50_09,
	} ;

	ad_item50_jmp[w->type]( w ) ;
}

/* where the models are placed, from their times */
static const OP_TKEY3 op5_place_tbl[5] = {
	{ 0, { 0.0f, 0.0f, 0.0f } },
	{ 40, { 0.0f, 46.0f, -280.0f } },
	{ 40, { 79.32f, -31.7f, -279.95f } },
	{ 40, { -25.7f, 24.0f, -279.0f } },
	{ 40, { -158.0f, 92.5f, -279.95f } },
} ;

/* ad_item50_04's models' alphas, sizes and places, at their keys' times */
static const OP_TKEYASP op5_keyasp0[5] = {
	{ 65, 0.0f, { 0.5f, 0.5f, 1.0f }, { 38.5f, -74.0f, -279.95f } },
	{ 78, 1.0f, { 1.0f, 1.0f, 1.0f }, { 38.5f, -74.0f, -279.95f } },
	{ 1800, 1.0f, { 1.0f, 1.0f, 1.0f }, { 38.5f, -74.0f, -279.95f } },
	{ 32767, 1.0f, { 1.0f, 1.0f, 1.0f }, { 38.5f, -74.0f, -279.95f } },
	{ -1, 1.0f, { 1.0f, 1.0f, 1.0f }, { 38.5f, -74.0f, -279.95f } },
} ;
static const OP_TKEYASP op5_keyasp1[3] = {
	{ 78, 1.0f, { 1.0f, 1.0f, 1.0f }, { 38.5f, -74.0f, -279.5f } },
	{ 88, 0.0f, { 1.2f, 1.2f, 1.0f }, { 38.5f, -74.0f, -279.5f } },
	{ -1, 0.0f, { 1.2f, 1.2f, 1.0f }, { 38.5f, -74.0f, -279.5f } },
} ;
static const OP_TKEYASP op5_keyasp2[4] = {
	{ 41, 1.0f, { 1.0f, 1.0f, 1.0f }, { 0.0f, 16.0f, -125.0f } },
	{ 50, 0.25f, { 2.0f, 2.0f, 1.0f }, { 0.0f, 16.0f, -115.0f } },
	{ 60, 0.0f, { 3.0f, 3.0f, 1.0f }, { 0.0f, 16.0f, -115.0f } },
	{ -1, 0.0f, { 3.0f, 3.0f, 1.0f }, { 0.0f, 16.0f, -115.0f } },
} ;
static const OP_TKEYASP op5_keyasp3[4] = {
	{ 41, 1.0f, { 1.0f, 1.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ 50, 0.25f, { 2.0f, 2.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ 60, 0.0f, { 3.0f, 3.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, { 3.0f, 3.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYASP op5_keyasp4[4] = {
	{ 41, 1.0f, { 1.0f, 1.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ 50, 0.25f, { 2.0f, 2.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ 60, 0.0f, { 3.0f, 3.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, { 3.0f, 3.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYASP op5_keyasp5[4] = {
	{ 41, 1.0f, { 1.0f, 1.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ 50, 0.25f, { 2.0f, 2.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ 60, 0.0f, { 3.0f, 3.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, { 3.0f, 3.0f, 1.0f }, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYASP op5_keyasp6[5] = {
	{ 65, 0.0f, { 0.5f, 0.5f, 1.0f }, { 34.0f, -74.25f, -279.95f } },
	{ 78, 1.0f, { 1.0f, 1.0f, 1.0f }, { 34.0f, -74.25f, -279.95f } },
	{ 1800, 1.0f, { 1.0f, 1.0f, 1.0f }, { 34.0f, -74.25f, -279.95f } },
	{ 32767, 1.0f, { 1.0f, 1.0f, 1.0f }, { 34.0f, -74.25f, -279.95f } },
	{ -1, 1.0f, { 1.0f, 1.0f, 1.0f }, { 34.0f, -74.25f, -279.95f } },
} ;
static const OP_TKEYASP op5_keyasp7[3] = {
	{ 78, 1.0f, { 1.0f, 1.0f, 1.0f }, { 34.0f, -74.25f, -279.5f } },
	{ 88, 0.0f, { 1.2f, 1.2f, 1.0f }, { 34.0f, -74.25f, -279.5f } },
	{ -1, 0.0f, { 1.2f, 1.2f, 1.0f }, { 34.0f, -74.25f, -279.5f } },
} ;
static const OP_TKEYASP *op5_keyasp_tbl[8] = {
	op5_keyasp0,
	op5_keyasp1,
	op5_keyasp2,
	op5_keyasp3,
	op5_keyasp4,
	op5_keyasp5,
	op5_keyasp6,
	op5_keyasp7,
} ;

/* ad_item50_03's models' alphas, fade colours and places, at their keys' times */
static const OP_TKEYAFP op5_keyafp0[4] = {
	{ 1, 1.0f, 0.0f, { 116.0f, -109.0f, 500.0f } },
	{ 40, 1.0f, 0.0f, { -30.0f, 24.5f, -279.5f } },
	{ 45, 0.0f, 1.0f, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, 1.0f, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYAFP op5_keyafp1[4] = {
	{ 1, 1.0f, 0.0f, { -30.0f, 24.5f, 500.0f } },
	{ 40, 1.0f, 0.0f, { -30.0f, 24.5f, -279.5f } },
	{ 45, 0.0f, 1.0f, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, 1.0f, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYAFP op5_keyafp2[4] = {
	{ 1, 1.0f, 0.0f, { -136.0f, 161.0f, 500.0f } },
	{ 40, 1.0f, 0.0f, { -30.0f, 24.5f, -279.5f } },
	{ 45, 0.0f, 1.0f, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, 1.0f, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYAFP *op5_keyafp_tbl[3] = {
	op5_keyafp0,
	op5_keyafp1,
	op5_keyafp2,
} ;

/* sizes like op5_size_key1's, which nothing reads */
static const OP_TKEY3 op5_size_key0[6] = {
	{ 42, { 0.0f, 0.0f, 0.0f } },
	{ 44, { 0.1f, 0.5f, 0.1f } },
	{ 50, { 0.42f, 0.75f, 0.42f } },
	{ 57, { 1.0f, 1.0f, 1.0f } },
	{ 60, { 1.2f, 1.2f, 1.2f } },
	{ -1, { 1.2f, 1.2f, 1.2f } },
} ;

/* ad_item50_02's and ad_item50_09's models' alphas and places, at their keys' times */
static const OP_TKEYAP op5_keyap0[4] = {
	{ 41, 1.0f, { 0.0f, 16.0f, -125.0f } },
	{ 50, 0.25f, { 0.0f, 16.0f, -115.0f } },
	{ 60, 0.0f, { 0.0f, 16.0f, -115.0f } },
	{ -1, 0.0f, { 0.0f, 16.0f, -115.0f } },
} ;
static const OP_TKEYAP op5_keyap1[4] = {
	{ 1, 1.0f, { 0.0f, 0.0f, 0.0f } },
	{ 40, 1.0f, { 0.0f, 0.0f, 0.0f } },
	{ 41, 0.0f, { 0.0f, 0.0f, 0.0f } },
	{ -1, 0.0f, { 0.0f, 0.0f, 0.0f } },
} ;
static const OP_TKEYAP op5_keyap2[4] = {
	{ 41, 1.0f, { -30.0f, 24.5f, -279.5f } },
	{ 50, 0.25f, { -30.0f, 24.5f, -279.5f } },
	{ 60, 0.0f, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYAP op5_keyap3[4] = {
	{ 41, 1.0f, { -30.0f, 24.5f, -279.5f } },
	{ 50, 0.25f, { -30.0f, 24.5f, -279.5f } },
	{ 60, 0.0f, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYAP op5_keyap4[4] = {
	{ 41, 1.0f, { -30.0f, 24.5f, -279.5f } },
	{ 50, 0.25f, { -30.0f, 24.5f, -279.5f } },
	{ 60, 0.0f, { -30.0f, 24.5f, -279.5f } },
	{ -1, 0.0f, { -30.0f, 24.5f, -279.5f } },
} ;
static const OP_TKEYAP *op5_keyap_tbl[5] = {
	op5_keyap0,
	op5_keyap1,
	op5_keyap2,
	op5_keyap3,
	op5_keyap4,
} ;

/* ad_item50_01's fade colours, and its alphas, at their keys' times */
static const OP_TKEY3 op5_tone0[8] = {
	{ 1, { 1.0f, 1.0f, 1.0f } },
	{ 60, { 1.0f, 0.7f, 0.3f } },
	{ 120, { 1.0f, 1.0f, 1.0f } },
	{ 180, { 1.0f, 0.7f, 0.3f } },
	{ 240, { 1.0f, 1.0f, 1.0f } },
	{ 300, { 1.0f, 0.7f, 0.3f } },
	{ 360, { 1.0f, 1.0f, 1.0f } },
	{ -1, { 1.0f, 1.0f, 1.0f } },
} ;
static const OP_TKEY op5_tone1[8] = {
	{ 1, 1.0f },
	{ 60, 0.0f },
	{ 120, 1.0f },
	{ 180, 0.0f },
	{ 240, 1.0f },
	{ 300, 0.0f },
	{ 360, 1.0f },
	{ -1, 1.0f },
} ;
static const OP_TKEY3 *op5_tone_tbl[2] = {
	op5_tone0,
	( const OP_TKEY3 * )op5_tone1,
} ;

/* ad_item50_06's model's sizes, at their keys' times */
static const OP_TKEY3 op5_size_key1[6] = {
	{ 42, { 0.0f, 0.0f, 0.0f } },
	{ 44, { 0.1f, 0.5f, 0.1f } },
	{ 50, { 0.42f, 0.75f, 0.42f } },
	{ 57, { 1.0f, 1.0f, 1.0f } },
	{ 60, { 1.2f, 1.2f, 1.2f } },
	{ -1, { 1.2f, 1.2f, 1.2f } },
} ;

/* ad_item50_05's model's alphas, at their keys' times */
static const OP_TKEY op5_alpha_key[4] = {
	{ 1, 1.0f },
	{ 40, 1.0f },
	{ 41, 0.0f },
	{ -1, 0.0f },
} ;

/*==============================================================*/
/*	Placed at its time and turned on y if it is the first model	*/
/*==============================================================*/
static void ad_item50_00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= op5_place_tbl[w->type0].time ){
			w->pos = op5_place_tbl[w->type0].val ;
			w->draw_type |= OBJ_POS ;
			if( w->obj_no == 0 ){
				w->rot.y = 36.0f ;
				w->draw_type |= OBJ_ROT_Y ;
			}
			if( w->type0 == 2 ){
				if( Sys->country_flag != 0 ){
					w->in_screen = 0 ;
					Push_work( w ) ;
					return ;
				}
			}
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
		if( w->obj_no == 0 ){
			w->rot.y -= 0.6f ;
			if( w->rot.y <= 360.0f ) w->rot.y += 360.0f ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Faded or see-through by its keys from its count, over and	*/
/*	over, turning on y											*/
/*==============================================================*/
static void ad_item50_01( PLAYER_WORK *w )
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
			w->pos.x = 0.0f ;
			w->pos.y = -55.0f ;
			w->pos.z = 0.0f ;
			w->draw_type |= OBJ_POS | OBJ_UV_SCROLL ;
		} else {
			w->col.a = ALPHA( w )[0].val ;
			w->pos.x = 0.0f ;
			w->pos.y = 1.0f ;
			w->pos.z = 0.0f ;
			w->draw_type |= OBJ_POS | OBJ_TRNSL ;
		}
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		w->draw_type |= OBJ_SCALE ;
		w->rot.y = 36.0f ;
		w->draw_type |= OBJ_ROT_Y ;
		w->timer0 = 0 ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 1:
		if( w->type0 == 0 ){
			if( ++ w->timer0 >= TONE( w )[w->routine_3].time ){
				w->routine_3 ++ ;
				if( TONE( w )[w->routine_3].time == -1 ){
					w->timer0 = 1 ;
					w->routine_3 = 1 ;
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
				if( ALPHA( w )[w->routine_3].time == -1 ){
					w->timer0 = 1 ;
					w->routine_3 = 1 ;
				}
			}
			w->col.a = KEY_CALC( ALPHA( w ), w->routine_3, val, w->timer0 ) ;
		}
		w->rot.y -= 0.6f ;
		if( w->rot.y <= 360.0f ) w->rot.y += 360.0f ;
		break ;
	}
}

/*==============================================================*/
/*	See-through and moved by its keys from the system's count	*/
/*==============================================================*/
static void ad_item50_02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= KEYAP( w )[0].time ){
			w->col.a = KEYAP( w )[0].alpha ;
			w->pos = KEYAP( w )[0].pos ;
			w->draw_type |= OBJ_POS | OBJ_TRNSL ;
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
		if( Sys->cnt_2 >= KEYAP( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			if( KEYAP( w )[w->routine_3].time == -1 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->col.a = KEY_CALC( KEYAP( w ), w->routine_3, alpha, Sys->cnt_2 ) ;
		w->pos.x = KEY_CALC( KEYAP( w ), w->routine_3, pos.x, Sys->cnt_2 ) ;
		w->pos.y = KEY_CALC( KEYAP( w ), w->routine_3, pos.y, Sys->cnt_2 ) ;
		w->pos.z = KEY_CALC( KEYAP( w ), w->routine_3, pos.z, Sys->cnt_2 ) ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	See-through, faded and moved by its keys from the system's	*/
/*	count														*/
/*==============================================================*/
static void ad_item50_03( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= KEYAFP( w )[0].time ){
			w->col.a = KEYAFP( w )[0].alpha ;
			w->col.g = w->col.r = KEYAFP( w )[0].fade ;
			w->col.b = w->col.r ;
			w->draw_type |= OBJ_POS | OBJ_TRNSL | OBJ_FADE ;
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
		if( Sys->cnt_2 >= KEYAFP( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			if( KEYAFP( w )[w->routine_3].time == -1 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->col.a = KEY_CALC( KEYAFP( w ), w->routine_3, alpha, Sys->cnt_2 ) ;
		w->col.r = KEY_CALC( KEYAFP( w ), w->routine_3, fade, Sys->cnt_2 ) ;
		w->col.g = w->col.r ;
		w->col.b = w->col.r ;
		w->pos.x = KEY_CALC( KEYAFP( w ), w->routine_3, pos.x, Sys->cnt_2 ) ;
		w->pos.y = KEY_CALC( KEYAFP( w ), w->routine_3, pos.y, Sys->cnt_2 ) ;
		w->pos.z = KEY_CALC( KEYAFP( w ), w->routine_3, pos.z, Sys->cnt_2 ) ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	See-through, sized and moved by its keys from the system's	*/
/*	count; the narrator's last line can change its model		*/
/*==============================================================*/
static void ad_item50_04( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= KEYASP( w )[0].time ){
			if( w->rate_gx && Sys->country_flag != 0 ){
				w->obj_no = 7 ;
				w->obj = scene_head->obj[7] ;
				w->type0 += 6 ;
			}
			w->col.a = KEYASP( w )[0].alpha ;
			w->pos = KEYASP( w )[0].pos ;
			w->scale.x = KEYASP( w )[0].scale.x ;
			w->scale.y = KEYASP( w )[0].scale.y ;
			w->scale.z = KEYASP( w )[0].scale.z ;
			w->draw_type |= OBJ_POS | OBJ_SCALE | OBJ_TRNSL ;
			w->scale.x *= 10.0f ;
			w->scale.y *= 10.0f ;
			w->scale.z *= 10.0f ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		if( Sys->cnt_2 >= KEYASP( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			if( KEYASP( w )[w->routine_3].time == -1 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->col.a = KEY_CALC( KEYASP( w ), w->routine_3, alpha, Sys->cnt_2 ) ;
		w->scale.x = KEY_CALC( KEYASP( w ), w->routine_3, scale.x, Sys->cnt_2 ) ;
		w->scale.y = KEY_CALC( KEYASP( w ), w->routine_3, scale.y, Sys->cnt_2 ) ;
		w->scale.z = KEY_CALC( KEYASP( w ), w->routine_3, scale.z, Sys->cnt_2 ) ;
		w->pos.x = KEY_CALC( KEYASP( w ), w->routine_3, pos.x, Sys->cnt_2 ) ;
		w->pos.y = KEY_CALC( KEYASP( w ), w->routine_3, pos.y, Sys->cnt_2 ) ;
		w->pos.z = KEY_CALC( KEYASP( w ), w->routine_3, pos.z, Sys->cnt_2 ) ;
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
/*	See-through by its keys from the system's count				*/
/*==============================================================*/
static void ad_item50_05( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		w->col.a = op5_alpha_key[0].val ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = -279.25f ;
		w->draw_type |= OBJ_POS ;
		w->draw_type |= OBJ_TRNSL ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.z *= 10.0f ;
		w->scale.x = 10.0f ;
		w->scale.y = 10.0f ;
		w->scale.z = 10.0f ;
		w->draw_type |= OBJ_SCALE ;
		break ;
	case 1:
		if( Sys->cnt_2 >= op5_alpha_key[w->routine_3].time ){
			w->routine_3 ++ ;
			if( op5_alpha_key[w->routine_3].time == -1 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->col.a = KEY_CALC( op5_alpha_key, w->routine_3, val, Sys->cnt_2 ) ;
		break ;
	}
}

/*==============================================================*/
/*	Laid flat at its time and sized by its keys from the		*/
/*	system's count												*/
/*==============================================================*/
static void ad_item50_06( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= op5_size_key1[0].time ){
			w->pos.x = 0.0f ;
			w->pos.y = 0.0f ;
			w->pos.z = -170.0f ;
			w->scale.x = op5_size_key1[0].val.x ;
			w->scale.y = op5_size_key1[0].val.y ;
			w->scale.z = op5_size_key1[0].val.z ;
			w->rot.x = -90.0f ;
			w->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_SCALE ;
			w->scale.x *= 10.0f ;
			w->scale.y *= 10.0f ;
			w->scale.z *= 10.0f ;
			w->pos.z *= 10.0f ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
		}
		break ;
	case 1:
		if( Sys->cnt_2 >= op5_size_key1[w->routine_3].time ){
			w->routine_3 ++ ;
			if( op5_size_key1[w->routine_3].time == -1 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->scale.x = KEY_CALC( op5_size_key1, w->routine_3, val.x, Sys->cnt_2 ) ;
		w->scale.y = KEY_CALC( op5_size_key1, w->routine_3, val.y, Sys->cnt_2 ) ;
		w->scale.z = KEY_CALC( op5_size_key1, w->routine_3, val.z, Sys->cnt_2 ) ;
		w->scale.x *= 10.0f ;
		w->scale.y *= 10.0f ;
		w->scale.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	Placed at its time, then its fade goes down and up each		*/
/*	second; the narrator's last line can change its model		*/
/*==============================================================*/
static void ad_item50_07( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= op5_place_tbl[w->type0].time ){
			w->pos = op5_place_tbl[w->type0].val ;
			w->draw_type |= OBJ_POS ;
			if( w->obj_no == 4 ){
				if( Sys->country_flag != 0 ){
					w->obj_no = 3 ;
					w->obj = scene_head->obj[3] ;
				}
			}
			w->src_mode = 4 ;
			w->dst_mode = 1 ;
			w->col.r = 0.9f ;
			w->col.g = 0.9f ;
			w->col.b = 0.9f ;
			w->draw_type |= OBJ_TRNSL_MODE | OBJ_FADE ;
			w->timer0 = 60 ;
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
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->timer0 = 60 ;
				w->routine_1 ++ ;
				w->col.r = 0.0f ;
			} else w->col.r -= 1.0f / 60.0f ;
			break ;
		case 1:
			if( -- w->timer0 <= 0 ){
				w->timer0 = 60 ;
				w->routine_1 = 0 ;
				w->col.r = 0.99f ;
			} else w->col.r += 1.0f / 60.0f ;
			break ;
		}
		w->col.g = w->col.b = w->col.r ;
		break ;
	}
}

/*==============================================================*/
/*	Placed at its time, then shrinks and grows back once		*/
/*==============================================================*/
static void ad_item50_08( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= op5_place_tbl[w->type0].time ){
			w->pos = op5_place_tbl[w->type0].val ;
			w->draw_type |= OBJ_POS ;
			w->src_mode = 4 ;
			w->dst_mode = 1 ;
			w->col.r = 0.9f ;
			w->col.g = 0.9f ;
			w->col.b = 0.9f ;
			w->draw_type |= OBJ_TRNSL_MODE | OBJ_FADE ;
			w->spd.x = 3.0f ;
			w->scale.x = w->spd.x * 10.0f ;
			w->scale.y = w->spd.x * 10.0f ;
			w->scale.z = w->spd.x * 10.0f ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			w->routine_0 ++ ;
			w->in_screen = 1 ;
			w->timer0 = 8 ;
		}
		break ;
	case 1:
		switch( w->routine_1 ){
		case 0:
			if( -- w->timer0 <= 0 ){
				w->spd.x = 0.8f ;
				w->timer0 = 8 ;
				w->routine_1 ++ ;
			} else w->spd.x -= 0.1375f ;
			break ;
		case 1:
			if( -- w->timer0 <= 0 ){
				w->routine_1 ++ ;
				w->spd.x = 1.0f ;
			} else w->spd.x += 0.025f ;
			w->scale.x = w->spd.x * 10.0f ;
			w->scale.y = w->spd.x * 10.0f ;
			w->scale.z = w->spd.x * 10.0f ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
/*	Moved by its keys from the system's count					*/
/*==============================================================*/
static void ad_item50_09( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		if( Sys->cnt_2 >= KEYAP( w )[0].time ){
			w->pos = KEYAP( w )[0].pos ;
			w->draw_type |= OBJ_POS ;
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
		if( Sys->cnt_2 >= KEYAP( w )[w->routine_3].time ){
			w->routine_3 ++ ;
			if( KEYAP( w )[w->routine_3].time == -1 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		}
		w->pos.x = KEY_CALC( KEYAP( w ), w->routine_3, pos.x, Sys->cnt_2 ) ;
		w->pos.y = KEY_CALC( KEYAP( w ), w->routine_3, pos.y, Sys->cnt_2 ) ;
		w->pos.z = KEY_CALC( KEYAP( w ), w->routine_3, pos.z, Sys->cnt_2 ) ;
		w->pos.x *= 10.0f ;
		w->pos.y *= 10.0f ;
		w->pos.z *= 10.0f ;
		break ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "op5.c" End of File	*/

/* The title: the opening's last scene again, its models set up from a table and kept turning,
   fading and blinking, under the attract's title. */
#include "system.h"
#include "work.h"
#include "pl_work.h"
#include "scr.h"
#include "op.h"

static void dm15_00_set( void ) ;
static void dm15_00_00( PLAYER_WORK *w ) ;

/* the camera and work list of the models that turn, and those of the others */
#ifdef TARGET_DC
#define CAM_TURN	0
#define CAM_FLAT	1
#else
#define CAM_TURN	1
#define CAM_FLAT	0
#endif

/* a value at the time t between keys no - 1 and no of k */
#define KEY_CALC( k, no, v, t )	( ( k )[( no ) - 1].v + ( ( k )[no].v - ( k )[( no ) - 1].v ) \
	/ ( Float )( ( k )[no].time - ( k )[( no ) - 1].time ) * ( Float )( ( t ) - ( k )[( no ) - 1].time ) )

/* the eye and target of the turning models' camera, then of the others' */
static const VEC3 title_cam_tbl[4] = {
	{ 0.0f, 1110.0f, 1000.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 1.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;

/*==============================================================*/
/*	The scene, its models and its cameras set up				*/
/*==============================================================*/
void TitleLogoDispInit( void )
{
	screen_init() ;
	bg_set( 1 ) ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	fog_init( 0 ) ;
	scene_load( SCENE_OPENING_6 ) ;
	dm15_00_set() ;
	cam_w[CAM_TURN].pos = title_cam_tbl[0] ;
	cam_w[CAM_TURN].tar = title_cam_tbl[1] ;
	cam_w[CAM_TURN].ang = 55.0f ;
	cam_w[CAM_TURN].shift_y = 0.0f ;
	cam_w[CAM_TURN].roll = 0 ;
	cam_w[CAM_TURN].pos.x *= 10.0f ;
	cam_w[CAM_TURN].pos.y *= 10.0f ;
	cam_w[CAM_TURN].pos.z *= 10.0f ;
	cam_w[CAM_TURN].tar.x *= 10.0f ;
	cam_w[CAM_TURN].tar.y *= 10.0f ;
	cam_w[CAM_TURN].tar.z *= 10.0f ;
	cam_w[CAM_FLAT].pos = title_cam_tbl[2] ;
	cam_w[CAM_FLAT].tar = title_cam_tbl[3] ;
	cam_w[CAM_FLAT].ang = 90.0f ;
	cam_w[CAM_FLAT].shift_y = 0.0f ;
	cam_w[CAM_FLAT].roll = 0 ;
	Sys->r_no_3 = 0 ;
	Sys->r_no_4 = 0 ;
	cam_w[CAM_FLAT].timer0 = 0 ;
}

/*==============================================================*/
/*	The turning models' camera, bobbing up and down				*/
/*==============================================================*/
void TitleLogoCamMove( void )
{
	cam_w[CAM_TURN].bob.x += 0.6f ;
	if( cam_w[CAM_TURN].bob.x >= 360.0f ) cam_w[CAM_TURN].bob.x -= 360.0f ;
	cam_w[CAM_TURN].pos.y = nlCos( DEG_ANG( cam_w[CAM_TURN].bob.x ) ) * 250.0f + 860.0f ;
	cam_w[CAM_TURN].pos.y *= 10.0f ;
}

/*==============================================================*/
/*	The models, from a table, each in its camera's list			*/
/*==============================================================*/
static void dm15_00_set( void )
{
	/* each: its model, routine, keys, path, pl_type, rate_x, rate_y and whether it turns */
	static const Uint8 tbl[] = {
		1, 1, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1,
		2, 2, 1, 0, 0, 0, 0, 1,
		5, 3, 1, 0, 0, 0, 0, 0,
		6, 4, 0, 0, 0, 0, 0, 0,
		22, 5, 0, 0, 0, 0, 0, 0,
		4, 6, 0, 0, 0, 0, 0, 0,
		23, 7, 0, 0, 0, 0, 0, 0,
	} ;
	PLAYER_WORK *w ;
	const Uint8 *p ;
	int i ;

	p = tbl ;
	for( i = 0 ; i < 8 ; i ++ ){
		if( p[7] == 0 ){
			if( ( w = Pull_work( NULL, CAM_FLAT, 1 ) ) == NULL ) return ;
		} else {
			if( ( w = Pull_work( NULL, CAM_TURN, 1 ) ) == NULL ) return ;
		}
		w->jmp_addr = dm15_00_00 ;
		/* a model's bytes: dir its model, type its routine and place */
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

/* the models' places, by their routines */
static const VEC3 title_pos_tbl[8] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, -55.0f, 0.0f },
	{ 0.0f, 1.0f, 0.0f },
	{ 0.0f, 46.0f, -280.0f },
	{ 38.5f, -74.0f, -279.95f },
	{ 79.32f, -31.7f, -279.95f },
	{ -25.7f, 24.0f, -279.0f },
	{ -158.0f, 92.5f, -279.95f },
} ;

/* the alphas at their keys' times */
static const OP_TKEY title_alpha_key[8] = {
	{ 1, 1.0f },
	{ 60, 0.0f },
	{ 120, 1.0f },
	{ 180, 0.0f },
	{ 240, 1.0f },
	{ 300, 0.0f },
	{ 360, 1.0f },
	{ 9999, 9999.0f },
} ;

/* the fade colours at their keys' times */
static const OP_TKEY3 title_tone_key[8] = {
	{ 1, { 1.0f, 1.0f, 1.0f } },
	{ 60, { 1.0f, 0.7f, 0.3f } },
	{ 120, { 1.0f, 1.0f, 1.0f } },
	{ 180, { 1.0f, 0.7f, 0.3f } },
	{ 240, { 1.0f, 1.0f, 1.0f } },
	{ 300, { 1.0f, 0.7f, 0.3f } },
	{ 360, { 1.0f, 1.0f, 1.0f } },
	{ 9999, { 1.0f, 1.0f, 1.0f } },
} ;

/*==============================================================*/
/*	A model of the title: placed by its routine, then faded,	*/
/*	made to blink or see-through by its keys, over and over;	*/
/*	the ones that turn are sized and turned on y				*/
/*==============================================================*/
static void dm15_00_00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0:
		switch( w->type ){
		case 1:
			w->pos = title_pos_tbl[w->type] ;
			w->col.r = title_tone_key[0].val.x ;
			w->col.g = title_tone_key[0].val.y ;
			w->col.b = title_tone_key[0].val.z ;
			w->draw_type |= OBJ_POS | OBJ_FADE ;
			w->timer0 = 0 ;
			w->scroll_u = 0.0f ;
			w->scroll_v = 0.0f ;
			w->draw_type |= OBJ_UV_SCROLL ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			CpSnd_sl_vo_Req( 4, 8, 0 ) ;
			CpSnd_sl_vo_Req( 1, 8, 0 ) ;
			break ;
		case 2:
			w->pos = title_pos_tbl[w->type] ;
			w->draw_type |= OBJ_POS ;
			w->draw_type |= OBJ_TRNSL ;
			w->col.a = title_alpha_key[0].val ;
			w->timer0 = 0 ;
			w->scale.x = 10.0f ;
			w->scale.y = 10.0f ;
			w->scale.z = 10.0f ;
			w->draw_type |= OBJ_SCALE ;
			w->pos.x *= 10.0f ;
			w->pos.y *= 10.0f ;
			w->pos.z *= 10.0f ;
			break ;
		case 4:
			w->pos = title_pos_tbl[w->type] ;
			if( Sys->country_flag != 0 ){
				w->pos.x = 34.0f ;
				w->pos.y = -74.25f ;
			}
			w->draw_type |= OBJ_POS ;
			if( w->rate_gx ){
				w->scale.x = 10.0f ;
				w->scale.y = 10.0f ;
				w->scale.z = 10.0f ;
				w->draw_type |= OBJ_SCALE ;
				w->pos.x *= 10.0f ;
				w->pos.y *= 10.0f ;
				w->pos.z *= 10.0f ;
			}
			if( w->obj_no == 6 ){
				if( Sys->country_flag != 0 ){
					w->obj_no = 7 ;
					w->obj = scene_head->obj[7] ;
				}
			}
			break ;
		case 6:
			w->pos = title_pos_tbl[w->type] ;
			w->draw_type |= OBJ_POS ;
			if( w->rate_gx ){
				w->scale.x = 10.0f ;
				w->scale.y = 10.0f ;
				w->scale.z = 10.0f ;
				w->draw_type |= OBJ_SCALE ;
				w->pos.x *= 10.0f ;
				w->pos.y *= 10.0f ;
				w->pos.z *= 10.0f ;
			}
			if( w->obj_no == 4 ){
				if( Sys->country_flag != 0 ){
					w->obj_no = 3 ;
					w->obj = scene_head->obj[3] ;
				}
			}
			w->src_mode = 1 ;
			w->dst_mode = 1 ;
			w->col.r = 0.99f ;
			w->col.g = 0.99f ;
			w->col.b = 0.99f ;
			w->draw_type |= OBJ_TRNSL_MODE | OBJ_FADE ;
			w->timer0 = 48 ;
			break ;
		case 7:
			w->pos = title_pos_tbl[w->type] ;
			w->draw_type |= OBJ_POS ;
			if( w->rate_gx ){
				w->scale.x = 10.0f ;
				w->scale.y = 10.0f ;
				w->scale.z = 10.0f ;
				w->draw_type |= OBJ_SCALE ;
				w->pos.x *= 10.0f ;
				w->pos.y *= 10.0f ;
				w->pos.z *= 10.0f ;
			}
			w->src_mode = 1 ;
			w->dst_mode = 1 ;
			w->col.r = 0.99f ;
			w->col.g = 0.99f ;
			w->col.b = 0.99f ;
			w->draw_type |= OBJ_TRNSL_MODE | OBJ_FADE ;
			break ;
		case 5:
			if( Sys->country_flag != 0 ){
				w->in_screen = 0 ;
				Push_work( w ) ;
				return ;
			}
		default:
			w->pos = title_pos_tbl[w->type] ;
			w->draw_type |= OBJ_POS ;
			if( w->rate_gx ){
				w->scale.x = 10.0f ;
				w->scale.y = 10.0f ;
				w->scale.z = 10.0f ;
				w->draw_type |= OBJ_SCALE ;
				w->pos.x *= 10.0f ;
				w->pos.y *= 10.0f ;
				w->pos.z *= 10.0f ;
			}
			break ;
		}
		if( w->rate_gx ){
			w->rot.y = 360.0f ;
			w->draw_type |= OBJ_ROT_Y ;
		}
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 1:
		switch( w->type ){
		case 1:
			if( ++ w->timer0 >= title_tone_key[w->routine_3].time ){
				w->routine_3 ++ ;
				if( title_tone_key[w->routine_3].time == 9999 ){
					w->routine_3 = 1 ;
					w->timer0 = 1 ;
				}
			}
			w->col.r = KEY_CALC( title_tone_key, w->routine_3, val.x, w->timer0 ) ;
			w->col.g = KEY_CALC( title_tone_key, w->routine_3, val.y, w->timer0 ) ;
			w->col.b = KEY_CALC( title_tone_key, w->routine_3, val.z, w->timer0 ) ;
			w->scroll_u += 0.001953125f ;
			if( w->scroll_u >= 1.0f ) w->scroll_u -= 1.0f ;
			break ;
		case 2:
			/* stepped by the fade keys' times, the same as the alpha keys' */
			if( ++ w->timer0 >= title_tone_key[w->routine_3].time ){
				w->routine_3 ++ ;
				if( title_tone_key[w->routine_3].time == 9999 ){
					w->routine_3 = 1 ;
					w->timer0 = 1 ;
				}
			}
			w->col.a = KEY_CALC( title_alpha_key, w->routine_3, val, w->timer0 ) ;
			break ;
		case 6:
			switch( w->routine_1 ){
			case 0:
				if( -- w->timer0 <= 0 ){
					w->timer0 = 48 ;
					w->routine_1 ++ ;
					w->col.r = 0.0f ;
				} else w->col.r -= 1.0f / 48.0f ;
				break ;
			case 1:
				if( -- w->timer0 <= 0 ){
					w->timer0 = 48 ;
					w->routine_1 = 0 ;
					w->col.r = 0.99f ;
				} else w->col.r += 1.0f / 48.0f ;
				break ;
			}
			w->col.g = w->col.b = w->col.r ;
			break ;
		default:
			break ;
		}
		if( w->rate_gx ){
			w->rot.y -= 0.6f ;
			if( w->rot.y <= 360.0f ) w->rot.y += 360.0f ;
		}
		break ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "title.c" End of File	*/

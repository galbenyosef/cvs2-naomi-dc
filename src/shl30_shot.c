/* Nakoruru's shots, each kept with what throws it (unk_14): Mamahaha's, as she flies at the
   opponent (fly), shoots (shoot), dives (dive) or flies at it from super combo 9 (sc9), and
   Nakoruru's own, move 10's slash (slash). */
#include "player.h"
#include "ef_char.h"
#include "pl1e_def.h"

static void pshl1e_move( PLAYER_WORK *ew ) ;
static void fly_main( PLAYER_WORK *ew ) ;
static void fly_init( PLAYER_WORK *ew ) ;
static void fly_move( PLAYER_WORK *ew ) ;
static void fly_hit( PLAYER_WORK *ew ) ;
static void shoot_main( PLAYER_WORK *ew ) ;
static void shoot_init( PLAYER_WORK *ew ) ;
static void shoot_move( PLAYER_WORK *ew ) ;
static void shoot_hit( PLAYER_WORK *ew ) ;
static void dive_main( PLAYER_WORK *ew ) ;
static void dive_init( PLAYER_WORK *ew ) ;
static void dive_move( PLAYER_WORK *ew ) ;
static void type02_die( PLAYER_WORK *ew ) ;
static void slash_main( PLAYER_WORK *ew ) ;
static void slash_init( PLAYER_WORK *ew ) ;
static void slash_move( PLAYER_WORK *ew ) ;
static void slash_hit( PLAYER_WORK *ew ) ;
static void slash_pos( PLAYER_WORK *ew, PLAYER_WORK *w ) ;
static void type04_move( PLAYER_WORK *ew ) ;
static void sc9_init( PLAYER_WORK *ew ) ;
static void sc9_move( PLAYER_WORK *ew ) ;
static void nako_hit( PLAYER_WORK *ew ) ;
static void nako_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			A shot of Mamahaha's set, by what she does			*/
/****************************************************************/
PLAYER_WORK *pshl1e_set( PLAYER_WORK *ew, Uint8 kind, Uint8 no )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *sw ;

	if( ( sw = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		sw->jmp_addr = pshl1e_move ;
		sw->master_add = w ;
		sw->pl_type = w->pl_type ;
		sw->pl_no = w->pl_id ;
		sw->square_flag = 0 ;
		sw->ef_w = ew ;
		sw->type = kind ;
		sw->type0 = no ;
		sw->atck_level = w->atck_level ;
		sw->dm_rate = w->dm_rate ;
		sw->master_id = w->master_id ;
		sw->oricom_flag = w->oricom_flag ;
		sw->be_flag = 1 ;
		sw->obj_prio = 2 ;
		sw->prio_level = -1 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = sw ;
	return sw ;
}

/****************************************************************/
/*			A shot of Nakoruru's own set, by the move			*/
/****************************************************************/
PLAYER_WORK *pshl1e_set2( PLAYER_WORK *w, Uint8 no, Uint8 kind )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_hitck( NULL, W_SHOT, 0 ) ) ){
		ew->jmp_addr = pshl1e_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->ef_w = w ;
		ew->type = no ;
		ew->type0 = kind ;
		ew->atck_level = w->atck_level ;
		ew->dm_rate = w->dm_rate ;
		ew->master_id = w->master_id ;
		ew->oricom_flag = w->oricom_flag ;
		ew->be_flag = 1 ;
		ew->obj_prio = 2 ;
		ew->prio_level = -1 ;
		w->pl_shl_cnt ++ ;
	}
	w->pl_shl_adrs = ew ;
	return ew ;
}

/*==============================================================*/
/*			A shot, by its kind; gone once her work is another	*/
/*			fighter's											*/
/*==============================================================*/
static void pshl1e_move( PLAYER_WORK *ew )
{
	static void ( *pshl1e_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		fly_main,
		shoot_main,
		dive_main,
		slash_main,
		type04_move
	} ;
	PLAYER_WORK *w = ew->master_add ;

	if( w->pl_type != ew->pl_type ) Push_hitck( ew ) ;
	else pshl1e_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she flies at the opponent, by step	*/
/*==============================================================*/
static void fly_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		fly_init,
		fly_move,
		fly_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by strength				*/
/*--------------------------------------------------------------*/
static void fly_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = hk->xyz ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->damage_new = 0xff ;
	ew->damage_old = 0xff ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	fly_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha till she stops flying at the			*/
/*			opponent or reaches the floor						*/
/*--------------------------------------------------------------*/
static void fly_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;
	PLAYER_WORK *w = ew->master_add ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	shell_char_move( ew ) ;
	ew->xyz = hk->xyz ;
	ew->xyz.x.l += hk->rate_x ;
	ew->xyz.y.l += hk->rate_y ;
	if( hk->routine_0 >= 2 || hk->routine_1 != 1 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	if( w->land_pos >= ew->xyz.y.w.h ){
		ew->routine_0 ++ ;
		ew->be_flag = 2 ;
	}
}

/*--------------------------------------------------------------*/
static void fly_hit( PLAYER_WORK *ew )
{
	nako_hit( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she shoots, by step					*/
/*==============================================================*/
static void shoot_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		shoot_init,
		shoot_move,
		shoot_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its picture by the shot				*/
/*--------------------------------------------------------------*/
static void shoot_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( !ew->type0 ) shell_char_set( ew, tbl, 10 ) ;
	else shell_char_set( ew, tbl, 11 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = hk->xyz ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	shoot_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she shoots (act 3)				*/
/*--------------------------------------------------------------*/
static void shoot_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( pshl_hit_stop_ck( ew ) ) return ;
	if( hk->routine_1 != 3 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
	}
	else shell_char_move( ew ) ;
	ew->xyz = hk->xyz ;
}

/*--------------------------------------------------------------*/
static void shoot_hit( PLAYER_WORK *ew )
{
	nako_hit( ew ) ;
}

/*==============================================================*/
/*			Mamahaha's as she dives, by step					*/
/*==============================================================*/
static void dive_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		dive_init,
		dive_move,
		type02_die,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its vitality, box and picture by		*/
/*			strength											*/
/*--------------------------------------------------------------*/
static void dive_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = ew->atck_level + 2 ;
	pshl_tbl_set( ew, ew->atck_level + 3 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, ew->atck_level + 4 ) ;
	ew->draw_type = 0 ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = hk->xyz ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->hs_timer = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	dive_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she dives (act 5), her pause	*/
/*			at its first hit; a pause between its hits			*/
/*--------------------------------------------------------------*/
static void dive_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( ew->dir == 0 && ( ew->hs_timer != 0 || ew->hs_timer2 != 0 || ew->hit_flag == -2 ) ){
		hk->utimer = 4 ;
		ew->dir = 1 ;
	}
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( hk->routine_1 != 5 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		ew->hs_timer = 0 ;
		return ;
	}
	ew->xyz = hk->xyz ;
	if( hk->utimer < 1 ) ew->xyz.x.l += hk->rate_x ;
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			shell_char_move( ew ) ;
			ew->hs_timer = 0 ;
			ew->hit_flag = 0 ;
			ew->dir = 0 ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level + 3 ) ;
		}
		return ;
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: its burst, if it hit, till its animation	*/
/*			ends												*/
/*--------------------------------------------------------------*/
static void type02_die( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->xyz = hk->xyz ;
	if( !ew->routine_1 ){
		if( ew->hit_flag ){
			ew->routine_1 ++ ;
			hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
			tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
			shell_char_set( ew, tbl, ew->atck_level + 7 ) ;
		}
		else nako_hit( ew ) ;
	}
	else {
		shell_char_move( ew ) ;
		if( ew->cg_end_flag < 0 ) nako_hit( ew ) ;
	}
}

/*==============================================================*/
/*			Move 10's slash, by step							*/
/*==============================================================*/
static void slash_main( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		slash_init,
		slash_move,
		slash_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her, as she is drawn; the EX move's its own	*/
/*			picture												*/
/*--------------------------------------------------------------*/
static void slash_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->routine_1 = 0 ;
	PL1E_LW( w )->slash_w = ew ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = -1 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ew->damage_old = 0 ;
	pshl_tbl_set( ew, 0 ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	if( ew->type0 ) shell_char_set( ew, tbl, 15 ) ;
	else shell_char_set( ew, tbl, ew->atck_level + 12 ) ;
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	slash_pos( ew, w ) ;
	ew->in_screen = 1 ;
	ew->hit_flag = 0 ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	ew->timer0 = 9 ;
	slash_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Before her for 9 frames, held while she is in a		*/
/*			hit's pause; gone if she is hit						*/
/*--------------------------------------------------------------*/
static void slash_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	if( w->hs_timer2 != 0 ) return ;
	if( w->pl_damage_flag || -- ew->timer0 == 0 ){
		ew->routine_0 ++ ;
		ew->routine_1 = 0 ;
		ew->in_screen = 0 ;
		return ;
	}
	slash_pos( ew, w ) ;
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void slash_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	ew->routine_0 ++ ;
	if( w->pl_shl_adrs == ew ) w->pl_shl_adrs = NULL ;
	PL1E_LW( w )->slash_w = NULL ;
	w->pl_shl_cnt -- ;
}

/*--------------------------------------------------------------*/
/*			Before her, by her size								*/
/*--------------------------------------------------------------*/
static void slash_pos( PLAYER_WORK *ew, PLAYER_WORK *w )
{
	if( ew->chr_dir == 1 ) ew->xyz.x.w.h = w->xyz.x.w.h + ( Sint16 )( 80.0f * w->scale.x ) ;
	else ew->xyz.x.w.h = w->xyz.x.w.h - ( Sint16 )( 80.0f * w->scale.x ) ;
	ew->xyz.y.w.h = w->xyz.y.w.h + ( Sint16 )( 52.0f * w->scale.y ) ;
}

/*==============================================================*/
/*			Mamahaha's from super combo 9, by step				*/
/*==============================================================*/
static void type04_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		sc9_init,
		sc9_move,
		nako_hit,
		nako_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/*--------------------------------------------------------------*/
/*			At Mamahaha, its vitality and box by strength		*/
/*--------------------------------------------------------------*/
static void sc9_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *hk = ew->ef_w ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->in_screen = 1 ;
	ew->dir = 0 ;
	ew->hit_flag = 0 ;
	ew->hs_timer = 0 ;
	ew->table_bin = w->table_bin ;
	ew->shell_vs_refrect = 0 ;
	ew->baigaeshi_ok = 0 ;
	ew->repel_ok = 0 ;
	ew->damage_new = ( ew->atck_level == 2 ) ? 6 : 2 ;
	ew->damage_old = ew->damage_new ;
	pshl_tbl_set( ew, ew->atck_level ) ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->shot_tbl + w->table_bin->bin_tbl ) ;
	shell_char_set( ew, tbl, 0 ) ;
	ew->draw_type = w->draw_type ;
	ew->col.a = ew->col.r = ew->col.g = ew->col.b = 1.0f ;
	ew->scale = w->scale ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->xyz = hk->xyz ;
	ew->range_u = ew->range_d = 16 ;
	ew->range_l = ew->range_r = 32 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 1 ;
	sc9_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			With Mamahaha while she flies at the opponent		*/
/*			(act 11), her pause at its first hit; a pause		*/
/*			between its hits									*/
/*--------------------------------------------------------------*/
static void sc9_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *hk = ew->ef_w ;

	if( ew->dir == 0 && ( ew->hs_timer != 0 || ew->hs_timer2 != 0 || ew->hit_flag == -2 ) ){
		hk->utimer = 4 ;
		ew->dir = 1 ;
	}
	if( pshl_hit_stop_ck( ew ) ) return ;
	if( hk->routine_0 >= 2 || hk->routine_1 != 11 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
		ew->be_flag = 2 ;
		return ;
	}
	ew->xyz = hk->xyz ;
	if( hk->utimer < 1 ){
		ew->xyz.x.l += hk->rate_x ;
		ew->xyz.y.l += hk->rate_y ;
	}
	if( ew->routine_1 ){
		if( ew->routine_2 == 0 ){
			ew->routine_2 ++ ;
			ew->utimer = 2 ;
			ew->hs_timer = 0 ;
			ew->hit_flag = 0 ;
			ew->dir = 0 ;
		}
		else if( -- ew->utimer == 0 ){
			ew->be_flag = 1 ;
			ew->routine_0 = 1 ;
			ew->routine_1 = 0 ;
			ew->routine_2 = 0 ;
			ew->routine_3 = 0 ;
			pshl_tbl_set( ew, ew->atck_level ) ;
		}
	}
	shell_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
/*			Its hit: no longer out								*/
/*--------------------------------------------------------------*/
static void nako_hit( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;

	w->pl_shl_cnt -- ;
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

/*--------------------------------------------------------------*/
static void nako_free( PLAYER_WORK *ew )
{
	ew->in_screen = 0 ;
	Push_hitck( ew ) ;
}

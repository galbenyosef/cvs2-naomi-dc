/* Vega's effects: what he tosses at his opponent, which falls, lies and fades, and what drops
   from over him as he comes in. */
#include "player.h"

static void pls08_move( PLAYER_WORK *ew ) ;
static void type00_move( PLAYER_WORK *ew ) ;
static void toss_init( PLAYER_WORK *ew ) ;
static void toss_move( PLAYER_WORK *ew ) ;
static void toss_wait( PLAYER_WORK *ew ) ;
static void toss_fall( PLAYER_WORK *ew ) ;
static void toss_lie( PLAYER_WORK *ew ) ;
static void toss_fade( PLAYER_WORK *ew ) ;
static void type01_move( PLAYER_WORK *ew ) ;
static void drop_init( PLAYER_WORK *ew ) ;
static void drop_move( PLAYER_WORK *ew ) ;
static void drop_fall( PLAYER_WORK *ew ) ;
static void drop_run( PLAYER_WORK *ew ) ;
static void ef08_die( PLAYER_WORK *ew ) ;
static void ef08_free( PLAYER_WORK *ew ) ;

/****************************************************************/
/*			An effect of his, by its type; its work returned	*/
/****************************************************************/
PLAYER_WORK *pls08_set( PLAYER_WORK *w, Uint8 type, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = Pull_work( NULL, 0, 0 ) ) ){
		ew->jmp_addr = pls08_move ;
		ew->master_add = w ;
		ew->pl_type = w->pl_type ;
		ew->pl_no = w->pl_id ;
		ew->square_flag = 0 ;
		ew->type = type ;
		ew->type0 = no ;
		ew->be_flag = 1 ;
	}
	return ew ;
}

/*==============================================================*/
/*			Each frame: his look and size, and its type run		*/
/*			unless his opponent's pl_special_req is set; gone		*/
/*			once his work is another fighter's					*/
/*==============================================================*/
static void pls08_move( PLAYER_WORK *ew )
{
	static void ( *pls08_jmp_tbl[] )( PLAYER_WORK *ew ) = {
		type00_move,
		type01_move
	} ;
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;

	if( ew->pl_type != w->pl_type ){
		Push_work( ew ) ;
		return ;
	}
	ew->draw_type = w->draw_type ;
	ew->col = w->col ;
	ew->scale = w->scale ;
	if( em->pl_special_req == 0 ) pls08_jmp_tbl[ew->type]( ew ) ;
}

/*==============================================================*/
/*			Type 0: the thing he tosses, by its step			*/
/*==============================================================*/
static void type00_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		toss_init,
		toss_move,
		ef08_die,
		ef08_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 5 at his place and way, in front of his priority */
static void toss_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 5 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->obj_prio = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	ew->xyz = w->xyz ;
}

/* its moves, by its second step */
static void toss_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		toss_wait,
		toss_fall,
		toss_lie,
		toss_fade
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* in his hand until its frame's cg_type: then let go, thrown up towards his opponent */
static void toss_wait( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PLAYER_WORK *em = w->vs_player ;
	Sint32 x ;

	ef_char_move( ew ) ;
	if( ew->cg_type ){
		ew->cg_type = 0 ;
		ew->routine_1 ++ ;
		x = ( em->xyz.x.w.h - ew->xyz.x.w.h ) / 32 ;
		ew->rate_x = x * 0x6000 ;
		ew->rate_gx = 0 ;
		ew->rate_y = 0x60000 ;
		ew->rate_gy = -0x3000 ;
		if( ew->chr_dir == 0 ) ew->xyz.x.w.h -= ( int )( ew->scale.x * 35.0f ) ;
		else ew->xyz.x.w.h += ( int )( ew->scale.x * 35.0f ) ;
		ew->xyz.y.w.h += ( int )( ew->scale.y * 127.0f ) ;
	}
}

/* falling to the floor; picture 6 there, to lie 60 frames */
static void toss_fall( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	pl_rate_add( ew ) ;
	if( w->land_pos > ew->xyz.y.w.h ){
		ew->xyz.y.w.h = w->land_pos ;
		ew->xyz.y.w.l = 0 ;
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 6 ) ;
		ew->timer0 = 60 ;
	}
}

/* lying there, then 30 frames to fade */
static void toss_lie( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->timer0 -- == 0 ){
		ew->routine_1 ++ ;
		ew->timer0 = 30 ;
	}
}

/* fading out; hidden at the end */
static void toss_fade( PLAYER_WORK *ew )
{
	ew->draw_type |= OBJ_TRNSL ;
	ew->col.a -= 1.0f / 30.0f ;
	if( ew->timer0 -- == 0 ){
		ew->routine_0 ++ ;
		ew->in_screen = 0 ;
	}
}

/*==============================================================*/
/*			Type 1: the thing that drops as he comes in, by its	*/
/*			step												*/
/*==============================================================*/
static void type01_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		drop_init,
		drop_move,
		ef08_die,
		ef08_free
	} ;

	tbl[ew->routine_0]( ew ) ;
}

/* the first step: picture 0 high over him, falling; run at once */
static void drop_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ew->routine_0 ++ ;
	ew->table_bin = w->table_bin ;
	ew->dir = 0 ;
	hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
	tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
	ef_char_set( ew, tbl, 0 ) ;
	ew->color_flag = 1 ;
	ew->obj_color = w->obj_color ;
	ew->chr_dir = w->chr_dir ;
	ew->in_screen = 1 ;
	ew->xyz = w->xyz ;
	ew->xyz.y.w.h += ( int )( ew->scale.y * 144.0f ) ;
	ew->rate_y = -0x10000 ;
	ew->rate_gy = 0 ;
	ew->obj_prio = 0 ;
	ew->src_mode = 4 ;
	ew->dst_mode = 5 ;
	drop_move( ew ) ;
}

/* its moves, by its second step */
static void drop_move( PLAYER_WORK *ew )
{
	static void ( *tbl[] )( PLAYER_WORK *ew ) = {
		drop_fall,
		drop_run
	} ;

	tbl[ew->routine_1]( ew ) ;
}

/* falling until his frame's cg_type; picture 1 then */
static void drop_fall( PLAYER_WORK *ew )
{
	PLAYER_WORK *w = ew->master_add ;
	PL_CHAR_HEAD *hd ;
	Sint32 *tbl ;

	ef_char_move( ew ) ;
	pl_rate_add_y( ew ) ;
	if( w->cg_type ){
		ew->routine_1 ++ ;
		hd = ( PL_CHAR_HEAD * )w->table_bin->bin_tbl ;
		tbl = ( Sint32 * )( hd->ef_tbl + w->table_bin->bin_tbl ) ;
		ef_char_set( ew, tbl, 1 ) ;
	}
}

/* run until its picture runs out */
static void drop_run( PLAYER_WORK *ew )
{
	ef_char_move( ew ) ;
	if( ew->cg_end_flag < 0 ) ew->routine_0 ++ ;
}

/*==============================================================*/
/*			The end												*/
/*==============================================================*/
static void ef08_die( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->in_screen = 0 ;
}

static void ef08_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

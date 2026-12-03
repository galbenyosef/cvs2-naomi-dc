/* The versus screen: its models, each a work of list 5 set from a table, and the key frames of place,
   turn, size and fade they move along by the frames the screen has run (Sys->cnt_3). */
#include "work.h"
#include "select.h"
#include "vs.h"

/* a model of the versus screen */
typedef struct {
	Uint16	obj ;		/* its model */
	Sint8	pos ;		/* its places' keys (vs_pos_tbl) */
	Uint8	rot ;		/* its turns' or sizes' keys (vs_rot_tbl), 0xff none */
	Sint8	key ;		/* its key frames (vs_key_tbl) */
	Sint8	kind ;
	Sint16	time ;		/* the frame it starts at */
} VS_OBJ ;

/* the screen's models */
VS_OBJ vs_obj_tbl[] = {
	{ 5, 1, 0xff, 0, 0, 1 },
	{ 6, 0, 0, 0, 1, 28 },
	{ 15, 2, 0, 1, 17, 56 },
	{ 16, 3, 1, 1, 17, 56 },
	{ 7, 0, 0xff, 0, 2, 56 },
	{ 8, 25, 0xff, 0, 2, 56 },
	{ 9, 0, 0xff, 0, 2, 28 },
	{ 2, 4, 0xff, 2, 0, 131 },
	{ 3, 5, 0xff, 3, 0, 147 },
	{ 51, 11, 0xff, 12, 0, 119 },
	{ 51, 12, 8, 13, 0, 175 },
	{ 17, 15, 9, 15, 12, 112 },
	{ 18, 16, 9, 16, 12, 116 },
	{ 19, 17, 9, 17, 12, 120 },
	{ 20, 18, 9, 15, 12, 112 },
	{ 21, 19, 9, 16, 12, 116 },
	{ 22, 20, 9, 17, 12, 120 },
	{ 71, 15, 9, 15, 12, 112 },
	{ 72, 16, 9, 16, 12, 116 },
	{ 73, 17, 9, 17, 12, 120 },
	{ 74, 18, 9, 15, 12, 112 },
	{ 75, 19, 9, 16, 12, 116 },
	{ 76, 20, 9, 17, 12, 120 },
	{ 23, 0, 0, 0, 13, 126 },
	{ 24, 1, 0, 0, 13, 126 },
	{ 25, 2, 0, 0, 13, 126 },
	{ 26, 0, 1, 0, 13, 126 },
	{ 27, 1, 1, 0, 13, 126 },
	{ 28, 2, 1, 0, 13, 126 },
	{ 77, 8, 2, 6, 4, 220 },
	{ 0, 7, 10, 5, 3, 220 },
	{ 78, 0, 1, 7, 5, 280 },
	{ 79, 0, 1, 8, 5, 360 },
	{ 1, 14, 2, 14, 6, 500 },
	{ 32, 9, 1, 9, 7, 662 },
	{ 33, 13, 1, 9, 7, 662 },
	{ 34, 10, 0, 9, 7, 662 },
	{ 35, 0, 0xff, 0, 2, 662 },
	{ 36, 0, 3, 10, 8, 650 },
	{ 37, 1, 4, 10, 8, 650 },
	{ 38, 2, 5, 10, 8, 650 },
	{ 39, 3, 4, 10, 8, 650 },
	{ 40, 4, 3, 10, 8, 650 },
	{ 41, 5, 6, 10, 8, 650 },
	{ 87, 0, 0, 0, 14, 400 },
	{ 51, 0, 0, 0, 11, 147 },
	{ 4, 6, 0xff, 4, 0, 147 },
	{ 42, 0, 0, 0, 10, 240 },
	{ 42, 0, 0, 0, 10, 240 },
	{ 43, 0, 0xff, 11, 9, 250 },
	{ 103, 21, 0xff, 0, 2, 56 },
	{ 103, 22, 0xff, 0, 2, 56 },
	{ 103, 23, 0xff, 0, 2, 56 },
	{ 104, 24, 0xff, 0, 2, 56 },
} ;
/* the places of each model's keys */
VEC3 vs_pos0[] = {
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 vs_pos1[] = {
	{ 120.0f, 0.0f, -49.0f },
	{ 0.0f, 0.0f, -49.0f },
} ;
VEC3 vs_pos2[] = {
	{ 0.0f, -2.0f, 25.0f },
	{ 0.0f, -2.0f, -30.0f },
	{ 0.0f, -2.0f, -30.0f },
	{ -10.2f, -2.0f, -30.0f },
	{ -10.2f, -2.0f, -30.0f },
	{ -10.2f, -2.0f, -30.0f },
	{ -11.0f, 6.0f, -33.0f },
} ;
VEC3 vs_pos3[] = {
	{ 0.0f, -2.0f, 25.0f },
	{ 0.0f, -2.0f, -30.0f },
	{ 0.0f, -2.0f, -30.0f },
	{ 10.2f, -2.0f, -30.0f },
	{ 10.2f, -2.0f, -30.0f },
	{ 10.2f, -2.0f, -30.0f },
	{ 11.0f, 6.0f, -33.0f },
} ;
VEC3 vs_pos4[] = {
	{ 0.0f, 0.0f, 15.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 vs_pos5[] = {
	{ 0.0f, -1.0f, 0.0f },
	{ 0.2f, -0.5f, 0.0f },
	{ 0.2f, -0.5f, 0.0f },
} ;
VEC3 vs_pos6[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 13.0f },
} ;
VEC3 vs_pos7[] = {
	{ 0.0f, -1.0f, -15.002f },
	{ 0.0f, -1.0f, -15.002f },
	{ 0.0f, -1.0f, -15.002f },
	{ 0.0f, 13.75f, -15.002f },
} ;
VEC3 vs_pos8[] = {
	{ 0.0f, -1.0f, -15.0f },
	{ 0.0f, -1.0f, -15.0f },
	{ 0.0f, -1.0f, -15.0f },
	{ 0.0f, -1.0f, -15.0f },
} ;
VEC3 vs_pos9[] = {
	{ -3.0f, -2.4f, -5.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 vs_pos10[] = {
	{ -1.5f, 1.0f, 3.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 vs_pos11[] = {
	{ 0.0f, -2.0f, 0.0f },
	{ 0.0f, -2.0f, -30.0f },
	{ 0.0f, -2.0f, -30.0f },
} ;
VEC3 vs_pos12[] = {
	{ 0.0f, -2.0f, -30.0f },
	{ 0.0f, 5.25f, -29.0f },
} ;
VEC3 vs_pos13[] = {
	{ 7.0f, -2.4f, -5.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
VEC3 vs_pos14[] = {
	{ 0.0f, -1.0f, -15.001f },
	{ 0.0f, -1.0f, -15.001f },
	{ 0.0f, -1.0f, -15.001f },
	{ 0.0f, 13.75f, -15.001f },
} ;
VEC3 vs_pos15[] = {
	{ -10.2f, 6.736f, -29.995f },
	{ -10.2f, 6.736f, -29.995f },
	{ -10.2f, 6.736f, -29.995f },
	{ -11.25f, 13.0f, -35.0f },
} ;
VEC3 vs_pos16[] = {
	{ -18.936f, -2.0f, -29.995f },
	{ -18.936f, -2.0f, -29.995f },
	{ -18.936f, -2.0f, -29.995f },
	{ -20.0f, 6.5f, -30.0f },
} ;
VEC3 vs_pos17[] = {
	{ -10.2f, -10.736f, -29.995f },
	{ -10.2f, -10.736f, -29.995f },
	{ -10.2f, -10.736f, -29.995f },
	{ -11.75f, -0.25f, -25.0f },
} ;
VEC3 vs_pos18[] = {
	{ 10.2f, 6.736f, -29.995f },
	{ 10.2f, 6.736f, -29.995f },
	{ 10.2f, 6.736f, -29.995f },
	{ 11.25f, 13.0f, -35.0f },
} ;
VEC3 vs_pos19[] = {
	{ 18.936f, -2.0f, -29.995f },
	{ 18.936f, -2.0f, -29.995f },
	{ 18.936f, -2.0f, -29.995f },
	{ 20.0f, 6.5f, -30.0f },
} ;
VEC3 vs_pos20[] = {
	{ 10.2f, -10.736f, -29.995f },
	{ 10.2f, -10.736f, -29.995f },
	{ 10.2f, -10.736f, -29.995f },
	{ 11.75f, -0.25f, -25.0f },
} ;
VEC3 vs_pos21[] = {
	{ -4.07f, 6.4f, -12.9f },
} ;
VEC3 vs_pos22[] = {
	{ -2.0f, 6.4f, -12.9f },
} ;
VEC3 vs_pos23[] = {
	{ 0.07f, 6.4f, -12.9f },
} ;
VEC3 vs_pos24[] = {
	{ 4.0f, 6.7f, -13.0f },
} ;
VEC3 vs_pos25[] = {
	{ -2.0f, 0.0f, 0.0f },
} ;
VEC3 *vs_pos_tbl[] = {
	vs_pos0, vs_pos1, vs_pos2, vs_pos3, vs_pos4, vs_pos5, vs_pos6, vs_pos7, vs_pos8, vs_pos9, vs_pos10, vs_pos11, vs_pos12, vs_pos13, vs_pos14, vs_pos15, vs_pos16, vs_pos17, vs_pos18, vs_pos19, vs_pos20, vs_pos21, vs_pos22, vs_pos23, vs_pos24, vs_pos25,
} ;
/* the turns or sizes of each model's keys */
VEC3 vs_rot0[] = {
	{ 0.0f, 270.0f, 0.0f },
	{ 0.0f, 225.566f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 180.0f, 0.0f, 0.0f },
	{ 360.0f, 0.0f, 0.0f },
	{ 360.0f, 0.0f, 0.0f },
	{ 320.0f, 0.0f, 0.0f },
} ;
VEC3 vs_rot1[] = {
	{ 0.0f, 270.0f, 0.0f },
	{ 0.0f, 225.566f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ -180.0f, 0.0f, 0.0f },
	{ -360.0f, 0.0f, 0.0f },
	{ -360.0f, 0.0f, 0.0f },
	{ -400.0f, 0.0f, 0.0f },
} ;
VEC3 vs_rot2[] = {
	{ 1.0f, 0.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
} ;
VEC3 vs_rot3[] = {
	{ 0.0f, 70.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
} ;
VEC3 vs_rot4[] = {
	{ 0.0f, -80.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
} ;
VEC3 vs_rot5[] = {
	{ 0.0f, 90.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
} ;
VEC3 vs_rot6[] = {
	{ 0.0f, -90.0f, 45.0f },
	{ 0.0f, 0.0f, 45.0f },
} ;
VEC3 vs_rot7[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 1.0f, 1.0f, 1.0f },
} ;
VEC3 vs_rot8[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ -40.0f, 0.0f, 0.0f },
} ;
VEC3 vs_rot9[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
	{ -40.0f, 0.0f, 0.0f },
} ;
VEC3 vs_rot10[] = {
	{ 1.0f, 0.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 3.25f, 3.25f, 3.25f },
} ;
VEC3 vs_rot11[] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f },
	{ 3.25f, 3.25f, 3.25f },
} ;
VEC3 *vs_rot_tbl[] = {
	vs_rot0, vs_rot1, vs_rot2, vs_rot3, vs_rot4, vs_rot5, vs_rot6, vs_rot7, vs_rot8, vs_rot9, vs_rot10, vs_rot11,
} ;
/* the fades of each model's keys */
Float vs_fade0[] = { 1.0f, 1.0f, 1.0f, 0.0f } ;
Float vs_fade1[] = { 0.0f, 1.0f, 1.0f, 0.0f } ;
Float *vs_fade_tbl[] = { vs_fade0, vs_fade1, vs_fade0, } ;
/* the frames of each model's keys */
Sint16 vs_key0[] = { 28, 0 } ;
Sint16 vs_key1[] = { 70, 84, 98, 112, 175, 200, 0 } ;
Sint16 vs_key2[] = { 147, 176, -1 } ;
Sint16 vs_key3[] = { 154, 176, -1 } ;
Sint16 vs_key4[] = { 154, 0 } ;
Sint16 vs_key5[] = { 240, 650, 670, -1 } ;
Sint16 vs_key6[] = { 240, 280, 320, -1 } ;
Sint16 vs_key7[] = { 320, 360, 400, -1 } ;
Sint16 vs_key8[] = { 400, 500, 540, -1 } ;
Sint16 vs_key9[] = { 682, 0 } ;
Sint16 vs_key10[] = { 670, 0 } ;
Sint16 vs_key11[] = { 270, 0 } ;
Sint16 vs_key12[] = { 133, 175, -1 } ;
Sint16 vs_key13[] = { 200, 0 } ;
Sint16 vs_key14[] = { 520, 650, 670, -1 } ;
Sint16 vs_key15[] = { 119, 175, 200, 0 } ;
Sint16 vs_key16[] = { 123, 175, 200, 0 } ;
Sint16 vs_key17[] = { 127, 175, 200, 0 } ;
Sint16 *vs_key_tbl[] = {
	vs_key0, vs_key1, vs_key2, vs_key3, vs_key4, vs_key5, vs_key6, vs_key7, vs_key8, vs_key9,
	vs_key10, vs_key11, vs_key12, vs_key13, vs_key14, vs_key15, vs_key16, vs_key17,
} ;
/* the stage's name plate, by stage_type */
VEC3 id0e_pos[] = {
	{ 2.55f, -3.1f, 0.0f },
	{ -1.9f, -6.0f, 0.0f },
	{ -1.9f, -6.0f, 0.0f },
	{ -1.25f, -4.5f, 0.0f },
	{ -2.5f, -4.75f, 0.0f },
	{ -2.0f, -4.0f, 0.0f },
	{ 0.85f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
	{ 1.25f, -5.0f, 0.0f },
} ;

/*==============================================================*/
/*			The screen's models									*/
/*==============================================================*/
void Dm03_set( void )
{
	PLAYER_WORK *w ;
	VS_OBJ *ot ;
	Uint32 i ;

	sel_item00_set() ;
	ot = vs_obj_tbl ;
	for( i = 0 ; i < 54 ; i ++ , ot ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = vs_obj_move ;
		w->in_screen = 0 ;
		w->routine_3 = ot->obj ;
		w->obj_no = ot->obj ;
		w->obj = scene_head->obj[ot->obj] ;
		/* a model's bytes: type its row of places, type0 of turns, id its kind (vs_obj's routine), dir the key reached; the faces' type0 their side */
		w->type = ot->pos ;
		w->type0 = ot->rot ;
		VS_WK( w )->start = w->timer0 = ot->time ;
		w->id = ot->kind ;
		w->dir = 0 ;
		w->draw_type |= OBJ_POS | OBJ_ROT_X | OBJ_ROT_Y | OBJ_ROT_Z ;
		VS_WK( w )->key = vs_key_tbl[ot->key] ;
	}
}

/*==============================================================*/
/*			A side's mark on its panel, and its flash			*/
/*==============================================================*/
void Dm03_set10( PLAYER_WORK *pl )
{
	PLAYER_WORK *w ;
	Sint32 i ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( ( w = Pull_work( NULL, 5, 1 ) ) == NULL ) return ;
		w->jmp_addr = vs_obj_move ;
		w->in_screen = 0 ;
		w->routine_3 = i * 2 + pl->pl_id + 99 ;
		w->obj_no = w->routine_3 ;
		w->obj = scene_head->obj[w->routine_3] ;
		w->id = 16 ;
		w->type = i ;
		w->type0 = pl->pl_id ;
		w->draw_type |= OBJ_POS | OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 1.0f ;
	}
}

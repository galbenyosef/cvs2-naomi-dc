/* The training mode: its settings given to the fighters, the dummy's stance, the recording of a
   dummy's moves and their playing back, the damage shown, and each side's buttons listed. */
#include "dc.h"
#include "key.h"

/* a line of the buttons listed: the frames they were held, and them */
typedef struct KEY_LOG {
	Sint16	cnt;
	Uint16	key;
} KEY_LOG;

extern void *memset( void *s, int c, unsigned long n ) ;
extern Sint16 vital_buff0[2] ;	/* each side's last hit's damage */
extern Sint16 vital_total[2] ;	/* each side's combo's damage */
extern void win_spr_put( Sint32 no, NLVERTEX01 *vt ) ;
extern void SysTransSet( void ( *func )( void ) ) ;
extern void turbo_init( void ) ;

void TrainingInit( void ) ;
void TrainingControll( void ) ;
void TrainingWorkSet( void ) ;
static void TrainingTurboSet( void ) ;
static void training_disp( void ) ;
static void CmdBuffInit( void ) ;
static void CmdBuffPut( void ) ;
static void draw_cmdbuff( void ) ;
static void cmdbuffsubput( PLAYER_WORK *pl ) ;
static void cmd_buff_set( PLAYER_WORK *pl ) ;
static void cmddraw( Sint8 *icon, Sint16 x, Sint16 y, Sint8 side ) ;
static void subsprset( NLVERTEX01 *vt, Sint8 no ) ;

Sint8 training_dummy[4] = { 20, 52, 84, 0 } ;	/* never read */

static Uint16 rec_buf[640] ;	/* the dummy's recorded buttons, a frame each, ended by 0x8000 */
static KEY_LOG cmd_buff[10] ;	/* the buttons listed, the newest first */

/* the training's recording and figures cleared, as it starts */
void TrainingInit( void )
{
	CS_TrainInit() ;
	CS_Train_Work.rep_r_no = 0 ;
	CS_Train_Work.rep_flag = 0 ;
	CS_Train_Work.rep_timer = 0 ;
	CS_Train_Work.record_flag = 0 ;
	CS_Train_Work.key_cng_flag = 0 ;
	CS_Train_Work.rep_ctr0 = 0 ;
	CS_Train_Work.rep_ctr1 = 0 ;
	CS_Train_Work.dm_new[0] = 0 ;
	CS_Train_Work.dm_new[1] = 0 ;
	CS_Train_Work.dm_total[0] = 0 ;
	CS_Train_Work.dm_total[1] = 0 ;
	CS_Train_Work.dm_max[0] = 0 ;
	CS_Train_Work.dm_max[1] = 0 ;
	CS_Train_Work.cmb_max[0] = 0 ;
	CS_Train_Work.cmb_max[1] = 0 ;
	CS_Train_Work.piyo_pnt[0] = 0 ;
	CS_Train_Work.piyo_pnt[1] = 0 ;
	CS_Train_Work.piyo_max[0] = 0 ;
	CS_Train_Work.piyo_max[1] = 0 ;
	TrainingWorkSet() ;
}

/* each frame of the fight: each side's figures kept, then the dummy's buttons, as it stands,
   records the other side's moves or plays them back */
void TrainingControll( void )
{
	TRAINING_WORK *tw = &CS_Train_Work ;
	PLAYER_WORK *pl, *em ;
	int ctr ;
	Uint16 sw, old ;

	if( tw->key_cng_flag ){
		player_work[0].sys_sw_buff = &Psw[1] ;
		player_work[1].sys_sw_buff = &Psw[0] ;
	}
	if( Sys->cs_mode_flag != HOME_TRAINING ) return ;
	if( Sys->r_no_0 != 2 ) return ;
	if( Sys->r_no_1 != 1 ) return ;
	if( Sys->r_no_2 != 2 ) return ;
	if( Sys->r_no_3 != 2 ) return ;
	if( CS_Pause_Work.pause_flag ) return ;
	for( ctr = 0 ; ctr < 2 ; ctr ++ ){
		pl = &player_work[ctr] ;
		em = pl->vs_player ;
		pl->pl_enemy_flag = 0 ;
		if( vital_buff0[pl->pl_id] ) tw->dm_new[pl->pl_id] = vital_buff0[pl->pl_id] ;
		if( vital_total[pl->pl_id] ) tw->dm_total[pl->pl_id] = vital_total[pl->pl_id] ;
		if( tw->dm_max[pl->pl_id] < vital_total[pl->pl_id] ) tw->dm_max[pl->pl_id] = vital_total[pl->pl_id] ;
		if( tw->cmb_max[pl->pl_id] < pl->dm_dm_cnt ) tw->cmb_max[pl->pl_id] = pl->dm_dm_cnt ;
		tw->piyo_pnt[pl->pl_id] = pl->stun_point ;
		tw->piyo_max[pl->pl_id] = pl->stun_max ;
		if( Sys->cs_player_flag & ( 1 << ctr ) ) continue ;
		switch( tw->dummy[2] ){
		case 0:
			pl->sw_buff->new = 0 ;
			break ;
		case 1:
			pl->sw_buff->new = KEY_DOWN ;
			break ;
		case 2:
			pl->sw_buff->new = KEY_UP ;
			break ;
		case 3:
			pl->pl_enemy_flag = 1 ;
			break ;
		case 4:
			break ;
		case 5:
			switch( tw->rep_r_no ){
			case 0:
				em->sw_buff->new = 0 ;
				em->sw_buff->old = 0 ;
				if( Sys->game_demo_flag ) break ;
				tw->rep_r_no ++ ;
				tw->rep_ctr0 = 600 ;
				tw->rep_ctr1 = 0 ;
				tw->rep_flag = 1 ;
				tw->record_flag = 1 ;
				break ;
			case 1:
				pl->sw_buff->new = em->sw_buff->new ;
				pl->sw_buff->old = em->sw_buff->old ;
				switch( tw->player[2] ){
				case 0:
					em->sw_buff->new = 0 ;
					break ;
				case 1:
					em->sw_buff->new = KEY_DOWN ;
					break ;
				case 2:
					em->sw_buff->new = KEY_UP ;
					break ;
				}
				sw = 0 ;
				if( pl->sw_buff->new & KEY_UP ) sw |= 1 ;
				if( pl->sw_buff->new & KEY_DOWN ) sw |= 2 ;
				if( pl->sw_buff->new & KEY_LEFT ) sw |= 4 ;
				if( pl->sw_buff->new & KEY_RIGHT ) sw |= 8 ;
				if( pl->sw_buff->new & KEY_LP ) sw |= 0x10 ;
				if( pl->sw_buff->new & KEY_MP ) sw |= 0x20 ;
				if( pl->sw_buff->new & KEY_HP ) sw |= 0x40 ;
				if( pl->sw_buff->new & KEY_LK ) sw |= 0x80 ;
				if( pl->sw_buff->new & KEY_MK ) sw |= 0x100 ;
				if( pl->sw_buff->new & KEY_HK ) sw |= 0x200 ;
				if( pl->sw_buff->new & 0 ) sw |= 0x400 ;
				if( pl->sw_buff->new & 0 ) sw |= 0x800 ;
				if( pl->sw_buff->new & KEY_START ) sw |= 0x1000 ;
				if( pl->sw_buff->new & 0 ) sw |= 0x2000 ;
				if( pl->chr_dir && pl->pl_id || !pl->chr_dir && !pl->pl_id ){
					old = sw ;
					sw = sw & 0xfff3 ;
					if( old & 4 ) sw |= 8 ;
					if( old & 8 ) sw |= 4 ;
				}
				rec_buf[tw->rep_ctr1 ++] = sw ;
				tw->rep_ctr0 -- ;
				if( tw->rep_ctr0 > 0 ) break ;
				rec_buf[tw->rep_ctr1] = 0x8000 ;
				tw->rep_flag = 0 ;
				tw->rep_r_no ++ ;
				tw->rep_timer = 60 ;
				break ;
			case 2:
				pl->sw_buff->new = 0 ;
				em->sw_buff->new = 0 ;
				if( -- tw->rep_timer < 0 ){
					tw->rep_r_no ++ ;
					tw->rep_timer = 0 ;
					tw->record_flag = 1 ;
				}
				break ;
			case 3:
				pl->sw_buff->new = 0 ;
				em->sw_buff->new = 0 ;
				break ;
			}
			break ;
		case 6:
			if( !tw->record_flag ){
				pl->sw_buff->new = 0 ;
				break ;
			}
			switch( tw->rep_r_no ){
			case 0:
				tw->rep_r_no ++ ;
				if( tw->rep_flag ){
					rec_buf[tw->rep_ctr1] = 0x8000 ;
					tw->rep_flag = 0 ;
				}
				tw->rep_ctr0 = tw->rep_ctr1 = 0 ;
				break ;
			case 1:
				pl->sw_buff->new = 0 ;
				sw = rec_buf[tw->rep_ctr1 ++] ;
				if( sw & 0x8000 ){
					tw->rep_ctr1 = 0 ;
					tw->rep_ctr0 = 30 ;
					tw->rep_r_no = 2 ;
					break ;
				}
				if( pl->chr_dir && pl->pl_id || !pl->chr_dir && !pl->pl_id ){
					old = sw ;
					sw = sw & 0xfff3 ;
					if( old & 4 ) sw |= 8 ;
					if( old & 8 ) sw |= 4 ;
				}
				if( sw & 1 ) pl->sw_buff->new |= KEY_UP ;
				if( sw & 2 ) pl->sw_buff->new |= KEY_DOWN ;
				if( sw & 4 ) pl->sw_buff->new |= KEY_LEFT ;
				if( sw & 8 ) pl->sw_buff->new |= KEY_RIGHT ;
				if( sw & 0x10 ) pl->sw_buff->new |= KEY_LP ;
				if( sw & 0x20 ) pl->sw_buff->new |= KEY_MP ;
				if( sw & 0x40 ) pl->sw_buff->new |= KEY_HP ;
				if( sw & 0x80 ) pl->sw_buff->new |= KEY_LK ;
				if( sw & 0x100 ) pl->sw_buff->new |= KEY_MK ;
				if( sw & 0x200 ) pl->sw_buff->new |= KEY_HK ;
				if( sw & 0x400 ) pl->sw_buff->new |= 0 ;
				if( sw & 0x800 ) pl->sw_buff->new |= 0 ;
				if( sw & 0x1000 ) pl->sw_buff->new |= KEY_START ;
				if( sw & 0x2000 ) pl->sw_buff->new |= 0 ;
				break ;
			case 2:
				if( -- tw->rep_ctr0 < 0 ){
					tw->rep_ctr0 = 0 ;
					tw->rep_r_no = 1 ;
				}
				pl->sw_buff->new = 0 ;
				break ;
			}
			break ;
		}
	}
	training_disp() ;
}

/* the training's settings given to each side and to the fight */
void TrainingWorkSet( void )
{
	Sint8 id ;

	if( Sys->cs_mode_flag != HOME_TRAINING ) return ;
	id = ( Sys->cs_player_flag & 1 ) ? 1 : 0 ;
	if( CS_Train_Work.dummy[0] ){
		if( player_work[id].gauge_type == 3 ) Sys->life_type[id] = 1 ;
		else {
			CS_Train_Work.dummy[0] = 0 ;
			Sys->life_type[id] = 2 ;
		}
	} else Sys->life_type[id] = 2 ;
	Sys->super_type[id] = CS_Train_Work.dummy[1] ;
	Sys->act_type[id] = CS_Train_Work.dummy[2] ;
	Sys->guard_type[id] = CS_Train_Work.dummy[3] ;
	Sys->guard_gauge_mode[id] = CS_Train_Work.dummy[4] ;
	Sys->sit_up_type[id] = CS_Train_Work.dummy[6] ;
	Sys->counter_ok[id] = CS_Train_Work.dummy[5] ;
	if( CS_Train_Work.player[0] ){
		if( player_work[id ^ 1].gauge_type == 3 ) Sys->life_type[id ^ 1] = 1 ;
		else {
			CS_Train_Work.player[0] = 0 ;
			Sys->life_type[id ^ 1] = 2 ;
		}
	} else Sys->life_type[id ^ 1] = 2 ;
	Sys->super_type[id ^ 1] = CS_Train_Work.player[1] ;
	Sys->act_type[id ^ 1] = CS_Train_Work.player[2] ;
	Sys->guard_type[id ^ 1] = CS_Train_Work.player[3] ;
	Sys->guard_gauge_mode[id ^ 1] = CS_Train_Work.player[4] ;
	Sys->sit_up_type[id ^ 1] = 0 ;
	Sys->counter_ok[id ^ 1] = 0 ;
	CS_Train_Work.rep_r_no = 0 ;
	TrainingTurboSet() ;
	Sys->nando1 = CS_Train_Work.option[2] ;
	Sys->damage_level = CS_Train_Work.option[3] ;
	nando_init() ;
	CmdBuffInit() ;
	if( CS_Train_Work.option[0] ) return ;
	CS_Train_Work.dm_new[0] = 0 ;
	CS_Train_Work.dm_new[1] = 0 ;
	CS_Train_Work.dm_total[0] = 0 ;
	CS_Train_Work.dm_total[1] = 0 ;
	CS_Train_Work.dm_max[0] = 0 ;
	CS_Train_Work.dm_max[1] = 0 ;
	CS_Train_Work.cmb_max[0] = 0 ;
	CS_Train_Work.cmb_max[1] = 0 ;
	CS_Train_Work.piyo_pnt[0] = 0 ;
	CS_Train_Work.piyo_pnt[1] = 0 ;
	CS_Train_Work.piyo_max[0] = 0 ;
	CS_Train_Work.piyo_max[1] = 0 ;
	vital_buff0[0] = 0 ;
	vital_total[0] = 0 ;
	vital_buff0[1] = 0 ;
	vital_total[1] = 0 ;
}

/* the damage's level from the training's option */
static void TrainingTurboSet( void )
{
	static Sint8 damage_tbl[5] = { 0, 3, 5, 6, 7 } ;

	if( Sys->cs_mode_flag != HOME_TRAINING ) return ;
	Sys->turbo_mode = CS_Train_Work.option[4] ;
	Sys->turbo_speed = damage_tbl[CS_Train_Work.option[4]] ;
	turbo_init() ;
}

/* the player's damage, combo and stun shown, and the recording's time */
static void training_disp( void )
{
	PLAYER_WORK *pl ;
	Sint16 x ;
	int id ;

	if( CS_Pause_Work.pause_flag ) return ;
	if( !CS_Train_Work.option[0] ){
		if( Sys->cs_player_flag == 1 ){
			x = 366 ;
			id = 1 ;
		} else {
			x = 22 ;
			id = 0 ;
		}
		GTrPrint( x, 96, 8, "DAMAGE       %5d", CS_Train_Work.dm_new[id] ) ;
		GTrPrint( x, 112, 8, "COMBO DAMAGE %5d", CS_Train_Work.dm_total[id] ) ;
		GTrPrint( x, 128, 8, "MAX DAMAGE   %5d", CS_Train_Work.dm_max[id] ) ;
		GTrPrint( x, 144, 8, "MAX COMBO     %4d", CS_Train_Work.cmb_max[id] ) ;
		GTrPrint( x, 160, 8, "STUN       %3d/%3d", player_work[id].stun_point, player_work[id].stun_max ) ;
	}
	if( CS_Train_Work.dummy[2] == 5 ){
		if( !Sys->game_demo_flag ){
			switch( CS_Train_Work.rep_r_no ){
			case 0:
			case 1:
				GTrPrint( 208, 176, 16, "RECORDING...%2d", CS_Train_Work.rep_ctr0 / 60 ) ;
				break ;
			case 2:
			case 3:
				GTrPrint( 208, 176, 16, "RECORDING FINISH" ) ;
				break ;
			}
		}
	} else CmdBuffPut() ;
}

/* the buttons listed, emptied */
static void CmdBuffInit( void )
{
	memset( cmd_buff, 0, sizeof( cmd_buff ) ) ;
}

/* the players' buttons listed, unless the option hides them */
static void CmdBuffPut( void )
{
	if( CS_Train_Work.option[1] ) return ;
	if( Sys->cs_player_flag & 1 ) cmd_buff_set( &player_work[0] ) ;
	if( Sys->cs_player_flag & 2 ) cmd_buff_set( &player_work[1] ) ;
	SysTransSet( draw_cmdbuff ) ;
}

/* the list drawn for the players */
static void draw_cmdbuff( void )
{
	if( Sys->cs_player_flag & 1 ) cmdbuffsubput( &player_work[0] ) ;
	if( Sys->cs_player_flag & 2 ) cmdbuffsubput( &player_work[1] ) ;
}

/* the list's ten lines, each its stick's arrow and its buttons */
static void cmdbuffsubput( PLAYER_WORK *pl )
{
	Sint8 icon[16] ;
	Sint16 x[2] = { 16, 592 } ;
	KEY_LOG *log ;
	Uint16 key ;
	Sint16 y ;
	Sint8 i, n ;

	for( i = 0, y = 96, log = cmd_buff ; i < 10 ; i ++, log ++ ){
		key = log->key ;
		memset( icon, 0, sizeof( icon ) ) ;
		n = 0 ;
		if( key ){
			if( ( key & ( KEY_UP | KEY_LEFT ) ) == ( KEY_UP | KEY_LEFT ) ){
				icon[0] = 13 ;
				n ++ ;
			} else if( ( key & ( KEY_UP | KEY_RIGHT ) ) == ( KEY_UP | KEY_RIGHT ) ){
				icon[0] = 15 ;
				n ++ ;
			} else if( ( key & ( KEY_DOWN | KEY_LEFT ) ) == ( KEY_DOWN | KEY_LEFT ) ){
				icon[0] = 11 ;
				n ++ ;
			} else if( ( key & ( KEY_DOWN | KEY_RIGHT ) ) == ( KEY_DOWN | KEY_RIGHT ) ){
				icon[0] = 9 ;
				n ++ ;
			} else if( ( key & KEY_UP ) == KEY_UP ){
				icon[0] = 14 ;
				n ++ ;
			} else if( ( key & KEY_DOWN ) == KEY_DOWN ){
				icon[0] = 10 ;
				n ++ ;
			} else if( ( key & KEY_LEFT ) == KEY_LEFT ){
				icon[0] = 12 ;
				n ++ ;
			} else if( ( key & KEY_RIGHT ) == KEY_RIGHT ){
				icon[0] = 8 ;
				n ++ ;
			}
			if( ( key & KEY_LP ) == KEY_LP ){
				icon[n] = 0 ;
				n ++ ;
			}
			if( ( key & KEY_MP ) == KEY_MP ){
				icon[n] = 1 ;
				n ++ ;
			}
			if( ( key & KEY_HP ) == KEY_HP ){
				icon[n] = 2 ;
				n ++ ;
			}
			if( ( key & KEY_LK ) == KEY_LK ){
				icon[n] = 4 ;
				n ++ ;
			}
			if( ( key & KEY_MK ) == KEY_MK ){
				icon[n] = 5 ;
				n ++ ;
			}
			if( ( key & KEY_HK ) == KEY_HK ){
				icon[n] = 6 ;
				n ++ ;
			}
			if( ( key & KEY_START ) == KEY_START ){
				icon[n] = 3 ;
				n ++ ;
			}
			icon[n] = -1 ;
			cmddraw( &icon[0], x[pl->pl_id], y, pl->pl_id ) ;
			y += 32 ;
		}
	}
}

/* a side's buttons this frame put on the list: a line counted on while they stay the same */
static void cmd_buff_set( PLAYER_WORK *pl )
{
	Uint16 key, old ;
	int i ;

	key = pl->sw_buff->new & KEY_LEVER ;
	key |= pl->sw_buff->on & ( KEY_START | KEY_PUNCH | KEY_KICK ) ;
	old = pl->sw_buff->old & KEY_LEVER ;
	if( old && key == cmd_buff[0].key ){
		if( cmd_buff[0].cnt < 999 ) cmd_buff[0].cnt ++ ;
		return ;
	}
	if( key ){
		for( i = 9 ; i > 0 ; i -- ) cmd_buff[i] = cmd_buff[i - 1] ;
		cmd_buff[0].key = key ;
		cmd_buff[0].cnt = 1 ;
	}
}

/* a line's icons drawn from x, y, to the right for the left side and to the left for the right */
static void cmddraw( Sint8 *icon, Sint16 x, Sint16 y, Sint8 side )
{
	NLVERTEX01 vt[2] ;
	int i ;
	float fx, fy ;

	fx = x ;
	fy = y ;
	i = 0 ;
	vt[0].x = vt[1].x = fx ;
	vt[0].y = vt[1].y = fy ;
	vt[0].z = vt[1].z = 10.0f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	while( icon[i] >= 0 ){
		subsprset( vt, icon[i] ) ;
		win_spr_put( 0x870, vt ) ;
		i ++ ;
		if( !side ) vt[0].x = vt[0].x + 32.0f ;
		else vt[0].x = vt[0].x - 32.0f ;
		vt[1].x = vt[0].x ;
	}
}

/* an icon's corners in the texture, a grid of four by four */
static void subsprset( NLVERTEX01 *vt, Sint8 no )
{
	vt[0].u = no % 4 / 4.0f ;
	vt[0].v = no / 4 / 4.0f ;
	vt[1].u = ( no % 4 + 1 ) / 4.0f ;
	vt[1].v = ( no / 4 + 1 ) / 4.0f ;
}

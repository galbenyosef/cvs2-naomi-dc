/* The test program's global work: the first part of the game's, in the same order, up to
   the system work. A file of data alone. */
unsigned char unk_0C06E598[8] ;	/* never used */

#include "work.h"

NLA_SYSTEM_FLAG *sys_flag ;
NLA_CREDIT_CONF *credit_conf ;
NLA_CREDIT_INFO credit_info ;
int jamma_cnt ;
int jamma_err ;
int jamma_err_timer ;
Sint32 jamma_err_cnt1[8] ;
Sint32 jamma_err_cnt2[8] ;
int book_save ;
char credit_str1[32], credit_str2[32] ;
Uint32 coin_old ;
Uint32 service_old ;
Uint32 peri_bit ;
SYS_SET sys_set ;
BOOK_WORK book ;

Sint8 conf_country ;
Sint8 conf_stereo ;
Sint8 conf_demo_sound_half, conf_cont_enable, conf_difficulty, conf_damage_level ;
Sint8 conf_time_speed, conf_game_speed ;
Sint8 conf_vms_mode ;
Sint8 conf_event_flag, conf_no_challenge_flag ;
Sint8 conf_pass_lv ;
Sint8 conf_battle_type ;
Sint8 unk_0C1D4351 ;

SW_WORK sys_sw ;
SW_WORK board_sw ;
PDS_PERIPHERAL *pad_peri[2] ;
MATRIX matrix_stack[64] ;
Uint8 unk_0C1D5384[0x40] ;

Sint32 common_tex_work[54480] ;
Sint32 sprite_work[26720] ;
Sint32 palette_work[128] ;

SCENE_HEAD *stage_head, *effect_head ;
SCENE_HEAD *scene_head ;
SCENE_HEAD *common_head, *join_head, *cont_head, *fade_head ;
SCENE_HEAD *unk_0C224AA0, *unk_0C224AA4, *unk_0C224AA8 ;

VIB_WORK vib_w[2] ;
Sint32 SystemSleep ;
Sint32 vsync_count ;
Sint32 sys_trans_flag ;
Sint32 vsync_flag ;
Sint32 rom_dma_flag ;
SW_WORK Psw[4] ;
SW_WORK Csw[4] ;
SYSTEM_WORK *Sys ;
SYSTEM_WORK SystemWork ;
Uint8 unk_0C0BF114[0x33144] ;	/* never used */

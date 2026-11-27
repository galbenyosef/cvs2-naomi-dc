/* The system: SYSTEM_WORK, the switches, the settings, and the routines of system.c and of the
   frame's other system modules. */
#ifndef SYSTEM_H
#define SYSTEM_H

#include "types.h"
#include "key.h"
#include "fighter.h"

/* the game's second version, the Dreamcast's and the US disc's: what they changed in the first,
   the Japanese arcade disc's (its fixes and balance) */
#if defined( TARGET_DC ) || defined( TARGET_US )
#define CVS2_REV2
#endif

/* an address in main RAM, which the Dreamcast's code reaches through 0x8c000000 */
#ifdef HOST_PORT	/* wherever the host has the RAM */
#define RAM_ADRS( adrs )	( ( adrs ) - 0x0c000000 + HOST_RAM_BASE )
#elif defined( TARGET_DC )
#define RAM_ADRS( adrs )	( ( adrs ) + 0x80000000 )
#else
#define RAM_ADRS( adrs )	( adrs )
#endif
#ifdef HOST_PORT
extern int host_unlock ;	/* the host's unlock = all: every character in each game, and on the Dreamcast the hidden stages and the options' secrets too */
extern int host_english ;	/* the host's language = en: the Dreamcast's English patch */
#endif

/* what is kept in main RAM from the start (sys_data_load) */
#define SYS_SPR_ADRS	RAM_ADRS( 0x0c488800 )	/* the system's sprites (sys_spr_thd) */
#define SYS_FONT_ADRS	RAM_ADRS( 0x0c48a180 )	/* and its font (sys_font_thd) */
#define COMMON_TEX_ADRS	RAM_ADRS( 0x0c4aa1a0 )	/* the common models' textures, packed (scene 7) */
#define COMMON_OBJ_ADRS	RAM_ADRS( 0x0c4de120 )	/* and the models (common_head) */
#define JOIN_TEX_ADRS	RAM_ADRS( 0x0c4def60 )	/* the textures of join_head's models */
#define JOIN_OBJ_ADRS	RAM_ADRS( 0x0c4e6f60 )	/* and the models (scene 21) */
#define FADE_TEX_ADRS	RAM_ADRS( 0x0c4f17e0 )	/* the textures of fade_head's models */
#define FADE_OBJ_ADRS	RAM_ADRS( 0x0c4f37e0 )	/* and the models (scene 9) */
#define CHAR_LZ_ADRS	RAM_ADRS( 0x0df30000 )	/* the characters' packed data, read from the ROM */
#define VERTEX_BUFF_ADRS	0x0cf00000	/* the library's vertex buffers, by the same address on both */
#define CFG_WORK_ADRS	RAM_ADRS( 0x0c480000 )	/* the work of the console's settings */

/* the switches of one side (sw_work), or of the cabinet */
typedef struct SW_WORK {
	Uint16	now;		/* 000: held */
	Uint16	old;		/* 002: held the frame before */
	Uint16	on;		/* 004: newly pressed */
	Uint16	off;		/* 006: newly released */
	Uint16	trg_r;		/* 008: a pad's right trigger */
	Uint16	trg_l;		/* 00a: and its left */
	Sint16	stick_x;	/* 00c: a pad's stick */
	Sint16	stick_y;
	Uint16	rep;		/* 010: held keys given again while they repeat (key_repeat) */
	Uint16	rep_cnt;	/* 012: the frames they have been held */
} SW_WORK;

typedef struct SYSTEM_WORK {
	Sint8	task_no;	/* 000: the system task running: 3 the test menu */
	Sint8	task_step;	/* 001: the task's step */
	Sint8	scene_no;	/* 002: the scene */
	Sint8	routine_0;	/* 003: the scene's step */
	Sint8	routine_1;	/* 004: the step within it */
	Sint8	routine_2;	/* 005: the step within routine_1 */
	Sint8	routine_3;	/* 006: the step within routine_2 */
	Sint8	exit_flag;	/* 007: in the opening's third part, the cut shown */
	Sint16	timer0;		/* 008: the scene's first timer: frames left in the opening's parts and fades */
	Sint16	timer1;		/* 00a: the second */
	Sint16	timer2;		/* 00c: the third: frames counted in the opening's parts */
	Sint16	timer3;		/* 00e: the fourth: the select's frames left to choose; on the Dreamcast, the mode menu's frames until its cursor moves again */
	Sint16	timer4;		/* 010: the fifth, cleared with the others: on the Dreamcast, the frames of the select's fades; in the mode menu, set while a mode's choices are open */
	Sint16	timer5;		/* 012: the sixth: the talks' line or camera key; on the Dreamcast, the network mode's choice */
	Sint16	timer6;		/* 014: the seventh: the talks' frames to the next key */
	Sint16	timer7;		/* 016: the eighth: in the credits, set once their models are shown (ROLL_OBJ); on the Dreamcast, the mode menu's music is started again */
	Sint32	vblank_cnt;	/* 018: counts every vertical blank */
	Sint32	game_timer;		/* 01c: counts the select's and the fight's frames, from the fight's start; its low bits pick the select's music and random characters */
	Sint8	unk_20;		/* 020: cleared by sys_work_init */
	Uint8	unk_21;
	Sint8	no_bgm_flag;	/* 022: while set, songs don't start */
	Sint8	unk_23;		/* 023: cleared by sys_work_init */
	Sint8	task_stop;	/* 024: holds the system task for a frame */
	Uint8	monitor_31k;	/* 025: 1 on a 31 kHz monitor (the system flag's DisplayMode, a VGA cable) */
	Sint8	demo_no;		/* 026: the attract's turn: odd shows the demo's fight and the second ranking (by wins), even the first; the name entry sets the ranking to show */
	Uint8	attract_step;		/* 027: the attract's step to start at, once: 1 or 3 after a game over, 5 after the Dreamcast's reset or its mode menu, 6 at its power on */
	Sint32	spr_cnt;		/* 028: counts the sprites drawn */
	Sint8	entry_side;	/* 02c: the sides that started the game, a bit each; on the Dreamcast also the sides that may cancel (pause_side's copy) */
	Sint8	pause_side;		/* 02d: on the Dreamcast, the sides that may pause, a bit each; tested with a fighter's unk_4dc */
	Sint8	entry_stop;	/* 02e: while set, no side can join or continue: set as a round starts */
	Sint8	country;	/* 02f: the system flag's Country (0 Japan); picks the narrator's last line in the opening */
	Sint8	play_mode;	/* 030: what the machine is doing (PLAY_INIT ...) */
	Sint8	cable_type;	/* 031: the cable: 1 as the work starts; 0 VGA, 1 NTSC, 2 PAL (syCblCheck) on the Dreamcast; 0 on the arcade */
	Sint8	join_flag;		/* 032: a side has joined mid-fight: the fight holds while it comes in */
	Sint8	join_step;		/* 033: the step of a side's joining the fight (join_jmp) */
	Sint8	pass_open;		/* 034: the password's level, as conf_unk_get gives it from pass_lv: 0 none, and the match is then ratio; else the attract shows the match's kind, and 3 opens the arcade's code */
	Sint8	pass_lv;		/* 035: a setting, conf_pass_lv */
	Sint8	event_flag;		/* 036: both sides start a game together; on the Dreamcast, set as the network game's fight starts, and as versus starts */
	Sint8	difficulty;		/* 037: the difficulty setting, copied to cpu_difficulty as the game starts */
	Sint8	time_speed;		/* 038: the time speed setting */
	Sint8	round_time_no;		/* 039: 2; on the Dreamcast, 3 as the training starts */
	Sint8	damage_level;		/* 03a: the damage's level: 0 low to 3 high */
	Uint8	stereo;		/* 03b: the stereo setting */
	Sint8	demo_sound;	/* 03c: the attract's sound: 0 none, 2 lower */
	Sint8	game_speed;		/* 03d: the game speed setting */
	Sint8	cont_enable;		/* 03e: the continue setting; on the Dreamcast, cleared as the network game's fight starts, and as a mode starts */
	Sint8	no_challenge_flag;		/* 03f: and set; in the arcade, a second side may not join the first's start */
	Uint8	vms_mode;		/* 040: the C-PANEL USE setting */
	Uint8	unk_41;		/* 041 */
	Uint8	vms_busy;	/* 042: set while a card task runs; on the Dreamcast it holds back the way out */
	Sint8	adx_pause_flag;	/* 043: on the Dreamcast, the sound is held */
	Uint8	unk_44;
	Sint8	cont_cnt;		/* 045: the continue's count, as shown */
	Sint8	home_mode;		/* 046: on the Dreamcast, the mode chosen in the mode menu (HOME_ARCADE ...) */
	Uint8	unk_47;		/* 047 */
	Sint16	join_timer;		/* 048: the frames left in the joining's step (join_jmp) */
	Sint8	vms_drive;		/* 04a: on the Dreamcast, the memory card used: its port times 2 and its slot */
	Uint8	vms_out;		/* 04b: on the Dreamcast, 1 once the card the file is on (vms_drive) has been taken out */
	Uint8	vms_file_flag;		/* 04c: on the Dreamcast, 1 while the game's file is on the card at vms_drive: loaded or made at the boot, or saved */
	Sint8	replay_mode;		/* 04d: on the Dreamcast, the replay (REPLAY_PLAY ...) */
	Sint8	battle_type;		/* 04e: the match's kind (BATTLE_RATIO ...); on the Dreamcast, chosen in the mode menu */
	Uint8	unk_4f;
	Uint32	card_bit;		/* 050: on the Dreamcast, the ports with a memory card at the boot's check, a bit each */
	Sint8	cpu_difficulty;		/* 054: the difficulty for the game (difficulty's copy) */
	Sint8	attract_load;		/* 055: the attract's files are in memory: 1 its scenes', 2 also its demo's; cleared as a game starts and by the Dreamcast's reset */
	Sint8	start_char[2];	/* 056: on the Dreamcast, each side's character to start the select's cursor on, below 0 none */
	Sint8	rank_kind;		/* 058: the match kind whose ranking the attract shows; the arcade's turns 0 to 2, the Dreamcast's by rank_turn */
	Uint8	low_mem;		/* 059: the files are read as each scene needs them, at the places the Dreamcast's smaller memory has: 1 on the Dreamcast, 0 on the arcade */
	Sint8	rank_turn;		/* 05a: on the Dreamcast, the turn of the match kinds the attract's ranking shows, 0 to 2 */
	Uint8	unk_5b;
	Uint8	patch_ver[2];	/* 05c: on the Dreamcast, the downloaded patches' version (patch_mem_set), shown in the attract */
	Uint8	unk_5e[0x100 - 0x5e];
	Sint8	stage_cnt;	/* 100: the fight on the route (in survival, the wins); starts the half cleared for each game (SYS_HALF), on the Dreamcast also as a mode starts */
	Sint8	round_no;	/* 101: the round, from 0; stage 4's light changes from the second, stage 7's from the third */
	Sint8	cpu_level;	/* 102: the computer's level of play, 0 to 31 */
	Sint8	play_side;	/* 103: the sides that play, a bit each (tested with a fighter's unk_4dc); 1 swaps the sides' pictures in scene 33; on the Dreamcast, the sides that may pause in modes 0 to 2 */
	Sint8	new_side;	/* 104: the sides that have joined and not yet been through the select, a bit each */
	Sint8	fight_side;	/* 105: play_side as the fight starts; on the Dreamcast, a side that continues goes back to the select only if it was one of them */
	Sint8	win_side;	/* 106: the sides that have won the match, a bit each (stage 7 lights their members' marks) */
	Sint8	round_over;	/* 107: the round is over: the clock ran out or a fighter was beaten; the gauges at their max don't run down */
	Sint8	ending_flag;	/* 108: the game's ending was reached */
	Sint8	ending_type;	/* 109: the ending's kind: the credits' pace, and from 3 its bonus */
	Sint8	entry_flag;	/* 10a: a side has joined the game */
	Sint8	cont_flag;	/* 10b: the sides in the continue count, a bit each */
	Sint16	round_time;	/* 10c: the clock's seconds left */
	Sint16	time_frame;	/* 10e: the frames left of the clock's count */
	Uint8	vs_flag;	/* 110: a versus: both sides human, the event, and on the Dreamcast versus and training */
	Sint8	winner;	/* 111: the side that won the round, then the match, or -1 none; whose team is shown */
	Sint8	name_stop;	/* 112: the name entry waits; on the Dreamcast, set as survival's end starts */
	Sint8	disp_line;	/* 113: the line the entry's messages are printed on */
	Uint8	final_round;	/* 114: the round is the match's last: a single match's last possible round, or both sides on their last member; its call, stage 7's light and some entrances */
	Sint8	first_attack;	/* 115: the side that struck the round's first hit, plus 1; 0 none yet */
	Uint8	frame_disp_flag;	/* 116: the fight's frame is drawn: 0 for one run again at once (speed_extra); never read */
	Sint8	speed_level;	/* 117: 0, or 3, 5, 6 or 7 by the game speed setting */
	Sint8	speed_extra;	/* 118: the fight's frame runs again at once */
	Sint8	speed_timer;	/* 119: the frames to the next extra one */
	Sint8	speed_wait;	/* 11a: the frames between extra ones */
	Sint8	finish_type;	/* 11b: the round's finishing hit, the kind of its finish effect */
	Sint16	finish_timer;	/* 11c: the frames left of the round's finish, 110 from its finishing blow (akebono_pull), its effects shown; -1 while the fighters are hidden (gouki_mp_on) */
	Sint8	boss_flag;	/* 11e: the next match is against a hidden fighter (CpuHereCheck) */
	Sint8	talk_no;	/* 11f: the boss talk, by the boss: 0 to 3 for characters 13, 25, 45 and 46; under 2, one skipped fades to red */
	Uint32	play_timer;	/* 120: the fight's frames, from the round's start, up to 0xfffffff0 */
	Uint8	pl_stop;	/* 124: while set the fighters don't move */
	Uint8	slow_cnt;	/* 125: a heavy hit's slow motion: the fighters' frames left to run slowly */
	Sint8	slow_timer;	/* 126: the frames the fighters hold before the next */
	Uint8	slow_wait;	/* 127: and between the rest */
	Uint8	home_select;	/* 128: on the Dreamcast, the game's select is the home one (EasySelectMainMove), not the arcade's (task_select): in every mode but the arcade, where the option sets it */
	Uint8	cont_select;	/* 129: on the Dreamcast, a side continuing goes back to the character select, not straight to the fight */
	Sint8	round_win_max;	/* 12a: the rounds that win a single match: 2, or on the Dreamcast the option's; 0 in a team match */
	Sint8	member_num;	/* 12b: the members of a team: 1 a single match, 3 3 on 3, 0 as many as the ratio gives */
	Sint8	pl_kind[2];	/* 12c: on the Dreamcast, each side's player kind */
	Sint8	dummy_guard[2];	/* 12e: each side's guard setting (the training's): 1 after the first hit, 2 always, NO_GUARD never */
	Sint8	gauge_mode[2];	/* 130: each side's gauge setting: 1 filled as the round starts, 2 refilled, 3 kept full by the groove */
	Sint8	vital_mode[2];	/* 132: each side's vitality setting: 1 kept at its pinch and refilled, 2 refilled, 3 no damage; none of them can be beaten */
	Uint8	unk_134;
	Uint8	no_pause;	/* 135: on the Dreamcast, no pause */
	Sint8	no_death_flag;	/* 136: set to keep the vitality from going below 0 (the Dreamcast's) */
	Sint8	same_char;	/* 137: on the Dreamcast, a side's members may be the same character */
	Uint8	ex_col_flag;	/* 138: on the Dreamcast, the extra colours may be chosen */
	Uint8	edit_groove_flag;	/* 139: on the Dreamcast, the edited grooves may be chosen */
	Uint8	no_disp_flag;	/* 13a: the fight's gauges, names and 2D lists are not shown: in the attract's demo, and on the Dreamcast by an option */
	Sint8	time_over;	/* 13b: the clock ran out */
	Uint8	unk_13c;
	Uint8	no_appear;	/* 13d: the fighters start standing, without their entrances (pl_to_normal): in the attract's demo and the Dreamcast's training */
	Uint8	fight_stop;	/* 13e: no fighting: before the round's call to fight, and once a fighter is beaten */
	Sint8	ending_side;	/* 13f: the match's winner as the game ends: whose team the credits show, and on the DC whose score the game over shows */
	Sint8	pose_end;	/* 140: set as each side's win pose ends, 1 the first side, 2 the second */
	Sint8	guard_break_timer;	/* 141: the frames before a broken guard is mended */
	Uint8	move_stop;	/* 142: while set, the works do not move (the effects' and fighters' moves return); nothing sets it */
	Sint8	round_result;	/* 143: how the round ended, for its call: 0 a win, 1 both beaten, 2 a draw, 3 a win on time */
	Uint8	finish_se_flag;	/* 144: the round's finish sound (0x8a, or 0x8b for finish type 1) has been made, once its slow motion ends */
	Sint8	straight_cnt;	/* 145: the straight wins in a row; the stage bonus gives 10000 for each */
	Sint8	straight_flag;	/* 146: the match was won straight: no member lost, or a single match in its last round */
	Sint8	lose_pl_type;	/* 147: the fighter the winner last beat; the boss of the win message, and on the Dreamcast the boss opened (45 Shin Gouki, 46 God Rugal) */
	Sint8	talk_fight_flag;	/* 148: the fight follows a talk: 1 with characters 13 or 25, 2 with 45 or 46 */
	Uint8	boss_select_flag;	/* 149: on the Dreamcast, the last boss was chosen straight away (boss_select_set), cleared by boss_select_clr; never read */
	Sint8	sa_finish[2];	/* 14a: each side's finishes by a super or a custom combo (finish_kind 2 to 4), to 99 */
	Sint8	big_finish[2];	/* 14c: each side's finishes worth more than 50000 points (finish_kind 5), to 99 */
	Sint8	counter_mode[2];	/* 14e: on the Dreamcast, each side's counter hit setting (the training dummy's): 1 every hit, 2 at random */
	Sint16	hit_se_timer;	/* 150: the frames before another of the fight's sounds 0x8c to 0x8f (a slow start, an early special, a quarter of the vitality, a long combo) may be made, 300 each */
	Uint8	quick_msg_flag;	/* 152: on the Dreamcast, the network rule's quick messages (net_msg_ck) */
	Uint8	net_next_game;	/* 153: on the Dreamcast, the network match has more games to come (ReBattle_Rule_Check) */
	Uint8	unk_154[0x158 - 0x154];
	Sint8	guard_gauge_mode[2];	/* 158: each side's guard gauge setting (the training's): 1 kept empty, 2 never broken */
	Sint8	talk_req;	/* 15a: bit 0 sends the next fight to the talk */
	Uint8	unk_15b;
	Sint32	surv_time;	/* 15c: on the Dreamcast, survival's time, in frames */
	Sint8	handicap[2];	/* 160: on the Dreamcast, each side's handicap: its vitality in eighths, 8 none */
	Sint8	pic_no;	/* 162: the picture file to load, from file 123 */
	Sint8	vs_cnt;	/* 163: on the Dreamcast, the versus games played, to 99 */
	Uint32	char_enable[2];	/* 164: on the Dreamcast, the characters that may be chosen, a bit each */
	Sint32	ex_col_enable[2];	/* 16c: on the Dreamcast, the characters whose extra colours may be chosen, a bit each */
	Sint8	groove_enable;	/* 174: on the Dreamcast, the grooves that may be chosen, a bit each, or 0 for all */
	Sint8	member_ratio;	/* 175: on the Dreamcast, each member's ratio plus one where member_num fixes the team; 0 gives 1 too */
	Sint8	new_open;	/* 176: on the Dreamcast, the secrets newly opened, a bit each, to be told and saved (8 by an ending passed over); 0x10 once the mode menu has its ninth mode */
	Uint8	talk_skip;	/* 177: the talk was skipped with start (CheckDemoCut) */
	Sint8	name_side;	/* 178: the sides in the name entry, a bit each */
#ifdef CVS2_REV2
	Sint8	stage_enable;	/* 179: on the Dreamcast, the hidden stages that may be chosen, a bit each (stages 8 and 9) */
	Sint8	cpu_finish[2];	/* 17a: the computer's finishes of a super or more against each side (the Japanese arcade's at 179) */
#else
	Sint8	cpu_finish[2];	/* 179: the computer's finishes of a super or more against each side, to 99 */
	Uint8	unk_17b;
#endif
	Sint8	k_finish[2];	/* 17c: each side's finishes of a super or more in K-Groove, to 99 */
	Sint8	boss_type;	/* 17e: the hidden fighter fought: bit 0 which, from 2 the stronger boss after */
	Sint8	code_flag;	/* 17f: the side playing entered a code (its code_flag): no bosses or continues */
	Uint8	boss_stage;	/* 180: the stage before the hidden fighter's */
	Sint8	talk_bgm_flag;	/* 181: the talk's music plays on into the fight, which doesn't start its own; cleared as a talk is skipped with its music faded */
	Sint8	safe_fall[2];	/* 182: each side's safe fall, on the Dreamcast */
	Uint16	edit_pal[2][16];	/* 184: each side's palette line, a fighter's first from colour 8 on */
	Sint8	col_name[2][8];	/* 1c4: each side's edited colour's name, coded (no2code), on the Dreamcast */
#ifdef CVS2_REV2
	Sint16	ed_ability[2][2];	/* 1d4: each side's edited grooves' abilities, a bit each */
	Sint8	ed_gauge[2][2];	/* 1dc: and gauges, as a groove's number; 6 for none */
	Sint8	bonus_kind;	/* 1e0: how the round was won (bonus.c's kind, to 3), for the round's bonus */
#ifdef TARGET_DC
	Uint8	net_single;	/* 1e1: the network rule's single game */
	Uint8	net_no_record;	/* 1e2: and its results not kept */
	Uint8	unk_1e3;
#else
	Uint8	unk_1e1[0x1e4 - 0x1e1];
#endif
#else
	Sint16	ed_ability[2];	/* 1d4: each edited groove's abilities, a bit each */
	Sint8	ed_gauge[2];	/* 1d8: each edited groove's gauge, as a groove's number; 6 for none */
	Uint8	unk_1da[0x1e4 - 0x1da];
#endif
	Uint8	patch_ver_use[2];	/* 1e4: on the Dreamcast, the version of the patches the game uses (patch_data_set): a replay's own while one plays */
#ifdef CVS2_REV2
	Uint8	unk_1e6[0x204 - 0x1e6];
#else
	Uint8	unk_1e6[0x200 - 0x1e6];
#endif
} SYSTEM_WORK;
#define SYS_HALF	0x100	/* sys_work is cleared in two halves: at power on, and for each game */

/* Sys->home_mode: the mode chosen on the Dreamcast's mode menu (always 0 in the arcade) */
#define HOME_ARCADE		0
#define HOME_SURVIVAL	1
#define HOME_VERSUS		2
#define HOME_TRAINING	3
#define HOME_GROOVE_EDIT	4	/* the grooves' edit */
#define HOME_NETWORK	5
#define HOME_COLOR_EDIT	6	/* the colours' edit */
#define HOME_REPLAY		7
#define HOME_OPTION		8

/* Sys->play_mode: what the machine is doing */
#define PLAY_INIT	32	/* the power on */
#define PLAY_DEMO	64	/* the attract */
#define PLAY_GAME	96
#define PLAY_TEST	0x80	/* the test menu */

/* Sys->battle_type: the match's kind */
#define BATTLE_RATIO	0
#define BATTLE_SINGLE	1
#define BATTLE_3ON3		2

/* Sys->replay_mode: on the Dreamcast, the replay */
#define REPLAY_PLAY	1	/* played back */
#define REPLAY_REC	2	/* recorded */
#define REPLAY_END	3	/* ended */

/* the settings in the EEPROM, as each country starts them (sys_set_tbl) */
typedef struct SYS_SET {
	Uint32	id;		/* 000: BOOK_ID */
	Sint8	country;	/* 004: the country again */
	Sint8	stereo, demo_sound_half, cont_enable, difficulty, damage_level, time_speed, game_speed;
	Sint8	vms_mode;	/* 00c: the C-PANEL USE setting */
	Sint8	event_flag, no_challenge_flag;
	Sint8	battle_type;	/* 00f: the BATTLE TYPE: 0 ratio, 1 3 on 3, 2 single match */
	Sint8	pass_lv;	/* 010: the test menu's password: the battle types it opens, 0 none */
	Sint8	unk_11;
} SYS_SET;

#ifdef TARGET_DC
/* the home game's pause: a side's start button, or its pad pulled out, holds the fight */
typedef struct PAUSE_WORK {
	Sint8	pause_flag;	/* 000: 1 or 2 the side that paused, bit 2 while a pad is pulled out */
	Sint8	side;		/* 001: a bit for each side that may pause */
	Sint8	replay_end_flag;		/* 002: the pause was asked for by the replay's end (mode 7): the menu says so */
	Sint8	hide_flag;	/* 003: the menu is hidden till a button is pressed (after page 12) */
	Sint8	pad_on[2];	/* 004: each side's pad was there the frame before */
	Sint8	req[2];		/* 006: what each side asks for: 1 its pad was pulled out, 2 it pressed start */
	Sint16	dark_timer;	/* 008: frames until the screen darkens */
	Sint16	dark;		/* 00a: how dark it is, 0 to 10 */
	Sint8	page;		/* 00c: the menu shown */
	Sint8	step;		/* 00d: the menu's step */
	Sint8	cursor;		/* 00e: the menu's line the cursor is on */
	Sint8	sub_cursor;	/* 00f: the line the cursor is on in a page: the exit's yes or no, the training's settings */
	Float	win_w;		/* 010: half the window's size */
	Float	win_h;		/* 014 */
	Sint8	page_flag;	/* 018: 1 while a page opened from the menu is shown, 0 back on the menu (only set) */
	Sint8	config_on;	/* 019: the button config is up: the window is its size as the pause ends; never set */
	Sint8	config_open;	/* 01a: and its window is open; only cleared */
	Sint8	list_side;		/* 01b: the side whose command list is shown */
	Sint32	unk_1c;
	Sint16	timer[2];	/* 020: the menus' timers: [0] the cursor's blink and the pages' waits, [1] a page's wait */
} PAUSE_WORK;


/* the home game's options */
/* what each of a side's buttons does */
typedef struct KEY_CONF {
	Uint16	key[8];
} KEY_CONF;

typedef struct OPTION_WORK {
	Sint8	difficulty;		/* 000: Sys->difficulty at first */
	Sint8	round_time_no;		/* 001: Sys->round_time_no at first */
	Sint8	damage_level;		/* 002: Sys->damage_level at first */
	Sint8	game_speed;		/* 003: Sys->game_speed at first */
	Uint8	unk_04;
	Sint8	stereo;		/* 005: the sound output: 1 stereo */
	Uint8	auto_save;	/* 006: the memory card's auto save on */
	Sint8	vib_bit;	/* 007: the vibration setting: a bit for each side whose packs may shake */
	Uint8	home_select;		/* 008: Sys->home_select as a game starts */
	Uint8	cont_select;	/* 009: Sys->cont_select as a game starts (the game options' eighth) */
	Uint8	edit_groove_flag;		/* 00a: Sys->edit_groove_flag as a game starts; the edited grooves may be chosen */
	Sint8	bgm_flag;	/* 00b: the music on */
	Uint8	se_flag;	/* 00c: the sounds on */
	Uint8	edit_open;		/* 00d: opened: the grooves' edit, the mode menu's ninth mode and the option that lets edited grooves be chosen (the ending's new_open 1) */
	Uint8	unk_0e[0x10 - 0x0e];
	Float	adjust_x;	/* 010: the screen's position */
	Float	adjust_y;
	Uint8	unk_18[0x1d - 0x18];
	Uint8	unk_1d;		/* 01d: the Sys field at 047 at first */
	Uint8	unk_1e;
	Sint8	stage_open;		/* 01f: the hidden stages opened, a bit each: Sys->stage_enable as a game starts (the network game's adds the other side's) */
	KEY_CONF key_config[2];	/* 020: what each side's buttons do */
	Uint8	arcade_round;	/* 040: the rounds that win a single match, less one, in the arcade mode */
	Uint8	vs_round;		/* 041: and in the versus */
	Uint8	vs_cpu_1p;		/* 042: side 1 is played by the computer in the versus */
	Uint8	vs_cpu_2p;		/* 043: and side 2 */
	Sint8	vital_mode_1p;		/* 044: side 1's Sys->vital_mode at first */
	Sint8	vital_mode_2p;		/* 045: and side 2's */
	Sint8	dummy_guard_1p;		/* 046: side 1's Sys->dummy_guard at first */
	Sint8	dummy_guard_2p;		/* 047: and side 2's */
	Sint8	gauge_mode_1p;		/* 048: side 1's Sys->gauge_mode at first */
	Sint8	gauge_mode_2p;		/* 049: and side 2's */
	Sint8	guard_gauge_mode_1p;		/* 04a: side 1's Sys->guard_gauge_mode at first */
	Sint8	guard_gauge_mode_2p;		/* 04b: and side 2's */
	Sint8	same_char;		/* 04c: Sys->same_char as a game starts */
	Uint8	no_disp_flag;		/* 04d: Sys->no_disp_flag as a game starts */
	Uint8	side_open;		/* 04e: opened: the options' page of each side's settings (extra_option_move); on the Dreamcast the ending opens it (ending_init, new_open 8), as does secret_all_open */
	Sint8	point_free;		/* 04f: opened: an edited groove may cost more than 4000 points */
	Uint8	code_open;		/* 050: opened: light and medium punch held as a side starts set its code_flag (BossModeCk; the arcade's is pass_open 3); the ending's new_open 4 */
	Uint8	unk_51[0x80 - 0x51];
} OPTION_WORK;

extern OPTION_WORK option_def ;	/* the options at first */

/* an option's secret as the menus and the game see it: on the host, unlock = all opens each for the session, and
   option_w (which the memory card keeps) is left as it was won */
#ifdef HOST_PORT
#define OPTION_OPEN( secret )	( option_w.secret || host_unlock )
#define OPTION_STAGES	( host_unlock ? 3 : option_w.stage_open )
#else
#define OPTION_OPEN( secret )	( option_w.secret )
#define OPTION_STAGES	( option_w.stage_open )
#endif

/* an edited groove */
typedef struct EDIT_GROOVE {
	Sint16	point;		/* 000: what it costs: 4000 at most for the network game */
	Sint8	point_free;	/* 002: option_w.point_free as it was when last edited; 2 in the network's data while edited grooves may be used */
	Sint8	gauge;		/* 003: its gauge: C, A, P, S, N, K, 6 none */
	Sint8	block;		/* 004: 1 for each system ability it has: blocking, */
	Sint8	just;		/* 005: just defence, */
	Sint8	chain;		/* 006: chains, */
	Sint8	air_chain;	/* 007: air chains, */
	Sint8	sp_cancel;	/* 008: specials cancelled by supers, */
	Sint8	nm_cancel;	/* 009: normals cancelled by both; */
	Sint8	step;		/* 00a: and for each sub system: the step, */
	Sint8	run;		/* 00b: the run, */
	Sint8	roll;		/* 00c: the roll, */
	Sint8	dodge;		/* 00d: the dodge, */
	Sint8	gc_attack;	/* 00e: the guard cancel attack, */
	Sint8	gc_move;	/* 00f: and move, */
	Sint8	air_guard;	/* 010: the air guard, */
	Sint8	small_jump;	/* 011: the small jump, */
	Sint8	late_up;	/* 012: the late get up, */
	Sint8	down_recover;	/* 013: the down recovery */
} EDIT_GROOVE;


/* the other side's data in a network game */
typedef struct NET_DATA {
	char	msg[6][16];	/* 000: its quick messages */
	Sint8	name[PL_MAX][8];	/* 060: its characters' edited names, coded */
	Uint32	col_open[2];	/* 1e0: the characters whose extra colours it may choose, a bit each */
	Uint32	chr_open[2];	/* 1e8: and those it may choose */
	KEY_CONF key;		/* 1f0: its first side's buttons */
	EDIT_GROOVE edit_groove[2];	/* 200: its edited grooves */
	Sint8	stage_open;	/* 228: its hidden stages that may be chosen, a bit each */
} NET_DATA;


#ifdef TARGET_DC
/* the state of each port's peripheral, as pad_read last found it */
typedef struct PORT_STATE {
	Sint8	now;		/* 000: a controller is in it */
	Sint8	old;		/* 001: and the frame before */
	Sint8	six_button;	/* 002: it has the C and Z buttons */
	Uint8	unk_03;
} PORT_STATE;


/* the network game's rules */
typedef struct NET_RULE {
	Sint8	damage_level;		/* 000: Sys->damage_level, the damage's level */
	Sint8	time_speed;		/* 001: Sys->time_speed, the time speed */
	Sint8	round_time_no;		/* 002: Sys->round_time_no */
	Sint8	game_speed;		/* 003: Sys->game_speed, the game speed */
	Sint8	gauge_mode;		/* 004: both sides' Sys->gauge_mode */
	Sint8	same_char;		/* 005: Sys->same_char */
	Sint8	ex_col_flag;		/* 006: Sys->ex_col_flag */
	Sint8	edit_groove_flag;		/* 007: Sys->edit_groove_flag */
	Sint8	quick_msg_flag;		/* 008: Sys->quick_msg_flag */
	Sint8	member_num;		/* 009: Sys->member_num */
	Sint8	round_win_max;		/* 00a: Sys->round_win_max */
	Sint8	groove_enable;		/* 00b: Sys->groove_enable */
	Sint8	member_ratio;		/* 00c: Sys->member_ratio */
	Uint8	unk_0d[0x10 - 0x0d];
	Sint8	game_max;		/* 010: the games of a match: 0 or above 10 one (ReBattle_Rule_Check); Sys->vs_cnt */
	Sint8	net_single;		/* 011: a single game; Sys->net_single */
	Sint8	net_no_record;		/* 012: the results are not kept; Sys->net_no_record */
	Uint8	unk_13[0x1a - 0x13];
	Sint8	unk_1a[6];	/* 01a: 0, 11, 7, 16, 28 and 40 at first */
	Uint32	char_enable[2];	/* 020: the characters that may be chosen, a bit each */
	Uint32	char_open[2];	/* 028: and those opened for both sides, whatever their cards */
} NET_RULE;

#endif

extern int replay_end_ck( void ) ;	/* -1 once the keys are recorded full or played back to their end */
extern void replay_off( void ) ;
extern void replay_net_end( void ) ;	/* the network game's recording ended */
#endif

/* a replay's head, which the replay mode's list keeps for each file on the card */
typedef struct REPLAY_HEAD {
	Uint16	year;		/* 000: when it was recorded (rtc_date_get) */
	Uint8	month, day, hour, minute, second, week;
	Uint8	flag;		/* 008: the match's kind (Sys->battle_type); 0x10 a network match, 0x20 a side the computer played */
	Uint8	state;		/* 009: 1 a replay; in the list 0 none and 2 the place to save the last match to */
	Uint8	member[2];	/* 00a: each side's members */
	Sint8	chr[2][3];	/* 00c: and their characters, -1 none */
	Sint8	winner;	/* 012: Sys->winner */
	Uint8	groove;		/* 013: each side's groove, a nibble each, 6 at most */
} REPLAY_HEAD;

/* a replay: the match's settings, a line of text about it, and each side's keys as they changed */
typedef struct REPLAY_FILE {
	REPLAY_HEAD	head;	/* 000 */
	Uint8	stage;		/* 014: the stage; 0x80 Sys->no_disp_flag */
	Sint8	side;		/* 015: the sides people played, a bit each */
	Uint8	cpu_difficulty;	/* 016: the difficulty (Sys->cpu_difficulty) */
	Uint8	speed;		/* 017: the game speed (Sys->game_speed) */
	Uint8	groove[2];	/* 018: each side's groove */
	Uint8	col[2][3];	/* 01a: each member's colour */
	Uint8	team_order[2][3];	/* 020: each side's members' order (team_order) */
	Uint8	ratio[2][3];	/* 026: each member's ratio, less one */
	Uint16	len[2];		/* 02c: each side's keys recorded */
	Uint16	seed;		/* 030: the random numbers as it started */
	Uint8	pal[6 * 32];	/* 032: each member's edited colours, side 1's first */
	Sint8	name[6][8];	/* 0f2: and their names, coded */
	Uint8	damage_level;	/* 122: the damage's level (Sys->damage_level) */
	Uint8	train_mode[4];	/* 123: the training's settings: Sys's vital_mode, dummy_guard, gauge_mode and guard_gauge_mode, a nibble each side */
	char	text[176];	/* 127: the match as text: "ULD=", its kind, its date, then each side's team, names and player */
	Uint8	serial[8];	/* 1d7: the machine's serial (serial_get) */
	Uint8	round_time_no;	/* 1df: Sys->round_time_no */
	Uint8	round_win_max;	/* 1e0: the rounds that win a single match (Sys->round_win_max) */
	Uint8	ed_gauge;	/* 1e1: each side's edited groove, a nibble each side: its gauge, */
	Uint8	ed_block;	/* 1e2: the block, */
	Uint8	ed_just;	/* 1e3: just defence, */
	Uint8	ed_chain;	/* 1e4: chains, */
	Uint8	ed_air_chain;	/* 1e5: air chains, */
	Uint8	ed_sp_cancel;	/* 1e6: specials cancelled by supers, */
	Uint8	ed_nm_cancel;	/* 1e7: normals cancelled by both, */
	Uint8	ed_step;	/* 1e8: the step, */
	Uint8	ed_run;		/* 1e9: the run, */
	Uint8	ed_roll;	/* 1ea: the roll, */
	Uint8	ed_dodge;	/* 1eb: the dodge, */
	Uint8	ed_gc_attack;	/* 1ec: the guard cancel attack, */
	Uint8	ed_gc_move;	/* 1ed: and move, */
	Uint8	ed_air_guard;	/* 1ee: the air guard, */
	Uint8	ed_small_jump;	/* 1ef: the small jump, */
	Uint8	ed_late_up;	/* 1f0: the late get up, */
	Uint8	ed_down_recover;	/* 1f1: and the down recovery */
	Sint8	handicap[2];	/* 1f2: Sys->handicap, each side's handicap, 8 for none */
	Uint8	patch_data[0x200];	/* 1f4: the patches the game used (patch_data), played back with it */
	Uint8	unk_3f4[0x412 - 0x3f4];
	Uint16	key[2][0xd59];	/* 412: each side's keys: the keys and frames held (16 and the frames in the next word past 15) */
	Uint8	unk_3976[0x397c - 0x3976];
	Uint32	unk_397c;	/* 397c */
} REPLAY_FILE;

#ifdef TARGET_DC
/* a file on the disc */
typedef struct FILE_DATA {
	Uint32	size;		/* 000 */
	char	name[16];	/* 004 */
} FILE_DATA;
#else
/* a file in the ROM */
typedef struct FILE_DATA {
	Uint32	adrs;		/* 000: its offset in the ROM */
	Uint32	size;		/* 004 */
} FILE_DATA;
#endif

#ifdef TARGET_DC
/* the queue of files read from the disc in the background (load_main) */
typedef struct LOAD_CTRL {
	Sint16	get;		/* 000: the request being read */
	Sint16	put;		/* 002: where the next one goes */
	Sint8	step;		/* 004: 0 to start a file, 1 while it is read, 2 after an error */
	Sint8	flag;		/* 005: set while requests wait */
	Sint8	stat;		/* 006: the file's state as last asked (ADXF_GetStat) */
	Uint8	retry;		/* 007: the errors since a file was last read */
	Uint8	unk_08[8];
} LOAD_CTRL;
#else
/* the queue of files read a little each frame, in the frame's spare time (load_main) */
typedef struct LOAD_CTRL {
	Sint16	get;		/* 000: the request being read */
	Sint16	put;		/* 002: where the next one goes */
	Sint8	step;		/* 004: 0 to start a file, 1 while it is read */
	Sint8	flag;		/* 005: set while requests wait */
	Sint32	done;		/* 008: the bytes of the file read so far */
	Sint16	rom_speed;	/* 00c: the time 0x1000 bytes take to read from the ROM */
	Sint16	ram_speed;	/* 00e: and 0x2000 bytes to copy in memory */
} LOAD_CTRL;
#endif

#define LOAD_ROM	0x8000	/* in a request's no: read the file from the ROM even if it is kept in memory */
typedef struct LOAD_REQ {
	Sint32	no;		/* 000: the file, and LOAD_ROM */
	Uint8	*adrs;		/* 004: where it goes */
	Uint8	unk_08[8];
} LOAD_REQ;

/* system.c */
#ifdef TARGET_DC
extern void system_init( void ) ;
#else
extern void system_init( int test ) ;
#endif
extern void key_repeat( SW_WORK *kw ) ;
extern Sint32 VBlankInIrq( void ) ;
extern int test_sw_ck( void ) ;
extern void test_mode_jump( void ) ;
extern void book_clear_ck( void ) ;
extern void book_count_clear( void ) ;
extern void book_play_add( void ) ;
extern void book_coin_ck( void ) ;
extern void sys_set_get( SYS_SET *set ) ;
extern void sys_set_save( void ) ;
extern int sys_set_load( void ) ;
extern void warning_disp( void ) ;
extern void jamma_err_init( void ) ;
extern void jamma_err_ck( void ) ;
extern Sint8 credit_enough_ck( int side, int cont ) ;
extern void credit_str_set( void ) ;
extern void play_time_ck( void ) ;
extern Sint8 conf_unk_get( Sint8 no ) ;
extern void sys_data_load( void ) ;
#if defined( HOST_PORT ) && defined( TARGET_DC )
extern FILE_DATA stream_tbl[] ;	/* every file on the disc, by number: the host's English patch renames some */
#else
extern const FILE_DATA stream_tbl[] ;	/* every file in the ROM, by number */
#endif
/* the files, by their names on the Dreamcast's disc (stream_tbl); the arcade's first fifteen are the same */
#define FILE_AICADRV	0x000	/* the sound driver */
#define FILE_FONT		0x001	/* the system's font */
#define FILE_DEBUG		0x003	/* the system's sprites */
#define FILE_S20RM04	0x004	/* the font's letters */
#define FILE_MESJ_WIN	0x005	/* the win messages, in Japanese */
#define FILE_MESJ_DM	0x006	/* the scenes' texts */
#define FILE_MESE_WIN	0x007	/* and in English */
#define FILE_MESE_DM	0x008
#define FILE_DM00FAC	0x00d	/* the large faces */
#define FILE_DM01FAC	0x00e	/* and the small */
#define FILE_DM40POL	0x197
#define FILE_DM04TEX	0x199
#define FILE_DM05POL	0x19a	/* the common models */
#define FILE_DM05TEX	0x19b
#define FILE_DM07POL	0x1a0	/* the fade's */
#define FILE_DM07TEX	0x1a1
#define FILE_DM18POL	0x1b6	/* the join's */
#define FILE_DM18TEX	0x1b7
#define FILE_ASK		0x205
extern Uint32 file_load( Sint32 no, void *adrs, Sint32 a ) ;
extern void load_req( Uint32 no, void *adrs ) ;
extern Sint32 LoadBusyCheck( void ) ;
extern int load_req_ck( Uint32 no ) ;
extern void load_init( void ) ;
extern void load_main( void ) ;

/* the frame's other system modules */
extern void System_Init( void ) ;
extern void sys_work_init( void ) ;	/* Sys cleared and started */
extern void sys_conf_set( void ) ;	/* the settings copied into Sys */
extern void vib_init( void ) ;
extern void Vib_req( int pl_no, int no ) ;	/* vibration no for side pl_no */
extern void vib_stop( void ) ;
extern void vib_move( void ) ;
extern void tex_req_send( void ) ;	/* the texture asked for sent, each vertical blank */
extern void sys_dummy( void ) ;	/* does nothing */
#ifdef TARGET_DC
extern void stage_file_load( void ) ;	/* the stage's file, by pic_no */
extern void option_init( void ) ;	/* the home options' defaults, and the console's sound mode */
extern void key_config_init( void ) ;	/* each side's buttons from their defaults */
extern void CS_Network_init( void ) ;	/* the save data's buffers set, and the settings from them */
extern void nwInit_WorkReset( void ) ;	/* the home game's work cleared */
#endif
extern void System_Main( void ) ;
extern void task_init( void ) ;	/* the system tasks: the start, the attract and the game */
extern void task_attract( void ) ;
extern void task_game( void ) ;
extern void rnd_init( void ) ;
extern void dbg_flag_init( void ) ;
extern void Rank_work_init( void ) ;	/* the ranking from its defaults */
extern void Work_init_all_all( void ) ;	/* every work and both fighters cleared */
extern void Player_work_init_sys( int no ) ;	/* a fighter cleared */
extern void Player_work_init( int no ) ;	/* a fighter cleared but for its side's entry (from entry_routine_1) */
extern void match_conf_set( void ) ;	/* the match's settings as a game starts: the teams' sizes by its kind */

/* a point of a table read by motion_float_liner and tbl_step_get: its value, and the key it starts at */
typedef struct TBL_POINT {
	Sint16	val ;
	Sint16	key ;
} TBL_POINT ;
extern Float motion_float_liner( TBL_POINT *tbl, int x, int n ) ;	/* the value at key x, along the line between two points */
extern Sint16 tbl_step_get( TBL_POINT *tbl, int x, int n ) ;	/* the last point's at or before x */
extern void col_send( void ) ;	/* col_work's changed lines sent */
extern void font_tex_send( void ) ;	/* the font's new characters sent */
extern void fade_move( void ) ;
extern void SysTransReset( void ) ;
extern void GameTrans( void ) ;
extern void SysTransSet( void ( *func )( void ) ) ;	/* func draws this frame */
extern void GTrPrint( Sint16 x, Sint16 y, Sint32 col, const char *fmt, ... ) ;	/* a line of text this frame */
extern void SysTransReset2( void ) ;
extern void SysTransSet2( void ( *func )( void ) ) ;	/* the same, on the second queue */
extern void STrPrint2( Sint16 x, Sint16 y, Sint32 col, const char *fmt, ... ) ;
extern void SysTrans2( void ) ;
extern void Palette_Init( void ) ;
extern void Texture_Init( void ) ;
extern Sint32 vblank_func( void ) ;
extern void vsync_wait( void ) ;
extern Uint32 file_load_reloc( Sint32 no, void *adrs ) ;	/* a file whose table of 16-byte entries is moved to adrs */
extern void obj_file_reloc( void *data, Uint8 *adrs ) ;	/* a file of models, its pointers moved to where it and its textures are */
extern void com_data_init( void ) ;	/* the work at 0x0cdfe000, and file 4 */
extern void vms_init( void ) ;
extern void Work_init_all( void ) ;	/* every work list emptied */
extern void Work_move( Uint8 list ) ;	/* each work of a list moved */
extern int no2code( Sint8 *code, char *str ) ;	/* a coded name written out; its length less the spaces at its end */
extern int name_decode2( Sint8 *code, char *str ) ;	/* the same, each code a letter */
extern void scene_file_load( int no ) ;	/* the files of a scene, read now */
extern void scene_file_req( int no ) ;	/* the files of a scene, asked for */
extern void scene_load( int no ) ;	/* the data of a scene, by number */
#ifdef TARGET_DC
extern Sint16 scene0_file_tbl[22] ;	/* scene 0's two files, by stage_no */
extern Sint32 scene_ofs_tbl[136] ;	/* where each scene's two files go, from SCENE_BUFF */
extern Sint16 scene_file_tbl[136] ;	/* each scene's two files */
#else
extern Sint16 scene0_file_jpn[22] ;	/* scene 0's two files, by stage_no: in Japan, and elsewhere */
extern Sint16 scene0_file_etc[22] ;
extern Sint32 scene_ofs_tbl[72] ;	/* where each scene's two files go, from SCENE_BUFF */
extern Sint16 scene_file_jpn[72] ;	/* each scene's two files: in Japan, and elsewhere */
extern Sint16 scene_file_etc[72] ;
#endif

/* a side's vibration: its frames left (-1 to start it) and its kind in vib_tbl */
typedef struct VIB_WORK {
	Sint32	cnt ;
	Sint32	no ;
} VIB_WORK ;

typedef struct SCENE_HEAD {
	void	**obj ;	/* 000: the scene's models */
	Sint32	cnt ;	/* 004: how many */
	struct NLthd *thd ;	/* 008: their textures, ended by one of width 0 */
} SCENE_HEAD ;
extern void op_sound_load( void ) ;	/* the opening's sound pack */
extern void dbg_disp( void ) ;	/* does nothing */

/* the board's clock, and the timer in microseconds (tmr_micro_get) */
typedef struct RTC_TIME {
	Uint32	sec;		/* 000: the clock's seconds */
	Uint32	usec;		/* 004: and the microseconds since the clock last changed */
} RTC_TIME;

extern Uint32 tmr_micro_get( void ) ;
extern int rtc_time_get( RTC_TIME *tm ) ;

/* the attract's messages */
/* the game's scenes */
extern void entry_main( void ) ;
extern void sw_set( void ) ;	/* each side's switches copied for its fighter */
extern void task_select( void ) ;	/* the game's scenes: the select, the fight, the continue, the game over and the ending */
extern void GameMainMove( void ) ;
extern void ContinueMainMove( void ) ;
extern void continue_fade( void ) ;	/* the continue's and the game over's dark plane behind */
extern void GameoverMainMove( void ) ;
extern void EndingMainMove( void ) ;
extern const Sint8 com_team_tbl[] ;	/* the teams the computer's start from, 15 for each of 8 */
/* the scenes, scene_file_set's, scene_file_req's and scene_load's numbers, with their two files on the
   Dreamcast's disc (xxxxPOL and xxxxTEX); the arcade's 0 to 35 are the same scenes */
#define SCENE_STAGE			0	/* the stage's, by stage_no */
#define SCENE_FIGHT_1		1	/* DM04, the fight's */
#define SCENE_EFFECT		2	/* EFCT */
#define SCENE_SEL_GROOVE	3	/* DM00, the select's grooves */
#define SCENE_SEL_GRID		4	/* DM01, its grid */
#define SCENE_SEL_ORDER		5	/* DM02, its order */
#define SCENE_VS			6	/* DM03 */
#define SCENE_COMMON		7	/* DM05, under most scenes */
#define SCENE_RESULT_1		8	/* DM06, the win message's, the continue's and the game over's */
#define SCENE_FADE			9	/* DM07 */
#define SCENE_RANKING		10	/* DM08 */
#define SCENE_FIGHT_2		11	/* DM09 */
#define SCENE_OPENING_1		12	/* DM10 to DM15, the opening's, the last also the title's */
#define SCENE_OPENING_2		13
#define SCENE_OPENING_3		14
#define SCENE_OPENING_4		15
#define SCENE_OPENING_5		16
#define SCENE_OPENING_6		17	/* 18 has its files too, unused */
#define SCENE_PICT			19	/* DM16; 20 (DM17) unused */
#define SCENE_JOIN			21	/* DM18 */
#define SCENE_RESULT_2		22	/* DM19, with SCENE_RESULT_1 */
#define SCENE_END_TALK		23	/* DM20 */
#define SCENE_END_NA		24	/* DM21 */
#define SCENE_TALK_2		25	/* DM22 to DM25 */
#define SCENE_TALK_3		26
#define SCENE_TALK_4		27
#define SCENE_TALK_5		28
#define SCENE_STAFF_1		29	/* DM26 to DM28 */
#define SCENE_STAFF_2		30
#define SCENE_STAFF_3		31
#define SCENE_CREDIT		32	/* DM29 */
#define SCENE_TALK			33	/* DM30 */
#define SCENE_RANKING_2		34	/* DM10, SCENE_OPENING_1's files */
#define SCENE_TITLE_SPR		35	/* SPR_TTL, a file only */
#define SCENE_OPT_GAME		36	/* DC00 to DC15, the Dreamcast's own */
#define SCENE_OPT_KEY		37
#define SCENE_OPT_ADJ		38
#define SCENE_OPT_SND		39
#define SCENE_OPT_CARD		40
#define SCENE_OPT_SEL		41	/* the options' menu of pages */
#define SCENE_CARD			42	/* the memory card's, under the other menus */
#define SCENE_OPT_SIDE		43
#define SCENE_OPT_RANK		44
#define SCENE_COL_EDIT		45
#define SCENE_HOME_MENU		46
#define SCENE_REPLAY_MENU	47
#define SCENE_DC_SELECT		48
#define SCENE_SURVIVAL		49
#define SCENE_GROOVE_EDIT	50
#define SCENE_PLAY_END		51	/* 52 (DC16) and 53 to 55 (DC10's again) unused */
#define SCENE_NET_1			56	/* DC20, net_char_load's 0 */
#define SCENE_NET_2			57	/* DC21, its 1 */
#define SCENE_NET_RESULT	58	/* DC22, its 2 and 3: the results and the modem */
#define SCENE_NET_HOME		59	/* DC23, its 5: the home game's network menu; 60 (DC24) unused */
#define SCENE_NET_COMMON	61	/* DC25, with SCENE_NET_1 and SCENE_NET_2 */
#define SCENE_NET_HELP		62	/* DC26, its 4 */
#define SCENE_ADX_LOGO		64	/* SPR_ADX, a file only; 63 (SPR_ACC) and 67 (SPR_PAL) unused */
#define SCENE_TRAINING		65	/* SPR_TRN */
#define SCENE_LOGO			66	/* SPR_FSH */
extern void scene_file_set( int no ) ;	/* a scene's files read, and its data set */
extern void country_file_load( void ) ;	/* file 5 in Japan, 7 elsewhere */
extern void country_file_req( void ) ;
extern void country_file2_load( void ) ;	/* 6, or 8 */
extern void country_file2_req( void ) ;
extern void net_msg_init( void ) ;	/* the network fight's quick messages: none showing */
extern void net_msg_ck( void ) ;	/* each side's asked for */
extern void net_msg_disp( void ) ;	/* and shown */
extern void ask_file_load( void ) ;	/* the network's question file, on the Dreamcast */
extern void gauge_frame_set( void ) ;	/* the fight's frame of the gauges */
extern void Pit02_set( void ) ;	/* the fight's score, time and marks */
extern Sint16 round_timer_calc( void ) ;	/* the round's time's tenths of a second */
extern void round_init( void ) ;	/* the fight's work cleared */
extern void nando_init( void ) ;	/* the computer's level of play, by the difficulty */
extern void fight_move( void ) ;	/* a frame of the fight */
extern void Ranking_demo( void ) ;	/* the attract's ranking */
extern void play_demo_work_set( void ) ;	/* the stage and both fighters at random */

extern void copyright_disp( void ) ;
extern void attract_disp( void ) ;
extern void demo_insert_disp( void ) ;
extern void credit_disp( void ) ;

/* cache.src: the operand cache over a range dropped (cache_inv) or written back (cache_purge) */
extern void cache_inv( void *adrs, Uint32 size ) ;
extern void cache_purge( void *adrs, Uint32 size ) ;

/* the sound */
extern void sound_init( void ) ;	/* the sound driver and its data, from file 0 */
extern void sound_vsync( void ) ;
extern void sdStreamStopN( void ) ;
extern void sound_all_off( void ) ;
extern void se_all_off( void ) ;
extern void pl_sound_load( void ) ;	/* the fighters' sound packs */
extern void stg_sound_load( void ) ;	/* the stage's */
extern void ex_sound_load2( void ) ;	/* the continue's pack in place of the players' */
extern void scene_sound_load( Sint8 no ) ;	/* a scene's sound pack */
extern void sdStreamFadeOutN( Uint16 time ) ;	/* the music faded out over time frames */
extern void sound_req( Uint32 code, Uint32 no, int pan, int side ) ;	/* sound no of a pack on a port */
extern void song_req( Uint8 no ) ;
extern void se_vol_req( int code, Uint32 no, Uint8 vol ) ;	/* a sound's volume */
extern void se_pan_req( Uint32 code, Uint32 no, int pan, int side ) ;	/* a sound moved to pan */
#ifdef TARGET_DC
extern void sound_all_off( void ) ;
extern void port_sound_off( Uint8 port ) ;
extern void stg_se_off( void ) ;
extern void stream_pause( Uint8 flag ) ;
#endif

/* a sound of a pack, a row of eight bytes: its sequence, its channel's volume and pan, and the
   next sound with it */
typedef Uint8 SE_DATA[8] ;
#define SE_CMD	1	/* the request's command */
#define SE_NO	2	/* the sequence */
#define SE_BANK	3
#define SE_CH	4	/* its MIDI channel */
#define SE_VOL	5	/* its volume, 0xff the pack's */
#define SE_PAN	6	/* its pan, 0xfe the one asked for, 0xff none */
#define SE_NEXT	7	/* the sound played with it, 0xff none */

/* se_tbl.c: the packs' sounds */
extern SE_DATA sys_se_tbl[] ;	/* the common pack's */
extern SE_DATA *pl_se_tbl[PL_MAX] ;	/* each character's */
extern SE_DATA *scene_se_tbl[] ;	/* each stage's, then the scenes' */

/* the songs, bgm_req's and bgm_load's numbers, named by their streams on the Dreamcast's disc (ADX_xxxx) */
#define BGM_ST08	8	/* 0 to 11 the stages' (ST00 to ST0B), by stage_no */
#define BGM_ST09	9
#define BGM_ST0A	10
#define BGM_ST0B	11
#define BGM_OPEN	12
#define BGM_GRV		13	/* the groove select */
#define BGM_SEL1	14	/* the character select, one or the other */
#define BGM_SEL2	15
#define BGM_RATO	16	/* the ratios */
#define BGM_VS		17
#define BGM_WIN1	18	/* the winner's, one of three */
#define BGM_WIN4	21
#define BGM_CONT	22
#define BGM_NAME	23	/* the name entry */
#define BGM_OVER	24
#define BGM_RANK	25
#define BGM_HER1	26	/* a new challenger */
#define BGM_HER2	27
#define BGM_NOIS	28
#define BGM_MENU	29	/* the Dreamcast's menus */
#define BGM_FNAL	30
#define BGM_DM01	31
#define BGM_DM02	32
#define BGM_NEWS	33
#define BGM_END1	34
#define BGM_END2	35
#define BGM_ROLL	36
#define BGM_WIN5	37

/* se_req.c: the music, the stage's, the menus' and the narrator's sounds */
extern void bgm_stop( void ) ;	/* the music stopped (in the second version) */
extern void bgm_prepare( void ) ;	/* the Dreamcast's sounds stopped and its music paused while a scene loads */
#ifdef TARGET_DC
extern void bgm_start( void ) ;	/* and started */
extern void bgm_start_dummy( void ) ;
extern void bgm_load( Uint8 no ) ;	/* song no, when the music is on */
#else
extern void bgm_req( Uint8 no ) ;	/* song no */
#endif
extern void bgm_dummy( void ) ;
extern void CpSnd_st_vo_Req( Uint8 no ) ;	/* the stage's sound no, from the middle */
extern void CpSnd_cm_sd_Req( Uint8 no, Sint32 pan ) ;	/* a sound of the common pack, for the menus */
#ifdef CVS2_REV2
extern void sys_se_req2( Uint8 no, Sint32 pan ) ;	/* the same, with the sounds off */
#endif
extern void CpSnd_na_vo_Req( Uint8 no, Sint32 pan ) ;	/* a sound effect of the common pack */
extern void CpSnd_sl_vo_Req( Uint8 no, Sint32 pan, Sint32 unused ) ;	/* a narrator's line */
extern void na_vol_req( Uint8 no, Uint8 vol ) ;	/* its volume */
extern void na_first_req( int no ) ;	/* the coin's sound, and the narrator's line for the first */

#endif

/* PLAYER_WORK, the work the work lists run: what CvS2's code is known to use of it,
   and the pool and lists it comes from. */
#ifndef PL_WORK_H
#define PL_WORK_H

#include "types.h"
#include "nl.h"
#include "fighter.h"

/* a command being read from the stick and buttons */
typedef struct COM_WORK {
	Sint8	step ;		/* 000: the step reached, an index of the reader's jump table */
	Sint8	cnt ;		/* 001: the command's word read next; a turn's way reached */
	Sint8	dir ;		/* 002: a turn's way, 1 or -1; a mash's count of the second buttons */
	Sint8	timer ;		/* 003: the frames left for the next step */
	Sint8	face_flag ;	/* 004: set by a move just before it reads the command: the stick is read by the facing (pl_sw), not by the opponent's side (rl_sw); a mash's count of the heavy buttons */
	Uint8	ok_flag ;	/* 005: 2 when the command is done, then counted down */
	Sint16	sw ;		/* 006: the buttons that finished it; a turn's quarters left, a hold's frames */
} COM_WORK ;

/* a 16.16 number, a fighter's place or speed, also read by its whole part */
typedef union {
	Sint32	l ;
	struct { Uint16 l ; Sint16 h ; } w ;
} FIXED ;

/* a place or a speed in 16.16: x, y (up) and z */
typedef struct {
	FIXED	x, y, z ;
} XYZ ;

/* a jump's speeds and their changes each frame, the work's rate_x to rate_gy for one way */
typedef struct JUMP_SPD {
	Sint32	rate_x, rate_y, rate_gx, rate_gy ;
} JUMP_SPD ;

/* a fighter's jumps: straight up, forward and back */
typedef struct JUMP_SPD_TBL {
	JUMP_SPD	way[3] ;
} JUMP_SPD_TBL ;

/* a box of a fighter's: its place from the fighter's, and its half width and height. The push boxes,
   the body boxes and each attack's box are all laid out so. */
typedef struct HIT_BOX {
	Sint16	x, y, w, h ;
} HIT_BOX ;

/* a frame's boxes, eight bytes in frame_box_tbl: its body boxes in body_box_tbl0 to body_box_tbl2,
   its push box in push_box_tbl and the box it is caught by; 0 none */
typedef struct FRAME_BOX {
	Uint8	body_box0 ;	/* 000 */
	Uint8	body_box1 ;	/* 001 */
	Uint8	body_box2 ;	/* 002 */
	Uint8	push_box ;	/* 003 */
	Uint8	catch_box ;	/* 004 */
	Uint8	unk_05[3] ;	/* 005 */
} FRAME_BOX ;

/* a frame's first word: its timer and flags, or after a frame with FRAME_LOOP, where the
   animation goes on, from the start of the fighter's data (pl_adrs's char_adrs) */
typedef union FRAME_HEAD {
	struct {
		Sint8	timer ;		/* 000: its frames */
		Sint8	flag ;		/* 001: FRAME_END, FRAME_LOOP */
		Sint8	cg_prm ;	/* 002: copied to the work's cg_prm */
		Sint8	cg_type ;	/* 003: and cg_type */
	} b ;
	Sint32	loop_ofs ;
} FRAME_HEAD ;
#define FRAME_END	0x40	/* the last frame: the animation stops on it */
#define FRAME_LOOP	0x80	/* the next frame is the loop's offset */

/* a frame of a fighter's animation */
typedef struct FRAME_DATA {
	FRAME_HEAD	head ;	/* 000 */
	Sint16	no ;		/* 004: the picture, the work's spr_no */
	Sint16	se ;		/* 006: a sound at this frame (pl_chr_tbl_sd), -1 none */
	Uint8	hit_no ;	/* 008: the body boxes, in the fighter's frame_box_tbl; set while its attack is out */
	Uint8	atck_no ;	/* 009: the attack, in the fighter's hit_data_tbl */
	Uint8	act_no ;	/* 00a: the fighter's frame_act, in its frame_act_tbl */
	Sint8	jphos ;		/* 00b: the height of its feet over its y, for the landing checks; character 27's loose part's picture (shl27_init.c) */
	Uint8	own_prm ;	/* 00c: a number for the character's own code at this frame, 0 for none: Eagle's voice, its part's picture or place, Morrigan's bats' mode (shl14_bat.c) */
	Sint8	guard ;		/* 00d: how the frame guards; -1 for no body */
	Sint8	unk_0e ;	/* 00e: the fighter's unk_b8 */
	Uint8	catch_se ;	/* 00f: the shared sound of the one held, 1 to 8 (Yun's throw, pshl2c.c); 0 none */
	Uint8	catch_pos ;	/* 010: where a throw holds the one it throws, its CATCH_POS */
	Uint8	ef_pos_no ;	/* 011: its places for the effects round the fighter, in PL_DATA_HEAD's ef_pos_tbl */
	Uint8	back_char ;	/* 012: the animation of the fighter's part drawn just behind him, in his effects' table, 0 for none (shl00_back_char); Morrigan's, her bats' pose */
	Uint8	front_char ;	/* 013: and of the one just in front; some characters' a step of their own */
} FRAME_DATA ;

/* four bytes a fighter's frame picks (its act_no), the fighter's frame_act */
typedef struct FRAME_ACT {
	Sint8	unk_00 ;
	Sint8	hs_cancel ;	/* 001: 1 and 2 let hs_char_move and hs_char_move2 move the animation */
	Sint8	unk_02 ;
	Sint8	yoke_no ;	/* 003: the frame's dodge, in the computer's dodge tables; below 0 none */
} FRAME_ACT ;

/* a frame of an effect's short animation */
typedef struct EF_FRAME {
	FRAME_HEAD	head ;	/* 000 */
	Sint16	no ;		/* 004: the picture */
	Sint16	se ;		/* 006: a sound at this frame, -1 none */
} EF_FRAME ;

/* a fighter's stick and buttons, one way of reading them (pl_sw_set) */
typedef struct PL_SW {
	Uint16	now ;		/* held this frame */
	Uint16	old ;		/* held the frame before */
	Uint16	on ;		/* newly pressed */
	Uint16	old_on ;	/* newly pressed the frame before */
	Uint16	off ;		/* let go */
	Uint16	chg ;		/* changed */
} PL_SW ;

/* an entry of a ranking: a game's team, its name and its score */
typedef struct RANK_DATA {
	Sint8	member[4] ;	/* 000: the team's characters, 48 after the last */
	Sint8	new_flag ;	/* 004: set on the entry just made */
	Sint8	groove ;	/* 005 */
	Sint8	win_cnt ;	/* 006: the fighter's win_cnt, its wins in versus */
	Sint8	ending_flag ;	/* 007: the ending reached, ( Sys->ending_type - 1 ) / 2 + 1 (0 none), and 0x80 when no other side joined; shown as a mark */
	Sint8	name[4] ;	/* 008: the name entered, as letter numbers */
	Sint32	score ;		/* 00c */
	Sint32	surv_time ;	/* 010: Sys->surv_time, survival's time, which orders its ranking after the wins */
	Sint32	rank_ng ;	/* 014: 1 the entry was made with settings changed from their defaults (rank_ng_ck) */
#ifdef TARGET_DC
	Sint16	surv_win_cnt ;	/* 018: the fighter's surv_win_cnt, its wins in survival */
	Uint8	unk_1a[0x20 - 0x1a] ;
#endif
} RANK_DATA ;

typedef struct PLAYER_WORK {
	Sint8	be_flag ;	/* 000: 1 while it is in the fight */
	Sint8	pl_type ;	/* 001: a fighter's character, 0 Ryu to 47 */
	Uint8	disp_flag ;	/* 002: whether it is drawn: 1 drawn, 0 hidden */
	Uint8	work_kind ;	/* 003: the list it is in */
	Sint8	routine_0 ;	/* 004: the steps, each within the one before (signed) */
	Sint8	routine_1 ;	/* 005 */
	Sint8	routine_2 ;	/* 006 */
	Sint8	routine_3 ;	/* 007 */
	struct PLAYER_WORK *before_w ;	/* 008: the work before it in its list, or the next free one */
	struct PLAYER_WORK *behind_w ;	/* 00c: the work after it in its list */
	void	( *work_func )( struct PLAYER_WORK *w ) ;	/* 010: the routine its list runs each frame */
	struct PLAYER_WORK *ef_w ;	/* 014: the effect work it keeps hold of: not 0 while a shot of its own is out; in survival's screens, the fighter shown */
	struct PLAYER_WORK *master_w ;	/* 018: an effect's: the fighter or work that made it */
	Sint16	timer0 ;	/* 01c */
	Sint16	timer1 ;	/* 01e */
	Sint8	type ;	/* 020: a work's kind, each module's own: an effect's setter's type; in the opening, the routine work_func runs */
	Uint8	sub_type ;	/* 021: beside type: an effect's number in its set; in the opening, its keys */
	Sint8	dir ;	/* 022: a direction, the one dir_move moves it in, 0 to 31; in the opening, its model */
	Sint8	sub_no ;	/* 023: a work's own number; in the opening, its turn */
	Sint8	prio ;	/* 024: the priority its sprite is drawn at (prio_z) */
	Sint8	pl_color ;	/* 025: a fighter's colour; from 8 on, its first line is the system's */
	Sint8	trnsl_src ;	/* 026: with OBJ_TRNSL_MODE, how the model is blended (nlSetTrnslMode's src) */
	Sint8	trnsl_dst ;	/* 027: and dst */
	Sint32	obj_flag ;	/* 028: how the work is drawn (OBJ_POS ...) */
	void	*obj ;		/* 02c: the model drawn */
	VEC3	pos ;		/* 030 */
	XYZ	xyz ;		/* 03c: a fighter's place: x, y (up) and z */
	VEC3	scale ;		/* 048 */
	VEC3	spd ;	/* 054: its step each frame, added to pos or scale (dm09_pos_add); for some works the place it moves to, or in the opening a move added to acc */
	NLCOLOR	col ;		/* 060: its colour: a, how solid it is drawn, 0 to 1, and r, g and b; copied whole */
	VEC3	acc ;	/* 070: the step's change each frame; for some works the place it moves to, or in the opening the place spd is added to */
	VEC3	rot ;		/* 07c: the turns about x, y and z */
	Sint16	obj_no ;	/* 088: its model's number in the scene's or the effects' (scene_head->obj[obj_no]) */
	Sint8	cam_no ;	/* 08a: the camera it is drawn with */
	Sint8	sub_prio ;	/* 08b: its order in its priority's draw list, the highest first */
	Sint8	char_side ;	/* 08c: an effect's side, whose CHAR_DATA its sprites and sounds come from (its setter's pl_index) */
	Uint8	unk_8d ;
	Uint8	spr_x1_flag ;	/* 08e: 1 its pictures are drawn at their own width, not twice it (a fighter's from pl_spr_x1_tbl, its effects' copied or set); the combo mark's hits shown (bonus.c) */
	Uint8	timer2 ;	/* 08f: a count of the work's own: a shot's frames to its next hit, a fade's, a page, a combo's hits */
	Sint32	rate_x ;	/* 090: its speed in x, 16.16 a frame; in the opening, its path */
	Sint32	rate_y ;	/* 094: in y; in the opening, its fade */
	Sint32	rate_gx ;	/* 098: the speed's change each frame, in x */
	Sint32	rate_gy ;	/* 09c: and in y */
	struct PL_ADRS *pl_adrs ;	/* 0a0: a fighter's data, part by part */
	Sint8	rl_flag ;	/* 0a4: the way it faces: 0 left, 1 right (toward a higher x) */
	Sint8	col_flag ;	/* 0a5: set with col_no; nothing here reads it */
	Sint16	col_no ;	/* 0a6: a fighter's first palette line */
	Uint8	size_top ;	/* 0a8: its reach up from xyz, for the screen checks (screen_in_ck) */
	Uint8	size_bottom ;	/* 0a9: down */
	Uint8	size_right ;	/* 0aa: right, whichever way it faces */
	Uint8	size_left ;	/* 0ab: left */
	Sint32	disp_ang ;	/* 0ac: the angle its sprite is drawn at, 16 bits */
	Uint8	unk_b0[0xb1 - 0xb0] ;
	Sint8	master_id ;	/* 0b1: the side the work belongs to: a fighter's pl_index, kept by its shots; a shot sent back takes the other's */
	Sint8	cg_type ;	/* 0b2: the code its frame passes to the program (CHR01) */
	Sint8	cg_prm ;	/* 0b3: a number its frame passes beside it: a step, a place, a picture (CHR00) */
	Sint8	cg_ctr ;	/* 0b4: the frames left in the frame */
	Sint8	cg_end_flag ;	/* 0b5: the frame's flags; -1 once the animation has ended */
	Sint16	spr_no ;	/* 0b6: the character data's picture drawn, -1 none */
	Sint8	unk_b8 ;	/* 0b8: the frame's unk_0e */
	Uint8	unk_b9[0xbc - 0xb9] ;
	struct FRAME_DATA *cg_adrs ;	/* 0bc: the animation's current frame */
	MATRIX	*base_mtx ;	/* 0c0: a matrix the model's is made from */
	MATRIX	obj_mtx ;	/* 0c4: the model's matrix, made each frame */
	Float	scroll_u ;	/* 104: its model's texture scroll, added to each u as it is drawn (obj_uv_scroll) */
	Float	scroll_v ;	/* 108: and taken from each v */
	Uint8	unk_10c[0x114 - 0x10c] ;
	Uint8	unk_114[0x143 - 0x114] ;	/* 114: a fighter's; [1] read by Mai's unused flames (shl20_ef) */
	Sint8	unk_143 ;	/* 143 */
	/* a fighter's from here; a work of the pool has only the head */
	Uint8	muteki_flag ;	/* 144: set by a move while it can't be hit (Invincible) */
	Sint8	muteki_timer ;	/* 145: the frames it can't be hit for: a super's start, by its level, or a guard break */
	Uint8	atck_level ;	/* 146: an attack's strength: 0 light, 1 medium, 2 heavy */
	Uint8	hit_box_bit ;	/* 147: the body boxes its attack hit, one bit each */
	Sint16	vitality ;	/* 148: its vitality, below 0 once beaten */
	Sint16	vital_old ;	/* 14a: the vitality the bar's red part shows, falling 50 a frame to vitality; a shot's strength at its start */
	Sint16	vital_max ;	/* 14c: its vitality at its most */
	Sint8	shot_keep_flag ;	/* 14e: a shot's: 1 one that goes on through what it hits, only its hit_end_flag set; 0 one that ends there (shot_hit, pshl_damage) */
	Sint8	dm_hold_flag ;	/* 14f: set by a hit that holds it (reaction 37, dm_kind_hd4: the Saika's flame pillar), cleared as it is let go or recovers */
	Uint8	hit_end_flag ;	/* 150: set once its attack may hit no more (its hits or its time used up, a shot gone through), till it is cleared; the computer then ignores the shot */
	Sint8	hit_stop ;	/* 151: the frames it stops for at a hit */
	Sint8	hit_stop2 ;	/* 152: the frames its attacker stops for */
	Sint8	roll_muteki_timer ;	/* 153: the frames a roll or dodge is invincible for (27 a roll, 3 each dodge frame; Athena's teleport 127), as muteki_timer but its own */
	Sint8	shot_one_hit ;	/* 154: a shot's: 1 one that ends at its first hit whatever its vitality, and as the Baigaeshi or the repel takes it */
	Sint8	refrect_flag ;	/* 155: a shot's: set once it is sent back, now the other side's */
	Sint8	catch_front_flag ;	/* 156: the thrown's: 1 drawn in front of its thrower, 0 behind (its CATCH_POS's front_flag) */
	Sint8	att_hit_ok ;	/* 157: its attack met: 1 hit or guarded, -1 Just Defended, -2 parried; a shot's -2 or -3 as it meets another; 0 not yet */
	Sint8	shell_vs_refrect ;	/* 158: a shot's: -1 one that sends shots back, 1 one that can be sent back, 0 neither */
	Sint8	baigaeshi_ok ;	/* 159: a shot's: 1 one Yamazaki's Baigaeshi can take */
	Sint8	repel_ok ;	/* 15a: a shot's: 1 one Eagle's repel can take */
	Sint8	jump_flag ;	/* 15b: set while in the air (-1 when knocked there) */
	Uint8	jump_flag_old ;	/* 15c: jump_flag as the frame starts; never read */
	Sint8	sjump_flag ;	/* 15d: the jump: -1 a short hop, 0 a jump, +1 a super jump */
	Sint16	orig_combo_timer ;	/* 15e: the A groove's Original Combo: its frames left, counted down every 3 and shown in the gauge */
	Uint8	dm_rate ;	/* 160: the character's damage rate: 0 low to 3 high */
	Sint8	all_hit_ok ;	/* 161: 1 its attack also hits a frame with no body (guard -1): set by a few moves for their last blows */
	Sint8	catch_flag ;	/* 162: in a throw: 1 throwing, -1 thrown; the thrower moves first */
	Sint8	counter_hit ;	/* 163: set by a counter hit: hit in its attack; its stun goes up a fifth */
	struct HIT_BOX *body_box_tbl0 ;	/* 164: its body's boxes, x, y, half width and half height, by the frame's frame_box->body_box0 */
	struct HIT_BOX *body_box_tbl1 ;	/* 168: by body_box1 */
	struct HIT_BOX *body_box_tbl2 ;	/* 16c: by body_box2 */
	struct HIT_BOX *push_box_tbl ;	/* 170: its push boxes, by the frame's frame_box->push_box and catch_box */
	struct HIT_DATA *hit_data_tbl ;	/* 174: its attacks, by the frame's attack */
	FRAME_BOX	*frame_box_tbl ;	/* 178: the table frame_box points into, by its HIT NO */
	FRAME_BOX	*frame_box ;	/* 17c: the frame's boxes */
	Sint8	shot_take_end ;	/* 180: a shot's: 1 one that ends as the Baigaeshi or the repel takes it */
	Uint8	hit_jump_flag ;	/* 181: set as it jumps from its attack that hit (Kyosuke's, pl_jump_set): it chains in the air as if air_chain_ok, and its chains keep their cancels */
	Uint8	unk_182[0x184 - 0x182] ;
	Sint8	win_flag ;	/* 184 */
	Uint8	escape_flag ;	/* 185: set by a throw's escape; the bonus for it clears it */
	Sint8	shot_dm_flag ;	/* 186: set as a shot hits it (hit_dir_set), cleared each frame; never read */
	Uint8	tobi_cnt ;	/* 187 */
	Uint8	combo_dm_cnt ;	/* 188: the hits of the combo it is taking */
	Sint8	dm_rl ;	/* 189: the way it is knocked */
	Uint8	dam_r_no ;	/* 18a: the kind of a hit's reaction, by which it moves */
	Sint8	dam_type ;	/* 18b: the reaction to the hit it is in, -1 none */
	Uint8	back_no ;	/* 18c */
	Uint8	catch_hit_no ;	/* 18d: the hit of the hold it is caught in */
	Uint8	elem_disp ;	/* 18e: the element it is shown with: attr_ef's glow and pl_color's colours (5 and 6 a character's own) */
	Uint8	damage_vec ;	/* 18f */
	Sint8	stun_ng_flag ;	/* 190: set as it is dizzied: no more stun is taken till it recovers */
	Uint8	dm_rl_keep ;	/* 191: set by its move (a hold, a throw): the one it hits keeps facing as it was (dm_chr_dir_set) */
	Sint8	guard_flag ;	/* 192: set as it guards a hit, which the hit's HIT_ST keeps; a KO through a guard (dm_ko_set) and the KO's slow-down go by it */
	Sint8	caught_flag ;	/* 193: set as a throw takes it (catch_out, catch_out2), cleared by a hit or as it recovers; never read */
	Uint8	catch_ng_timer ;	/* 194: the frames it can't be thrown for (Catch Invincible) */
	Uint8	combo_cnt_max ;	/* 195: the most hits of its combos */
	Sint8	damage_flag ;	/* 196: set as it is hit or thrown, cleared as it recovers; its effects end by it */
	Uint8	kabe_push_ng ;	/* 197: set by some moves (supers, the Psycho Crusher, a shot's throw) and a landing after a fall: against the screen's edge it pushes the opponent back only while one of the two has it clear (pl_range_ck) */
	Sint8	shot_hit_ok ;	/* 198: its shot met, as att_hit_ok: 1 hit, 2 a super's hit, -1 guarded or parried, -2 a super's guarded; -1 or -2 also on the one a shot hits */
	Uint8	dm_elem ;	/* 199: the element of the hit it took, while it lasts */
	Uint8	blade_flag ;	/* 19a: set for a fighter whose attacks cut, a blade's or claws': its hits sound as cuts; Vega's goes with his claw, which the Bloody High Claw needs */
	Uint8	yoke_flag ;	/* 19b: set by a super's start (super_nando) and some specials: the computer dodges it (YOKE, a dodge) */
	Uint8	low_atck_flag ;	/* 19c: set by an attack that must be guarded crouching */
	Uint8	unk_19d ;	/* 19d */
	Sint8	dizzy_flag ;	/* 19e: set while it is dizzy */
	Uint8	push_flag ;	/* 19f: set on both as their push boxes meet (oshi_check) */
	Uint8	push_prio_flag ;	/* 1a0: set by a move, a roll, a dash or a throw, for the frame: it pushes the other and not the other way (oshi_move clears it) */
	Uint8	dm_atck_type ;	/* 1a1: the atck_type of the attack that last hit it, which can't hit it again till it is out (pl_em_dm_atck_clear) */
	Uint8	stun_point ;	/* 1a2: its stun, from the hits it takes */
	Uint8	stun_max ;	/* 1a3: the stun that dizzies it */
	Uint8	bound_flag ;	/* 1a4: set as it bounces back off the one it hit (Blanka's rolls, Cammy's Spike and EX): against the screen's edge it then pushes the other off even in the air */
	Sint8	guard_break_flag ;	/* 1a5: set as its guard breaks (guard_point below 0) */
	Sint8	guard_break_timer ;	/* 1a6: a guard break's frames (60), counted down on the ground; guard_break_flag cleared at 0 */
	Sint8	unk_1a7 ;	/* 1a7 */
	Uint8	sa_stop_flag ;	/* 1a8: set while its super combo's start stops the fight; the other side waits */
	Uint8	reversal_flag ;	/* 1a9: set the frame a reversal starts, for its bonus; cleared each frame */
	Uint8	reversal_ok ;	/* 1aa: set as a hit's reaction ends (dm_end_set): the next move it starts is a reversal */
	Uint8	guard_rec_wait ;	/* 1ab: frames after a hit before the guard comes back (120) */
	Sint8	guard_max ;	/* 1ac: its guard at its most: 48, less in the grooves that parry or Just Defend */
	Sint8	guard_point ;	/* 1ad: its guard, broken below 0 */
	Sint8	guard_rec_timer ;	/* 1ae: frames to the guard's next point, by its level (pl_guard_lv_set) */
	Uint8	cancel_flag ;	/* 1af */
	Uint8	dash_req_f ;	/* 1b0: a dash forward asked for */
	Uint8	dash_req_b ;	/* 1b1: a dash back asked for */
	Sint8	chain_flag ;	/* 1b2: set as its attack starts as a chain (pl_touroku): it gives no stun and half the guard damage, and leaves no cancel_timer */
	Uint8	atck_flag ;	/* 1b3: set while it is in an attack, normal or special; the computer dodges by it */
	Sint8	down_timer ;	/* 1b4: the frames it lies down for */
	Uint8	wall_ng_flag ;	/* 1b5: set by a move while the screen's edges do not hold it */
	Uint8	scroll_stop ;	/* 1b6: set by a move while the screen holds still */
	Sint8	back_cnt ;	/* 1b7: the frames it has been pushed back for */
	Uint8	entrance_flag ;	/* 1b8: set as the round starts, cleared as its entrance ends (FIGHT_SET); the round is called once both are clear */
	Uint8	yoke_ng_flag ;	/* 1b9: set while its attack is one the computer need not dodge (em_body_atck_ck): a light attack pressed again (pl_rensya), a mashed special kept going, a charge held, a super's rush */
	Uint8	rl_waza ;	/* 1ba: 1 when the opponent is on its right (at a higher x), kept while they are within 8 (set_rl_waza) */
	Uint8	stand_flag ;	/* 1bb: 0 standing, 1 crouching (STAND) */
	Sint8	hit_pos_cnt ;	/* 1bc: counted at each hit's place (hit_pos_sel), cleared as the round starts; never read */
	Uint8	catch_no_f ;	/* 1bd: the throw tried forward */
	Uint8	catch_no_b ;	/* 1be: the throw tried back */
	Uint8	jcatch_no_f ;	/* 1bf: the throw tried forward in the air */
	Uint8	jcatch_no_b ;	/* 1c0: the throw tried back in the air */
	Sint8	block_nml ;	/* 1c1: the frames a parry high, low or in the air is ready */
	Sint8	block_sit ;	/* 1c2 */
	Sint8	block_jmp ;	/* 1c3 */
	Sint8	block_nml_ng ;	/* 1c4: and the frames before each can be tried again */
	Sint8	block_sit_ng ;	/* 1c5 */
	Sint8	block_jmp_ng ;	/* 1c6 */
	Uint8	unk_1c7[0x1ca - 0x1c7] ;
	Sint8	jd_nml ;	/* 1ca: the frames a Just Defend high, low or in the air is ready */
	Sint8	jd_sit ;	/* 1cb */
	Sint8	jd_jmp ;	/* 1cc */
	Sint8	jd_nml_ng ;	/* 1cd: and the frames before each can be tried again */
	Sint8	jd_sit_ng ;	/* 1ce */
	Sint8	jd_jmp_ng ;	/* 1cf */
	Sint8	catch_set_flag ;	/* 1d0: set as its throw takes hold (catch_out, catch_out2) till pl_to_clr; pl_yusen_set leaves its priority alone meanwhile */
	Sint8	cancel_timer ;	/* 1d1: frames (2) after an attack is cancelled into (cancel_time_set) in which a roll or another cancel is still taken */
	Sint8	juggle_timer ;	/* 1d2: frames from a hit, by its data (19), in which it can be juggled past an attack's limit (tobi_cnt) */
	Sint8	dm_routine_1 ;	/* 1d3: its routine_1 to routine_3 when it was hit */
	Sint8	dm_routine_2 ;	/* 1d4 */
	Sint8	dm_routine_3 ;	/* 1d5 */
	Uint8	down_flag ;	/* 1d6: set on the one thrown as it is slammed down or let go */
	Uint8	back_flag ;	/* 1d7: set on a frame it is pushed back (hit_back_sub) */
	Uint8	lying_flag ;	/* 1d8: set as it is left lying down, alive or KOed (a throw letting it go, a knock-down's landing), cleared as it gets up (dm_down_4); never read */
	Uint8	gc_bonus ;	/* 1d9: set by a guard cancel (pl_gc_set), till the bonus for it; its colour flashes meanwhile */
	Uint8	shot_out_cnt ;	/* 1da: the shots of its own out */
	Uint8	groove_no ;	/* 1db: the groove chosen, copied as the round starts: 0 C to 5 K, 6 and 7 the bosses' (o1, o2) */
	Sint8	block_flag ;	/* 1dc: 1 after a parry, -1 after a Just Defend, till the bonus for it */
	Uint8	win_no ;	/* 1dd: the win pose, picked at random of 6; some characters pick by the opponent */
	Uint8	sp_cancel_flag ;	/* 1de */
	Sint8	dm_quake ;	/* 1df: the frames it shakes for, quake_x turned each frame */
	Sint8	catch_pk ;	/* 1e0: the throw's button: 0 a punch's, 1 a kick's */
	Uint8	cpu_level ;	/* 1e1: the computer's level, Sys->cpu_level's (16 for a player, 31 for Shin Gouki) */
	Sint8	escape_ng ;	/* 1e2: set while a throw on it can't be escaped (caught_01): a super's throw, a dizzy; set and cleared by many of its acts */
	Uint8	chained_flag ;	/* 1e3: set as an attack of its own chains (with chain_flag), kept till it lands, jumps again or is hit; never read */
	Uint8	kabe_flag ;	/* 1e4 */
	Uint8	pl_sex ;	/* 1e5: 1 for a woman (pl_sex_tbl) */
	Sint16	gauge ;	/* 1e6: the groove's power gauge (gauge.c): the C groove's 56 a level, the N groove's 72 a stock, full at 144 in A, 192 in P, 100 in S and 72 in K */
	Sint8	sp_gauge_lv ;	/* 1e8: the gauge's charge level, 0 to 15, which picks sp_gauge_timer */
	Sint8	dash_type ;	/* 1e9: its dash: -1 a run, else a step; 0 none */
	Sint8	down_escape_ok ;	/* 1ea: 1 in a groove that falls safely */
	Sint8	down_delay_ok ;	/* 1eb */
	Sint8	roll_type ;	/* 1ec: 1 in a groove that rolls, -1 in the one that dodges */
	Sint8	groove_type ;	/* 1ed: the groove: 0 C, 1 A, 2 P, 3 S, 4 N, 5 K */
	Sint8	chain_combo_ok ;	/* 1ee: 1 in a groove whose attacks chain */
	Sint8	blocking_ok ;	/* 1ef: 1 in the groove that parries */
	Sint8	just_defence_ok ;	/* 1f0: 1 in the groove that makes Just Defends */
	Sint8	air_guard_ok ;	/* 1f1: 1 in a groove that guards in the air */
	Sint8	small_jump_ok ;	/* 1f2: 1 in a groove with small jumps */
	Sint8	all_cancel_ok ;	/* 1f3: 1 in a groove whose attacks all cancel (ALL CANCEL) */
	Sint8	super_cancel_ok ;	/* 1f4: 1 in a groove whose specials cancel into supers */
	Sint8	gc_attack_ok ;	/* 1f5: 1 in a groove whose guard cancel is an attack (6 MP MK) */
	Sint8	gc_roll_ok ;	/* 1f6: 1 in a groove whose guard cancel is a roll */
	Sint8	air_chain_ok ;	/* 1f7: 1 in a groove whose jumps take a kept attack */
	Sint8	sa_cancel_flag ;	/* 1f8: set as a super starts cancelled out of another move: 1 out of a special or a C groove level 1 super; the juggle count starts again and no groove effect is drawn. On the Dreamcast one out of a special takes 2 and keeps the effect */
	Sint8	prio_flag ;	/* 1f9: set by a move to draw it over pl_yusen_set: -1 in front of the opponent, 1 behind */
	Sint8	no_stun_flag ;	/* 1fa: set by its move: its hits give no stun */
	Uint8	ko_flag ;	/* 1fb: its KO: 1 beaten (its cry made once), 2 the KO scored, 3 the slow-down started, 4 the KO voice played; no hits while either is set */
	Uint8	atck_type ;	/* 1fc: its attack's stance: 0 standing, 1 crouching, 2 in the air */
	Uint8	atck_pk ;	/* 1fd: an attack's button: 0 a punch, 1 a kick */
	Uint8	back_stop ;	/* 1fe: frames the push-back does not move it: 127 after a Just Defend */
	Uint8	atemi_ng ;	/* 1ff: set by a super whose attack no counter move takes; cleared as each attack starts */
	Sint16	timer ;	/* 200: TIMER: a move's own count; a dizzy's frames (KIZETU TIME) */
	Uint16	prio_point ;	/* 202: the weight pl_yusen_set gives its act; the higher is drawn in front */
	Uint16	pl_sp_kind ;	/* 204: the special move */
	Sint16	em_dist ;	/* 206: the distance to the opponent */
	Uint16	chain_sw ;	/* 208: the buttons pressed (0x10, 0x400) */
	Uint16	atck_sw ;	/* 20a: the stick and buttons its move started with (4 forward, 0x70 the kicks): pl_sw.now each frame, or the computer's attack's */
	Sint16	max_timer ;	/* 20c: the frames left of its MAX (1080), 0 none */
	Sint16	stun_reset_timer ;	/* 20e: frames after a hit until stun_point is cleared */
	Sint16	quake_x ;	/* 210: added to x where it is drawn, as it shakes */
	Sint16	ground_y ;	/* 212: the floor's height */
	Uint16	now_koc ;	/* 214: the group of pl_char_set's animation */
	Sint8	ko_timer ;	/* 216: the frames from the KO's slow-down to its voice (3) */
	Sint8	ukemi_ng ;	/* 217: set when it can't fall safely (down_esc_ck): from the hit's data (17), a super's hit or a dizzy */
	Sint16	hit_at_x ;	/* 218: where the boxes met (hit_range_ck): x of the attack's box, x of the body's, then their y */
	Sint16	hit_dm_x ;	/* 21a */
	Sint16	hit_at_y ;	/* 21c */
	Sint16	hit_dm_y ;	/* 21e */
	Uint16	hit_box_pos[3][4] ;	/* 220: for each body box hit, the attack's x and y and the body's */
	Uint16	hit_box_len0 ;	/* 238: and how far apart they were, in x and y, for each: the nearest is taken (hit_pos_sel) */
	Uint16	hit_box_len1 ;	/* 23a */
	Uint16	hit_box_len2 ;	/* 23c */
	Sint16	orig_combo_wait ;	/* 23e: frames to the Original Combo timer's next count, every 3 */
	Sint32	char_index ;	/* 240: and its number in the group */
	Uint8	unk_244[0x248 - 0x244] ;
	Sint8	chouhatsu_flag ;	/* 248: set by a taunt */
	Uint8	orig_cancel_ng ;	/* 249: set by a move the Original Combo can't cancel out of: a super, a teleport; cleared as it ends */
	Sint16	pinch_vital ;	/* 24a: the vitality below which it is weak, 30% of its most */
	Sint8	sp_gauge_timer ;	/* 24c: the frames to the charge's next point, or the gauge's next fall */
	Uint8	muteki_keep_flag ;	/* 24d: set as a normal throw's hit makes it invincible: the next hit (pl_dm_to_clr) keeps its invincibility */
	Sint8	auto_block_timer ;	/* 24e: frames in which it parries what comes: 6 after each parry, and the training dummy's by its setting (dummy_guard 4 always, 5 half the time) */
	Sint8	auto_jd_timer ;	/* 24f: the same for a Just Defend (dummy_guard 6 and 7) */
	Sint16	hit_mark_x ;	/* 250: the hit's place, half way between the boxes */
	Sint16	hit_mark_y ;	/* 252: and its y */
	Sint8	no_dm_flag ;	/* 254: set when a move of its own took the hit, a counter, a parry or a Just Defend: no damage and no score for it (no_dm_cnt) */
	Sint8	atemi_bonus ;	/* 255: a counter move's bonus to come: 1 an attack caught (5000), -1 a shot sent back (3000) */
	Sint8	counter_bonus ;	/* 256: set with counter_hit, till the bonus for it */
	Sint8	win_pose_timer ;	/* 257: the frames before the win pose */
	Sint8	com_clear_flag ;	/* 258: set by a parry: the commands are read afresh till its pose starts (pl_mv0D) */
	Sint8	cc_muteki_timer ;	/* 259: the frames (14) it can't be hit or thrown for after its custom combo starts */
	Sint8	guard_gauge_mode_old ;	/* 25a: on the Dreamcast, the side's Sys->guard_gauge_mode it last took */
	Sint8	gc_1st ;	/* 25b */
	COM_WORK	sys_com_w[13] ;	/* 25c: the shared commands' works (pl_com.c): the dashes forward and back, the super jump, the stick down or up twice, two buttons together (5 to 11) and the start button (12, which pl_main leaves) */
	COM_WORK	com_w[24] ;	/* 2c4: the special moves' commands */
	Sint32	catch_ang ;	/* 384: the angle it is held at in a throw, from the hold's place, 16 bits; disp_ang follows it */
	const JUMP_SPD_TBL	*jump_spd_tbl ;	/* 388: the jump's speeds and their changes, for each way */
	const Sint32	*walk_spd_tbl ;	/* 38c: the walk's speeds, forward and back */
	const Sint32	*dash_spd_tbl ;	/* 390: a step dash's speeds and their changes, x, y, gx and gy, forward then back (pl_dash_spd_tbl) */
	const Sint32	*roll_spd_tbl ;	/* 394: the roll's speeds, forward and back (pl_roll_spd_tbl) */
	const Sint32	*run_spd_tbl ;	/* 398: the run's speed (pl_run_spd_tbl) */
	struct HIT_DATA *hit_data_adrs ;	/* 39c: the attack that hit it */
	struct PLAYER_WORK *dm_hit_w ;	/* 3a0: the work whose attack it was */
	Sint32	*char_grp_tbl ;	/* 3a4: the animations' groups, offsets in the fighter's data */
	struct FRAME_ACT *frame_act ;	/* 3a8: the frame's, in frame_act_tbl by its act_no */
	struct FRAME_ACT *frame_act_tbl ;	/* 3ac: the table frame_act points into */
	struct PLAYER_WORK *shot_w ;	/* 3b0: a shot of its own, while it is out */
	struct PLAYER_WORK *em_w ;	/* 3b4: the opponent */
	Uint8	unk_3b8[0x3c4 - 0x3b8] ;
	Sint32	tlocal[0x20 / 4] ;	/* 3c4: the character's own work */
	Uint8	unk_3e4[0x494 - 0x3e4] ;
	Uint8	em_r_no_0 ;	/* 494: the computer's (EM_R_NO): the step of its mode */
	Uint8	em_r_no_1 ;	/* 495: the step of its script */
	Uint8	em_r_no_2 ;	/* 496: the kind of move a command started, which cpu_wait waits on */
	Uint8	em_r_no_3 ;	/* 497: the wait within the kind */
	Uint8	em_mode ;	/* 498: the script set run, 0 to 3: standing by, attacking, dodging and answering (TAIKI, ATCK, YOKE, EYE) */
	Uint8	em_rank ;	/* 499: the standing-by script's rank, by the time and the vitality (cpu_level.c) */
	Uint16	em_recover ;	/* 49a: a script's first word: what it does as it gets up (enemy_reset) */
	Uint16	em_r_buff0 ;	/* 49c: the command read: its group in the high byte, 0xff a jump */
	Uint16	em_r_buff2 ;	/* 49e: the command's first word: a distance, a height, a count or an attack; the Skull Diver's wait in its low four bits */
	Uint16	em_r_buff4 ;	/* 4a0: its second: a jump's flags (the low two bits how it jumps in, 0x80 off a wall), or an if's distance */
	Uint16	em_r_buff6 ;	/* 4a2: its third: the distance a jump attacks from */
	Uint8	em_jump_type ;	/* 4a4: em_r_buff4's jump kind, never read */
	Uint8	em_dir ;	/* 4a5: the way it walks or dashes: 0 in, 1 out, -1 a dash back */
	Uint8	unk_4a6 ;
	Uint8	em_pick_top ;	/* 4a7: where in a script table its random pick starts */
	Uint8	unk_4a8 ;
	Uint8	em_if_cnt ;	/* 4a9: the ifs of its script it is in */
	Uint8	unk_4aa ;	/* 4aa */
	Uint8	em_answer_flag ;	/* 4ab: the answers it may give, a bit each */
	Sint16	em_recover_old ;	/* 4ac: em_recover kept */
	Sint16	em_timer ;	/* 4ae: the frames a command waits, 0 to 255 (EM_TIMER) */
	Uint8	em_answer_no ;	/* 4b0: the answer picked */
	Uint8	em_sc_no ;	/* 4b1: the script picked */
	Uint8	em_req_flag ;	/* 4b2: an attack's request, left for cpu_req_ck */
	Uint8	unk_4b3 ;
	Uint8	em_atck_kind ;	/* 4b4: an attack's kind bits; a throw in the air (1) or an attack in it waits for the height */
	Uint8	em_answer_stop ;	/* 4b5: while set, no answer is due */
	Uint8	em_sel_cnt ;	/* 4b6: the selects of its script it is in */
	Uint8	unk_4b7 ;
	Uint16	*em_taiki ;	/* 4b8: where each set's script is: standing by (EM_TAIKI) */
	Uint16	*em_atck ;	/* 4bc: attacking (EM_ATCK) */
	Uint16	*em_yoke ;	/* 4c0: dodging (EM_YOKE) */
	Uint16	*em_eye ;	/* 4c4: answering (EM_EYE) */
	Uint16	*em_read ;	/* 4c8: the script read (EM_READ) */
	Uint16	*em_r_top ;	/* 4cc: the standing-by script's start (EM_R_TOP) */
	Sint8	entry_routine_1 ;	/* 4d0: the side's entry (ENTRY_WAIT ...); Player_work_init keeps it and what follows */
	Sint8	entry_routine_2 ;	/* 4d1: the step within it */
	Sint8	name_cursor ;	/* 4d2: the name entry's cursor, 0 to 3; 5 done */
	Sint8	blink_flag ;	/* 4d3: the cursor's blink: set while it shows the letter */
	Sint16	entry_timer ;	/* 4d4: the message flash, the continue count, the name entry's time, the game over's */
	Sint16	entry_timer2 ;	/* 4d6: the message phase, the continue's frames per count, the name entry's idle time */
	Sint16	name_letter ;	/* 4d8: the letter under the name entry's cursor */
	Sint16	blink_timer ;	/* 4da: frames until the cursor's blink changes */
	Sint8	side_bit ;	/* 4dc: the side's bit, tested against the system's side masks (play_side, new_side ...) */
	Sint8	cont_cnt ;	/* 4dd: the continues, up to 9 */
	Sint8	unk_4de ;	/* 4de: set as the side enters */
	Sint8	win_cnt ;	/* 4df: its wins in versus, up to 99; copied to its ranking entry */
	Uint32	cont_credit ;	/* 4e0: the credits counted when the continue started; a coin restarts the count */
	Uint32	cont_remain ;	/* 4e4: and the coins toward the next credit */
	Uint32	score ;	/* 4e8: the points of its rounds */
	Sint32	cont_gp_point ;	/* 4ec: gp_point less 50000, taken on a continue */
	struct SW_WORK *side_sw ;	/* 4f0: the side's switches, sw_work[side] (swapped in the training; the network game's own there); the select and menus read them */
	struct SW_WORK *play_sw ;	/* 4f4: the switches it is played by this frame: sw_copy[side], written over by the training, a replay or the network; pad_sw comes from them */
	PL_SW	pl_sw ;		/* 4f8: the stick and buttons, left and right turned by the facing (pl_sw_set) */
	PL_SW	rl_sw ;		/* 504: the same turned by rl_waza, the side set_rl_waza finds */
	PL_SW	pad_sw ;	/* 510: as read (1 up, 2 down, 4 and 8 the sides) */
	Sint16	hdcp_vital_max ;	/* 51c: on the Dreamcast's versus and replays, its vitality at the round's start by the handicap: the most it is refilled to */
	Sint8	code_flag ;	/* 51e: set by BossModeCk, by buttons held at the start: the opponents' grooves and teams then come from the second tables */
	Uint8	unk_51f ;
	Sint8	team_pl_type[4] ;	/* 520: each member of the team's character (its face with snk_groove), -1 after the last */
	Sint8	team_color[4] ;	/* 524: each member's colour */
	Sint8	team_order[4] ;	/* 528: the order they fight in: each place's member, -1 after the last */
	Sint8	team_ratio[4] ;	/* 52c: each member's ratio, less one */
	Sint8	groove ;	/* 530: the groove chosen at the select: 0 C, 1 A, 2 P, 3 S, 4 N, 5 K */
	Sint8	team_cnt ;	/* 531: the members of the team */
	Sint8	team_no ;	/* 532: the member fighting, 0 the first */
	Sint8	stage_cnt ;	/* 533: the fight it has reached, kept in Sys->stage_cnt while it plays; in survival, its wins */
	Sint32	gp_point ;	/* 534: its ranking entry's score, 100000 as it enters; on the Dreamcast, survival's score */
	Sint16	gauge_keep ;	/* 538: its gauge as a round ends, given back as the next starts as its groove allows */
	Sint16	vital_next ;	/* 53a: the vitality the next fight starts with, vital_bonus added */
	Uint8	route_no ;	/* 53c: the arcade route, a row of stage_tbl picked at random */
	Sint8	unk_53d ;	/* 53d */
	Uint8	com_team_no ;	/* 53e: the computer's teams' row in com_team_tbl (on the Dreamcast also in survival's surv_enemy_tbl), picked at random; its low bit picks the last boss */
	Sint8	finish_kind ;	/* 53f: the kind of blow that won the round, for its bonus; -1 none */
	Sint8	round_win_cnt ;	/* 540: the rounds it has won */
	Sint8	snk_groove ;	/* 541: 1 in an SNK groove (groove_snk_ck), whose faces are the second 48 */
	Sint16	vital_bonus ;	/* 542: the vitality given back after a win (vital_bonus_get); cleared as a game's fights start */
	Sint16	quick_msg_timer ;	/* 544: on the Dreamcast, the frames its quick message is left on */
	Sint8	quick_msg_no ;	/* 546: and the message, 1 to 6, or 0 */
	Sint8	first_dm_cnt ;	/* 547: the fights the computer struck first in against it; over 5, no hidden fighter (CpuHereCheck) */
	Sint8	chouhatsu_cnt ;	/* 548: the taunts made, up to 99 */
	Uint8	judge_flag ;	/* 549: set when a round of a person's ends by the judges (pl_time_over); then no hidden fighter (CpuHereCheck) */
	Sint16	surv_win_cnt ;	/* 54a: on the Dreamcast, survival's wins, up to 999; copied to its ranking entry */
	Sint8	pl_index ;	/* 54c: the side, 0 or 1; also its CHAR_DATA */
	Sint8	cpu_flag ;	/* 54d: set while the computer plays it */
	Sint8	load_pl_type ;	/* 54e: the member fighting's character, made its pl_type; its part of the data at CHAR_LZ_ADRS */
	Sint8	game_flag ;	/* 54f: the side's game so far, a bit each: 1 the hidden fighter met, 2 the last boss set, 4 the fourth match's talk had, 8 on the Dreamcast survival's screen seen, 16 survival's winner (its vitality kept), 32 the hidden fighter beaten, 64 a person's side fought it */
	Sint32	*pl_data_adrs ;	/* 550: its data file */
	Sint8	best_rank ;	/* 554: the better of score_rank and win_rank, 10 for none */
	Sint8	score_rank ;	/* 555: its place in the score's ranking, 10 for none */
	Sint8	win_rank ;	/* 556: and in the wins', 10 for none */
	Sint8	name_flag ;	/* 557: a bit for each letter of the name entered */
	Sint8	appear_flag ;	/* 558: Nakoruru's: 1 after her own entrance, not Mamahaha's, and the win pose that goes with it */
	Uint8	unk_559 ;
	Sint16	gauge_fill_cnt ;	/* 55a: on the Dreamcast's training, the frames after a gauge change before it fills again (120) */
	Uint32	vs_record[3] ;	/* 55c: three counts, cleared as the side enters, not used again */
	Sint8	load_color ;	/* 568: and its colour, copied to pl_color */
	Sint8	load_dm_rate ;	/* 569: and its ratio, copied to dm_rate */
	Uint8	unk_56a[0x56c - 0x56a] ;
	RANK_DATA	rank ;	/* 56c: its ranking entry (on the Dreamcast 8 bytes longer, and so the work) */
	Uint8	unk_584[0x5cc - 0x584] ;
} PLAYER_WORK ;

/* a HIT_DATA's kind_of_waza */
#define WAZA_NORMAL	0	/* a normal attack */
#define WAZA_SPECIAL	1	/* a special move */
#define WAZA_SUPER	2	/* a super combo */
#define WAZA_NODEATH	3	/* a special that can't KO: it gives no stun, and the max mode doesn't raise its damage */

/* an attack: its box, then its hit data */
typedef struct HIT_DATA {
	HIT_BOX	box ;	/* 000: its place from the fighter's, and its half width and height */
	Uint8	atck_pow ;	/* 008: its damage, below 0x80 (0x80 NoDeath); its stun too when piyo_pnt is 0 */
	Uint8	back_no ;	/* 009: the hit fighter's back_no */
	Uint8	damage_vec ;	/* 00a: the hit fighter's damage_vec */
	Sint8	dm_rl ;	/* 00b: the way the hit knocks, xored into the hit fighter's dm_rl; 3 or 4 by the places */
	Sint8	piyo_pnt ;	/* 00c: its stun; -1 none */
	Sint8	reaction ;	/* 00d: the reaction of the fighter it hits */
	Uint8	atck_type ;	/* 00e: the attack's kind */
	Sint8	hit_se ;	/* 00f: the hit's sound (dm_se_req), -1 none; its kind also picks the sparks and the cry (6 to 8 and 21 a blade's) */
	Sint8	hit_stop_no ;	/* 010: the frames the two stop for, in hit_stop_tbl; -1 none */
	Sint8	gauge_pnt ;	/* 011: the gauge it gives the attacker, 0 by its kind, -1 none (sp_point_set) */
	Sint8	kezuri ;	/* 012: chip damage: 0 for none when it is guarded */
	Sint8	kind_of_waza ;	/* 013: WAZA_NORMAL to WAZA_NODEATH */
	Sint8	hit_mark ;	/* 014: below 0, no sparks where it hits or is guarded */
	Sint8	guard_ng ;	/* 015: 1, 2, 4: it can't be guarded standing, crouching, jumping */
	Sint8	block_ng ;	/* 016: and can't be parried */
	Sint8	ukemi_ng ;	/* 017: the hit fighter's ukemi_ng */
	Uint8	air_guard_ng ;	/* 018: 1 it can't be guarded in the air, as a super can't */
	Uint8	juggle_timer ;	/* 019: the hit fighter's juggle_timer */
	Sint8	guard_pow ;	/* 01a: what a guard of it takes from the guard gauge: 0 its damage's, below 0 none */
	Sint8	quake_no ;	/* 01b: the screen's shake (quake_set), -1 none */
	Uint8	down_timer ;	/* 01c: the hit fighter's down_timer */
	Sint8	slow_no ;	/* 01d: the slow-down it starts (dm_slow_set), 0 none */
	Sint8	cancel_ok ;	/* 01e: 1 the move it is part of may always be cancelled (pl_sp_ok_ck_2) */
	Sint8	max_combo ;	/* 01f: the juggle limit, against the hit fighter's tobi_cnt */
} HIT_DATA ;

/* a fighter's state when it was last hit: its routines, its attack's strength and the attack */
typedef struct HIT_ST {
	Uint8	routine_1 ;	/* 000 */
	Uint8	routine_2 ;	/* 001 */
	Uint8	routine_3 ;	/* 002 */
	Uint8	atck_level ;	/* 003: its atck_level then */
	Uint8	atck_no ;	/* 004: its frame's attack then, 0 none */
	Uint8	guard_flag ;	/* 005: set as it guards a hit; a throw's, its opponent's guard_flag */
} HIT_ST ;


/* the head of a fighter's unpacked data (PL_ADRS's data_adrs): offsets from its start */
typedef struct PL_DATA_HEAD {
	Sint32	frame_act_tbl ;	/* 000: frame_act's */
	Sint32	frame_box_tbl ;	/* 004: the frames' body boxes (frame_box) */
	Sint32	box_tbl ;	/* 008: a table of the offsets of its body boxes (three), push boxes and attacks */
	Sint32	hit_data_tbl ;	/* 00c: its attacks (hit_data), as box_tbl's fifth, from which the code takes them */
	Sint32	catch_pos_tbl ;	/* 010: a table of the offsets of the thrown's places, by the one thrown's character */
	Sint32	unk_14 ;
	Sint32	ef_pos_tbl ;	/* 018: its frames' places for the effects round it, by the frame's ef_pos_no (attr_ef.c, shl47_ef.c) */
	Sint32	box_set_tbl ;	/* 01c: a table of the offsets of other sets of frame boxes, body boxes and attacks (pshl_tbl_set) */
} PL_DATA_HEAD ;

/* the head of a fighter's animations (PL_ADRS's char_adrs): offsets from its start */
typedef struct PL_CHAR_HEAD {
	Sint32	grp_tbl ;	/* 000: the fighter's own, a table of its groups (char_grp_tbl) */
	Sint32	unk_04 ;
	Sint32	shot_tbl ;	/* 008: its shots', a table for shell_char_set */
	Sint32	ef_tbl ;	/* 00c: its effects', a table for ef_char_set */
	Sint32	unk_10 ;
} PL_CHAR_HEAD ;

/* where a fighter holds the one it throws, at one of its frames (the frame's catch_pos) */
typedef struct CATCH_POS {
	Sint16	x, y ;		/* 000: from the thrower's place */
	Uint8	rl_flag ;	/* 004: turned from the thrower's facing */
	Sint8	front_flag ;	/* 005: 1 the thrown is drawn in front of the thrower, 0 behind (its catch_front_flag) */
	Uint8	no ;		/* 006: the thrown's picture (catch_char_set) */
	Sint8	angle ;		/* 007: its turn, a 256th of a circle */
} CATCH_POS ;

/* where each of the four pictures round a fighter stands (attr_ef.c), by its frame's ef_pos_no */
typedef struct ATTR_POS {
	Sint16	x, y ;
} ATTR_POS ;

/* a frame's four places, in PL_DATA_HEAD's ef_pos_tbl */
typedef struct ATTR_SET {
	ATTR_POS	pos[4] ;
} ATTR_SET ;

/* where the parts of a fighter's data are, from its file and from what is unpacked from it */
typedef struct PL_ADRS {
	Uint8	*part_adrs ;	/* 000: the file's first four parts: the animations' parts (CHAR_DATA's part) */
	Uint8	*spr_adrs ;	/* 004: the sprites (CHAR_DATA's spr); both hold offsets from their own start, moved to addresses */
	Uint8	*col_adrs ;	/* 008: the palettes, six lines for each colour */
	Uint8	*unk_0c ;
	Uint8	*unk_10 ;	/* 010: cleared */
	Uint8	*char_adrs ;	/* 014: the unpacked data's first three parts: the animations' head (PL_CHAR_HEAD) */
	Uint8	*data_adrs ;	/* 018: the unpacked data's head (PL_DATA_HEAD): the boxes, attacks and holds */
	Uint8	*cpu_data_adrs ;	/* 01c: the computer's data: the offsets of its eight parts */
	Uint8	*cpu_taiki_adrs ;	/* 020: its first scripts, standing by, by its rank (em_taiki) */
	Uint8	*cpu_atck_adrs ;	/* 024: its second, attacking (em_atck) */
	Uint8	*cpu_yoke_adrs ;	/* 028: its third, dodging, by the opponent's frame (em_yoke) */
	Uint8	*cpu_answer_adrs ;	/* 02c: its answers */
	Uint8	*cpu_chance_adrs ;	/* 030: its chances (kakuritu_sub) */
	Uint8	*cpu_sub_adrs ;	/* 034: its sub-scripts (em_readc) */
	Uint8	*cpu_atck2_adrs ;	/* 038: Geese's offsets of the second, in place of cpu_atck_adrs's own */
	Uint8	*unk_3c ;
} PL_ADRS ;
extern void to_game_init( PLAYER_WORK *pl ) ;	/* a side's entry, as it starts the game */
extern void BossModeCk( PLAYER_WORK *pl ) ;
extern void pl_data_load( PLAYER_WORK *pl ) ;	/* its data file read, and its data set */
extern void pl_data_req( PLAYER_WORK *pl, int no, int mode ) ;
extern void pl_data_copy( PLAYER_WORK *pl ) ;
extern int pl_file_no_get( int no, int side, int col ) ;
extern void load_player_face( int side ) ;	/* the files of the sides' team members, by the sides' bits */
#ifdef CVS2_REV2
extern void load_req_player_face( int side ) ;	/* the same, queued */
extern void load_req_player_face_once( PLAYER_WORK *pl, int no ) ;	/* a member's fighter file queued */
#endif

/* a cell of a CHAR_DATA's textures: the part it holds, and the frames it is kept unused */
typedef union CHAR_CACHE {
	Uint32	all ;
	struct {
		Uint16	no ;	/* the part's number plus 1, 0 for none */
		Sint16	timer ;
	} s ;
} CHAR_CACHE ;

/* a fighter's character data, set up from its files */
typedef struct CHAR_DATA {
	Sint32	*data ;		/* 000: the data file */
	Uint8	**part ;	/* 004: each part: its size, its size in the texture, and its packed texels */
	Sint16	**spr ;		/* 008: each picture: how many parts, and each one's place, flips and palette */
	CHAR_CACHE	*cache ;	/* 00c: 0x100 cells of 8x8, 0xc0 of 16x16 and 0x80 of 32x32 */
	Sint32	tex_no ;	/* 010: its first strip texture: 4 of 8x8 cells, 12 of 16x16, 32 of 32x32 */
} CHAR_DATA ;


/* the after-images of a fighter's groove (grv_ef.c): a place the fighter was at */
typedef struct AFTER_IMG {
	Sint16	x, y ;		/* 000 */
	Sint16	no ;		/* 004: its picture */
	Sint16	rl_flag ;	/* 006 */
	struct AFTER_IMG *next ;	/* 008: the next in the ring */
} AFTER_IMG ;

extern Sint32 char_tex_load( Sint32 no, void *src, Sint32 ofs, Sint32 size ) ;
extern void char_init( CHAR_DATA *cd ) ;
extern void char_data_set( CHAR_DATA *cd, Uint8 **part, Sint16 **spr ) ;
extern void char_tex_free( void ) ;
extern void char_cache_move( CHAR_DATA *cd ) ;
extern void char_disp( CHAR_DATA *cd, int no, int col, Uint32 argb ) ;	/* picture no drawn, from palette line col */
/* obj_flag: how obj_disp draws a work's model, and how a sprite or box is drawn */
#define OBJ_POS			0x0001	/* placed at pos */
#define OBJ_ROT_X		0x0002	/* turned on x by rot.x */
#define OBJ_ROT_Y		0x0004	/* turned on y by rot.y */
#define OBJ_ROT_Z		0x0008	/* turned on z by rot.z */
#define OBJ_SCALE		0x0010	/* scaled by scale */
#define OBJ_TRNSL		0x0020	/* drawn see-through at col.a */
#define OBJ_TRNSL_MODE	0x0040	/* blended by its own trnsl_src and trnsl_dst */
#define OBJ_FACE_X		0x0080	/* turned on x to face the camera */
#define OBJ_FACE_Y		0x0100	/* turned on y to face the camera */
#define OBJ_FADE		0x0400	/* its own fade colour, col */
#define OBJ_SCREEN		0x0800	/* on the screen: moved with the camera as far as it is deep */
#define OBJ_BASE_MTX	0x1000	/* placed on base_mtx */
#define OBJ_ML			0x2000	/* drawn by nlObjPutMLUseViewMatrix */
#define OBJ_UV_SCROLL	0x4000	/* its texture scrolled */
#define OBJ_SPR_TBL		0x8000	/* drawn as a table of sprites (spr_tbl_disp) */
#define OBJ_BOX			0x10000	/* drawn as a box (scr_box_disp) */
#define OBJ_BOX_R		0x40000	/* drawn as a box turned round (scr_box_disp_r) */

#define PRIO_MAX	8	/* the sprites' draw priorities */
#define W_PL		0xff	/* work_kind: a fighter */

/* entry_routine_1: a side's entry */
#define ENTRY_WAIT	0
#define ENTRY_PLAY	1
#define ENTRY_CONT	2	/* continue? */
#define ENTRY_NAME	3	/* name entry */
#define ENTRY_OVER	4	/* game over */
extern void pl_disp( PLAYER_WORK *w ) ;
extern void ef_disp( PLAYER_WORK *w ) ;
extern void spr_obj_disp( PLAYER_WORK *w ) ;
extern void flash_disp( void ) ;
extern void spr_tbl_disp( PLAYER_WORK *w ) ;
extern void scr_box_disp( PLAYER_WORK *w ) ;
extern void scr_box_disp_r( PLAYER_WORK *w ) ;
extern void pl_data_set( PLAYER_WORK *pl ) ;
#ifdef CVS2_REV2
extern void pl_data_patch( void *dat, Sint8 no ) ;	/* the Dreamcast's changes to character no's data (the US disc's does nothing) */
#endif

/* the works and their lists (hit_work.c) */
#define WORK_MAX	300	/* works in the pool */
#define WORK_SIZE	0x144	/* each one's size */
typedef struct { Uint8 buff[WORK_SIZE]; } WORK_BUFF ;	/* one work of the pool */
#define LIST_MAX	10	/* lists of works */
#define SHOT_MAX	32	/* the shots' works */
#define SHOT_LIST_MAX	1	/* lists of shots */
#define SHOT_SIZE	0x184
typedef struct { Uint8 buff[SHOT_SIZE]; } SHOT_BUFF ;
#define W_SHOT		0x80	/* work_kind: a shot, in shot list work_kind & 0x7f */
extern void Work_chain_init( Uint8 list ) ;	/* every work of a list given back */
extern PLAYER_WORK *Pull_work( PLAYER_WORK *base, Uint8 list, Uint8 mode ) ;	/* a free work, or 0 */
extern void Push_work( PLAYER_WORK *w ) ;	/* gives a work back to the pool */
extern void shot_work_init( void ) ;
extern void shot_list_kill( Uint8 list ) ;
extern void shot_list_move( Uint8 list ) ;
extern PLAYER_WORK *Pull_hitck( PLAYER_WORK *base, Uint8 list, Uint8 mode ) ;	/* a free shot's work, list W_SHOT on, or 0 */
extern void Push_hitck( PLAYER_WORK *w ) ;
extern void disp_prio_set( PLAYER_WORK *w ) ;	/* a work put in its priority's draw list */
extern void disp_prio_init( void ) ;
extern void disp_prio_sort( void ) ;
extern void pl_disp_prio_set( void ) ;
extern void work_list_disp( Uint8 list ) ;
extern void shot_list_disp( Uint8 list ) ;

/* obj_uv.c: a work's model's texture scrolled by scroll_u and scroll_v before its draw and put back
   after it, and the vertices and materials of a model counted */
extern void obj_uv_scroll( PLAYER_WORK *w ) ;
extern void obj_uv_back( PLAYER_WORK *w ) ;
extern void obj_amb_set( Float amb ) ;
extern void obj_dummy( int no ) ;
extern void obj_trnsl_mode( Sint32 src, Sint32 dst ) ;
extern void obj_disp( PLAYER_WORK *w, Uint8 list ) ;	/* a work's model drawn, as its obj_flag says */
extern Float obj_scale_max( VEC3 *scale ) ;
extern void obj_vtx_count( Sint32 *obj, Sint32 *num ) ;
extern void obj_mat_count( Sint32 *obj, Sint32 *num ) ;

/* the screen: its middle and its edges in x, and its scroll (scroll.c) */
typedef struct SCR_WORK {
	Uint8	routine_0 ;	/* 000: the scroll's step: 0 set up, 1 following the fighters, 2 held still */
	Uint8	routine_1 ;	/* 001: cleared with routine_0; never used */
	Uint8	routine_2 ;	/* 002 */
	Uint8	routine_3 ;	/* 003 */
	FIXED	center_x ;	/* 004: the middle of the screen in x, as a fighter's place */
	FIXED	center_y ;	/* 008: and in y */
	Sint32	center_z ;	/* 00c: and in z, cleared with them; never read */
	FIXED	spd_x ;	/* 010: the scroll's speed in x, a quarter of the way to the fighters, 8 at most */
	FIXED	spd_y ;	/* 014: and in y */
	Uint8	unk_18[0x34 - 0x18] ;
	Sint16	scr_left ;	/* 034: the screen's left edge from its middle; the scroll's left end */
	Sint16	scr_right ;	/* 036: its right */
	Sint16	scr_top ;	/* 038: its top, from 224 above the middle; the scroll's highest */
	Sint16	scr_bottom ;	/* 03a: its bottom */
	Sint8	stg_step ;	/* 03c: the stage's frame's step (stg_ef_move): 0 set up, 1 a frame's wait, 2 the stage's own */
	Sint8	stg_step1 ;	/* 03d: the stage's own step; stages 8 and 9, a flash's frames left */
	Sint8	stg_step2 ;	/* 03e: stage 7's other look's step */
	Sint8	stg_step3 ;	/* 03f: the stage's third step, cleared with the others */
	Sint16	stg_timer ;	/* 040: the stage's timer */
	Sint16	stg_cnt ;	/* 042: the stage's count: stage 3's turn's speed; stage 7's frames into its other look's step, to 12 */
	Uint32	stg_timer2 ;	/* 044: the stage's second timer: stage 3's frames to its next speed */
	Float	stg_rot ;	/* 048: stages 1 and 3, a turn */
	Uint8	quake_no ;	/* 04c: the screen's shake (quake_set), 0xff none */
	Sint8	quake_index ;	/* 04d: its step */
	Sint16	left_x ;	/* 04e: the screen's left end in the stage, its middle less 192 */
	Sint16	right_x ;	/* 050: and its right */
	Sint16	quake_x ;	/* 052: the shake's offsets, added to the camera's place */
	Sint16	quake_y ;	/* 054 */
	Uint8	unk_56[0x58 - 0x56] ;
	Sint16	quake_timer ;	/* 058: the frames left in its step */
	Sint16	quake_time ;	/* 05a: the frames of each step */
} SCR_WORK ;

#endif

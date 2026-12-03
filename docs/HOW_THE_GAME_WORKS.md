# How Capcom vs. SNK 2 works

This is a tour of the Capcom vs. SNK 2 arcade program, and of its Dreamcast port, *Capcom vs. SNK 2: Millionaire
Fighting 2001*, written from this source. It explains how the game is put together: what happens in each frame, how
a stick motion becomes a Hadouken, how the six grooves change the rules, and how the computer decides what to do. You
don't need to read C to follow it. The code samples are for those who do, and every name in `code font` is a real
name you can search for in the source.

A few things to know before you start:

- **Frame** means one video frame, one picture on the screen, about 1/60 of a second. Nearly everything in the game
  is counted in frames.
- **One source, two machines.** The arcade game runs on Sega's NAOMI board. The Dreamcast build is the same source
  built with `TARGET_DC` set, which adds the home modes and changes a few rules. Where the two differ, this tour says
  so. When it says nothing, they are the same.
- **The game never touches the hardware itself.** It calls Sega's libraries to draw, play sound and read the
  controls. The stages are 3D models. The fighters are flat pictures, built from small cells kept in textures
  (`char_tex.c`, `char_disp.c`).
- **The names.** Most routines' names are Capcom's own, from the symbols left in the US PS2 version's program:
  about 9,700 of them, and the fighters', shots' and stages' files. The rest come from three places. Many are
  Marvel vs. Capcom 2's, whose names came from Capcom's own text left in that game's ROMs. The two games share some
  code (much of the system's, a little of the memory card's) and the shape of the fighter's work. Some are from
  Street Fighter III: Third Strike's symbols, whose fighters' code is closer to this game's. And some are printed by
  the game's own debug screens (`pl_debug_disp` prints `jump_flag`, "Tobi Cnt", "BLOCK NML"). Everything else is
  named for what it does, in Capcom's style. The comments say what the code does, not where a name came from. A
  field called `unk_` and a number is one we don't understand yet.

---

## The big picture: one loop per frame

The arcade program is one loop in `main` (`src/system.c`). It goes round once per frame:

```c
while( 1 ){
	nlWaitVSync() ;			/* the last frame's picture goes out */
	/* ... */
	CS_key_repeat( &Psw[0] ) ;	/* the held keys' repeat, for the menus */
	CS_key_repeat( &Psw[1] ) ;
	/* ... */
	credit_str_set() ;		/* the "CREDIT" text */
	book_coin_ck() ;		/* new coins counted in the book-keeping */
	jamma_err_ck() ;		/* the I/O board still there */
	sound_vsync() ;			/* the streamed music kept going */
	/* ... */
	System_Main() ;			/* the game: one frame of whatever is on */
	play_time_ck() ;		/* the play time, for the book-keeping */
	GameTrans() ;			/* the frame's drawing sent to the library */
	/* ... */
	vsync_wait() ;			/* wait for the vertical blank */
	load_main() ;			/* read a little more of a file, if one is asked for */
}
```

`System_Main` is the game; the rest is housekeeping. It runs the task that is on, then sends the colours that changed
(`col_send`) and the font's texture.

The Dreamcast's `main` is the same shape. It has no coins or JAMMA board. Instead it checks the disc's lid
(`gd_door_ck`), handles a request to leave the game, and runs the memory cards each frame (`vms_main`).

### The vertical blank

The vertical blank is the short gap between two pictures. Sega's library calls `VBlankInIrq` then. It counts the
frames (`Sys->system_timer`, `vsync_count`), counts down `SystemSleep`, and reads the controls (`jamma_read`). On the
Dreamcast it instead keeps the ADX music library running (`ADXT_ExecServer`) and reads the pads (`pad_read`).

---

## Start-up: two programs on one disc

The arcade disc's `SNKGD_SL.BIN` holds two programs. The main program runs at 0C021000. The test program runs at
0C020000 and has its own `main` (`src/test`). The Dreamcast has one program, `1ST_READ.BIN`.

Before the loop, `main` does this:

1. `system_init` prints "LOADING GAME NOW...", counts the JAMMA I/O boards, checks the backup RAM and the EEPROM,
   and stops on "THIS BOOT ROM IS NOT A REGULAR ROM." if the board is wrong. It hooks `VBlankInIrq`, then starts the
   sound (`sound_init`), the memory cards (`vms_init`) and times the loader (`load_speed_set`).
2. `sys_data_load` reads what the game keeps in memory for good. The fighters' packed data comes from 0x240000 into
   `CHAR_LZ_ADRS` (0xd0000 bytes), with the fonts and common textures. The files listed in `file_ram_tbl` (369 of
   them) are copied in too.
3. `warning_disp` shows the title and then the warning, each for 180 frames or until a button. With no I/O board it
   stops for good on "JAMMA I/O BOARD NOT FOUND." With one that lacks switches, it says so and stops.
4. `jamma_err_init` notes the I/O boards' error counts. A minute later `jamma_err_ck` compares them, and too many
   new errors, a bad connection, stop the game with a message. `CS_System_Init` sets up the system's work.

### Loading

`stream_tbl` lists every file on the disc. `file_load` reads one at once with `nlaReadROMDMA`. `LoadBinReq` puts one
in the queue, `ld_req`, which has 32 places, and each frame `load_main` reads part of the first file, as much as the
frame's spare time allows. `load_speed_set` timed the ROM and the memory at boot, so the loader knows how much fits.
`LoadBusyCheck` says whether the queue is still busy, and a scene that needs a file waits on it. Packed data is unpacked by
the LZ routine in `o_sub1.c`. The Dreamcast reads from the GD-ROM through ADX's file system (`ADXF_Open`,
`ADXF_ReadNw32`), with the same queue above it.

---

## Tasks and scenes: which screen is on

The game is a few layers of jump tables. Each layer is a number in the system's work, `Sys` (`SYSTEM_WORK`,
`include/system.h`), and a table of routines that the number picks.

The top layer is the **task**, `Sys->r_no_0`, run by `sys_task` (`src/sys_task.c`): 0 `task_init` (the power on),
1 `MainDemo` (the demo, the rankings and the title), 2 `MainGame` (a game), and 3 `test_mode_jump` (the test
menu) on the arcade or `MainMenu` (the mode menu) on the Dreamcast. A task only runs while `SystemSleep` is 0, so it
can pause itself for a few frames by setting it. Then `screen_move` moves the screen's fade.

Within a task, `Sys->r_no_2` picks the scene, and `Sys->r_no_3` to `r_no_6` are the scene's own steps, each
inside the one before. This shape, a number and a table at every level, runs all through Capcom's code, the
fighters included.

### The attract

`attract_jmp` (`src/attract.c`) runs `demo_init`, `demo_rank`, `demo_demo`, `demo_rank` again,
`demo_play`, then `demo_wait`, the title screen that waits for a start once there are credits. It calls
`Rnd()` every frame, so the numbers a game starts with depend on how long the attract has run.

The demo (`demo_play00`) is a real fight between two computer players. Each side gets a random groove, with A
changed to S. `Sys->nando1` is set to 7, the highest, and the clock to 1800 frames. In the demo each fighter
starts with a full gauge and at its "pinch" vitality (`pinch_vital`), and `total_calc` takes no damage off.

The Dreamcast's attract adds the memory card's load (`demo_auto`), two logos, one of them ADX's
(`attract_logo`, `demo_adx`), and the link to the Neo Geo Pocket (`attract_link`).

### A game

`MainGame` (`src/game.c`) runs each side's entry (`PlOverMove`, which handles "insert coin", joining in and the
continue count), copies the switches (`sw_set`), then the scene, by `game_move_jmp`: 0 `initialize`, 1
`select_main` (the character select, `select.c`), 2 `game_main` (the fights, `s_play.c`), 3 `continue_main` (the
continue, `cont.c`), 4 `ending_main` (the staff roll), 5 `game_over_main` and 6 `game_exit`.

`game_root_init` picks each side's route (`stage_tbl_type`) and the computer's teams (`cpu_tbl_type`) at random, then calls
`make_enemy_tbl`, which builds the computer's five teams, and `nando_init`, which sets its starting level.

### The fight scene

`GameMainMove` (`src/s_play.c`) runs the fight scene's steps: `stage_init`, `start_demo` (the versus screen), `game_body`,
`clear_demo` (the win screen, `win_mes.c`), `boss_demo`, `replay_save`, `net_wait`, `rival_demo` and `replay_resave`.
`game_body`'s own steps, by `Sys->r_no_4`, are `body_load`, `body_init`, `body_sync` (the entrances),
`body_round` (the round's call), `body_main` (the fight), `body_wait`, `body_score` and `body_exit`.

`stage_init` runs once a match. It sets `vs_flag` when two people play, turns the game speed setting into a level
(1 to 3, 2 to 5, 3 to 6, 4 to 7), and marks both sides as computer players (`cpu_flag`), then clears that for each
side a person plays.

---

## Inputs

### The keys

`include/key.h` gives each key a bit:

| Bit | Name | | Bit | Name |
|---|---|---|---|---|
| 0x0001 | `KEY_UP` | | 0x0010 | `KEY_LK` (light kick) |
| 0x0002 | `KEY_DOWN` | | 0x0020 | `KEY_MK` |
| 0x0004 | `KEY_LEFT` | | 0x0040 | `KEY_HK` |
| 0x0008 | `KEY_RIGHT` | | 0x0100 | `KEY_LP` (light punch) |
| 0x4000 | `KEY_SERVICE` | | 0x0200 | `KEY_MP` |
| 0x8000 | `KEY_START` | | 0x0400 | `KEY_HP` |

`KEY_FORWARD` is the same bit as `KEY_LEFT`, and `KEY_BACK` the same as `KEY_RIGHT`: they are what a fighter facing
left would press. A fighter facing right has its stick turned round first (next). `KEY_LEVER`, `KEY_KICK`,
`KEY_PUNCH` and `KEY_BUTTON` are the groups.

`jamma_read` builds `Psw[0]` and `Psw[1]` from one I/O board or two, and `jamma_key_get` maps the board's
bits to these keys. Each holds `now` (held), `old` (held last frame), `on` (just pressed) and `off` (just let go).
`CS_key_repeat` adds a repeat for the menus: a key held for 36 frames repeats, then every 6.

### A fighter's three sets of switches

Each frame `pl_lever_set` (`src/pl_main.c`) gives a human fighter three copies of its switches. Each is a `PL_SW`
with `now`, `old`, `on`, `old_on`, `off` and `chg` (the bits that changed this frame, pressed or let go):

- `pl_io_buff` is the stick as read.
- `pl_sw_buff` has left and right swapped when the fighter faces right (`rl_flag` 1). In it, `KEY_FORWARD` is always the
  way the fighter faces.
- `pl_sp_buff` is swapped when the opponent is on the right (`rl_waza`). That flag is kept while the two are within 8 of
  each other, so passing through each other doesn't flip the commands back and forth. The commands are read from
  this one.

`atck_sw` is `pl_sw_buff.new`, which the normal attacks read. A computer fighter's three sets are cleared. It never presses a virtual stick. Its scripts set the fighter's steps
directly, as described in "The computer player".

---

## The fight: one frame, in order

`body_main` is the fight's frame:

```c
	Sys->game_timer ++ ;
	if( ++ Sys->stage_timer > 0xfffffff0 ) Sys->stage_timer = 0xfffffff0 ;
	turbo_check() ;
again :
	game_round_end_ck() ;		/* the clock, and a round won */
	if( Sys->round_clr_flag ){
		/* ... */			/* game_round_next, then the finish */
	}
	nando_move() ;		/* the computer's level */
	game_move_sub() ;			/* everything moves */
	if( Sys->turbo_flag && !Sys->round_clr_flag ) goto again ;
	game_sort_sub() ;			/* everything is queued to be drawn */
	akebono_pull() ;
	GameTransSet( game_disp ) ;
```

### Game speed

`turbo_init` sets `turbo_cnt2` to `9 - turbo_speed`, and `turbo_check` sets `turbo_flag` once every `turbo_cnt2`
frames. That makes `body_main` go round `again` and run a second frame of the fight that is never drawn. At speed
level 3 one frame in six runs twice. At level 7 one in two does.

### `game_move_sub`

`game_move_sub` moves everything in a fixed order:

1. **Slow motion.** While `Sys->slow_timer0` is set, the fighters move only one frame in `slow_timer2` (`slow_busy_flag`).
2. `move_player_work`: the two fighters.
3. Unless the fighters are stopped: `oshi_move` (they push each other apart), `hit_ck0` (the hit check),
   `plt_move` (their colours), `ScrollMainMove` (the scroll) and `camera_move` (the camera).
4. Unless a super combo's freeze is on (`sa_stop_flag`): the stage's effects (`stage_set_move`), the fighters' shots
   (`Hitck_move( W_SHOT )`) and the effect lists 1, 4 and 7.
5. Lists 0 and 3 move whenever the fighters do. Lists 2, 5 and 6 always move; 5 and 6 hold the gauges.

The lists are of works. A **work** is the game's one struct for everything that moves: a fighter, a shot, a spark,
a gauge, a letter on the screen. All are `PLAYER_WORK` (`include/pl_work.h`). Effects take their works from one pool
(`Pull_work`, `Push_work`) and shots from another (`Pull_hitck`, `Push_hitck`). Each work has a routine, run when its
list moves (`hit_work.c`). Drawing goes the same way: `game_sort_sub` sorts the works by priority and queues them.

### The clock

`game_round_end_ck` runs the clock. One count lasts a number of frames from `round_timer_tbl`, which is {79, 59, 49, 39}
by the clock speed setting. The round's time comes from `round_time_tbl`: {29, 59, 99, 99} on the arcade, {30, 60,
99, 99} on the Dreamcast. Setting 3 is no clock at all. The clock stands still during a super combo's freeze and
after a round is won.

When the clock runs out or a fighter is beaten, `game_round_next` decides the round. The winner is the side with more
of its life left, as a share of its full life (`vitality * 100 / vital_max`). Both beaten is `ko_status` 1, an
equal share is a draw (2), and a win on time is 3. The loser's next member comes on (`stage_clr_check`), with its own
character, colour and ratio. The winner keeps the life it had, and `recover_hp_calc` gives some back by the time
left, filled in by `pl_hp_recover` at 100 a frame.

---

## Fighters

### Two works, two teams

The two fighters are `player_work[0]` and `player_work[1]`. A side's team fights one member at a time in that one work. The
team is kept in the same work: `team_pl_type` (the characters), `team_color`, `team_order`, `team_ratio` (stored less
one), `team_cnt` (how many) and `team_no` (who is on now).

Each frame `move_player_work` works out which way each fighter faces the other (`chr_dir_sub`), reads both sides'
switches (`pl_lever_set`), then chooses who moves first (`player_move_main`). A fighter in the middle of a throw
(`catch_flag`) always goes first. Otherwise the order is random each frame, so neither side always wins a tie. It
also sorts the two for drawing (`prio`).

### The state machine

A fighter is a state machine of four numbers, `routine_0` to `routine_3`. `routine_0` is 1 (`PL_FIGHT`) during the
fight. `routine_1` is the big state, run by `pl_move_2`'s table `pl_jmp`:

| `routine_1` | Routine | What it is |
|---|---|---|
| 0 | `pl_move0` | free: standing, walking, jumping, attacking (`pl_nml.c`) |
| 1 | `pl_move1` | hit or guarding |
| 2 | `pl_move2` | throwing |
| 3 | `pl_move3` | being thrown |
| 4 | `pl_move4` | the win pose |
| 5 | `pl_move5` | the time-over pose |
| 6 | `pl_move6` | beaten |
| 7 | `pl_move7` | the entrance |

Within `pl_move0`, `routine_2` is the move: 7 a special move, 8 a super combo, 10 a roll, 12 a safe fall, 13 a parry,
14 a dodge, 15 a custom combo's start, 16 a run, 17 a MAX's start, 18 a Just Defend, 19 a guard cancel's roll.
`routine_3` is the step within the move.

Before the table, `pl_move_2` lets the fighter decide: a human's commands are read by `pl_special_ck`, and a computer
checks its answers to the opponent (`em_eye_ck`). After it, a beaten fighter's `ko_flag` steps bring the KO's
slow-down and voice.

### A round's start

`pl_init` starts a fighter at its entrance (`routine_1 = 7`) and calls `pl_type_set` (`src/pl_sub.c`). That sets
its groove (`pl_ism_flag`) and ratio (`dm_rate`, the ratio less one); its tables from the head of its data (body boxes,
push boxes, attacks in `hit_data_tbl`, frame boxes and animation groups); the computer's scripts (below); its
speeds (`chrmove.c`); its stun limit (`pl_stun_tbl`, 60 to 80) and life (`pl_vital_tbl`, about 12800 to 15600); and
its four throws (`catch_no_tbl`) and own effects (`pl_ef_set_tbl`).

Then the life is scaled by the ratio (next section), and `pinch_vital`, the point where the fighter counts as
nearly beaten, is set to 30% of it. The gauge carries over from the last round (`keep_sp_gauge`), except that S and K
start each round empty unless they won the last one.

The winner of a round keeps its life (`vital_next`). A single battle always starts at full. In the Dreamcast's
versus and replays a handicap gives `vital_max / 8 * handicap`.

---

## Ratios: life and damage

In a ratio battle each team has 4 ratio points to share. One member gets all 4, two share 2 and 2 or 3 and 1, and
three get 2, 1 and 1 in some order (`sel_ratio_tbl`, `sel_end.c`). The computer's teams take a random one of the same
shapes (`next_stage_set`). `Sys->battle_type` is `BATTLE_RATIO` 0, `BATTLE_SINGLE` 1 or `BATTLE_3ON3` 2. In the last two
every member is ratio 2.

The ratio changes a fighter's life (`pl_type_set`) and its attacks (`atck_calc`, `hit.c`):

| Ratio | Life | Attack |
|---|---|---|
| 1 | ×0.80 | ×0.82 |
| 2 | ×1 (×0.80 in 3-on-3) | ×1 |
| 3 | ×1.17 | ×1.17 |
| 4 | ×1.40 | ×1.30, and ×0.8 more against another ratio 4 |

A few characters are changed when a person plays them. Shin Gouki and God Rugal have ×0.8 life on the arcade (×0.5 and
×0.6 on the Dreamcast), and so do Evil Ryu and Orochi Iori (×0.8).

---

## The arcade route and its bosses

A game is five matches against computer teams, and up to two bosses added to them. The tables are in `route_tbl.c`.

`make_enemy_tbl_sub` (`game.c`) builds the computer's five teams before the first match. Each is up to three members drawn
from `com_member_tbl` (40 characters), none twice, each with a random groove. The secret route (`code_flag`, below)
uses `com_boss_tbl` instead.

Before each match, `next_stage_set` sets the stage from `stage_tbl[stage_tbl_type * 5 + no]` and the computer's team from
those five.

The bosses are in `win_mes.c`:

- **After the fourth match** a hidden fighter, M. Bison or Geese, can come in for an extra match, alone (`CpuHereCheck`).
  It comes for a person whom the computer struck first in no more than five fights (`first_dm_cnt`), and who took
  no more than two of the computer's super finishes (`Sys->sp_em_cnt`). `Sys->boss_tbl_no` picks which: the count of
  the side's taunts (`provoke_cnt`) sets it, or chance if there were none.
- **After the fifth match** `BossBattleCheck` decides the last boss. It scores the winner on three things: whether it met
  the hidden fighter, a score of 1,000,000 (with its GP points), and its finishes (four by a super or custom combo,
  or two in K). Two of the three bring Akuma or Rugal (`BossBattleSet`). A higher bar (the hidden fighter beaten,
  1,500,000, a big finish) brings Shin Gouki or God Rugal instead. `boss_tbl_no` picks between the two. With fewer than
  two, the game goes to its ending without a last boss (`next_demo_ck`).

`BossModeCk` reads a code at the start: medium punch and medium kick held as a side starts, once `pass_open` is 3,
set `code_flag`. On the Dreamcast it is light and medium punch, once the option is opened. With it the five teams
come from `com_boss_tbl` and the last boss is Shin Gouki or God Rugal by `cpu_tbl_type`.

---

## Commands: from the stick to a special move

### A command table

Each motion is a small table in `src/pl_com.c`: the stick's ways in order, then the buttons. Ryu's Hadouken is
down, down-forward, forward and a punch:

```c
static Uint16 cmd_236p_tbl[] = { KEY_DOWN, KEY_DOWN | KEY_FORWARD, COM_LAST | KEY_FORWARD, KEY_PUNCH } ;
```

`COM_LAST` marks the stick's last way. `COM_ANY` means any way that holds these bits (any downward way, for a charge).
`COM_ALL` in the buttons means all three punches or all three kicks. The names follow the numbers on a keypad, with
5 in the middle, as players write them: `cmd_623p_tbl` is the Shoryuken's forward, down, down-forward and a punch.

### Reading a motion

Each command has its own `COM_WORK`, the reader's state. A fighter has 24 of them for its own commands (`com_w`) and
a few shared ones (`sys_com_w`). `command_check` is a little state machine of three steps:

1. `cmd_ck_init`: the stick must be on the first way.
2. `cmd_ck_move`: each next way must come within 12 frames (`cmd_check_next` sets `pl_check_timer` to 12). A frame on the old way
   just waits. Running out of time starts the motion again.
3. `cmd_ck_shot`: a button must come within 12 frames of the last way.

The button test reads `chg`, the buttons that changed this frame, so a motion's button counts whether it is pressed
or let go. During an Original Combo it only takes presses (`on`).

A command that is found sets `pl_check_ok` to 2, and stays good for one more frame. A move that couldn't start on the
frame the command ended can still start on the next.

### Other readers

- **Charges** (`charge_check`): `chg_46p_tbl` is `{ 60, COM_ANY | KEY_BACK, COM_LAST | KEY_FORWARD, KEY_PUNCH }`. Back
  must be held for 60 frames. Then the stick goes forward within 12 frames, and a button within 12 more. The charge
  stands still while the fighter parries or Just Defends. During an Original Combo it takes one frame.
- **Dashes** (`fdash_check`, `bdash_check`): neutral, a tap, neutral within 10 frames, then the same tap within 10 frames.
  `sjump_check` is the super jump: down, then up.
- **Buttons together**: `cmd_PP_check` (two punches), `cmd_KK_check`, `cmd_HH_check` (heavy punch and heavy kick), `cmd_gc_check`
  (forward with medium punch and kick, the guard cancel's attack), `cmd_gc_r_check`.
- **Turns of the stick** (`round_check`, `round1_p_tbl`, `round2_p_tbl`), **mashing** (`rapid_check`), **a button held**
  (`shotchg_check`, which says how long it was held, 1 to 10) and **a sequence of presses** (`button1_check`). The Shun
  Goku Satsu, `btn_aa6cd_tbl`, is light punch, light punch, forward, light kick, heavy punch; Akuma and four others use
  it.

### What a human may do this frame

`pl_special_ck` (`pl_sub.c`) checks, in this order: the character's own commands, by `pl_com_ck_tbl[pl_type]`
(`pl00_special_ck` for Ryu); unless the fighter is frozen or in a hit's stop, the custom combo (`oricom_ck`), the MAX
(`max_start_ck`), a parry's tap (`blocking_ck`) and a Just Defend's tap (`jd_ck`); the guard cancel's roll
(`pl_gc_roll_ck`); and last the dashes and the super jump (`fdash_check`, `bdash_check`, `sjump_check`).

---

## The grooves

A **groove** is the rules a side plays by. There are six, C, A, P, S, N and K, numbered 0 to 5 in `pl_ism_flag`. The
Dreamcast adds 6 and 7, two grooves of the player's own making. `groove_type` is the kind of gauge, 0 to 5 again, or
-1 for none; an edited groove can pair any gauge with any abilities. The debug screen prints them as `C_GROOVE` and
`C_GAUGE`. S, N and K are the "SNK" grooves (`player_face_type_check`).

### What each groove allows

`pl_ism_set` (`pl_sub.c`) turns a groove into flags:

| Flag | What it is | C | A | P | S | N | K |
|---|---|---|---|---|---|---|---|
| `dash_type` | 1 a step dash, -1 a run | dash | dash | dash | run | run | run |
| `small_jump_ok` | a short hop | | | yes | yes | yes | yes |
| `air_guard_ok` | guarding in the air | yes | | | | | |
| `roll_type` | 1 a roll, -1 a dodge | roll | roll | | dodge | roll | |
| `down_escape_ok` | a safe fall | | yes | | | yes | yes |
| `down_delay_ok` | a delayed rise from a knock-down | yes | | yes | yes | | |
| `blocking_ok` | the parry | | | yes | | | |
| `just_defence_ok` | the Just Defend | | | | | | yes |
| `gc_attack_ok` | the guard cancel's attack | yes | yes | | yes | yes | |
| `gc_roll_ok` | the guard cancel's roll | | | | | yes | |

`chain_combo_ok`, `air_chain_ok`, `all_cancel_ok` and `super_cancel_ok` are off in all six; only the Dreamcast's
edited grooves turn them on. Morrigan always has chain combos.

### The gauges

`super_calc` (`hit.c`) fills a gauge, and plays a sound as each level fills:

- **C** fills to 168 in three levels of 56.
- **A** fills to 144, with a sound at 72.
- **P** fills to 192, one level, and only a full gauge counts.
- **S** fills to 100 by charging. `sp_gauge_up_ck` needs heavy punch and heavy kick held on the ground, and
  `sp_gauge_up` adds a point every few frames (`sp_gauge_time_tbl`, faster when nearly beaten). At 100 the fighter
  is in MAX (`max_timer`), and the gauge drains one point every 10 frames.
- **N** fills to 216 in three stocks of 72. Heavy punch and heavy kick with at least one stock start a MAX
  (`max_start_set`), which takes a stock and lasts 900 frames.
- **K** fills to 72 from damage taken (`damage_point_set`), more when nearly beaten (×1.10 at half life, ×1.25 at a
  quarter). Full, it empties and the fighter is in rage for 1080 frames (`sp_gauge_up_sub`).

C, A, P and N gain gauge from their attacks; S and K don't (`super_add`). `sp_point_set` gives what the
attack row says (`sp_point`), or else by its kind: a normal gives 2, 4 or 6 by its strength on a combo's first hit
and 2 after that, a special 4 then 2, a guarded attack 1, a super nothing, and all of that doubled. Special moves add
a little as they start. Every groove but K also gets 2 points for each hit it takes, outside a MAX (`damage_point_set`).
A taunt (`provoke_gauge_up`) gives the *opponent* gauge, by its groove: C 21, A 18, P 24, S 12, N 27, K 9.

The two adders begin with a test meant to stop a gauge filling once the round is over or while a side joins. On the
arcade it joins its conditions with "and" instead of "or", so it almost never stops anything. The Dreamcast's uses
"or".

### Super combo levels

A super combo's level is chosen by the button, light to heavy for levels 1 to 3 (`combo_punch`), then
`combo_last_ck` brings it down to what the groove allows, and `combo_calc` takes the cost:

| Groove | When a super is allowed | Its level | What it costs |
|---|---|---|---|
| C | 56 or more | up to the levels it has | 56 a level |
| A | 72 or more | 1 | 72 |
| P | a full 192 | 3 | all of it |
| S | nearly beaten, or in MAX | 1; 3 when both | the MAX, if on |
| N | a stock of 72 | 1; 3 in MAX | a stock, and the MAX |
| K | in rage | 3 | the rage |

A few supers are level 3 only, as Ryu's Shin Shoryuken; `super3_ck` checks those. In C a level 2 super that hits
can be cancelled into another super (`sa_cancel_flag`).

A super starts with a freeze. `super_time_set` stops the opponent for 2, 4 or 6 frames by the level, and makes the
attacker invincible for 4, 10 or 18. While a super's `sa_stop_flag` is set, the clock and most of the screen stand
still.

### The custom combo (A)

A's custom combo is called an Original Combo in the code (`orig_combo_timer`). Heavy punch and heavy kick with a full
144 gauge start it (`oricom_ck`, then `routine_2` 15). At its start the gauge becomes its timer, which runs down one
every 3 frames, so a full gauge gives 432 frames. While it runs, any attack that hits can be cancelled into another,
charges take a frame, and a combo's damage falls fast (below). The computer's scripts can start one with only 72.

### Parry (P)

Tapping forward (for a high or air attack) or down (for a low one) from neutral opens a 6-frame window (`block_nml`,
`block_sit`, `block_jmp`), and then the same tap can't be tried again for 24 frames (`block_nml_ng` and its pair).

When an attack meets an open window, `blocking_ok_ck` and `blocking_set` (`hit.c`) take no damage. The fighter goes to
`routine_2` 13, the attacker stops for 17 frames (`hit_stop2`), the parrying fighter gets 3 points of gauge (5 on the
Dreamcast), and `ef_blocking_set` shows the flash. The computer parries when `(Rnd() & 127) < cpu_level`, so more at
higher levels, but never a super combo.

### Just Defend (K)

Tapping back or down-back opens an 8-frame window, and letting go of back closes it for 8 (`jd_nml` and the rest).
A Just Defend (`jd_set`) blocks the attack, gives back some life, `((atck_pow & 127) / 16 + 1) * 100`, and 6 points
of gauge, and shows `ef_just_dif_set`'s effect.

### Guard cancels, rolls and safe falls

- The guard cancel's attack is each character's own (`cmd_gc00_ck` for Ryu): forward with medium punch and kick while
  guarding. `pl_sp_ok_ck3` needs the gauge (`gc_ck`): C 56, A 72, P a full gauge, S in MAX, N 72, K 36 (on
  the Dreamcast also in rage, which it ends). `pl_gc_set` takes 15 points of the guard gauge and makes the fighter
  invincible for 18 frames.
- N's guard cancel roll (`pl_gc_roll_set`, light punch and light kick) takes 10 guard points.
- A roll (`pl_escape_set`, `routine_2` 10) is invincible for 27 frames (`hit_muteki_timer`). S's dodge is
  `routine_2` 14.
- A safe fall (`down_esc_ck`) is two punches just before landing. The computer's chance is by its level.
- Only Chun-Li, Vega, Mai and Athena jump off the walls (`pl_delta_tbl`, `pl_delta_ck`).

---

## Special moves and super combos

### One character's commands

Each character's command check is a list of tries, supers first. Ryu's, `pl00_special_ck` (`src/pl00.c`), tries his
three supers, then the Shoryuken, the Shakunetsu Hadouken, the Hadouken, the Tatsumaki, the taunt and the guard
cancel. So a Shinkuu Hadouken's motion, which holds a Hadouken's, starts the super when there is gauge for it, and
the Hadouken when there isn't. One try looks like this:

```c
/* Hadouken */
static int cmd_hadou_ck( PLAYER_WORK *w )
{
	COM_WORK *cw = &w->com_w[1] ;

	if( cmd_236p_check( w, cw ) == 1 && !w->shot_out_cnt && pl_sp_ok_ck( w ) == 1 ){
		pl_special_set( w ) ;
		w->pl_sp_kind = 1 ;
		w->rl_flag = w->rl_waza ;
		w->atck_flag = 1 ;
		pl_sp_punch( w, cw ) ;
		return 1 ;
	}
	return 0 ;
}
```

The motion must be done, no Hadouken of his may be on the screen (`shot_out_cnt`), and the fighter must be free to
start a special (`pl_sp_ok_ck`). Then `pl_special_set` sets `routine_2` 7, `pl_sp_kind` says which move it is, the
fighter turns to the opponent, and `pl_sp_punch` sets the strength (`atck_level`) from the punch used.

### When a move may start

`pl_sp_ok_ck` and its kin (`pl_act.c`) say whether a move may start now. It may if the fighter is waking up
(`reversal_ok`, which counts as a reversal for the bonus), or if it is on the ground and `pl_sp_ok_ck_2` allows it. A
free fighter may always start one. A normal attack may be cancelled into a special if its `cancel_flag` is set, and
into a super if its `sp_cancel_flag` is. A row with `cancel_ok` can always be cancelled, and so can anything that hit
during an Original Combo. A fighter in a special, a super, a roll, a parry, a Just Defend, or dizzy, can't start one.
`pl_sp_ok_ck_1` then refuses any move once the round is over (`time_over_flag`, `game_demo_flag`, `win_flag`).

### The move itself

`pl00_special` runs the move by `pl_sp_kind`, and each move by `routine_3`. The Hadouken has two steps and an end:

```c
static void pl00_sp11( PLAYER_WORK *w )
{
	pl_char_move( w ) ;
	if( w->cg_type ){
		w->routine_3 ++ ;
		if( w->pl_sp_kind == 1 ) pshl00_set( w, 0 ) ;
		else pshl00_set( w, 1 ) ;
		w->shot_out_cnt ++ ;
	}
}
```

`pl_char_move` plays the animation. When a frame carries a code for the program (`cg_type`), the move throws the
shot. The animation decides the timing, the code reacts to it. The shot is a work of its own from `pshl00.c`,
which moves it, hits with it and frees it. `pl_suki_move` ends the move.

The computer's specials run the same steps. They are started through `em_sp_ck_jmp` (`chrmove.c`), a routine for
each character that sets up a move by its number.

### The animation

`pl_char_set( w, group, no )` starts an animation from the character's groups (`char_tbl`), and
`pl_char_move` steps it. The frame shown is `cg_adrs`, a `FRAME_DATA`. It names the picture and a sound, the body
boxes (`hit_no`), the attack (`atck_no`, a row of `hit_data_tbl`, 0 for none), four bytes more (`zip_no`, a
`FRAME_ACT`, whose `yoke_no` tells the computer which dodge fits) and how the frame guards (`guard`, -1 for no body).
So a punch is an animation whose middle frames name an attack. Nothing in the code says when the punch is out.

---

## Hits, damage and guarding

### Boxes and the hit check

Each frame names up to three body boxes (`frame_box->head`, `body` and `foot`, from `body_box_tbl0` to `2`) and maybe an
attack, whose row (`HIT_DATA`) starts with its own box. A box is a place from the fighter's and a half width and
height (`HIT_BOX`), and `hit_range_ck` tests two of them. Throws use another box, the grab box (`catch`).

`hit_ck0` (`src/hit.c`) runs once a frame, unless a super's freeze is on. It tests shots against shots
(`pshl_pshl_check`), each fighter's attack against the other (`player_check`, then `hit_checker`), then shots against
fighters (`pshl_pl_check`).

`pl_ck_sub( at_w, dm_w )` tests the attacker's box against each of the defender's body boxes, and keeps which
were hit in `hit_box_bit`. It refuses when:

- the defender is in the air and has been juggled more often than the attack allows (`max_combo` against `tobi_cnt`,
  "Tobi Cnt" on the debug screen), unless the attacker is in an Original Combo
- the defender can't be hit (`vs_no_hit_ck`): it is throwing, invincible (`muteki_flag`, `muteki_timer`,
  `cc_muteki_timer`, `hit_muteki_timer`), dizzy, or its frame has no body boxes
- the same attack's type already hit it (`dm_atck_type`), so one attack hits once

### An attack row

Every attack has a `HIT_DATA` row. Its fields are named in `include/pl_work.h`. The main ones:

| Field | What it is |
|---|---|
| `atck_pow` | its damage, a row of `dm_pow_tbl`; 0x80 means it can't KO |
| `piyo_pnt` | its stun (piyo is the dizzy state), 0 for "as its damage", -1 for none |
| `dmg_kind` | how the one it hits reacts, one of 50 |
| `waz_kind` | `WAZA_NORMAL`, `WAZA_SPECIAL`, `WAZA_SUPER` or `WAZA_NODEATH` |
| `hs_kind`, `sp_point` | how long both stop at the hit, and the gauge it gives |
| `kezuri` | whether it does chip damage when guarded |
| `guard_ng`, `air_grd_dis`, `block_ng` | the guards it beats, and whether it can be parried |
| `grd_pnt` | what a guard of it takes off the guard gauge |
| `aerial_time`, `max_combo` | its juggle |

### What happens at a hit

`dm_data_set` runs `damage_set`, then `sp_point_set`, then, if the attack does damage, `calc_main`, `hs_timer_set` and the
push and direction routines. `damage_set` decides what the hit is, in this order:

1. A parry (`blocking_ok_ck`), then a Just Defend (`jd_ok_ck`).
2. A counter move. Some frames' `guard` is a code from 4 to 18 that names a character's own counter: Geese's
   (`pl16_atemi_set`), Yamazaki's (`pl17_sado_set`, `pl17_kaesi_set`), Eagle's (`pl23_gatck_set`), Rock's
   (`pl29_crack_set`) and others.
3. A guard, if the frame guards the right way.
4. Otherwise a hit.

A frame's `guard` from 0 to 3 is how it guards: 1 standing, 2 crouching, 3 in the air, 0 in the air with back held.
`grd_enable_ck` checks it against the row's `guard_ng`. The computer guards in the air when `(Rnd() & 63) <
cpu_level`.

### The guard gauge

A guard takes the row's `grd_pnt`, or its damage, off the guard gauge. The amount is raised by the attacker's
groove state, ×1.5 in the air, then halved, a quarter for a super or during an Original Combo, and half for a chain;
at least 1. The gauge holds 48 (`gc_init`), ×0.8 with the parry and ×0.9 with Just Defend. When it goes below
0 the guard breaks (`guard_break_flag`), and that hit's stop is at least 16 frames. It recovers 120 frames after the
last hit (`guard_rec_wait`, `pl_guard_rec_tbl`).

### A hit

`no_guard_set` makes the hit. It counts the combo (`dm_cnt_calc`). A **counter hit** is a hit on a fighter that is
attacking, on a frame the computer has a dodge for (`frame_act->yoke_no >= 0`). It sets `counter_hit` and plays a
sound. The Dreamcast's training can force every hit to count.

Then the stun is added (`piyo_calc`): the row's `piyo_pnt`, or its damage for normals and specials, ×1.2 on a counter
hit, and none during an Original Combo or a chain. At `stun_max` the fighter is dizzy (`dizzy_flag`), and its next
limit is 3 higher, up to 150. The stun points clear 180 frames after the last hit (`stun_reset_timer`).

The reaction comes from the row's `dmg_kind`, through a table of 50 routines (`dm_set_nml_jmp`), or `dm_set_jmp_jmp` when the
fighter is dizzy or in the air. Some attacks slow the game for a moment (the row's `slow_type`, `slow_time_set`, 30
frames or 20), and so does a KO.

### Damage

`calc_main` works the damage out in steps:

```c
	no = ( hd->atck_pow & 127 ) * 32 + w->cpu_level ;
	no = dm_pow_tbl[no] ;
	dm_buff = no * 100 ;
```

1. **The base**: a row of `dm_pow_tbl` (`chrmove.c`), one column for each of the computer's 32 levels. A person always
   reads column 16. A computer player reads its own level, so it hits softer at low levels and harder at high ones.
   Shin Gouki uses 31.
2. **Combo scaling**, except for supers: during an Original Combo, ×(10 − hits)/10. Otherwise, after 5 hits,
   ×(29 − hits)/24. At least 100.
3. **A counter hit**: ×1.2.
4. **The attacker's groove**: C ×1.01, ×1.02 or ×1.05 by its gauge; S in MAX ×1.15; N in MAX ×1.20; K in rage
   ×1.35 for normals and ×1.30 for specials, and K's supers always ×1.10. A K defender in rage takes 7/8.
5. **The attacker** (`atck_calc`): its ratio (above), Vega without his mask, a computer Shin Gouki or God Rugal
   (×1.5), its own low life (×1.10 at 15% or less, ×1.05 at 30% or less), the damage setting (`Sys->damage_level`:
   ×0.8, ×1, ×1.2, ×1.4) and an Original Combo (×0.8). At least 100.
6. **The defender's low life** (`def_calc`): ×0.75 at 15% or less, ×0.90 at 30% or less.
7. **A guard** (`kezuri_calc`): only chip damage, an eighth, if the row's `kezuri` allows it.

C's bonus tests the gauge against `PL_GAUGE_LV`, which is 48 on the arcade and 56 on the Dreamcast. The Dreamcast's
lines up with C's levels; the arcade's doesn't, so its full ×1.05 needs the gauge at exactly 144.

`total_calc` takes the damage off `vitality`. An attack with the 0x80 bit, or a `WAZA_NODEATH` one, leaves at least
a dot. A beaten fighter's `vitality` is -1 (`calc_die_set`). The red part of the life bar (`vital_old`) falls 50 a frame
after the hit, and the gauges are drawn by `gauge.c`.

### Throws

`catch_check` (`pl_act.c`) allows a throw if the opponent is on the ground, not invincible, not just thrown
(`catch_ng_timer`), and free or attacking, or in a broken guard. Then the thrower's box is tested against the
opponent's grab box. Each character has four throws (`catch_no_tbl`) and its own routines (`pl_catch_tbl`). The one
thrown can break out (`pl_nige_check`).

---

## The computer player

### Scripts

The computer plays from scripts in each character's data, not from code. A script is a list of 16-bit words read by
`cpu.c`. The high byte is a group (`em_read_sub`), and the low byte a command in it. Group 0 waits: a number of frames,
or until the opponent is in the air, near or far. Group 1 walks, dashes, runs or rolls. Group 2 jumps. Group 3 is a
normal attack, S's charge or N's MAX, group 4 a special move and group 5 a super combo or A's custom combo. Group 6
is if, else and end-if, with 44 conditions (`em_read60_tbl`): near, far, random, the gauge, the opponent's state, the
level. Groups 7 to 12 change the script, turn answers on and off, and select among cases. A word with 0xff in its
high byte jumps to another set of scripts (`next_read_sub`).

The commands don't press buttons. `read30` sets the fighter straight to `routine_2` 5 with the attack, and
`em_read4` to `routine_2` 7 with a special. They still check what a person would need: `read33` needs N's gauge,
`read32` S's groove.

### Four sets

`enemy_read` runs one of four sets, by `em_mode`, from the free state (`pl_move0`):

| `em_mode` | Script | Where it starts |
|---|---|---|
| 0 | `em_taiki` (waiting) | by `em_rank` |
| 1 | `em_atck` (attacking) | picked at random from a table of 96 |
| 2 | `em_yoke` (dodging) | by the opponent's frame (`yoke_no`) |
| 3 | `em_eye` (answers) | the answer chosen by `em_eye_ck` |

`em_rank` is 0 to 3 by the clock and by the computer's own life, whichever is further on: the less time or life is
left, the higher the rank. The demo always uses 3.

`em_eye_ck` lets the computer break off and answer, each answer as its script turns it on (`em_eye_flag`): an
attack coming close on the ground (within 48), a reversal on waking against an attack within 64, the opponent knocked
down (within 96), and the opponent in one kind of hit reaction.

### The level

The computer's level is `Sys->nando`, 0 to 31. It is kept as points, 0 to 255, eight to a level
(`cpu_level.c`):

- **The start**: by the difficulty setting (`start_lv_tbl`: 5, 7, 7, 9, 14, 19, 23, 31).
- **Each match**: by the difficulty and the matches won so far (`round_lv_tbl`).
- **During a fight**: 8 points every 1920 frames, 32 seconds (`timer_nando`).
- **A person's moves**: a throw 1, a special 2, a super 3 to 5 by its level, a guard cancel 4. Playing well makes
  the computer play better.
- **A round's end** (`round_end_nando`): points by the time left and by the person's life, then a cut by the
  difficulty and by chance.
- **A continue** (`cont_nando`): 48 or 64 points off for each continue, and some by chance.

Two more checks (`combo_nando`, `touroku_nando`) can never pass as they are written.

The level reaches the fight in a few places: the damage column above, and the chances to parry, to guard in the
air and to fall safely. `oni_tbl_set` also sets where in each 96-script table the attack scripts are picked from
(`em_pick_top`), by the difficulty and the matches won. In a game of two people both sides are at level 16
(`stage_vs_nando`).

---

## How a character's code is laid out

There are 48 characters, numbered in `include/fighter.h` from `PL_RYU` (0) to `PL_ROLENTO` (47). `PL_SHIN_GOUKI` (45)
and `PL_GOD_RUGAL` (46) are the bosses. Each character's code is the module of its number in hex, as Capcom named
it: `src/plNN.c` (Cammy, 12, is `pl0c.c`).

### The module

Every character's module has the same entries. Ryu's:

| Entry | What it is |
|---|---|
| `pl00_init` | the character's effects at the round's start |
| `pl00_appear` | the entrance, with its own against Ken, Sagat, Kyo and Ryo (`vs01_appear0` and so on) |
| `pl00_win` | the win pose |
| `pl00_atck`, `pl00_jatck_set` | the normal attacks on the ground and in the air |
| `pl00_special_ck` | the commands |
| `em00_special_ck` | which of its moves can be cancelled into another |
| `pl00_special` | the special moves and supers, by `pl_sp_kind` |
| `pl00_nage` | the throws |
| `cmd_gc00_ck` | the guard cancel's attack |

The shared code reaches them through tables in `chrmove.c`, one entry per character: `pl_atck_tbl`, `pl_jatck_tbl`,
`pl_sp_atck_tbl`, `pl_cpu_sp_atck_tbl`, `pl_catch_tbl`, `pl_t3_tbl`, `pl_timeover_tbl` and `pl_appear_tbl`, with
`pl_com_ck_tbl` and `pl_ef_set_tbl` beside them.

Each move is a table of steps by `routine_3`, ending with a shared step (`pl_suki_move`, `pl_atck_move`). The normal
attacks choose by strength and distance. Ryu's medium punch is a far or near one by `em_dist`, or his forward
medium punch if the stick is held forward.

The tables that differ by character are in `chrdef.c` (life, stun, male or female, who jumps off walls, guard
recovery) and `chrmove.c` (speeds, push backs, damage).

### A character's own work

Some characters need fields no other character has. They keep them in `local_work`, 32 bytes at the end of the
fighter's work, through a struct and a macro of their own in `include/plNN_def.h` (NN in hex, as in its module's name):

```c
#define	PL05_LW( w )	( ( PL05_LOCAL * )( w )->local_work )
```

Dhalsim's (`PL05_LOCAL`) holds his teleport's distance and how solid he is drawn. Fields not understood yet keep
`unk_` names.

### Effects and shots

A character's effects are in modules of Capcom's names, its number in hex, where those are known, and else in
`src/shlNN_*.c`, its number in decimal. The shots are in `pshlNN.c` (`shlNN_hadou.c`, `shlNN_shot.c` and their
like); each is a work from the shot pool, with the strength and ratio of the fighter that threw it. `plsNN.c`
(`shlNN_ef.c`) holds other effects, as the whirl under Ryu's air Shinkuu Tatsumaki. `efctNN.c` (`shlNN_init.c`)
draws parts that follow the fighter, as headbands and hair; `shl00_init.c` serves ten characters. The shared effects are in `src/` by name: `hit_spark.c`,
`guard_ef.c`, `jd_ef.c`, `rage_ef.c`, `grv_ef.c`, `sa_ef.c`, `piyo_ef.c` and others.

---

## The test program

The test program (`src/test`) is a small program of its own. `test_mode.c` is the "GAME TEST MODE": the input test,
the game's data, its settings and a password that opens the battle types. `test_sys.c` reads the I/O board and keeps
the backup data, whose settings the main program copies into `Sys` (`o_sub1.c`).

---

## The Dreamcast version

The Dreamcast build adds the home modes, in `src/dc`, and changes the rules noted above: C's damage bonus lines up
with its levels, a parry gives 5 points of gauge, the rounds last 30, 60 or 99, K's guard cancel in rage ends it, a
person's Shin Gouki and God Rugal have half and 0.6 of their life, and the code is light and medium punch.

### The mode menu

The Dreamcast's task 3 is `MainMenu` (`home_menu.c`). `Sys->cs_mode_flag` is the mode chosen:

| `cs_mode_flag` | Mode | Its code |
|---|---|---|
| `HOME_ARCADE` | the arcade game | the code above |
| `HOME_SURVIVAL` | survival | `surv.c`: fighters one after another; the computer's level by the wins, in tens |
| `HOME_VERSUS` | versus | handicaps (`sel_hcap.c`), wins shown after (`play_end.c`) |
| `HOME_TRAINING` | training | `training.c` |
| `HOME_GROOVE_EDIT` | the groove edit | `groove_edit.c` |
| `HOME_NETWORK` | the network game | `net_*.c` |
| `HOME_COLOR_EDIT` | the colour edit | `col_edit.c` |
| `HOME_REPLAY` | replays | `replay_menu.c` |
| `HOME_OPTION` | options | `option.c` and `opt_*.c` |

The home game has its own character select (`sel_main.c`, `sel_side.c` and the other `sel_*.c` files) and a pause
(`pause.c`), with each character's command list.

### Training

`TrainingWorkSet` turns the training menu's choices into system settings for each side: `life_type` (life refills),
`super_type` (3 is a gauge that never runs down), `guard_type` (how the dummy defends: guarding, parrying, Just
Defending or guard cancelling, always or now and then), `guard_gauge_mode`, `sit_up_type` and `counter_ok` (every
hit a counter hit). It can record the dummy's moves and play them back, list each side's keys (`cmdbuffsubput`), and
show the damage, the combo's damage and the stun.

In the groove edit a home groove is a gauge and a set of abilities, each with a cost (`gauge_cost`, `system_cost`,
`sub_cost`). A groove over 4000 points can't be used on the network. `Sys->ed_ability` holds the abilities for
`pl_ism_set`.

### The network

The network game runs over the Dreamcast's modem. `ppp.c` dials up with the AvePPP library, and `net_mdm.c` can link
two machines straight over the modem, measuring the line's delay. The rest of `net_*.c` is the server's lobby: log-in,
rooms (`net_rooms.c`), chat (`net_chat.c`), a software keyboard (`net_kbd.c`), rankings, news and tournaments
(`net_entry.c`). During a network fight `body_main` exchanges both sides' keys each frame (`match_IO_read`) and
records the replay.

### Replays, the memory card and the Neo Geo Pocket

`o_sub1.c` records each side's keys during a fight, so a replay plays the fight again from the keys. `replay_menu.c`
saves and loads replays on the memory card, and `vms_boot.c` loads the game's file from a card at start-up, or makes
one. `ngp_link.c` links to *Card Fighters 2* on the Neo Geo Pocket by cable, through the serial port (`sio.c`) and
the syCom protocol (`sycom.c`). It is started from the attract, and a link opens every secret.

---

## Where to look in the source

| To see... | Read |
|---|---|
| the main loop, the start-up and the tasks | `src/system.c`, `src/sys_init.c`, `src/sys_task.c` |
| the attract and the demo | `src/attract.c` |
| a game's scenes, the computer's teams, the bosses | `src/game.c`, `src/route_tbl.c`, `src/win_mes.c` |
| the fight's frame, the clock, the rounds | `src/s_play.c` |
| the character select and the ratios | `src/select.c`, `src/sel_ratio.c`, `src/sel_end.c` |
| the system's work | `include/system.h`, `src/work.c` |
| the controls | `include/key.h`, `src/pl_main.c` (`pl_lever_set`) |
| the commands | `src/pl_com.c` |
| a fighter's frame and its state machine | `src/pl_main.c`, `src/pl_nml.c` |
| a round's start, the grooves, parry and Just Defend | `src/pl_sub.c` |
| when a special or super may start, throws | `src/pl_act.c` |
| the hit check, damage, gauges and stun | `src/hit.c` |
| the speeds, the damage table, the character tables | `src/chrmove.c`, `src/chrdef.c` |
| the fighter's work and the attack row | `include/pl_work.h`, `include/player.h` |
| the works, the lists and the pools | `src/hit_work.c` |
| the computer's scripts and its level | `src/cpu.c`, `src/cpu_level.c` |
| one character | `src/plNN.c`, `src/shlNN_*.c`, `include/plNN_def.h` |
| the gauges, the camera and the scroll | `src/gauge.c`, `src/cam.c`, `src/scroll.c` |
| the test program, the Dreamcast's modes | `src/test`, `src/dc` |

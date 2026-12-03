/* The stick and buttons, as a side's switch words (SW_WORK) hold them: jamma_read turns the I/O
   board's bits into these, and pad_read a Dreamcast pad's. A fighter's words (pl_sw_buff, pl_sp_buff and
   atck_sw) have left and right turned by its facing (pl_lever_set): KEY_FORWARD is toward the
   opponent, KEY_BACK away. */
#ifndef KEY_H
#define KEY_H

#define KEY_UP		0x0001
#define KEY_DOWN	0x0002
#define KEY_LEFT	0x0004
#define KEY_RIGHT	0x0008
#define KEY_FORWARD	0x0004
#define KEY_BACK	0x0008
#define KEY_LEVER	0x000f	/* any direction */

#define KEY_LK		0x0010	/* light kick */
#define KEY_MK		0x0020	/* medium kick */
#define KEY_HK		0x0040	/* heavy kick */
#define KEY_LP		0x0100	/* light punch */
#define KEY_MP		0x0200	/* medium punch */
#define KEY_HP		0x0400	/* heavy punch */

#define KEY_SERVICE	0x4000	/* the I/O board's service switch */
#define KEY_START	0x8000

#define KEY_KICK	0x0070	/* any kick */
#define KEY_PUNCH	0x0700	/* any punch */
#define KEY_BUTTON	0x0770	/* any of the six buttons */

#endif

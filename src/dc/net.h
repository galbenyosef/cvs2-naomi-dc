/* The network game's works, as net_work.c lays them out and the network's modules share them. */
#ifndef NET_H
#define NET_H

#include "work.h"

/* the server's commands, by their codes (SetSendCommand's, and Check_RecvData's): 0x60xx the line's, 0x61xx
   the log-in's and the lobby's, 0x62xx to 0x65xx the menu's, the rooms' and the fights asked for,
   0x67xx the calls, 0x69xx the match made, 0x68xx the news, topics, files, lists, rankings and
   patches, 0x70xx the tournament's */
#define NC_ALIVE	0x6001	/* the server's check that the line is kept, answered at once */
#define NC_LINE_CLOSE	0x6002	/* the line to be closed */
#define NC_SRV_END	0x6003	/* the server's message that the game ends */
#define NC_SRV_EXIT	0x6004	/* the server's way out */
#define NC_LOGIN	0x6101	/* the server's first command, answered */
#define NC_LOGIN_NEWS	0x6103	/* the news at the log-in, and the answer once it is read */
#define NC_LOGIN_KIND	0x6110	/* how the log-in goes (Net_mode_state); from the server, the next step */
#define NC_ID_LIST	0x6111	/* the IDs and handles the server knows */
#define NC_MY_ID	0x6112	/* the ID and handle chosen, and the ID the server gives */
#define NC_LOBBY_ID	0x6113	/* the player's ID, sent to go into the lobby */
#define NC_VERSION	0x6117	/* the game's version, asked for */
#define NC_LOBBY_DONE	0x6118	/* the lobby's questions over */
#define NC_RESULT	0x6120	/* a fight's result, asked for */
#define NC_UPLOAD_HEAD	0x6121	/* the replay sent: its blocks, size and sum */
#define NC_UPLOAD_BLOCK	0x6122	/* a block of it */
#define NC_UPLOAD_END	0x6123	/* the replay sent */
#define NC_UPLOAD_ACK	0x6124	/* every fourth block, the server's answer waited for */
#define NC_USER_TEL	0x6131	/* the player's details, asked for and sent coded: the phone number */
#define NC_USER_NAME	0x6132	/* the name */
#define NC_USER_ADDRESS	0x6133	/* the postal code and address */
#define NC_USER_TEL2	0x6134	/* the second phone number */
#define NC_USER_AGE	0x6135	/* the age */
#define NC_USER_MAIL	0x6136	/* the mail address */
#define NC_USER_WANT	0x6137	/* "wanted" or not */
#define NC_USER_END	0x6139	/* the details over */
#define NC_USER_BEGIN	0x613a	/* sent before the first of them */
#define NC_RIVAL_SHOWN	0x6141	/* the rival's screen over */
#define NC_MONEY	0x6142	/* the player's money */
#define NC_MY_DATA	0x6143	/* the player's data, sent with a fight */
#define NC_RANK		0x6144	/* a player's rank and place, and the players ranked */
#define NC_RECORD	0x6145	/* a player's games, wins, losses, draws, voided fights and points */
#define NC_CONTROLS	0x6148	/* the controls: a keyboard in the fourth port */
#define NC_GAME_PEOPLE	0x6205	/* the players in a game of the menu */
#define NC_MENU_SEL	0x6207	/* the network game's menu's choice */
#define NC_FIGHT_REQ	0x6209	/* the fight asked for */
#define NC_LOBBY_PEOPLE	0x6303	/* the players in a lobby */
#define NC_GAME_SEL	0x6305	/* a game of mode 1's menu chosen */
#define NC_GAMES_EXIT	0x6306	/* the way back from mode 1 */
#define NC_GAMES_OUT	0x6307	/* the server's message, and the way back from mode 1 */
#define NC_ROOM_CNT	0x6401	/* the rooms' count */
#define NC_ROOM_NAME	0x6402	/* a room's name */
#define NC_ROOM_PEOPLE	0x6403	/* the players in a room */
#define NC_ROOM_STATE	0x6404	/* a room's state */
#define NC_ROOM_SEL	0x6406	/* a room of mode 2's list chosen */
#define NC_ROOMS_EXIT	0x6408	/* the way back from mode 2 */
#define NC_ROOMS_OUT	0x640c	/* the server's message, and the way back from mode 2 */
#define NC_ROOM_EXIT	0x6501	/* the way out of the room (mode 9) */
#define NC_WAIT		0x6504	/* the wait for a fight, on or off */
#define NC_ROOM_OUT	0x6505	/* the server's message, and the way out of the room */
#define NC_REQ_CNT	0x6506	/* the server's count of requests */
#define NC_TEXT		0x6701	/* the text keyed in */
#define NC_CALLED	0x6702	/* a fight's call: who calls */
#define NC_FIND		0x6703	/* a player asked for by ID, and the room they are in */
#define NC_SRV_MES	0x6706	/* a message to all */
#define NC_CALL		0x6707	/* a call to the rival, with the player's message */
#define NC_CALL_ANS	0x6708	/* a call answered */
#define NC_MATCH	0x6901	/* a match made */
#define NC_SIDE		0x6902	/* the side this player is on */
#define NC_RIVAL	0x6903	/* the rival and the record */
#define NC_RULES	0x6904	/* the fight's rules */
#define NC_FIGHT_TIME	0x6905	/* the fight's date and time */
#define NC_DIAL_NO	0x6906	/* the number to dial */
#define NC_NEWS_KINDS	0x6801	/* the news' kinds, by name */
#define NC_NEWS_KIND_MES	0x6802	/* a kind's message */
#define NC_SRV_LINES	0x6810	/* the server's two lines and the news list's pages */
#define NC_NEWS_LIST	0x6811	/* a page of the news list: its title and the news' numbers */
#define NC_NEWS_ANS	0x6812	/* the server's answer to a piece of news */
#define NC_NEWS		0x6813	/* a piece of news: its title and text */
#define NC_TOPIC_VER	0x6820	/* the topics' versions, the game's sent */
#define NC_TOPIC	0x6821	/* a topic: its title and text */
#define NC_TOPIC_END	0x6822	/* the last topic sent */
#define NC_TOPIC_SEEN	0x6823	/* the topics' version seen, the server's answer */
#define NC_LIST_KIND	0x6830	/* the lists' kind */
#define NC_LIST_TEXT	0x6831	/* a text with tags */
#define NC_LIST_SEC	0x6832	/* the seconds before the lists are asked for again */
#define NC_LIST1_SIZE	0x6833	/* the first list's pages and size */
#define NC_LIST1_PAGE	0x6834	/* a page of the first list */
#define NC_LIST2_SIZE	0x6835	/* the second list's */
#define NC_LIST2_PAGE	0x6836
#define NC_FILE_LIST	0x6841	/* the files' names and notes */
#define NC_FILE_HEAD	0x6842	/* a file to come: its blocks, size and sum */
#define NC_FILE_BLOCK	0x6843	/* a block of it */
#define NC_FILE_END	0x6844	/* the file sent */
#define NC_FILE_ECHO	0x6845	/* the server's check while a file comes, sent back as it came */
#define NC_RANK_NAMES	0x6851	/* the rankings' names */
#define NC_RANK_PLAYERS	0x6852	/* the players ranked */
#define NC_RANK_PAGE	0x6853	/* a page of a ranking */
#define NC_PATCH_VER	0x6861	/* the patches' version, the game's sent */
#define NC_PATCH_HEAD	0x6862	/* the patches to come: their blocks, size and sum */
#define NC_PATCH_BLOCK	0x6863	/* a block of them */
#define NC_PATCH_END	0x6864	/* the patches sent, their sum checked */
#define NC_PATCH_ECHO	0x6865	/* the server's check while the patches come, sent back as it came */
#define NC_ENTRY	0x7001	/* the tournament's entry, its answer */
#define NC_MY_ENTRY	0x7002	/* our own entry's place and marks */
#define NC_TOUR_STATE	0x7003	/* how far the tournament has gone */
#define NC_TOUR_TOP	0x7005	/* the tournament's two at the top, and whether it is over */
#define NC_ENTRY_STATE	0x7006	/* the entries' state */
#define NC_ENTRY_CNT	0x7007	/* the entries' count and the entries so far */
#define NC_ENTRY_NO	0x7008	/* an entry asked for by its number */
#define NC_DRAW		0x700a	/* the draw: each block's players and who went on */
#define NC_LOBBY_MES	0x700c	/* the lobby's message */
#define NC_TOUR_TEXT	0x700d	/* the tournament's text */
#define NC_ENTRY_TEXT	0x700e	/* the entry's text */
#define NC_DRAW_BLOCK	0x700f	/* a block's eight players */
#define NC_SEC_LEFT	0x7010	/* the seconds left */
#define NC_GALLERY	0x7011	/* to the gallery, with its number */
#define NC_TOUR_CLOSE	0x7012	/* the tournament closed */
#define NC_ENTRY_PAGE	0x7013	/* an entry of the page shown */
#define NC_TOUR_BACK	0x7014	/* back in the tournament after a fight: won or not, the gallery's number */

/* the menus' sounds (Sound_Heart_SYSTEM's) */
#define NET_SE_CURSOR	0x90	/* the cursor moved */
#define NET_SE_DECIDE	0x92	/* a choice made */
#define NET_SE_CANCEL	0x93	/* cancelled, or refused */

/* tk_lever_ck's modes: the keys that move the choice, and whether it goes round from one end to the other */
#define SEL_UD		0	/* up and down, round */
#define SEL_LR		1	/* left and right, round */
#define SEL_UD_STOP	2	/* up and down, stopped at the ends */
#define SEL_LR_STOP	3	/* left and right, stopped */

/* the network game's menus and steps */
typedef struct NET_WORK {
	Uint8	r_no[8];	/* 000: the steps: [0] the network game's, [1] its mode's, then the steps within */
	Sint16	timer[8];	/* 008: the steps' timers, [0] the one used */
	Sint8	mes;		/* 018: the message shown before the network game ends */
	Uint8	unk_19;
} NET_WORK;
/* the four steps r_no[n] to r_no[n + 3] set as one word */
#define NET_R_NO_SET( n, l )	( *( Uint32 * )&dcon_tk_w.r_no[n] = ( l ) )

typedef struct NET_WIN {	/* the window's work */
	Uint8	unk_00[9];
	Uint8	open_flag;	/* 009: the window has opened and its answers are up (herecome_open) */
	Uint8	unk_0a[0x20 - 0x0a];
} NET_WIN;

/* the keyboard's last key */
typedef struct KEYBOARD {
	Uint8	now;		/* 000: the key down */
	Uint8	old;		/* 001: the key down the frame before */
	Uint8	key;		/* 002: its code, the frame it goes down */
	Uint8	shift;		/* 003: the shift keys held */
	Uint8	shift_old;	/* 004: those held the frame before */
	Uint8	shift_new;	/* 005: those pressed this frame */
} KEYBOARD;
/* its shift keys of either side (shinobi.h's) */
#define KB_CTRL		( PDD_KEY_CTRL_LCTRL | PDD_KEY_CTRL_RCTRL )
#define KB_SHIFT	( PDD_KEY_CTRL_LSHIFT | PDD_KEY_CTRL_RSHIFT )
#define KB_ALT		( PDD_KEY_CTRL_LALT | PDD_KEY_CTRL_RALT )

/* the codes of a Japanese keyboard's own keys, as the network's keyboard (net_kbd.c) reads them */
#define KB_DAKUTEN	0x2f	/* the '@' key: a kana's dakuten */
#define KB_HANDAKUTEN	0x30	/* the '[' key: its handakuten */
#define KB_ZENHAN	0x35	/* hankaku/zenkaku: half or full width */
#define KB_PAD_LAST	0x86	/* the number pad's last code */
#define KB_RO		0x87	/* the "ro" key, by the right Shift */
#define KB_KANA		0x88	/* katakana/hiragana */
#define KB_YEN		0x89	/* the yen key */
#define KB_HENKAN	0x8a	/* the kana converted to kanji */
#define KB_MUHENKAN	0x8b	/* the kana left unconverted */
#define KB_CODES	0x8c	/* the first code past the keyboard's keys */

/* a pad's buttons, each side's */
typedef struct NET_PAD {
	Uint16	on;		/* 000: held */
	Uint16	old;		/* 002: held the frame before */
	Uint16	trg;		/* 004: pressed this frame */
	Uint16	unk_06;
} NET_PAD;

/* one frame's keys of one side, as both sides keep them and as they are sent */
typedef struct NET_KEY {
	Uint16	sw;	/* 000: the keys, Psw[0].now as sent; taken into net_game_sw */
	Uint16	sw2;	/* 002: the copy's keys, Csw[0].now as sent; taken into net_game_sw2 */
	Uint8	pad;	/* 004: the pad's kind (pad_kind); 0x10, a word of the message is sent with them */
	Uint8	flag;	/* 005: the side's com_load_flag: 1 while it may keep the other waiting longer */
	Uint16	no;	/* 006: the frame's number, 0 to 63 */
} NET_KEY;
#define NET_KEY_WORD	0x10	/* pad's bit: a word of the message comes with the keys */

/* six rows of 18 bytes, whose first 16 mess_setting copies */
typedef struct NET_ROW {
	Uint8	text[16];	/* 000: a text of sixteen letters, as net_six_texts' rows */
	Uint8	unk_10[2];	/* 010 */
} NET_ROW;

/* the console's network settings */
typedef struct NET_INFO {
	Sint32	unk_000[0xb4] ;	/* 0x2d0 bytes, copied whole */
} NET_INFO;

/* a player's place in the tournament's draw: eight to a block */
typedef struct NET_ENTRY {
	Uint8	unk_00;
	Uint8	block;		/* 001: the block, from 1 */
	Uint8	place;		/* 002: the place in the block, from 1 */
	Uint8	round;		/* 003: the round reached, 1 to 3 */
	Uint8	win;		/* 004: the wins in the part of the draw it is on, the lines lit to it (0 to 3) */
	Uint8	out;		/* 005: the player is out (tk_lose_mv) */
	char	id[8];		/* 006: the player's ID, six letters */
	char	handle[0x20 - 0x0e];	/* 00e: the player's handle name */
} NET_ENTRY;

/* the player's details, sent to the server */
typedef struct NET_USER {
	char	tel[0x80];	/* 000: the phone number the calls are billed to, eleven figures at most */
	char	tel2[0x80];	/* 080: a second phone number, eleven figures at most (0x6134) */
	char	mail[0x80];	/* 100: the mail address */
	char	name[0x40];	/* 180: the player's name */
	char	note[0x40];	/* 1c0: the second page's first entry, any text of 32 letters, not asked for (0x6138) */
	char	zip_code[0x0a];	/* 200: the postal code, seven figures */
	char	address[0x80];	/* 20a */
	Sint8	age;		/* 28a: the player's age, two figures */
	Uint8	no_want;	/* 28b: 1 if "not wanted" is chosen (dummy_d_mail_no), sent inverted (0x6137) */
} NET_USER;

/* a room of the server's list, ten to a page */
typedef struct NET_ROOM {
	Uint16	no;		/* 000: its number */
	Uint16	people;		/* 002: the players in it, shown beside its name */
	Uint8	state;		/* 004: 3 open (shown as a circle), else full (a cross); 4 and 7 are entered at once */
	Uint8	unk_05;
	Uint8	known;		/* 006: what the server has sent of it: 1 people, 2 state, 4 its name (Acc_RoomTitle to 6404) */
	Uint8	unk_07;
	char	name[0x48 - 0x08];	/* 008 */
} NET_ROOM;

/* the fight asked for of the server */
typedef struct NET_REQ {
	Uint16	game;		/* 000: the server's game, always 1 (as the players of game 1 are asked for, 0x6205) */
	Uint16	req_kind;	/* 002: its kind */
	Uint16	room;		/* 004: its room's number */
	Uint8	find_ans;	/* 006: the answer to a player asked for by ID (0x6703): 0 found */
	char	place[0x88 - 0x07];	/* 007: the name of where the player asked for is (message 115) */
} NET_REQ;

/* the two lists the server sends a page at a time */
typedef struct NET_LISTS {
	Uint32	total1;		/* 000: the first's size, as the server gives it */
	Sint16	pages1;		/* 004: the first's pages */
	Uint8	unk_06[2];
	Uint8	*list1;		/* 008: the first */
	Uint32	total2;		/* 00c: the second's */
	Sint16	pages2;		/* 010: the second's pages */
	Uint8	unk_12[2];
	Uint8	*list2;		/* 014: the second */
	Uint32	size1;		/* 018: the first's size so far */
	Uint32	size2;		/* 01c: the second's size so far */
} NET_LISTS;

typedef struct NET_BUF {
	Uint8	list1[0x900];	/* 000: the first list */
	Uint8	list2[0x300];	/* 900: the second */
	char	text[0x300];	/* c00: a text with tags */
	Uint8	text_head[0x100];	/* f00: a head for the text's pages, cleared with the lists and copied to page_head */
	char	page_text[2][0x300];	/* 1000: the text's pages, a colour before each letter */
	Uint8	page_head[2][0x100];	/* 1600: each page's head: [1] how it is shown, [3] its speed */
	Uint8	page_frames[2][4];	/* 1800: each page's frames shown */
} NET_BUF;

/* the work of the routines that read and save the network's files on the memory card */
typedef struct NET_FILE {
	Sint16	timer;		/* 000: frames before the next step */
	Uint8	routine_0;	/* 002: the step */
	Uint8	routine_1;	/* 003: the step within it */
	Uint8	routine_2;	/* 004: the step within that */
	Uint8	routine_3;	/* 005: the step within that one */
	Uint8	mode;		/* 006: how the caller wants it: the help 1 in a game, the user edit 0 or 1 by its menu, saving 0 for the .SYS file */
	Uint8	list_no;	/* 007: the second choice: the page shown (user edit, news, ranking), the help's topic, the phone screen's line */
	Uint8	sel_no;		/* 008: the entry chosen */
	Uint8	ans_no;		/* 009: the answer chosen, the entry's or -1's */
	Uint8	outside_ans;	/* 00a: the phone screen's second line, an outside line dialled first: 0 yes, 1 no (net_outside_flag inverted) */
	Uint8	yes_no;		/* 00b: yes or no, asked */
	Uint8	mes_no;		/* 00c: the message its works show */
	Uint8	disp_page;	/* 00d: the page its works show */
	Uint8	disp_kind;	/* 00e: what its works show: the topics, a topic, the server's, the question */
	Uint8	unk_0f[0x11 - 0x0f];
	Uint8	file_err;	/* 011: 1 if the server answered the file asked for, or a block of it, with an error */
	Uint8	unk_12[0x34 - 0x12];
} NET_FILE;

#endif

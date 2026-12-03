/* The network game's global work: its steps, the line, both sides' keys, the server's pages, the
   entries, the rooms and the rivals, as most of the network's modules share it. A file of data
   alone, linked after net_tex: net_tex's own B ends with tex_src_ofs, read by it alone, and
   opening's starts after this. */
#include "net.h"

NET_WORK dcon_tk_w ;
static Uint8 unk_8C269986[2] ;	/* unused */
NET_WIN dcon_free_w ;
KEYBOARD net_kbd ;
Uint8 net_mes_state ;
Uint8 net_kbd_open ;	/* the keyboard is open */
Uint8 bg_set_flag ;	/* the background is up */
Sint8 net_bgm_on ;	/* the network game's music is playing */
static Uint8 unk_8C2699B2[10] ;	/* unused */
NET_PAD net_pad[2] ;	/* each side's pad's keys */
static Uint8 unk_8C2699CC[20] ;	/* unused */
Uint16 net_mes_recv[10] ;	/* the message received */
Uint16 net_mes_send[10] ;	/* the message sent */
static Uint8 unk_8C269A08[16] ;	/* unused */
SW_WORK net_game_sw[2] ;	/* each side's keys in the network game */
SW_WORK net_game_sw2[2] ;	/* and their second set */
NET_KEY net_key_buf[2][64] ;	/* each side's keys of the last 64 frames */
Uint16 net_frame ;	/* the frame both sides play */
Uint16 net_frame_recv[2] ;	/* each side's next frame received */
Uint8 net_key_wait_cnt ;
Uint8 net_key_waiting ;
Sint16 net_wait_timer ;
Sint8 net_outside_flag ;	/* an outside line is dialled first */
char net_outside_no[5] ;	/* its number */
Sint8 net_dial_type ;	/* the dial type: 0 tone, 1 pulse */
Sint8 net_redial_cnt ;	/* the redials left */
Uint8 net_line_up ;	/* the line is open */
static Uint8 unk_8C269E7B ;	/* unused */
Uint8 net_line_lost ;	/* the line was lost */
Uint8 COM_R_No_0 ;	/* the connection's step */
Uint8 COM_R_No_1 ;	/* the step within it */
Uint8 COM_R_No_2 ;
Uint8 COM_R_No_3 ;
Uint8 COM_R_No_4 ;
Uint8 COM_R_No_5 ;
Uint8 net_redial_step ;	/* the redial's step */
Uint8 net_close_step ;	/* the modem's closing step */
Uint8 net_close_ck_step ;
Uint8 net_line_close_step ;	/* the line's closing step */
Sint8 COM_RET ;	/* how the connection went: below 0 why it failed */
Sint8 net_start_step ;	/* the start's step: 5 both sides ready */
Uint8 net_login_kind ;
Sint16 Vs_Cnt_0 ;	/* the end's timer */
Sint16 net_dial_left ;	/* the dials left */
Sint16 net_ppp_retry ;
Sint16 net_timer2 ;
Sint16 net_step_timer ;	/* the step's timer */
Sint16 unk_8C269E94 ;
Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
Sint8 net_dial_mode ;	/* 1 this side dials, 2 it answers */
static Uint8 unk_8C269E98[2] ;	/* unused */
Sint8 net_exit_step ;	/* the step of the network game's closing */
Uint8 net_exit_flag ;	/* set while the network game closes: no reset */
Sint32 net_hn ;	/* the network's handle */
Uint8 tsgModemFound ;	/* the modem is open */
Uint8 net_connected ;	/* a call is connected */
Uint8 net_mes_recv_len ;
Sint8 net_first_side ;	/* this side is the first */
Uint8 net_pad_kind[2] ;	/* each side's pad's kind */
Uint8 net_my_pad_kind ;	/* this side's pad's kind */
Uint8 net_side_flag[2] ;
char net_dial_no[128] ;	/* the number dialled */
char *net_script_p ;	/* where the modem's set-up script has been read to */
char net_cmd_echo[64] ;	/* the last command sent, as the modem echoes it */
char net_rx_part[64] ;	/* the bytes read from the modem, not yet a line */
Sint8 net_rx_part_len ;	/* the bytes in net_rx_part */
char net_rx_line[64] ;	/* the line received */
Uint8 net_rx_line_len ;	/* its length */
char *net_mdm_scripts[3] ;	/* the modem's set-up strings */
Uint8 net_mdm_kind ;
Uint16 *net_word_send_p ;	/* the words to send with the keys */
Uint16 *net_word_recv_p ;	/* where the words received go */
Uint8 net_word_left ;	/* the bytes left to send */
Uint8 net_no_outside ;	/* the outside line's number is not dialled */
char net_rx_buf[256] ;	/* the bytes read from the modem */
char *net_rx_p ;	/* the next of them */
Uint8 net_answered ;	/* the call was answered */
Uint16 net_ping_time[8] ;
Uint8 net_ping_cnt ;	/* the PINGs made */
Sint8 net_cont_cur[2] ;	/* each side's cursor after the game: 0 play again, 1 end */
Sint8 net_cont_ans[2] ;	/* each side's choice: 1 play again, 2 end */
Sint16 net_cont_timer ;	/* the frames left to choose */
Uint8 unk_8C26A12E ;
Sint32 net_info_ret ;	/* what reading the settings gave: 0 read, -3 none */
NET_INFO net_info ;
NET_INFO *net_info_p ;
Uint8 MAX_REBATTLE ;	/* the games played before the match ends */
Sint8 net_cursor ;	/* the choice under the cursor */
Sint8 net_panel_sel ;	/* the panel's choice */
Uint8 Shot_ptr ;
Sint8 Play_Junle ;	/* the choice sent */
Uint8 unk_8C26A40D ;
Uint16 net_total_games ;	/* the totals kept */
Uint16 net_total_win ;	/* the totals kept */
Uint16 net_total_lose ;	/* the totals kept */
Uint16 net_total_draw ;	/* the totals kept */
Uint8 net_my_rank_old ;
Sint8 Hear_Come_Enable ;
Uint8 net_entry_ans ;
Uint8 Tournament_status ;	/* the entry's state */
Uint8 Tr_matching_chat ;
static Uint8 unk_8C26A41B ;	/* unused */
Uint8 Tour_exit_flag ;
Uint8 net_draw_on ;
Uint16 TOURNAMENT_NUMBER ;	/* the server's word with the gallery (0x7011), sent back after a fight (0x7014) */
Uint16 rest_entry_time ;
Sint8 net_sec_frames ;
char net_lobby_mes[128] ;
char net_tour_text[128] ;
char net_entry_text[128] ;
char net_draw_buf[128] ;
Uint8 net_entry_now ;
Uint8 ENTRY_MAX ;	/* the entries */
Uint8 DispBlockNumber ;
Uint8 DispBlockLevel ;
Uint8 net_draw_place_cnt ;
static Uint8 unk_8C26A628[2] ;	/* unused */
Sint8 net_entry_last_page ;
Sint8 net_entry_page ;
Uint8 FirstEntryNo ;
Uint8 net_entry_got ;
NET_ENTRY net_my_entry ;	/* our own entry */
NET_ENTRY net_entry_list[10] ;
NET_ENTRY net_tour_entry[16][8] ;	/* the tournament's entries */
NET_ENTRY net_draw_round_2[2][8] ;
NET_ENTRY net_draw_round_3[1][8] ;
NET_ENTRY net_tour_top[2] ;	/* its winner and runner-up */
NET_ENTRY *net_draw_page_p ;	/* the draw's page shown */
int net_sock ;	/* the socket to the game's server */
static Uint8 unk_8C26BAD8[128] ;	/* unused */
NET_USER user_prof ;	/* the player's details */
char net_my_id[8] ;	/* the player's own name */
char net_my_handle[18] ;
char net_fight_time[14] ;
char net_my_data[640] ;
Uint16 BATTLE_CNT ;	/* the games played */
Uint16 net_win_cnt ;	/* won, lost and drawn */
Uint16 net_lose_cnt ;	/* won, lost and drawn */
Uint16 net_draw_cnt ;	/* won, lost and drawn */
Uint32 USER_MONEY ;	/* the player's money */
Uint8 USER_RANK ;	/* and rank */
Uint32 net_my_place ;	/* the player's place in the ranking */
Uint32 net_ranked_cnt ;	/* the players ranked */
Uint16 net_my_win ;
Uint16 net_my_lose ;
Uint16 net_my_draw ;
Uint16 net_my_void ;
Uint16 net_my_games ;
Uint32 net_my_pts ;
Uint32 unk_8C26C0B4 ;
char net_riv_id[8] ;	/* the other side's player */
char net_riv_handle[18] ;
char net_riv_mes[128] ;	/* and its message */
Uint16 net_riv_rank ;	/* and rank */
Uint16 net_riv_win ;
Uint16 net_riv_lose ;
Uint16 net_riv_draw ;
Uint16 net_riv_void ;
char net_riv_data[640] ;
char net_caller_id[8] ;
char net_caller_handle[18] ;
char net_caller_mes[128] ;
Uint8 net_caller_col1 ;
Uint8 net_caller_col2 ;
Uint8 net_caller_col3 ;
Uint8 net_caller_col0 ;
char net_kbd_text[128] ;
Sint16 CHAT_LOG_VIEW ;	/* the help shown: the chat is scrolled by hand */
Uint8 net_srv_mes_flag ;	/* the server has a message */
char net_srv_title[18] ;
char net_srv_mes[128] ;
static Uint8 unk_8C26C58F[5] ;	/* unused */
Uint16 net_room_people[10] ;
Uint16 LOBBY_JOIN[10] ;	/* [0] the people in the tournament's lobby */
Sint8 SearchErrorNo ;	/* the server's answer */
char net_target_id[8] ;	/* the player's name */
char net_my_mes[128] ;	/* the player's message */
Uint8 VS_USER_FAIL ;
Sint8 NET_FLAG ;
NET_ROOM RoomInfo[10] ;
Sint8 net_room_last_page ;	/* the last page */
Sint8 net_room_page ;	/* the page shown */
Sint8 net_room_first ;	/* the first room shown */
Sint8 net_room_known ;	/* the rooms known on the page */
Sint8 RoomErrorFlag ;
Sint8 net_room_sel ;	/* the room chosen, on the page */
Sint16 net_room_cnt ;	/* the rooms */
Sint32 net_cancel_hold ;	/* the frames the cancel button has been held */
static Uint8 unk_8C26C924 ;	/* unused */
Uint8 unk_8C26C925 ;
static Uint8 unk_8C26C926[26] ;	/* unused */
char net_rules[250] ;
Sint32 unk_8C26CA3C ;
Sint8 net_menu3_state ;
Uint8 net_menu3_ok ;
Sint16 net_menu3_ans ;	/* the choice made on the menu of three, from 1 */
NET_REC net_rival_rec[50] ;	/* the rivals met */
NET_ROW unk_8C26D084[6] ;
NET_ROW unk_8C26D0F0[6] ;
char net_six_texts[6][18] ;	/* the texts typed */
static Uint8 unk_8C26D1C8[108] ;	/* unused */
Uint8 net_frames_flag ;
Sint32 isp_connect_timer ;	/* the frames connected */
Sint16 net_alive_timer ;
Uint16 net_cmd_seen ;
Sint32 net_idle_timer ;
Sint16 net_srv_end ;
Sint32 net_call ;	/* a fight's call: 1 made, 2 answered */
Sint8 net_call_step ;	/* its step */
Sint8 net_call_step2 ;
Uint8 unk_8C26D24E ;
Uint8 unk_8C26D24F ;
Sint8 net_win_ans ;	/* the answer chosen */
Sint8 net_call_ans ;
Sint16 net_call_wait ;
Sint16 net_call_timer ;
Uint8 net_win_shut ;
Uint8 net_win_keys_on ;
Uint8 net_win_decided ;
NET_REQ Site_info ;
Sint8 net_list_step ;
Uint8 unk_8C26D2E3 ;
Uint8 unk_8C26D2E4 ;
static Uint8 unk_8C26D2E5 ;	/* unused */
Uint8 net_banner_page ;	/* the page shown */
Uint8 net_banner_pages ;	/* the pages made, a bit each */
Uint8 FONT_MOVE_END ;	/* its text has ended: 1, 0xff to shut it */
NET_LISTS NetPub ;
NET_BUF *net_buf ;	/* the lists' buffer */
Sint8 net_stop_sel ;
Uint8 net_choice_done ;
static Uint8 unk_8C26D312 ;	/* unused */
Sint8 lobby_cursor[3] ;
Uint16 net_req_cnt ;
Uint8 net_news_err ;
char net_news_title[64] ;	/* the news's title */
char warning_message[768] ;	/* the server's news */
Sint16 net_news_sec ;	/* the seconds the news is shown */
Sint8 net_news_frames ;	/* the frames of a second */
static Uint8 unk_8C26D65D[3] ;	/* unused */
NET_FILE network_work ;
static Uint8 unk_8C26D694[12] ;	/* unused */
char net_handle_buf[18] ;
char net_entry_id[3][8] ;	/* the entries' names, from the memory card */
char tmp_user_handle[3][18] ;
Uint8 net_entry_id_cnt ;
Uint8 net_entry_used ;	/* the entry used */
Uint8 net_news_kinds ;	/* the news kept */
Uint8 net_news_kind_no ;
Uint8 unk_8C26D704 ;
char net_news_kind_name[4][64] ;	/* their names */
char net_news_kind_mes[4][768] ;	/* their messages */
static Uint8 unk_8C26E405[27] ;	/* unused */
Uint8 *download_ptr ;	/* the file's bytes, as they are checked or sent */
Uint8 net_file_cnt ;	/* the files to take */
char net_file_line[3][768] ;	/* their lines */
char net_file_name[3][128] ;
Uint16 net_file_blocks ;	/* the file's whole blocks */
Uint32 net_file_size ;	/* the file's size */
Uint32 net_file_sum ;	/* its sum */
Uint16 net_file_sent ;	/* the blocks sent */
Uint8 net_echo_b1 ;	/* the server's checks, sent back as they came (0x6845, 0x6865) */
Uint8 net_echo_b2 ;
Uint16 net_echo_w ;
char net_echo_str[128] ;
Uint8 net_rank_cnt ;	/* the rankings */
Uint8 net_rank_no ;	/* the one asked for */
char net_rank_name[10][64] ;	/* their names */
Uint16 net_rank_players ;	/* the players ranked */
char net_rank_page[5][768] ;	/* a page's ranked players */
Uint16 net_rank_req_page ;	/* the page asked for */
Uint16 net_rank_last_page ;	/* the last page */
Uint32 net_rank_my_place ;	/* the player's place, and the players */
Uint32 net_rank_ranked ;	/* the player's place, and the players */
Uint8 net_rec_rank ;
Uint16 net_rec_win ;
Uint16 net_rec_lose ;
Uint16 net_rec_draw ;
Uint16 net_rec_void ;
Uint16 net_rec_games ;
Uint32 net_rec_pts ;
Uint32 unk_8C2700D8 ;
Uint8 net_news_got ;	/* the news taken */
char net_srv_lines[2][64] ;
char net_list_title[768] ;	/* the list's title */
Uint8 net_list_pages ;	/* the list's pages */
Uint8 net_news_cnt ;	/* the news listed */
Uint8 net_news_no[5] ;	/* their numbers */
char net_news_titles[5][128] ;	/* their titles */
char net_news_texts[5][768] ;
static Uint8 unk_8C2715E4 ;	/* unused */
Uint8 reguration_read_num ;	/* the server's topics, taken so far */
char net_topic_ver[8] ;	/* the topics' version (0x6820), sent back once they are shown (0x6823) */
char net_topic_seen[8] ;	/* the version the player saw last: the topics are shown when it differs */
char net_topic_title[10][128] ;	/* their titles */
char net_topic_text[10][768] ;	/* their texts */
Uint8 net_topic_new ;	/* the server's topics are newer than the ones seen */
char anser_string[768] ;
Uint8 net_call_kind ;
Uint8 net_mdm_loaded ;	/* the modem's settings were read from the memory card */
Uint8 net_sys_port ;	/* the port and the place of the system file */
Uint8 net_sys_slot ;	/* the port and the place of the system file */
Uint8 net_disp_set ;	/* set when a step chose this frame's drawing */
Uint8 net_wk_moved ;	/* set when a step moved the works itself */
Uint8 net_card_busy ;
Sint16 unk_8C273BFE ;
Sint16 unk_8C273C00 ;
Sint16 net_kbd_on ;
char net_ver_buf[8] ;	/* a version: sys_version from nwInit_WorkReset, sent with 0x6861, then the one the server answers with */
Uint8 dialog_signal ;

/* The network's window of yes or no: the window opened and shut, its message, and the cursor on
   its answers. */
#include "dc.h"
#include "net_wk.h"
#include "font.h"

extern void tk_eff_dummy( PLAYER_WORK *w ) ;
extern void tk_eff_change2( PLAYER_WORK *w, Sint16 no ) ;
extern void tk_eff_release( PLAYER_WORK *w ) ;
extern void netInit_Cursor( PLAYER_WORK *w ) ;
extern void tk_bright_sub( PLAYER_WORK *w ) ;
extern Sint8 tk_kettei_sub( PLAYER_WORK *w ) ;
extern PLAYER_WORK *tk_eff_set2( Sint16 no, void ( *func )( PLAYER_WORK *w ) ) ;
extern Sint16 tk_sw_on_ck( int key ) ;
extern unsigned long strlen( const char *s ) ;
extern char *strncpy( char *s1, const char *s2, unsigned long n ) ;
extern void *memset( void *s, int c, unsigned long n ) ;
extern Sint32 tk_lever_ck4( Sint8 *p, Uint8 max, Uint8 mode, Sint8 *shut ) ;
extern void tk_bg_set( void ) ;
extern void Dcon_Work_Init( void ) ;
extern void Sound_Heart_SYSTEM( int side, int no ) ;
extern void net_time_disp( void ) ;
extern void screen_init( void ) ;
extern void win_spr_put( Sint32 no, NLVERTEX01 *vt ) ;
extern void nwDispStr_Html( Float x, Float y, Float z, char *str ) ;
extern char *strcpy( char *s1, const char *s2 ) ;
extern void *memcpy( void *s1, const void *s2, unsigned long n ) ;
extern int sprintf( char *s, const char *format, ... ) ;

typedef struct NET_TEXT {	/* a page's text shown, in a work's ef_w */
	char	*str ;		/* the letter it is up to */
} NET_TEXT ;
#define NET_TEXT_WK( w )	( ( NET_TEXT * )&( w )->ef_w )

typedef struct NET_MSGW {	/* a message window, from its work's ef_w */
	NET_REC	*rec ;		/* the rival its message names */
} NET_MSGW ;
#define NET_MSGW_WK( w )	( ( NET_MSGW * )&( w )->ef_w )

typedef struct NET_PICT {	/* a message window's picture, from its work's ef_w */
	Uint8	*no ;		/* the picture's place */
} NET_PICT ;
#define NET_PICT_WK( w )	( ( NET_PICT * )&( w )->ef_w )

typedef struct NET_MES_NUM {	/* a message window's numbers for its message, from its work's range_u */
	Uint8	num[3] ;
} NET_MES_NUM ;
#define NET_MES_NUM_WK( w )	( ( NET_MES_NUM * )&( w )->range_u )

typedef struct NET_MSG {	/* a line of a network message */
	Uint16	col ;		/* its font colour */
	Float	x, y ;
	char	*str ;
	Sint16	end ;		/* 1 on its last line; 2 on a line drawn by hand */
} NET_MSG ;

extern NET_WIN dcon_free_w ;
extern char net_riv_handle[] ;	/* the window's title */
extern char net_riv_mes[128] ;	/* and its message */
extern Sint8 HC_cursor ;	/* the answer chosen */
extern Uint8 HC_ng_flag, HC_input_ok, HC_input_signal ;
extern char net_srv_title[] ;	/* the server's title */
extern char net_srv_mes[] ;	/* and its message */
extern Uint8 manager_message_flag ;	/* the server has a message */
extern Sint32 VS_SEARCH_FLAG ;	/* a fight's call: 1 made, 2 answered */
extern Uint8 dialog_act, kbd_act_flag ;
Sint8 net_mes_ans ;
extern Sint8 TASK_ACT_FLAG ;
extern Sint16 ROOM_EXIT_FLAG ;	/* the choice made on the menu of three, from 1 */
extern NET_BUF *NET_PUB_PTR ;	/* the lists' buffer */
extern Uint8 PUB_CURRENT_NO ;	/* the page shown */
extern Uint8 PUB_DATA_OK ;	/* it is shown */
extern Uint8 FONT_MOVE_END ;	/* its text has ended: 1, 0xff to shut it */
extern Uint8 cm_col_tbl[] ;	/* the font's colour for each of the text's */
extern Uint8 COM_R_No_1 ;	/* the screen the menus are called from */
extern Uint8 dialog_signal ;
static Sint16 nfc_blink ;	/* a blink's timer */
extern char net_my_id[8] ;
extern char SEARCH_ID[8] ;
extern char net_riv_id[] ;	/* the rival's name */
extern char net_tour_text[128] ;
extern NET_ENTRY net_tour_entry[16][8] ;	/* the tournament's entries */
extern NET_ENTRY net_tour_top[2] ;	/* its winner and runner-up */
extern Uint8 net_sys_port, net_sys_slot ;	/* the port and the place of the system file */

void cm_1line_font( PLAYER_WORK *w ) ;
void font_disp_type0( PLAYER_WORK *w ) ;
void font_disp_type1( PLAYER_WORK *w ) ;
void cm_1line_icon( PLAYER_WORK *w ) ;
Sint32 icon_disp_type1( PLAYER_WORK *w ) ;
void cm_1line_kabe( PLAYER_WORK *w ) ;
void tk_dialog_mv00( PLAYER_WORK *w ) ;
void tk_dialog_mv02( PLAYER_WORK *w ) ;
void tk_dialog_mv01( PLAYER_WORK *w ) ;
void tk_dialog_mv03( PLAYER_WORK *w ) ;
void tk_dialog_mv04( PLAYER_WORK *w ) ;

static const Uint8 mask_type_tbl[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0 } ;
const Sint8 net_menu3_shut[4][3] = {	/* the choices shut on the menu of three, by its kind */
	{ 0, 0, 0 }, { 0, -1, 0 }, { -1, 0, 0 }, { -1, -1, 0 },
} ;
const Sint8 net_menu3_first[4] = { 0, 0, 1, 2 } ;	/* and the first open */


static NET_MSG dialog_str00[] = {	/* message 1 */
	{ 3, 224.0f, 108.0f, "課金対象電話番号", 0 },
	{ 3, 296.0f, 156.0f, "氏名", 0 },
	{ 3, 296.0f, 204.0f, "年令", 0 },
	{ 3, 272.0f, 252.0f, "郵便番号", 0 },
	{ 3, 296.0f, 300.0f, "住所", 0 },
	{ 0, 200.0f, 348.0f, "は必ず入力して下さい", 1 },
} ;
static NET_MSG dialog_str01[] = {	/* message 2 */
	{ 0, 116.0f, 180.0f, "この内容で登録してよろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str02[] = {	/* message 3 */
	{ 0, 164.0f, 156.0f, "電話番号が正しくありません", 0 },
	{ 0, 164.0f, 276.0f, "お使いの電話番号を確認して", 0 },
	{ 0, 188.0f, 300.0f, "もう一度入力して下さい", 1 },
} ;
static NET_MSG dialog_str03[] = {	/* message 4 */
	{ 0, 116.0f, 180.0f, "ダウンロードしてもよろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str04[] = {	/* message 5 */
	{ 0, 212.0f, 132.0f, "使用している本体が", 0 },
	{ 0, 164.0f, 180.0f, "登録時のものではありません", 0 },
	{ 0, 164.0f, 276.0f, "新たに登録しなおして下さい", 1 },
} ;
static NET_MSG dialog_str05[] = {	/* message 6 */
	{ 0, 212.0f, 204.0f, "ダウンロード中です", 1 },
} ;
static NET_MSG dialog_str06[] = {	/* message 7 */
	{ 0, 212.0f, 228.0f, "接続に失敗しました", 1 },
} ;
static NET_MSG dialog_str07[] = {	/* message 8 */
	{ 0, 200.0f, 108.0f, "接続できませんでした", 0 },
	{ 0, 200.0f, 156.0f, "モジュラーケーブルが", 0 },
	{ 0, 188.0f, 180.0f, "本体につながっているか", 0 },
	{ 0, 104.0f, 204.0f, "モデムの設定が正しいか確認して下さい", 0 },
	{ 0, 140.0f, 276.0f, "正しい設定であるにもかかわらず", 0 },
	{ 0, 224.0f, 300.0f, "反応がない場合は", 0 },
	{ 0, 116.0f, 324.0f, "カプコンユーザーサポートセンターに", 0 },
	{ 0, 212.0f, 348.0f, "お問い合わせ下さい", 1 },
} ;
static NET_MSG dialog_str08[] = {	/* message 9 */
	{ 0, 164.0f, 228.0f, "ダウンロードが失敗しました", 1 },
} ;
static NET_MSG dialog_str09[] = {	/* message 10 */
	{ 0, 260.0f, 156.0f, "話し中です", 0 },
	{ 0, 164.0f, 252.0f, "しばらく時間をおいて下さい", 0 },
	{ 0, 188.0f, 300.0f, "モデムの設定が正しいか", 0 },
	{ 0, 236.0f, 324.0f, "確認して下さい", 1 },
} ;
static NET_MSG dialog_str10[] = {	/* message 11 */
	{ 0, 152.0f, 156.0f, "システムデータが複数あります", 0 },
	{ 0, 128.0f, 204.0f, "どのポートのデータを使用しますか？", 0 },
	{ 0, 284.0f, 290.0f, "Ａ－１", 0 },
	{ 0, 284.0f, 324.0f, "Ａ－２", 1 },
} ;
static NET_MSG dialog_str11[] = {	/* message 12 */
	{ 0, 140.0f, 132.0f, "ただいま対戦相手を捜しています", 0 },
	{ 0, 200.0f, 204.0f, "しばらくお待ち下さい", 1 },
} ;
static NET_MSG dialog_str12[] = {	/* message 13 */
	{ 0, 164.0f, 228.0f, "ダウンロードが終了しました", 1 },
} ;
static NET_MSG dialog_str13[] = {	/* message 14 */
	{ 0, 212.0f, 228.0f, "対戦を断られました", 1 },
} ;
static NET_MSG dialog_str14[] = {	/* message 15 */
	{ 0, 104.0f, 156.0f, "適当な対戦相手が見つかりませんでした", 0 },
	{ 0, 128.0f, 228.0f, "対戦ジャンルや選択方法を変えるか", 0 },
	{ 0, 116.0f, 300.0f, "しばらくしてから再度ためして下さい", 1 },
} ;
static NET_MSG dialog_str15[] = {	/* message 16 */
	{ 0, 176.0f, 324.0f, "ＫＤＤＩ回線で接続中です", 0 },
	{ 0, 200.0f, 372.0f, "しばらくお待ち下さい", 0 },
	{ 2, 104.0f, 420.0f, "対戦中は電源を切ったりしないで下さい", 1 },
} ;
static NET_MSG dialog_str16[] = {	/* message 17 */
	{ 0, 128.0f, 180.0f, "回線が不安定なため切断されました", 0 },
	{ 4, 188.0f, 252.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str17[] = {	/* message 18 */
	{ 0, 116.0f, 228.0f, "ハンドルネームが入力されていません", 1 },
} ;
static NET_MSG dialog_str18[] = {	/* message 19 */
	{ 0, 116.0f, 180.0f, "このハンドルネームで登録しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str20[] = {	/* message 21 */
	{ 0, 212.0f, 156.0f, "ＩＤ：", 0 },
	{ 0, 236.0f, 300.0f, "を登録しました", 1 },
	{ 4, 212.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str21[] = {	/* message 22 */
	{ 0, 212.0f, 132.0f, "ＩＤ：", 0 },
	{ 0, 188.0f, 228.0f, "を登録できませんでした", 0 },
	{ 0, 152.0f, 300.0f, "これ以上ＩＤを登録できません", 0 },
	{ 0, 152.0f, 324.0f, "ＩＤの編集をおこなって下さい", 1 },
	{ 4, 212.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str22[] = {	/* message 23 */
	{ 0, 212.0f, 132.0f, "登録が完了しました", 0 },
	{ 0, 188.0f, 204.0f, "あなたのカプコンＩＤは", 0 },
	{ 0, 296.0f, 300.0f, "です", 1 },
	{ 4, 248.0f, 252.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str23[] = {	/* message 24 */
	{ 0, 164.0f, 252.0f, "マルチマッチングサーバーに", 0 },
	{ 0, 260.0f, 276.0f, "接続中です", 1 },
	{ 4, 128.0f, 324.0f, "スタートボタンを１秒間以上押すと", 0 },
	{ 4, 224.0f, 348.0f, "キャンセルします", 1 },
} ;
static NET_MSG dialog_str24[] = {	/* message 25 */
	{ 0, 164.0f, 156.0f, "最新の通信ゲーム利用規約に", 0 },
	{ 0, 236.0f, 204.0f, "同意しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str25[] = {	/* message 26 */
	{ 0, 164.0f, 228.0f, "は現在、通信対戦サーバーに", 0 },
	{ 0, 152.0f, 300.0f, "接続していないか、対戦中です", 1 },
} ;
static NET_MSG dialog_str26[] = {	/* message 27 */
	{ 0, 152.0f, 108.0f, "接続中は通信料金がかかります", 0 },
	{ 0, 116.0f, 132.0f, "マルチマッチングサーバーに接続中は", 0 },
	{ 2, 140.0f, 156.0f, "３分１０円の接続料がかかります", 0 },
	{ 0, 260.0f, 180.0f, "対戦時には", 0 },
	{ 2, 140.0f, 204.0f, "１分１３円の接続料がかかります", 0 },
	{ 0, 164.0f, 228.0f, "マルチマッチングサーバーに", 0 },
	{ 0, 236.0f, 252.0f, "接続しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str27[] = {	/* message 28 */
	{ 0, 308.0f, 84.0f, "", 1 },
} ;
static NET_MSG dialog_str28[] = {	/* message 29 */
	{ 0, 140.0f, 156.0f, "メモリーカードをチェック中です", 0 },
	{ 0, 140.0f, 276.0f, "電源を切ったりメモリーカードを", 0 },
	{ 0, 188.0f, 300.0f, "抜いたりしないで下さい", 1 },
} ;
static NET_MSG dialog_str29[] = {	/* message 30 */
	{ 0, 152.0f, 228.0f, "正しくロードできませんでした", 1 },
} ;
static NET_MSG dialog_str30[] = {	/* message 31 */
	{ 0, 248.0f, 156.0f, "ご案内送る？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str31[] = {	/* message 32 */
	{ 0, 212.0f, 132.0f, "ＩＤ：", 0 },
	{ 0, 188.0f, 228.0f, "のＩＤを登録しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 212.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str32[] = {	/* message 33 */
	{ 0, 224.0f, 156.0f, "ゲームに戻ります", 0 },
	{ 0, 128.0f, 204.0f, "回線を切断してもよろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str33[] = {	/* message 34 */
	{ 0, 140.0f, 156.0f, "メモリーカードをチェック中です", 0 },
	{ 0, 140.0f, 276.0f, "電源を切ったりメモリーカードを", 0 },
	{ 0, 188.0f, 300.0f, "抜いたりしないで下さい", 1 },
} ;
static NET_MSG dialog_str34[] = {	/* message 35 */
	{ 0, 152.0f, 156.0f, "正しくセーブできませんでした", 0 },
	{ 0, 164.0f, 276.0f, "登録済みのメモリーカードを", 0 },
	{ 0, 152.0f, 300.0f, "ポート　　　に接続して下さい", 1 },
	{ 4, 152.0f, 300.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str35[] = {	/* message 36 */
	{ 0, 152.0f, 228.0f, "カプコンサーバーと交信中です", 1 },
} ;
static NET_MSG dialog_str36[] = {	/* message 37 */
	{ 0, 188.0f, 156.0f, "モデムが見つかりません", 0 },
	{ 0, 188.0f, 276.0f, "モデムが外れていないか", 0 },
	{ 0, 236.0f, 300.0f, "確認して下さい", 1 },
} ;
static NET_MSG dialog_str37[] = {	/* message 38 */
	{ 0, 116.0f, 132.0f, "通信ゲーム利用規約に同意しない場合", 0 },
	{ 0, 116.0f, 180.0f, "通信対戦を利用する事ができませんが", 0 },
	{ 0, 200.0f, 228.0f, "よろしいでしょうか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str38[] = {	/* message 39 */
	{ 0, 104.0f, 84.0f, "本体に電話回線が接続されていることを", 0 },
	{ 0, 224.0f, 108.0f, "確認してください", 0 },
	{ 0, 128.0f, 132.0f, "電話回線契約者（ご家族の方等）の", 0 },
	{ 0, 200.0f, 156.0f, "承諾を得ていますか？", 0 },
	{ 0, 176.0f, 180.0f, "通信対戦をプレイするには", 0 },
	{ 0, 200.0f, 204.0f, "通信ゲーム利用規約に", 0 },
	{ 0, 188.0f, 228.0f, "同意する必要があります", 0 },
	{ 0, 104.0f, 252.0f, "通信ゲーム利用規約を確認しましたか？", 0 },
	{ 0, 272.0f, 290.0f, "同意する", 0 },
	{ 0, 260.0f, 324.0f, "同意しない", 1 },
} ;
static NET_MSG dialog_str39[] = {	/* message 40 */
	{ 0, 248.0f, 228.0f, "モデム認識中", 1 },
} ;
static NET_MSG dialog_str40[] = {	/* message 41 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 164.0f, 228.0f, "サーバーがメンテナンス中の", 0 },
	{ 0, 224.0f, 300.0f, "可能性もあります", 1 },
} ;
static NET_MSG dialog_str41[] = {	/* message 42 */
	{ 0, 164.0f, 156.0f, "一定時間入力が無かったため", 0 },
	{ 0, 212.0f, 204.0f, "回線を切断しました", 0 },
	{ 4, 188.0f, 276.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str42[] = {	/* message 43 */
	{ 0, 188.0f, 180.0f, "相手の反応がありません", 0 },
	{ 0, 116.0f, 252.0f, "何らかの原因で回線を切断されました", 1 },
} ;
static NET_MSG dialog_str43[] = {	/* message 44 */
	{ 0, 140.0f, 156.0f, "通信ゲームファイルが登録された", 0 },
	{ 0, 224.0f, 228.0f, "メモリーカードを", 0 },
	{ 0, 152.0f, 300.0f, "ポート　　　に接続して下さい", 1 },
	{ 4, 152.0f, 300.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str44[] = {	/* message 45 */
	{ 0, 236.0f, 156.0f, "ポート　　　に", 0 },
	{ 0, 176.0f, 228.0f, "９ブロック以上空きがある", 0 },
	{ 0, 140.0f, 300.0f, "メモリーカードを接続して下さい", 1 },
	{ 4, 236.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str45[] = {	/* message 46 */
	{ 0, 116.0f, 132.0f, "登録内容を変更してよろしいですか？", 0 },
	{ 0, 104.0f, 204.0f, "通信ゲームファイルは対応するゲームで", 0 },
	{ 0, 224.0f, 228.0f, "共通して使えます", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str46[] = {	/* message 47 */
	{ 0, 128.0f, 156.0f, "対応している接続機器（モデム）が", 0 },
	{ 0, 236.0f, 204.0f, "見つかりません", 0 },
	{ 0, 188.0f, 252.0f, "解説書に表記されている", 0 },
	{ 0, 200.0f, 300.0f, "モデムをご使用下さい", 1 },
} ;
static NET_MSG dialog_str47[] = {	/* message 48 */
	{ 0, 128.0f, 132.0f, "対応している接続機器（モデム）が", 0 },
	{ 0, 236.0f, 180.0f, "見つかりません", 0 },
	{ 0, 164.0f, 228.0f, "他のモデムを使用する場合は", 0 },
	{ 0, 164.0f, 276.0f, "１度本体の電源を切ってから", 0 },
	{ 0, 152.0f, 324.0f, "「通信対戦」を選択して下さい", 1 },
} ;
static NET_MSG dialog_str48[] = {	/* message 49 */
	{ 0, 200.0f, 132.0f, "通信ゲームファイルに", 0 },
	{ 0, 200.0f, 180.0f, "設定を保存しています", 0 },
	{ 0, 140.0f, 276.0f, "電源を切ったりメモリーカードを", 0 },
	{ 0, 188.0f, 300.0f, "抜いたりしないで下さい", 1 },
} ;
static NET_MSG dialog_str49[] = {	/* message 50 */
	{ 0, 236.0f, 228.0f, "セーブしました", 1 },
} ;
static NET_MSG dialog_str50[] = {	/* message 51 */
	{ 0, 236.0f, 204.0f, "ロードしました", 1 },
} ;
static NET_MSG dialog_str51[] = {	/* message 52 */
	{ 0, 284.0f, 228.0f, "移動中", 1 },
} ;
static NET_MSG dialog_str52[] = {	/* message 53 */
	{ 0, 188.0f, 228.0f, "対戦を申し込んでいます", 1 },
} ;
static NET_MSG dialog_str53[] = {	/* message 54 */
	{ 0, 212.0f, 228.0f, "接続を中断しました", 1 },
} ;
static NET_MSG dialog_str54[] = {	/* message 55 */
	{ 0, 128.0f, 108.0f, "通信ゲームファイルをロードします", 0 },
	{ 0, 152.0f, 156.0f, "ファイルをロードしない場合は", 0 },
	{ 0, 116.0f, 180.0f, "モデム設定や他プレイヤーのＩＤ等が", 0 },
	{ 0, 116.0f, 204.0f, "セーブできませんのでご注意ください", 0 },
	{ 0, 104.0f, 252.0f, "通信ゲームファイルをロードしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str55[] = {	/* message 56 */
	{ 4, 164.0f, 156.0f, "「通信対戦」モード終了まで", 0 },
	{ 4, 188.0f, 180.0f, "メモリーカードを絶対に", 0 },
	{ 4, 224.0f, 204.0f, "抜かないで下さい", 0 },
	{ 4, 188.0f, 276.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str56[] = {	/* message 57 */
	{ 0, 152.0f, 132.0f, "正しくロードできませんでした", 0 },
	{ 0, 176.0f, 204.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str57[] = {	/* message 58 */
	{ 0, 236.0f, 132.0f, "ポートＡ－１に", 0 },
	{ 0, 176.0f, 156.0f, "９ブロック以上空きがある", 0 },
	{ 0, 140.0f, 180.0f, "メモリーカードを接続して下さい", 0 },
	{ 0, 176.0f, 228.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str58[] = {	/* message 59 */
	{ 0, 128.0f, 132.0f, "対応している接続機器（モデム）が", 0 },
	{ 0, 236.0f, 180.0f, "見つかりました", 0 },
	{ 0, 212.0f, 228.0f, "通信ゲーム可能です", 0 },
	{ 2, 212.0f, 276.0f, "これ以降はモデムを", 0 },
	{ 2, 188.0f, 324.0f, "抜き差ししないで下さい", 1 },
} ;
static NET_MSG dialog_str59[] = {	/* message 60 */
	{ 0, 212.0f, 132.0f, "ＩＤ：", 0 },
	{ 0, 140.0f, 228.0f, "のＩＤを削除してもいいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 212.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str60[] = {	/* message 61 */
	{ 0, 152.0f, 132.0f, "あなたのＩＤや通信相手のＩＤ", 0 },
	{ 0, 140.0f, 180.0f, "などメモリーカードの登録情報を", 0 },
	{ 0, 140.0f, 228.0f, "全て消去してもよろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str61[] = {	/* message 62 */
	{ 0, 152.0f, 180.0f, "元のメモリーカードを接続して", 0 },
	{ 0, 188.0f, 228.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str62[] = {	/* message 63 */
	{ 0, 176.0f, 132.0f, "正しくセーブされないので", 0 },
	{ 0, 236.0f, 180.0f, "先に進めません", 0 },
	{ 0, 176.0f, 228.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str63[] = {	/* message 64 */
	{ 0, 152.0f, 132.0f, "元のメモリーカードがないので", 0 },
	{ 0, 236.0f, 180.0f, "接続できません", 0 },
	{ 0, 176.0f, 228.0f, "通信対戦を終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str64[] = {	/* message 65 */
	{ 0, 152.0f, 132.0f, "正しくセーブできませんでした", 0 },
	{ 0, 164.0f, 180.0f, "このモードを終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str65[] = {	/* message 66 */
	{ 0, 212.0f, 228.0f, "登録しませんでした", 1 },
} ;
static NET_MSG dialog_str66[] = {	/* message 67 */
	{ 0, 224.0f, 204.0f, "はビジー状態です", 0 },
	{ 0, 224.0f, 252.0f, "しばらくしてから", 0 },
	{ 0, 176.0f, 300.0f, "再度チャレンジして下さい", 1 },
} ;
static NET_MSG dialog_str67[] = {	/* message 68 */
	{ 0, 152.0f, 204.0f, "モデムからの応答がありません", 1 },
} ;
static NET_MSG dialog_str68[] = {	/* message 69 */
	{ 0, 200.0f, 108.0f, "データをロードします", 0 },
	{ 0, 140.0f, 132.0f, "メモリーカードを拡張ソケットに", 0 },
	{ 0, 248.0f, 156.0f, "入れて下さい", 0 },
	{ 4, 128.0f, 204.0f, "                      Ａ－１", 0 },
	{ 4, 128.0f, 228.0f, "                      Ａ－１か２", 0 },
	{ 0, 128.0f, 204.0f, "ＮＥＴファイル      ＝", 0 },
	{ 0, 128.0f, 228.0f, "システムファイル　　＝", 0 },
	{ 4, 236.0f, 300.0f, "準備ができたら", 0 },
	{ 4, 152.0f, 324.0f, "スタートボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str69[] = {	/* message 70 */
	{ 0, 188.0f, 132.0f, "データをロードしました", 0 },
	{ 0, 152.0f, 204.0f, "ＮＥＴファイル      ＝", 0 },
	{ 0, 152.0f, 228.0f, "システムファイル　　＝", 0 },
	{ 0, 176.0f, 324.0f, "のデータが設定されました", 1 },
} ;
static NET_MSG dialog_str70[] = {	/* message 71 */
	{ 0, 164.0f, 228.0f, "入室条件を満たしていません", 1 },
} ;
static NET_MSG dialog_str71[] = {	/* message 72 */
	{ 0, 176.0f, 228.0f, "この対戦ルームは満員です", 1 },
} ;
static NET_MSG dialog_str72[] = {	/* message 73 */
	{ 0, 140.0f, 228.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 104.0f, 300.0f, "サーバーが混雑しているかもしれません", 1 },
} ;
static NET_MSG dialog_str73[] = {	/* message 74 */
	{ 0, 200.0f, 204.0f, "相手は切断されました", 1 },
} ;
static NET_MSG dialog_str74[] = {	/* message 75 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 140.0f, 252.0f, "モデムの設定が正しいか確認して", 0 },
	{ 0, 164.0f, 300.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str75[] = {	/* message 76 */
	{ 0, 200.0f, 156.0f, "接続できませんでした", 0 },
	{ 0, 140.0f, 252.0f, "モデムの設定が正しいか確認して", 0 },
	{ 0, 164.0f, 300.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str76[] = {	/* message 77 */
	{ 0, 152.0f, 156.0f, "システムファイルがありません", 0 },
	{ 4, 104.0f, 252.0f, "Ａ－１か２", 0 },
	{ 0, 104.0f, 252.0f, "          にシステムファイルの入った", 0 },
	{ 0, 188.0f, 276.0f, "メモリーカードを入れて", 0 },
	{ 0, 188.0f, 300.0f, "Ａボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str77[] = {	/* message 78 */
	{ 0, 152.0f, 132.0f, "モデムの設定が間違っているか", 0 },
	{ 0, 164.0f, 156.0f, "接続先が大変混み合っており", 0 },
	{ 0, 212.0f, 180.0f, "電話がかかりません", 0 },
	{ 0, 224.0f, 228.0f, "再接続しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str78[] = {	/* message 79 */
	{ 0, 188.0f, 180.0f, "相手の反応がありません", 0 },
	{ 0, 116.0f, 252.0f, "何らかの原因で接続できませんでした", 1 },
} ;
static NET_MSG dialog_str79[] = {	/* message 80 */
	{ 0, 140.0f, 156.0f, "サーバーに接続できませんでした", 0 },
	{ 0, 212.0f, 252.0f, "カプコンサーバーが", 0 },
	{ 0, 164.0f, 300.0f, "混雑しているかもしれません", 1 },
} ;
static NET_MSG dialog_str80[] = {	/* message 81 */
	{ 0, 152.0f, 276.0f, "カプコンサーバーに接続中です", 1 },
} ;
static NET_MSG dialog_str81[] = {	/* message 82 */
	{ 0, 200.0f, 180.0f, "回線が混雑しています", 0 },
	{ 0, 164.0f, 228.0f, "次の番号でかけ直しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str82[] = {	/* message 83 */
	{ 0, 152.0f, 228.0f, "電話番号が登録されていません", 1 },
} ;
static NET_MSG dialog_str83[] = {	/* message 84 */
	{ 0, 152.0f, 180.0f, "前回の戦いのリプレイデータを", 0 },
	{ 0, 164.0f, 228.0f, "ファイルにセーブしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str84[] = {	/* message 85 */
	{ 0, 188.0f, 180.0f, "セーブを終了しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str85[] = {	/* message 86 */
	{ 0, 224.0f, 180.0f, "上書きしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str86[] = {	/* message 87 */
	{ 0, 188.0f, 180.0f, "新規でセーブしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str87[] = {	/* message 88 */
	{ 0, 104.0f, 132.0f, "Ａ－１にささっているメモリーカードに", 0 },
	{ 0, 140.0f, 156.0f, "ＮＥＴファイルを新規作成します", 0 },
	{ 0, 224.0f, 204.0f, "よろしいですか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str88[] = {	/* message 89 */
	{ 0, 116.0f, 228.0f, "は現在、この対戦ルームにはいません", 1 },
} ;
static NET_MSG dialog_str89[] = {	/* message 90 */
	{ 0, 200.0f, 156.0f, "回線が混雑しています", 0 },
	{ 0, 224.0f, 252.0f, "しばらくしてから", 0 },
	{ 0, 164.0f, 300.0f, "もう一度おかけなおし下さい", 1 },
} ;
static NET_MSG dialog_str90[] = {	/* message 91 */
	{ 0, 152.0f, 228.0f, "はメッセージを受け取りました", 1 },
} ;
static NET_MSG dialog_str91[] = {	/* message 92 */
	{ 0, 224.0f, 228.0f, "メッセージ送信中", 1 },
} ;
static NET_MSG dialog_str92[] = {	/* message 93 */
	{ 0, 212.0f, 132.0f, "ＩＤ：", 0 },
	{ 0, 104.0f, 228.0f, "のメッセージを次回から拒否しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 212.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str93[] = {	/* message 94 */
	{ 0, 212.0f, 156.0f, "ＩＤ：", 0 },
	{ 0, 104.0f, 300.0f, "のメッセージは次回から受け取りません", 1 },
	{ 4, 212.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str94[] = {	/* message 95 */
	{ 0, 188.0f, 228.0f, "相手の反応がありません", 1 },
} ;
static NET_MSG dialog_str95[] = {	/* message 96 */
	{ 0, 212.0f, 132.0f, "ＩＤ：", 0 },
	{ 0, 140.0f, 228.0f, "の対戦を次回から拒否しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 212.0f, 132.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str96[] = {	/* message 97 */
	{ 0, 212.0f, 156.0f, "ＩＤ：", 0 },
	{ 0, 164.0f, 300.0f, "の対戦を次回から拒否します", 1 },
	{ 4, 212.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str97[] = {	/* message 98 */
	{ 0, 128.0f, 228.0f, "これよりトーナメントを開始します", 1 },
} ;
static NET_MSG dialog_str98[] = {	/* message 99 */
	{ 0, 164.0f, 180.0f, "トーナメント情報取得中です", 0 },
	{ 0, 140.0f, 252.0f, "しばらくそのままでお待ち下さい", 1 },
} ;
static NET_MSG dialog_str99[] = {	/* message 100 */
	{ 0, 116.0f, 228.0f, "相手がいないため不戦勝になりました", 1 },
} ;
static NET_MSG dialog_str100[] = {	/* message 101 */
	{ 0, 224.0f, 228.0f, "対戦を開始します", 1 },
} ;
static NET_MSG dialog_str101[] = {	/* message 102 */
	{ 0, 200.0f, 228.0f, "次の対戦を開始します", 1 },
} ;
static NET_MSG dialog_str102[] = {	/* message 103 */
	{ 0, 116.0f, 180.0f, "只今、トーナメントが行われています", 0 },
	{ 0, 116.0f, 252.0f, "時間をおいて再エントリーして下さい", 1 },
} ;
static NET_MSG dialog_str103[] = {	/* message 104 */
	{ 0, 128.0f, 228.0f, "トーナメントは開催されていません", 1 },
} ;
static NET_MSG dialog_str104[] = {	/* message 105 */
	{ 0, 104.0f, 180.0f, "エントリー条件が満たされていないため", 0 },
	{ 0, 200.0f, 252.0f, "エントリーできません", 1 },
} ;
static NET_MSG dialog_str105[] = {	/* message 106 */
	{ 0, 200.0f, 228.0f, "全試合が終了しました", 1 },
} ;
static NET_MSG dialog_str106[] = {	/* message 107 */
	{ 0, 224.0f, 156.0f, "お疲れさまでした", 0 },
	{ 0, 116.0f, 252.0f, "これでトーナメントは終了いたします", 0 },
	{ 0, 152.0f, 300.0f, "またの参加をお待ちしています", 1 },
} ;
static NET_MSG dialog_str107[] = {	/* message 108 */
	{ 0, 104.0f, 180.0f, "一定時間でサーバーに戻れなかったので", 0 },
	{ 0, 224.0f, 252.0f, "失格となりました", 1 },
} ;
static NET_MSG dialog_str108[] = {	/* message 109 */
	{ 0, 188.0f, 180.0f, "参加者が足りませんので", 0 },
	{ 0, 128.0f, 252.0f, "トーナメントは不成立になりました", 1 },
} ;
static NET_MSG dialog_str109[] = {	/* message 110 */
	{ 0, 164.0f, 228.0f, "優勝者が決まりませんでした", 1 },
} ;
static NET_MSG dialog_str110[] = {	/* message 111 */
	{ 0, 188.0f, 180.0f, "登録拒否数オーバーです", 0 },
	{ 0, 140.0f, 252.0f, "これ以上、拒否者登録できません", 1 },
} ;
static NET_MSG dialog_str111[] = {	/* message 112 */
	{ 0, 152.0f, 180.0f, "ギャラリーモードで入りました", 0 },
	{ 0, 104.0f, 252.0f, "開催中のトーナメントの経過が見れます", 0 },
	{ 0, 140.0f, 276.0f, "トーナメントへの参加希望の方は", 0 },
	{ 0, 176.0f, 300.0f, "次回開催までお待ち下さい", 1 },
} ;
static NET_MSG dialog_str112[] = {	/* message 113 */
	{ 0, 116.0f, 132.0f, "トーナメントモードを退場しますか？", 0 },
	{ 0, 164.0f, 180.0f, "一度退場すると次回開催まで", 0 },
	{ 0, 200.0f, 204.0f, "入場できなくなります", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str113[] = {	/* message 114 */
	{ 0, 284.0f, 228.0f, "検索中", 1 },
} ;
static NET_MSG dialog_str114[] = {	/* message 115 */
	{ 0, 212.0f, 156.0f, "ＩＤ：", 0 },
	{ 0, 308.0f, 204.0f, "は", 0 },
	{ 0, 272.0f, 300.0f, "にいます", 1 },
	{ 4, 212.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str115[] = {	/* message 116 */
	{ 0, 176.0f, 108.0f, "メモリーカード差込口　の", 0 },
	{ 0, 188.0f, 156.0f, "メモリーカード(PS2)が ", 0 },
	{ 0, 164.0f, 204.0f, "フォーマットされていません", 0 },
	{ 0, 188.0f, 252.0f, "フォーマットしますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
	{ 4, 176.0f, 108.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str116[] = {	/* message 117 */
	{ 0, 176.0f, 108.0f, "メモリーカード差込口　の", 0 },
	{ 0, 188.0f, 156.0f, "メモリーカード(PS2)を ", 0 },
	{ 0, 176.0f, 204.0f, "フォーマットしています…", 0 },
	{ 0, 236.0f, 252.0f, "電源を切ったり", 0 },
	{ 0, 188.0f, 276.0f, "メモリーカード(PS2)を ", 0 },
	{ 0, 176.0f, 300.0f, "抜き差ししないでください", 1 },
	{ 4, 176.0f, 108.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str117[] = {	/* message 118 */
	{ 0, 116.0f, 228.0f, "正しくフォーマットできませんでした", 1 },
} ;
static NET_MSG dialog_str118[] = {	/* message 119 */
	{ 0, 176.0f, 180.0f, "ハードディスクドライブに", 0 },
	{ 0, 200.0f, 204.0f, "エラーが発生しました", 0 },
	{ 0, 152.0f, 252.0f, "ハードディスクドライブ付属の", 0 },
	{ 0, 176.0f, 276.0f, "取扱説明書の指示に従って", 0 },
	{ 0, 200.0f, 300.0f, "修復を行ってください", 1 },
} ;
static NET_MSG dialog_str119[] = {	/* message 120 */
	{ 0, 236.0f, 156.0f, "ポート　　　に", 0 },
	{ 0, 176.0f, 228.0f, "１２ブロック以上空きがある", 0 },
	{ 0, 140.0f, 300.0f, "メモリーカードを接続して下さい", 1 },
	{ 4, 236.0f, 156.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str120[] = {	/* message 121 */
	{ 0, 152.0f, 156.0f, "システムファイルが登録された", 0 },
	{ 0, 224.0f, 228.0f, "メモリーカードを", 0 },
	{ 0, 152.0f, 300.0f, "ポート　　　に接続して下さい", 1 },
	{ 4, 152.0f, 300.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_str121[] = {	/* message 122 */
	{ 0, 188.0f, 132.0f, "メモリーカード(PS2)と ", 0 },
	{ 0, 176.0f, 156.0f, "ハードディスクドライブが", 0 },
	{ 0, 200.0f, 180.0f, "見つかりませんでした", 0 },
	{ 0, 140.0f, 228.0f, "通信ゲームファイルを利用せずに", 0 },
	{ 0, 224.0f, 252.0f, "先へ進みますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str122[] = {	/* message 123 */
	{ 0, 200.0f, 84.0f, "通信ゲームファイルが", 0 },
	{ 0, 200.0f, 108.0f, "見つかりませんでした", 0 },
	{ 0, 164.0f, 156.0f, "ファイルを作成しない場合は", 0 },
	{ 0, 116.0f, 180.0f, "モデム設定や他プレイヤーのＩＤ等が", 0 },
	{ 0, 116.0f, 204.0f, "セーブできませんのでご注意ください", 0 },
	{ 0, 212.0f, 252.0f, "新規作成しますか？", 0 },
	{ 0, 296.0f, 290.0f, "はい", 0 },
	{ 0, 284.0f, 324.0f, "いいえ", 1 },
} ;
static NET_MSG dialog_str123[] = {	/* message 124 */
	{ 0, 188.0f, 156.0f, "メモリーカード(PS2)と ", 0 },
	{ 0, 176.0f, 180.0f, "ハードディスクドライブを", 0 },
	{ 0, 200.0f, 204.0f, "チェックしています…", 0 },
	{ 0, 236.0f, 252.0f, "電源を切ったり", 0 },
	{ 0, 188.0f, 276.0f, "メモリーカード(PS2)を ", 0 },
	{ 0, 176.0f, 300.0f, "抜き差ししないでください", 1 },
} ;
static NET_MSG dialog_str124[] = {	/* message 125 */
	{ 0, 176.0f, 156.0f, "ハードディスクドライブに", 0 },
	{ 0, 200.0f, 180.0f, "通信ゲームファイルの", 0 },
	{ 0, 188.0f, 204.0f, "設定を保存しています…", 0 },
	{ 0, 152.0f, 300.0f, "電源を切ったりしないで下さい", 1 },
} ;
static NET_MSG dialog_str125[] = {	/* message 126 */
	{ 0, 176.0f, 204.0f, "ハードディスクドライブに", 0 },
	{ 0, 236.0f, 228.0f, "セーブしました", 1 },
} ;
static NET_MSG dialog_str126[] = {	/* message 127 */
	{ 0, 176.0f, 180.0f, "ハードディスクドライブに", 0 },
	{ 0, 200.0f, 204.0f, "通信ゲームファイルを", 0 },
	{ 0, 152.0f, 228.0f, "正しくセーブできませんでした", 0 },
	{ 4, 188.0f, 324.0f, "○ボタンを押して下さい", 1 },
} ;
static NET_MSG dialog_str127[] = {	/* message 128 */
	{ 0, 176.0f, 108.0f, "メモリーカード差込口　の", 0 },
	{ 0, 176.0f, 132.0f, "メモリーカード(PS2)には ", 0 },
	{ 0, 140.0f, 156.0f, "通信ゲームファイルがありません", 0 },
	{ 0, 140.0f, 204.0f, "通信ゲームファイルが登録された", 0 },
	{ 0, 188.0f, 228.0f, "メモリーカード(PS2)を ", 0 },
	{ 0, 176.0f, 252.0f, "メモリーカード差込口　に", 0 },
	{ 0, 236.0f, 276.0f, "接続して下さい", 0 },
	{ 4, 188.0f, 348.0f, "○ボタン＝セーブしない", 1 },
	{ 4, 176.0f, 108.0f, "ダミー", 2 },
	{ 4, 176.0f, 252.0f, "ダミー", 2 },
} ;
static NET_MSG dialog_dummy[] = {	/* message 0 and 20 */
	{ 0, 308.0f, 84.0f, "", 1 },
} ;
static NET_MSG *dialog_table[129] = {	/* the messages, by number */
	dialog_dummy, dialog_str00, dialog_str01, dialog_str02,
	dialog_str03, dialog_str04, dialog_str05, dialog_str06,
	dialog_str07, dialog_str08, dialog_str09, dialog_str10,
	dialog_str11, dialog_str12, dialog_str13, dialog_str14,
	dialog_str15, dialog_str16, dialog_str17, dialog_str18,
	dialog_dummy, dialog_str20, dialog_str21, dialog_str22,
	dialog_str23, dialog_str24, dialog_str25, dialog_str26,
	dialog_str27, dialog_str28, dialog_str29, dialog_str30,
	dialog_str31, dialog_str32, dialog_str33, dialog_str34,
	dialog_str35, dialog_str36, dialog_str37, dialog_str38,
	dialog_str39, dialog_str40, dialog_str41, dialog_str42,
	dialog_str43, dialog_str44, dialog_str45, dialog_str46,
	dialog_str47, dialog_str48, dialog_str49, dialog_str50,
	dialog_str51, dialog_str52, dialog_str53, dialog_str54,
	dialog_str55, dialog_str56, dialog_str57, dialog_str58,
	dialog_str59, dialog_str60, dialog_str61, dialog_str62,
	dialog_str63, dialog_str64, dialog_str65, dialog_str66,
	dialog_str67, dialog_str68, dialog_str69, dialog_str70,
	dialog_str71, dialog_str72, dialog_str73, dialog_str74,
	dialog_str75, dialog_str76, dialog_str77, dialog_str78,
	dialog_str79, dialog_str80, dialog_str81, dialog_str82,
	dialog_str83, dialog_str84, dialog_str85, dialog_str86,
	dialog_str87, dialog_str88, dialog_str89, dialog_str90,
	dialog_str91, dialog_str92, dialog_str93, dialog_str94,
	dialog_str95, dialog_str96, dialog_str97, dialog_str98,
	dialog_str99, dialog_str100, dialog_str101, dialog_str102,
	dialog_str103, dialog_str104, dialog_str105, dialog_str106,
	dialog_str107, dialog_str108, dialog_str109, dialog_str110,
	dialog_str111, dialog_str112, dialog_str113, dialog_str114,
	dialog_str115, dialog_str116, dialog_str117, dialog_str118,
	dialog_str119, dialog_str120, dialog_str121, dialog_str122,
	dialog_str123, dialog_str124, dialog_str125, dialog_str126,
	dialog_str127,
} ;
Float net_mes_pict_y[2] = { -61.0f, -95.0f } ;	/* a message's picture's y, by its place */
Float net_mes2_pict_y[2] = { -72.0f, -96.0f } ;	/* and with the second kind of window */
Sint32 net_win_dummy_0 = 0 ;

Float hc_pos_tbl[3][6] = {	/* the cursor's x and y on each answer, by the window's kind */
	{ -150.0f, -175.0f, 0.0f, -175.0f, 150.0f, -175.0f },
	{ -150.0f, -175.0f, 0.0f, -175.0f, 150.0f, -175.0f },
	{ -110.0f, -130.0f, 110.0f, -130.0f, 0.0f, 0.0f },
} ;
Float net_win_mes_pos[3] = { 136.0f, 176.0f, 198.0f } ;	/* the title's y, then the message's x and first y */
Sint32 net_win_dummy_1 = 20 ;
Float mmenu_cur_pos[4] = { -165.0f, 0.0f, 164.0f, -200.0f } ;	/* the menu of three's choices' x */
char *net_port_name[8] = {	/* the memory card ports' names, four to a row */
	"Ａ－１", "Ｂ－１", "Ｃ－１", "Ｄ－１",
	"Ａ－２", "Ｂ－２", "Ｃ－２", "Ｄ－２",
} ;
Float net_win_dummy_2[6] = { 0.0f, 240.0f, 80.0f, 90.0f, 240.0f, 75.0f } ;
Float test_size[3] = { 102.0f, 147.0f, 121.0f } ;	/* the window of message 16: its height, and two lines' */

/* the cursor on the window's answers */
void tk_ms_cursor( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;

	if( !win->open_flag ) w->in_screen = 0 ;
	else w->in_screen = 1 ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = 1.1f ;
		w->scale.y = 1.0f ;
		w->scale.z = 1.0f ;
	case 1 :
		w->pos.x = hc_pos_tbl[w->type][HC_cursor * 2] ;
		w->pos.y = hc_pos_tbl[w->type][HC_cursor * 2 + 1] ;
		tk_bright_sub( w ) ;
		if( HC_input_signal ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		break ;
	case 2 :
		if( !HC_input_signal ) w->routine_0 = 1 ;
		else tk_kettei_sub( w ) ;
		break ;
	}
}

/* the window's title and its message, four lines of 24 bytes at most */
void Disp_HerecomeString( void )
{
	char str[128] ;
	Uint8 len ;
	int n ;
	int i ;

	len = strlen( net_riv_handle ) ;
	font_col_set( 17 ) ;
	font_print( ( Float )( 320 - len * 24 / 2 / 2 ), net_win_mes_pos[0], 858.0f, net_riv_handle ) ;
	font_col_set( FONT_GREY ) ;
	n = strlen( net_riv_mes ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		memset( str, 0, sizeof( str ) ) ;
		if( n <= 0 ) break ;
		if( n < 24 ) strncpy( str, &net_riv_mes[i * 24], n ) ;
		else strncpy( str, &net_riv_mes[i * 24], 24 ) ;
		n -= 24 ;
		font_print( net_win_mes_pos[1], net_win_mes_pos[2] + ( Float )i * 26.0f, 858.0f, str ) ;
	}
}

/* the window of two answers opened, its answer waited for and the window shut */
void tk_herecome_mv( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;
	PLAYER_WORK *ew ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ;
		w->scale.x = w->scale.y = 0.02f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->timer0 = 92 ;
		CpSnd_cm_sd_Req( 105, 8 ) ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->scale.y = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->col.r = w->col.g = w->col.b = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->rot.z = ( Float )( w->timer0 * 3 * 0x800 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~( OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ) ;
		win->open_flag = 1 ;
		ew = tk_eff_set( 1, 27, tk_ms_cursor ) ;
		ew->type = 0 ;
		tk_eff_set( 1, 0xa4, tk_eff_dummy ) ;
		break ;
	case 2 :
		if( tk_sw_on_ck( 0x1010 ) && HC_input_ok ){
			if( HC_cursor == 1 ){
				w->routine_0 ++ ;
				w->routine_3 = 1 ;
			}
			else {
				w->routine_0 ++ ;
				w->routine_3 = 0 ;
				w->timer0 = 16 ;
			}
		}
		else if( HC_ng_flag ){
			w->routine_0 ++ ;
			w->routine_3 = 0 ;
			w->timer0 = 16 ;
		}
		Disp_HerecomeString() ;
		break ;
	case 3 :
		Disp_HerecomeString() ;
		if( w->routine_3 ) break ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		w->timer0 = 8 ;
	case 4 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x800 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the same, of three answers */
void tk_message_mv( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;
	PLAYER_WORK *ew ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ;
		w->scale.x = w->scale.y = 0.02f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->timer0 = 92 ;
		CpSnd_cm_sd_Req( 105, 8 ) ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->scale.y = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->col.r = w->col.g = w->col.b = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->rot.z = ( Float )( w->timer0 * 3 * 0x800 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~( OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ) ;
		win->open_flag = 1 ;
		ew = tk_eff_set( 1, 27, tk_ms_cursor ) ;
		ew->type = 1 ;
		tk_eff_set( 1, 0xad, tk_eff_dummy ) ;
		break ;
	case 2 :
		if( tk_sw_on_ck( 0x1010 ) && HC_input_ok ){
			if( HC_cursor == 1 ){
				w->routine_0 ++ ;
				w->routine_3 = 1 ;
			}
			else {
				w->routine_0 ++ ;
				w->routine_3 = 0 ;
				w->timer0 = 16 ;
			}
		}
		else if( HC_ng_flag ){
			w->routine_0 ++ ;
			w->routine_3 = 0 ;
			w->timer0 = 16 ;
		}
		Disp_HerecomeString() ;
		break ;
	case 3 :
		Disp_HerecomeString() ;
		if( w->routine_3 ) break ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		w->timer0 = 8 ;
	case 4 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x800 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the window of no answers, the server's message: opened, waited on and shut */
void tk_manager_mv( PLAYER_WORK *w )
{
	NET_WIN *win = &dcon_free_w ;
	PLAYER_WORK *ew ;
	char str[128] ;
	Uint8 len ;
	int n ;
	int i ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ;
		w->scale.x = w->scale.y = 0.02f ;
		w->col.r = w->col.g = w->col.b = 0.0f ;
		w->timer0 = 92 ;
		CpSnd_cm_sd_Req( 105, 8 ) ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->scale.y = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->col.r = w->col.g = w->col.b = 1.0f - nlSin( ( Sint32 )( ( Float )( w->timer0 * 534 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		w->rot.z = ( Float )( w->timer0 * 3 * 0x800 ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~( OBJ_ROT_Z | OBJ_SCALE | OBJ_FADE ) ;
		win->open_flag = 1 ;
		ew = tk_eff_set( 1, 27, tk_ms_cursor ) ;
		ew->type = 2 ;
		tk_eff_set( 1, 38, tk_eff_dummy ) ;
		break ;
	case 2 :
		if( HC_input_signal ){
			w->routine_0 ++ ;
			w->routine_3 = 1 ;
			net_bgm_on = 1 ;
		}
		len = strlen( net_srv_title ) ;
		font_col_set( 16 ) ;
		font_print( ( Float )( 320 - len * 24 / 2 / 2 ), 97.0f, 858.0f, net_srv_title ) ;
		font_col_set( 16 ) ;
		n = strlen( net_srv_mes ) ;
		for( i = 0 ; i < 4 ; i ++ ){
			memset( str, 0, sizeof( str ) ) ;
			if( n <= 0 ) break ;
			if( n < 24 ) strncpy( str, &net_srv_mes[i * 24], n ) ;
			else strncpy( str, &net_srv_mes[i * 24], 24 ) ;
			n -= 24 ;
			font_print( net_win_mes_pos[1], 168.0f + ( Float )i * 26.0f, 858.0f, str ) ;
		}
		break ;
	case 3 :
		len = strlen( net_srv_title ) ;
		font_col_set( 16 ) ;
		font_print( ( Float )( 320 - len * 24 / 2 / 2 ), 97.0f, 858.0f, net_srv_title ) ;
		font_col_set( 16 ) ;
		n = strlen( net_srv_mes ) ;
		for( i = 0 ; i < 4 ; i ++ ){
			memset( str, 0, sizeof( str ) ) ;
			if( n <= 0 ) break ;
			if( n < 24 ) strncpy( str, &net_srv_mes[i * 24], n ) ;
			else strncpy( str, &net_srv_mes[i * 24], 24 ) ;
			n -= 24 ;
			font_print( net_win_mes_pos[1], 168.0f + ( Float )i * 26.0f, 858.0f, str ) ;
		}
		if( w->routine_3 ) break ;
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = w->scale.z = 1.0f ;
		w->timer0 = 8 ;
	case 4 :
		w->timer0 -- ;
		w->scale.x = 1.0f - nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x800 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
	default :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the window and its works set going, by the kind of call */
void fight_appear( void )
{
	memset( &dcon_free_w, 0, sizeof( NET_WIN ) ) ;
	Dcon_Work_Init() ;
	tk_bg_set() ;
	net_time_disp() ;
	screen_init() ;
	TASK_ACT_FLAG = 0 ;
	ROOM_EXIT_FLAG = 0 ;
	net_mes_ans = -1 ;
	dialog_act = 0 ;
	kbd_act_flag = 0 ;
	if( manager_message_flag ){
		tk_eff_set( 1, 37, tk_manager_mv ) ;
		return ;
	}
	switch( VS_SEARCH_FLAG ){
	case 1 :
		tk_eff_set( 1, 20, tk_herecome_mv ) ;
		break ;
	case 2 :
		tk_eff_set( 1, 64, tk_message_mv ) ;
		break ;
	}
}

/* the window's answers are up (its callers pass 0 for no, which goes unused) */
Sint16 herecome_open( int no )
{
	NET_WIN *win = &dcon_free_w ;

	return win->open_flag ;
}

/* the server's page shown: its frames and its text */
void disp_1line_set( Uint8 flag )
{
	PLAYER_WORK *w ;

	if( !flag ) FONT_MOVE_END = 0 ;
	w = tk_eff_set( 1, 0, cm_1line_icon ) ;
	w->in_screen = 0 ;
	w = tk_eff_set( 1, 0, cm_1line_kabe ) ;
	w->in_screen = 0 ;
	w = tk_eff_set( 1, 0, cm_1line_font ) ;
	w->in_screen = 0 ;
}

/* the page's text, by how its head says it is shown */
void cm_1line_font( PLAYER_WORK *w )
{
	if( PUB_DATA_OK == 0 ) return ;
	switch( NET_PUB_PTR->page_head[PUB_CURRENT_NO][1] ){
	case 0 :
		font_disp_type0( w ) ;
		break ;
	case 1 :
		font_disp_type1( w ) ;
		break ;
	}
}

/* the text from s drawn at w's place, each letter in the colour before it: mode 0 as many letters
   as w's timer has left, mode 1 up to the end of its part */
void disp_font_1line( PLAYER_WORK *w, char *s, Uint8 mode )
{
	char buf[4] ;
	Float x ;
	int n ;
	int c ;

	x = w->pos.x ;
	switch( mode ){
	case 0 :
		while( *s ){
			font_col_set( cm_col_tbl[*s ++ - 1] ) ;
			n = 0 ;
			buf[n ++] = *s ++ ;
			if( SJIS_1ST( ( Uint8 )buf[n - 1] ) ) buf[n ++] = *s ++ ;
			if( w->timer0 - n < 0 ) return ;
			w->timer0 = w->timer0 - n ;
			buf[n] = 0 ;
			font_print( x, w->pos.y, 859.0f, buf ) ;
			x += n * 12 ;
		}
		break ;
	case 1 :
		while( *s != 0 && *s != 1 ){
			c = *s ++ ;
			if( c < 4 ) continue ;
			font_col_set( cm_col_tbl[c] ) ;
			n = 0 ;
			buf[n ++] = *s ++ ;
			if( SJIS_1ST( ( Uint8 )buf[n - 1] ) ) buf[n ++] = *s ++ ;
			buf[n] = 0 ;
			font_print( x, w->pos.y, 859.0f, buf ) ;
			x += n * 12 ;
		}
		break ;
	}
}

/* the page's text run past from the right, a letter dropped as it goes off the left */
void font_disp_type0( PLAYER_WORK *w )
{
	char *p ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->spd.x = -( Float )NET_PUB_PTR->page_head[PUB_CURRENT_NO][3] ;
		w->spd.x = -1.0f ;
		p = NET_PUB_PTR->page_text[PUB_CURRENT_NO] ;
		if( 1 ) NET_TEXT_WK( w )->str = p ;
		else NET_TEXT_WK( w )->str = p ;	/* never run */
		w->pos.x = 576.0f ;
		w->pos.y = 390.0f ;
	case 1 :
		p = NET_TEXT_WK( w )->str ;
		switch( *p ){
		case 0 :
			w->routine_0 ++ ;
			return ;
		case 1 :
		case 2 :
		case 3 :
			break ;
		}
		if( SJIS_1ST( ( Uint8 )p[1] ) ){
			if( w->pos.x <= 40.0f ){
				w->pos.x = 64.0f ;
				p += 3 ;
			}
		}
		else if( w->pos.x <= 52.0f ){
			w->pos.x = 64.0f ;
			p += 2 ;
		}
		NET_TEXT_WK( w )->str = p ;
		w->pos.x += w->spd.x ;
		w->timer0 = ( 576.0f - w->pos.x ) / 12.0f + 2.0f ;
		disp_font_1line( w, p, 0 ) ;
		break ;
	case 2 :
		FONT_MOVE_END = 1 ;
		w->routine_0 ++ ;
		break ;
	case 3 :
		if( !FONT_MOVE_END ) w->routine_0 = 0 ;
		if( FONT_MOVE_END == 0xff ) tk_eff_release( w ) ;
		break ;
	}
}

/* the page's text a part at a time, each held for the page's time */
void font_disp_type1( PLAYER_WORK *w )
{
	char *p ;

	switch( w->routine_0 ){
	case 0 :
		w->spd.x = 0.0f ;
		w->routine_0 ++ ;
		p = NET_PUB_PTR->page_text[PUB_CURRENT_NO] ;
		NET_TEXT_WK( w )->str = p ;
		w->pos.x = 96.0f ;
		w->pos.y = 390.0f ;
		w->timer0 = NET_PUB_PTR->page_head[PUB_CURRENT_NO][3] ;
	case 1 :
		p = NET_TEXT_WK( w )->str ;
		if( -- w->timer0 < 0 ){
			while( *p != 0 && *p != 1 ){
				p ++ ;
				if( SJIS_1ST( ( Uint8 )*p ) ) p ++ ;
				p ++ ;
			}
			if( !*p ++ ){
				w->routine_0 ++ ;
				break ;
			}
			w->timer0 = NET_PUB_PTR->page_head[PUB_CURRENT_NO][3] ;
			NET_TEXT_WK( w )->str = p ;
		}
		disp_font_1line( w, p, 1 ) ;
		break ;
	case 2 :
		FONT_MOVE_END = 1 ;
		w->routine_0 ++ ;
		break ;
	case 3 :
		if( !FONT_MOVE_END ) w->routine_0 = 0 ;
		if( FONT_MOVE_END == 0xff ) tk_eff_release( w ) ;
		break ;
	}
}

/* the page's first frame, two sprites blinking */
void cm_1line_icon( PLAYER_WORK *w )
{
	NLVERTEX01 vt[2] ;
	Float x ;
	int i ;
	Sint32 blink ;

	if( NET_PUB_PTR->page_frames[PUB_CURRENT_NO][0] == 0 || PUB_DATA_OK == 0 ) return ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->routine_1 = 0 ;
		break ;
	case 1 :
		if( FONT_MOVE_END == 0xff ){
			tk_eff_release( w ) ;
			return ;
		}
		break ;
	}
	blink = icon_disp_type1( w ) ;
	x = 0.0f ;
	vt[0].y = 386.0f ;
	vt[1].y = vt[0].y + 32.0f ;
	vt[0].z = vt[1].z = 857.0f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	vt[0].u = 0.0f ;
	vt[0].v = 1.0f ;
	vt[1].u = 1.0f ;
	vt[1].v = 0.0f ;
	for( i = 0 ; i < 2 ; i ++ ){
		vt[0].x = x + ( Float )i * 32.0f + 32.0f ;
		vt[1].x = vt[0].x + 32.0f ;
		win_spr_put( PUB_CURRENT_NO * 5 + i + blink + 16, vt ) ;
	}
}

/* a blink every 60 frames: 0 or 2 */
Sint32 icon_disp_type1( PLAYER_WORK *w )
{
	switch( w->routine_1 ){
	case 0 :
		w->timer1 = 60 ;
		w->routine_1 ++ ;
		w->type = 0 ;
	case 1 :
		if( -- w->timer1 <= 0 ){
			w->type ^= 1 ;
			w->timer1 = 60 ;
		}
		break ;
	}
	return w->type * 2 ;
}

/* the page's second frame, a row of 18 sprites */
void cm_1line_kabe( PLAYER_WORK *w )
{
	NLVERTEX01 vt[2] ;
	Float x ;
	int i ;

	if( NET_PUB_PTR->page_frames[PUB_CURRENT_NO][1] == 0 || PUB_DATA_OK == 0 ) return ;
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		break ;
	case 1 :
		if( FONT_MOVE_END == 0xff ){
			tk_eff_release( w ) ;
			return ;
		}
		break ;
	}
	x = 0.0f ;
	vt[0].y = 386.0f ;
	vt[1].y = vt[0].y + 32.0f ;
	vt[0].col = vt[1].col = 0xffffffff ;
	vt[0].u = 0.0f ;
	vt[0].v = 1.0f ;
	vt[1].u = 1.0f ;
	vt[1].v = 0.0f ;
	for( i = 0 ; i < 18 ; i ++ ){
		vt[0].x = x + ( Float )i * 32.0f + 32.0f ;
		vt[1].x = vt[0].x + 32.0f ;
		if( i == 17 || i == 0 || i == 1 ) vt[0].z = vt[1].z = 858.0f ;
		else vt[0].z = vt[1].z = 860.0f ;
		win_spr_put( PUB_CURRENT_NO * 5 + 20, vt ) ;
	}
}

/* the menu of three choices dropped in from the top, one moved to, and lifted away */
void tk_mmenu_mv00( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.x = 0.0f ;
		w->pos.y = -60.0f ;
		w->pos.z = 3.0f ;
		w->spd.y = 6.0f ;
		w->pl_no = net_menu3_first[w->type >> 1] ;	/* char_side: here the work's own number */
		break ;
	case 1 :
		switch( w->routine_1 ){
		case 0 :
			w->pos.y += w->spd.y ;
			if( w->pos.y >= 0.0f ){
				w->routine_1 ++ ;
				w->pos.y = 0.0f ;
			}
			else if( tk_sw_on_ck( 0x120 ) || VS_SEARCH_FLAG ){
				w->routine_1 = 3 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 1 :
			tk_lever_ck4( &w->pl_no, 2, SEL_LR_STOP, net_menu3_shut[w->type >> 1] ) ;
			if( tk_sw_on_ck( 0x1010 ) ){
				w->routine_1 ++ ;
				w->timer0 = 16 ;
				ROOM_EXIT_FLAG = w->pl_no + 1 ;
				Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
			}
			else if( tk_sw_on_ck( 0x120 ) || VS_SEARCH_FLAG ){
				w->routine_1 = 3 ;
				Sound_Heart_SYSTEM( 0, NET_SE_CANCEL ) ;
			}
			break ;
		case 2 :
			if( w->timer0 -- ) break ;
			w->routine_1 ++ ;
		case 3 :
			if( ( w->pos.y -= w->spd.y ) > -60.0f ) break ;
			w->routine_0 ++ ;
			w->routine_1 ++ ;
			w->pos.y = -60.0f ;
			if( !ROOM_EXIT_FLAG ) TASK_ACT_FLAG = 0 ;
			else TASK_ACT_FLAG = 2 ;
		}
		break ;
	case 2 :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the cursor's shadow on the menu of three, kept under its cursor */
void tk_mmenu_mv02( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->ef_w ;

	w->pos.x = pw->pos.x ;
	w->pos.y = pw->pos.y ;
	w->pos.z = pw->pos.z + 0.1f ;
	if( pw->routine_0 >= 2 ) tk_eff_release( w ) ;
}

/* the cursor of the menu of three, or (type 1) a choice shut on it, dropped in with the menu */
void tk_mmenu_mv01( PLAYER_WORK *w )
{
	PLAYER_WORK *pw = w->ef_w ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		if( !w->type ){
			w->pos.x = mmenu_cur_pos[pw->pl_no] ;
			w->pos.z = 3.05f ;
		}
		else {
			w->pos.x = mmenu_cur_pos[w->pl_no] ;
			w->pos.z = 3.15f ;
		}
		w->pos.x = mmenu_cur_pos[pw->pl_no] ;
		w->pos.y = -258.0f ;
		w->spd.y = 6.0f ;
		netInit_Cursor( w ) ;
		break ;
	case 1 :
		if( !w->type ) w->pos.x = mmenu_cur_pos[pw->pl_no] ;
		else w->pos.x = mmenu_cur_pos[w->pl_no] ;
		switch( w->routine_1 ){
		case 0 :
			tk_bright_sub( w ) ;
			if( ( w->pos.y += w->spd.y ) >= -198.0f ){
				w->routine_1 ++ ;
				w->pos.y = -198.0f ;
			}
			else if( pw->routine_1 >= 3 ) w->routine_1 = 3 ;
			break ;
		case 1 :
			tk_bright_sub( w ) ;
			if( ROOM_EXIT_FLAG ){
				w->routine_1 ++ ;
				netInit_Cursor( w ) ;
			}
			else if( pw->routine_1 >= 3 ) w->routine_1 = 3 ;
			break ;
		case 2 :
			if( !tk_kettei_sub( w ) ) break ;
			if( !w->type ){
				w->routine_0 ++ ;
				break ;
			}
			w->routine_1 ++ ;
		case 3 :
			tk_bright_sub( w ) ;
			if( ( w->pos.y -= w->spd.y ) <= -258.0f ){
				w->routine_0 ++ ;
				w->pos.y = -258.0f ;
			}
		}
		break ;
	case 2 :
		tk_eff_release( w ) ;
		break ;
	}
}

/* the menu of three set going, its kind by the screen it is called from */
void tk_taskbar_disp( void )
{
	PLAYER_WORK *w ;
	PLAYER_WORK *ew ;
	Uint8 kind ;
	int i ;

	TASK_ACT_FLAG = -1 ;
	ROOM_EXIT_FLAG = 0 ;
	Sound_Heart_SYSTEM( 0, NET_SE_DECIDE ) ;
	kind = mask_type_tbl[COM_R_No_1] ;
	w = tk_eff_set( 1, 11, tk_mmenu_mv00 ) ;
	w->type = kind ;
	ew = tk_eff_set( 1, 0x9d, tk_mmenu_mv02 ) ;
	ew->ef_w = w ;
	ew = tk_eff_set( 1, 27, tk_mmenu_mv01 ) ;
	ew->ef_w = w ;
	ew->type = 0 ;
	for( i = 0 ; i < 3 ; i ++ ){
		if( 4 >> i & kind ){
			ew = tk_eff_set( 1, 28, tk_mmenu_mv01 ) ;
			ew->ef_w = w ;
			ew->type = 1 ;
			ew->pl_no = i ;
		}
	}
}

/* a message window of the network's, message no */
void tk_disp_dialog( Sint8 no )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
}

/* the same, with its picture of p */
void tk_disp_dialog2( Sint8 no, void *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	dialog_signal = 0 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
	w = tk_eff_set( 1, 36, tk_dialog_mv01 ) ;
	w->pl_no = no ;
	w->type = 0 ;
	NET_PICT_WK( w )->no = p ;
}

/* the window of message 16 */
void tk_disp_dialog_matching( void )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv03 ) ;
	w->pl_no = 16 ;
}

/* a message window, with three numbers for its message */
void net_mes_set_num( Sint8 no, Uint8 a, Uint8 b, Uint8 c )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
	NET_MES_NUM_WK( w )->num[0] = a ;
	NET_MES_NUM_WK( w )->num[1] = b ;
	NET_MES_NUM_WK( w )->num[2] = c ;
}

/* a message window for q, with its picture of p */
void tk_erase_ID_dialog( Sint8 no, void *p, NET_REC *q )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	dialog_signal = 0 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv00 ) ;
	w->pl_no = no ;
	NET_MSGW_WK( w )->rec = q ;
	w = tk_eff_set( 1, 36, tk_dialog_mv01 ) ;
	w->pl_no = no ;
	w->type = 0 ;
	NET_PICT_WK( w )->no = p ;
}

/* a message window of the second kind, for p */
void nwSetEff_FreeDialog( Sint8 no, char *str )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv02 ) ;
	w->pl_no = no ;
	NET_TEXT_WK( w )->str = str ;
}

/* the same, with its picture of q */
void nwSetEff_FreeDialog2( Sint8 no, char *str, void *p )
{
	PLAYER_WORK *w ;

	net_mes_ans = -1 ;
	dialog_act = 1 ;
	dialog_signal = 0 ;
	w = tk_eff_set( 1, 8, tk_dialog_mv02 ) ;
	w->pl_no = no ;
	NET_TEXT_WK( w )->str = str ;
	w = tk_eff_set( 1, 36, tk_dialog_mv01 ) ;
	w->pl_no = no ;
	w->type = 1 ;
	NET_PICT_WK( w )->no = p ;
}

/* the message's own work: messages 24 and the others */
void nwSetEff_ConnectChar( Uint8 no )
{
	PLAYER_WORK *w ;

	if( no == 24 ){
		w = tk_eff_set2( 2, tk_dialog_mv04 ) ;
		w->type = 0 ;
	}
	else {
		w = tk_eff_set2( 4, tk_dialog_mv04 ) ;
		w->type = 1 ;
	}
	w->pl_no = no ;
	w->in_screen = 0 ;
}

/* the answer to the message windows */
void tk_erase_dialog( int answer )
{
	net_mes_ans = answer ;
}

/* a message window: opened, its message drawn, and shut once its answer comes */
void tk_dialog_mv00( PLAYER_WORK *w )
{
	NET_MSG *msg ;
	NET_REC *rec ;
	NET_ENTRY *ent ;
	Uint8 str[80] ;		/* a line put together: an id or a name, full-width */
	Uint8 name[40] ;	/* a tournament player's id, full-width */
	Uint8 len ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.z = 2.5f ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = 0.02f ;
		w->scale.z = 1.0f ;
		w->timer0 = 16 ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x400 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 16 ;
	case 2 :
		w->timer0 -- ;
		w->scale.y = nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x400 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~OBJ_SCALE ;
		nfc_blink = 63 ;
		dialog_act = 2 ;
		if( w->pl_no == 24 || w->pl_no == 81 ) nwSetEff_ConnectChar( w->pl_no ) ;
	case 3 :
		if( net_mes_ans == w->pl_no ){
			w->routine_0 = 4 ;
			w->routine_1 = 0 ;
		}
		font_zoom_set( 1.0f, 1.0f ) ;
		msg = dialog_table[( Uint8 )w->pl_no] ;
		if( w->pl_no != 24 && w->pl_no != 81 ){
			while( !msg->end ){
				font_col_set( msg->col ) ;
				font_print( msg->x, msg->y, 2.0f, msg->str ) ;
				msg ++ ;
			}
			font_col_set( msg->col ) ;
			font_print( msg->x, msg->y, 2.0f, msg->str ) ;
		}
		switch( ( Uint8 )w->pl_no ){
		case 23 :
			msg ++ ;
			font_str_zen( net_my_id, ( char * )str ) ;
			font_col_set( msg->col ) ;
			font_print( msg->x, msg->y, 2.0f, ( char * )str ) ;
			break ;
		case 26 :
		case 89 :
		case 67 :
		case 91 :
			font_str_zen( SEARCH_ID, ( char * )str ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( 248.0f, 156.0f, 2.0f, ( char * )str ) ;
			break ;
		case 60 :
			msg ++ ;
			rec = NET_MSGW_WK( w )->rec ;
			font_str_zen( rec->name, ( char * )str ) ;
			font_col_set( msg->col ) ;
			font_print( msg->x + 72.0f, msg->y, 2.0f, ( char * )str ) ;
			len = strlen( rec->handle ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( ( Float )( 296 - len * 24 / 2 / 2 ), 180.0f, 2.0f, rec->handle ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( ( Float )( ( len / 2 - 1 ) * 24 - len * 24 / 2 / 2 + 320 ), 180.0f, 2.0f, "さん" ) ;
			break ;
		case 32 :
		case 22 :
			msg ++ ;
			font_str_zen( net_riv_id, ( char * )str ) ;
			font_col_set( msg->col ) ;
			font_print( msg->x + 72.0f, msg->y, 2.0f, ( char * )str ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( ( Float )( 296 - len * 24 / 2 / 2 ), 180.0f, 2.0f, net_riv_handle ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( ( Float )( ( len / 2 - 1 ) * 24 - len * 24 / 2 / 2 + 320 ), 180.0f, 2.0f, "さん" ) ;
			break ;
		case 21 :
			msg ++ ;
			font_str_zen( net_riv_id, ( char * )str ) ;
			font_col_set( msg->col ) ;
			font_print( msg->x + 72.0f, msg->y, 2.0f, ( char * )str ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( ( Float )( 296 - len * 24 / 2 / 2 ), msg->y + 72.0f, 2.0f, net_riv_handle ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( ( Float )( ( len / 2 - 1 ) * 24 - len * 24 / 2 / 2 + 320 ), msg->y + 72.0f, 2.0f, "さん" ) ;
			break ;
		case 93 :
		case 96 :
			msg ++ ;
			font_str_zen( net_riv_id, ( char * )str ) ;
			font_col_set( msg->col ) ;
			font_print( msg->x + 72.0f, msg->y, 2.0f, ( char * )str ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( ( Float )( 296 - len * 24 / 2 / 2 ), msg->y + 48.0f, 2.0f, net_riv_handle ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( ( Float )( ( len / 2 - 1 ) * 24 - len * 24 / 2 / 2 + 320 ), msg->y + 48.0f, 2.0f, "さん" ) ;
			break ;
		case 94 :
		case 97 :
			msg ++ ;
			font_str_zen( net_riv_id, ( char * )str ) ;
			font_col_set( msg->col ) ;
			font_print( msg->x + 72.0f, msg->y, 2.0f, ( char * )str ) ;
			len = strlen( net_riv_handle ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( ( Float )( 296 - len * 24 / 2 / 2 ), msg->y + 72.0f, 2.0f, net_riv_handle ) ;
			font_col_set( FONT_WHITE ) ;
			font_print( ( Float )( ( len / 2 - 1 ) * 24 - len * 24 / 2 / 2 + 320 ), msg->y + 72.0f, 2.0f, "さん" ) ;
			break ;
		case 70 :
			font_col_set( FONT_YELLOW ) ;
			switch( NET_MES_NUM_WK( w )->num[0] ){
			case 0 :
				font_print( 416.0f, 204.0f, 2.0f, "なし" ) ;
				break ;
			default :
				font_print( 416.0f, 204.0f, 2.0f, "Ａ－１" ) ;
				break ;
			}
			switch( NET_MES_NUM_WK( w )->num[1] ){
			case 0 :
				font_print( 416.0f, 228.0f, 2.0f, "Ａ－１" ) ;
				break ;
			default :
				font_print( 416.0f, 228.0f, 2.0f, "Ａ－２" ) ;
				break ;
			}
			break ;
		case 44 :
		case 45 :
		case 35 :
		case 116 :
		case 117 :
		case 120 :
		case 121 :
			msg ++ ;
			font_col_set( msg->col ) ;
			font_print( msg->x + 72.0f, msg->y, 2.0f, net_port_name[net_sys_port * 4 + net_sys_slot] ) ;
			break ;
		case 28 :
			nfc_blink -- ;
			if( nfc_blink & 2 ) font_col_set( FONT_RED ) ;
			else font_col_set( FONT_YELLOW ) ;
			font_print( 140.0f, 94.0f, 2.0f, "Ｃｏｎｇｒａｔｕｌａｔｉｏｎ！" ) ;
			nwDispStr_Html( 152.0f, 138.0f, 2.0f, net_tour_text ) ;
			font_zoom_set( 1.0f, 1.0f ) ;
			font_col_set( 25 ) ;
			font_print( 300.8f, 178.0f, 2.0f, "優勝" ) ;
			font_zoom_set( 0.8f, 0.8f ) ;
			font_col_set( FONT_CYAN ) ;
			font_print( 291.2f, 310.0f, 2.0f, "準優勝" ) ;
			font_col_set( FONT_WHITE ) ;
			if( net_tour_top[0].block && net_tour_top[0].place ){
				ent = &net_tour_entry[net_tour_top[0].block - 1][net_tour_top[0].place - 1] ;
				font_zoom_set( 2.0f, 2.0f ) ;
				strcpy( str, ent->handle ) ;
				font_print( -( ( Float )( int )strlen( str ) * 24.0f * 2.0f / 2.0f / 2.0f ) + 320.0f, 208.0f, 2.0f, ( char * )str ) ;
				font_zoom_set( 1.5f, 1.5f ) ;
				memcpy( str, ent->id, 6 ) ;
				str[6] = 0 ;
				font_str_zen( ( char * )str, ( char * )name ) ;
				sprintf( ( char * )str, "（%s）", ( char * )name ) ;
				font_print( 176.0f, 258.0f, 2.0f, ( char * )str ) ;
			}
			if( net_tour_top[1].block && net_tour_top[1].place ){
				ent = &net_tour_entry[net_tour_top[1].block - 1][net_tour_top[1].place - 1] ;
				font_zoom_set( 1.2f, 1.2f ) ;
				strcpy( str, ent->handle ) ;
				font_print( -( ( Float )( int )strlen( str ) * 24.0f * 1.2f / 2.0f / 2.0f ) + 320.0f, 335.0f, 2.0f, ( char * )str ) ;
				font_zoom_set( 0.8f, 0.8f ) ;
				memcpy( str, ent->id, 6 ) ;
				str[6] = 0 ;
				font_str_zen( ( char * )str, ( char * )name ) ;
				sprintf( ( char * )str, "（%s）", ( char * )name ) ;
				font_print( 243.2f, 365.0f, 2.0f, ( char * )str ) ;
			}
			font_zoom_set( 1.0f, 1.0f ) ;
			break ;
		case 115 :
			font_str_zen( SEARCH_ID, ( char * )str ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( 236.0f, 156.0f, 2.0f, ( char * )str ) ;
			len = strlen( Site_info.place ) ;
			font_col_set( FONT_YELLOW ) ;
			font_print( ( Float )( 320 - len * 24 / 2 / 2 ), 252.0f, 2.0f, Site_info.place ) ;
			break ;
		case 81 :
			if( !nfc_blink -- ) nfc_blink = 63 ;
			if( nfc_blink & 0x20 ){
				while( !msg->end ){
					font_col_set( msg->col ) ;
					font_print( msg->x, msg->y, 2.0f, msg->str ) ;
					msg ++ ;
				}
				font_col_set( msg->col ) ;
				font_print( msg->x, msg->y, 2.0f, msg->str ) ;
			}
			break ;
		case 24 :
			if( !nfc_blink -- ) nfc_blink = 63 ;
			if( nfc_blink & 0x20 ){
				while( !msg->end ){
					font_col_set( msg->col ) ;
					font_print( msg->x, msg->y, 2.0f, msg->str ) ;
					msg ++ ;
				}
				font_col_set( msg->col ) ;
				font_print( msg->x, msg->y, 2.0f, msg->str ) ;
				msg ++ ;
			}
			else msg += 2 ;
			while( !msg->end ){
				font_col_set( msg->col ) ;
				font_print( msg->x, msg->y, 2.0f, msg->str ) ;
				msg ++ ;
			}
			font_col_set( msg->col ) ;
			font_print( msg->x, msg->y, 2.0f, msg->str ) ;
			break ;
		}
		break ;
	case 4 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = w->scale.y = 1.0f ;
			w->timer0 = 12 ;
		case 1 :
			w->timer0 -- ;
			w->scale.x = 1.0f + 0.7f * nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x555 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
			w->scale.y = 1.0f - nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x555 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
			if( w->timer0 ) break ;
			w->in_screen = 0 ;
			w->routine_1 ++ ;
			if( net_mes_ans != -1 ) dialog_act = 0 ;
			tk_eff_release( w ) ;
			break ;
		}
		break ;
	}
}

/* a message window of a tagged text, opened and shut as tk_dialog_mv00's */
void tk_dialog_mv02( PLAYER_WORK *w )
{
	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->pos.z = 2.5f ;
		w->draw_type |= OBJ_SCALE ;
		w->scale.x = w->scale.y = 0.02f ;
		w->scale.z = 1.0f ;
		w->timer0 = 16 ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x400 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 16 ;
	case 2 :
		w->timer0 -- ;
		w->scale.y = nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x400 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->draw_type &= ~OBJ_SCALE ;
		nfc_blink = 63 ;
		dialog_act = 2 ;
	case 3 :
		if( net_mes_ans == w->pl_no ){
			w->routine_0 = 4 ;
			w->routine_1 = 0 ;
		}
		if( !NET_TEXT_WK( w )->str ) break ;
		nwDispStr_Html( 104.0f, 84.0f, 2.0f, NET_TEXT_WK( w )->str ) ;
		break ;
	case 4 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = w->scale.y = 1.0f ;
			w->timer0 = 12 ;
		case 1 :
			w->timer0 -- ;
			w->scale.x = 1.0f + 0.7f * nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x555 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
			w->scale.y = 1.0f - nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x555 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
			if( w->timer0 ) break ;
			w->in_screen = 0 ;
			w->routine_1 ++ ;
			if( net_mes_ans != -1 ) dialog_act = 0 ;
			tk_eff_release( w ) ;
			break ;
		}
		break ;
	}
}

/* the picture beside a message window, faded in under it */
void tk_dialog_mv01( PLAYER_WORK *w )
{
	Uint8 *pict = NET_PICT_WK( w )->no ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 0 ;
		w->draw_type |= OBJ_SCALE | OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 0.2f ;
		w->pos.x = 0.0f ;
		if( !w->type ){
			w->pos.y = net_mes_pict_y[*pict] ;
			w->scale.x = 1.0f ;
			w->scale.y = 0.7f ;
		}
		else {
			w->pos.y = net_mes2_pict_y[*pict] ;
			w->scale.x = 1.0f ;
			w->scale.y = 0.55f ;
		}
		w->scale.z = 1.0f ;
		w->pos.z = 2.6f ;
		w->timer0 = 32 ;
		netInit_Cursor( w ) ;
		break ;
	case 1 :
		if( -- w->timer0 ) break ;
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		break ;
	case 2 :
		if( !w->type ) w->pos.y = net_mes_pict_y[*pict] ;
		else w->pos.y = net_mes2_pict_y[*pict] ;
		tk_bright_sub( w ) ;
		if( dialog_signal ){
			w->routine_0 ++ ;
			netInit_Cursor( w ) ;
		}
		if( net_mes_ans == w->pl_no ) tk_eff_release( w ) ;
		break ;
	case 3 :
	default :
		tk_kettei_sub( w ) ;
		if( net_mes_ans == w->pl_no ) tk_eff_release( w ) ;
		break ;
	}
}

/* the window of message 16, opened from a line */
void tk_dialog_mv03( PLAYER_WORK *w )
{
	NET_MSG *msg ;
	char name[40] ;
	char str[80] ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->draw_type |= OBJ_SCALE ;
		w->pos.x = 0.0f ;
		w->pos.y = ( 360.0f - test_size[0] ) / 2.0f ;
		w->pos.y += -test_size[1] - test_size[2] ;
		w->pos.z = 2.0f ;
		w->scale.x = 0.02f ;
		w->scale.y = 0.02f ;
		w->scale.z = 1.0f ;
		w->timer0 = 16 ;
	case 1 :
		w->timer0 -- ;
		w->scale.x = nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x400 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
		if( w->timer0 ) break ;
		w->routine_0 ++ ;
		w->timer0 = 16 ;
	case 2 :
		w->scale.y += 0.040833332f ;
		if( !( w->scale.y > 0.40833333f ) ) break ;
		w->routine_0 ++ ;
		w->scale.y = 0.40833333f ;
		nfc_blink = 63 ;
	case 3 :
		if( net_mes_ans == w->pl_no ){
			w->routine_0 = 4 ;
			w->routine_1 = 0 ;
		}
		font_zoom_set( 1.0f, 1.0f ) ;
		msg = dialog_table[( Uint8 )w->pl_no] ;
		if( !nfc_blink -- ) nfc_blink = 63 ;
		if( !( nfc_blink & 0x20 ) ) break ;
		while( !msg->end ){
			font_col_set( msg->col ) ;
			font_print( msg->x, msg->y + -6.0f, 2.0f, msg->str ) ;
			msg ++ ;
		}
		font_col_set( msg->col ) ;
		font_print( msg->x, msg->y + -6.0f, 2.0f, msg->str ) ;
		break ;
	case 4 :
		switch( w->routine_1 ){
		case 0 :
			w->routine_1 ++ ;
			w->draw_type &= ~OBJ_TRNSL ;
			w->draw_type |= OBJ_SCALE ;
			w->scale.x = w->scale.y = 1.0f ;
			w->timer0 = 12 ;
		case 1 :
			w->timer0 -- ;
			w->scale.x = 1.0f + 0.7f * nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x555 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
			w->scale.y = 1.0f - nlCos( ( Sint32 )( ( Float )( w->timer0 * 0x555 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) ;
			if( w->timer0 ) break ;
			w->in_screen = 0 ;
			w->routine_1 ++ ;
			if( net_mes_ans != -1 ) dialog_act = 0 ;
			tk_eff_release( w ) ;
			break ;
		}
		break ;
	}
}

/* the message's own picture, its two frames turned over each second */
void tk_dialog_mv04( PLAYER_WORK *w )
{
	static const Sint16 tbl[2][2] = { { 2, 3 }, { 4, 5 } } ;

	switch( w->routine_0 ){
	case 0 :
		w->routine_0 ++ ;
		w->in_screen = 1 ;
		w->pos.x = 0.0f ;
		w->pos.y = 0.0f ;
		w->pos.z = 3.0f ;
		w->timer0 = 60 ;
		w->timer1 = 0 ;
		break ;
	case 1 :
		w->timer0 -- ;
		if( w->timer0 < 0 ){
			w->timer0 = 60 ;
			w->timer1 ++ ;
			w->timer1 &= 1 ;
			tk_eff_change2( w, tbl[w->type][w->timer1] ) ;
		}
		if( net_mes_ans == w->pl_no ) tk_eff_release( w ) ;
		break ;
	}
}

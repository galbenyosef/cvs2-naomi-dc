/* The opening: the attract's 3D scenes in six parts, timed to the music by the microseconds since
   it started, each with its cameras moved through tables of keys. */
#include "work.h"
#include "scr.h"
#include "op.h"

static void ad_demo_init( void ) ;
static void ad_demo_init_wait( void ) ;
static void ad_demo_move00( void ) ;
static void ad_demo_move01( void ) ;
static void ad_demo_move02( void ) ;
static void ad_demo_move03( void ) ;
static void ad_demo_move04( void ) ;
static void ad_demo_move05( void ) ;
static void ad_demo_move06( void ) ;
static void ad_demo_move07( void ) ;
static void ad_demo_move08( void ) ;
static void ad_demo_move09( void ) ;
static void ad_demo_move0a( void ) ;
static void ad_demo_move0b( void ) ;
static void ad_demo_exit( void ) ;
static void ad_cam_set( int no ) ;
static void cam_move_pos_tar_set( CAM_WORK *cw, const VEC3 *eye, const VEC3 *target, Uint32 *time, Sint8 no ) ;
static void cam_move_pos_tar2( CAM_WORK *cw, const VEC3 *eye, const VEC3 *target, Uint32 *time, Sint8 no ) ;

/* the board's clock and the timer as the music started */
static Uint32 keep_sec ;
static Uint32 keep_usec ;
static Uint32 keep_msec ;
static Uint32 now_sec ;
static Uint32 now_usec ;
static Uint32 unk_0C1C4618 ;	/* never used */
static Uint32 keep_ck_sec ;	/* the clock then, in microseconds */

/* each part's cameras: keys of where the eye is, the point it looks at and the roll, and the
   times they are reached (the frames, in the last part); the last time is never reached */
static const Uint32 op0_time0[10] = {
	0, 8500000, 9942000, 16200000, 16620000, 16900000,
	17729842, 18368182, 19666194, 999999999,
} ;
static const VEC3 op0_eye0[10] = {
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, 373.0f }, { 0.0f, 170.0f, 373.0f },
} ;
static const VEC3 op0_target0[10] = {
	{ -38.0f, 211.0f, -735.0f }, { -38.0f, 211.0f, -735.0f },
	{ -38.0f, 211.0f, -735.0f }, { -1.0f, 209.0f, -745.0f },
	{ 0.0f, 207.0f, -746.0f }, { 0.0f, 195.0f, -746.0f },
	{ 0.0f, 195.0f, -746.0f }, { 0.0f, 195.0f, -746.0f },
	{ 0.0f, 195.0f, 296.0f }, { 0.0f, 195.0f, 296.0f },
} ;
static const Uint32 op0_time1[9] = {
	0, 8500000, 9620000, 16200000, 16900000, 17719203,
	18357543, 19666194, 999999999,
} ;
static const VEC3 op0_eye1[9] = {
	{ 0.0f, 0.0f, 873.0f }, { 0.0f, 0.0f, 873.0f },
	{ 0.0f, 0.0f, 873.0f }, { 0.0f, 0.0f, 645.0f },
	{ 0.0f, 0.0f, 337.0f }, { 0.0f, 0.0f, 337.0f },
	{ 0.0f, 0.0f, 343.0f }, { 130.0f, 0.0f, 22.0f },
	{ 130.0f, 0.0f, 22.0f },
} ;
static const VEC3 op0_target1[9] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 80.0f, 0.0f, 0.0f },
	{ 80.0f, 0.0f, 0.0f },
} ;
static const Uint32 op0_time2[9] = {
	0, 8500000, 16200000, 16620000, 17006390, 17729842,
	18368182, 19666194, 999999999,
} ;
static const VEC3 op0_eye2[8] = {
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, -668.0f }, { 0.0f, 170.0f, -668.0f },
	{ 0.0f, 170.0f, 373.0f }, { 0.0f, 170.0f, 373.0f },
} ;
static const VEC3 op0_target2[8] = {
	{ -38.0f, 211.0f, -735.0f }, { -1.0f, 209.0f, -745.0f },
	{ 0.0f, 207.0f, -746.0f }, { 0.0f, 195.0f, -746.0f },
	{ 0.0f, 195.0f, -746.0f }, { 0.0f, 195.0f, -746.0f },
	{ 0.0f, 195.0f, 296.0f }, { 0.0f, 195.0f, 296.0f },
} ;
static const VEC3 op1_eye0[40] = {
	{ -473.0f, 40.0f, 2280.0f }, { -254.0f, 40.0f, 2022.0f },
	{ 97.0f, 40.0f, 1420.0f }, { 496.0f, 40.0f, 688.0f },
	{ 794.0f, 40.0f, -59.0f }, { 742.0f, 50.0f, -645.0f },
	{ 600.0f, 50.0f, -1186.0f }, { 399.0f, 92.0f, -1741.0f },
	{ 304.19f, 155.45f, -2104.0f }, { 304.19f, 162.09f, -2208.83f },
	{ 304.19f, 162.09f, -2208.83f }, { 287.81f, 173.09f, -2259.23f },
	{ 287.81f, 173.66f, -2259.23f }, { 285.55f, 193.22f, -2297.29f },
	{ 285.55f, 193.22f, -2297.29f }, { 285.55f, 193.22f, -2297.29f },
	{ 285.55f, 193.22f, -2297.29f }, { 294.42f, 193.2265f, -2297.29f },
	{ 281.34f, 209.86f, -2335.01f }, { 281.34f, 209.86f, -2335.01f },
	{ -473.0f, 40.0f, 2280.0f }, { -254.0f, 40.0f, 2022.0f },
	{ 97.0f, 40.0f, 1420.0f }, { 496.0f, 40.0f, 688.0f },
	{ 794.0f, 40.0f, -59.0f }, { 742.0f, 50.0f, -645.0f },
	{ 600.0f, 50.0f, -1186.0f }, { 399.0f, 92.0f, -1741.0f },
	{ 304.19f, 135.45f, -2104.0f }, { 304.19f, 152.09f, -2208.83f },
	{ 304.19f, 152.09f, -2208.83f }, { 287.81f, 173.09f, -2259.23f },
	{ 287.81f, 173.66f, -2259.23f }, { 285.55f, 193.22f, -2297.29f },
	{ 285.55f, 193.22f, -2297.29f }, { 285.55f, 193.22f, -2297.29f },
	{ 285.55f, 193.22f, -2297.29f }, { 294.42f, 193.2265f, -2297.29f },
	{ 281.34f, 209.86f, -2335.01f }, { 281.34f, 209.86f, -2335.01f },
} ;
static const VEC3 op1_eye1[9] = {
	{ 436.0f, -92.0f, 38.0f }, { 436.0f, -92.0f, 38.0f },
	{ 59.0f, -92.0f, 39.0f }, { 12.0f, -92.0f, 39.0f },
	{ 12.0f, -92.0f, 39.0f }, { 369.0f, 30.0f, 35.0f },
	{ -9.0f, 30.0f, 35.0f }, { -56.0f, 30.0f, 35.0f },
	{ -56.0f, 30.0f, 35.0f },
} ;
static const VEC3 op1_target0[40] = {
	{ -434.0f, 40.0f, 2237.0f }, { -221.0f, 40.0f, 1981.0f },
	{ 118.0f, 40.0f, 1382.0f }, { 503.0f, 40.0f, 653.0f },
	{ 789.0f, 40.0f, -89.0f }, { 735.0f, 50.0f, -668.0f },
	{ 594.0f, 50.0f, -1203.0f }, { 395.0f, 92.0f, -1752.0f },
	{ 303.41f, 155.67f, -2107.56f }, { 303.41f, 162.3f, -2212.39f },
	{ 303.41f, 162.3f, -2212.39f }, { 287.02f, 173.31f, -2262.79f },
	{ 287.02f, 173.88f, -2262.79f }, { 284.76f, 193.44f, -2300.86f },
	{ 284.76f, 193.44f, -2300.86f }, { 284.76f, 193.44f, -2300.86f },
	{ 284.76f, 193.44f, -2300.86f }, { 293.63f, 193.44f, -2300.86f },
	{ 280.55f, 210.07f, -2338.58f }, { 280.55f, 210.07f, -2338.58f },
	{ -434.0f, 40.0f, 2237.0f }, { -221.0f, 40.0f, 1981.0f },
	{ 118.0f, 40.0f, 1382.0f }, { 503.0f, 40.0f, 653.0f },
	{ 789.0f, 40.0f, -89.0f }, { 735.0f, 50.0f, -668.0f },
	{ 594.0f, 50.0f, -1203.0f }, { 395.0f, 92.0f, -1752.0f },
	{ 303.41f, 135.67f, -2107.56f }, { 303.41f, 152.3f, -2212.39f },
	{ 303.41f, 152.3f, -2212.39f }, { 287.02f, 173.31f, -2262.79f },
	{ 287.02f, 173.88f, -2262.79f }, { 284.76f, 193.44f, -2300.86f },
	{ 284.76f, 193.44f, -2300.86f }, { 284.76f, 193.44f, -2300.86f },
	{ 284.76f, 193.44f, -2300.86f }, { 293.63f, 193.44f, -2300.86f },
	{ 280.55f, 210.07f, -2338.58f }, { 280.55f, 210.07f, -2338.58f },
} ;
static const VEC3 op1_target1[9] = {
	{ 432.0f, -84.0f, 0.0f }, { 432.0f, -84.0f, 0.0f },
	{ 54.0f, -84.0f, 0.0f }, { 7.0f, -84.0f, 0.0f },
	{ 7.0f, -84.0f, 0.0f }, { 378.0f, 31.0f, 0.0f },
	{ -4.0f, 31.0f, 0.0f }, { -51.0f, 31.0f, 0.0f },
	{ -51.0f, 31.0f, 0.0f },
} ;
static const Float op1_roll0[40] = {
	20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 8.091603f,
	0.76335907f, -5.6488533f, -10.229008f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
	20.0f, 8.091603f, 0.76335907f, -5.6488533f, -10.229008f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f,
} ;
static const Uint32 op1_time0[40] = {
	19666194, 19884947, 20103700, 20303431, 20655338, 21026267,
	21254531, 21454262, 21596927, 21901479, 21971565, 22018291,
	22174039, 22251917, 22261187, 22264895, 22368729, 23116894,
	23129159, 23239564, 23239565, 23455305, 23671045, 23868025,
	24215085, 24580905, 24806025, 25003005, 25143705, 25444078,
	25512718, 25558479, 25634743, 25672880, 25691035, 25698297,
	25901683, 26688034, 26700925, 999999999,
} ;
static const Uint32 op1_time1[9] = {
	19666194, 22045153, 22581124, 23145304, 23239565, 25621307,
	26157905, 26722745, 999999999,
} ;
static const VEC3 op2_eye0[66] = {
	{ 0.0f, 160.0f, 1500.0f }, { 0.0f, 160.0f, 1500.0f },
	{ 0.0f, 159.0f, 1374.0f }, { 0.0f, 174.0f, 1247.0f },
	{ 6.0f, 127.0f, 1122.0f }, { 10.0f, 196.0f, 1027.0f },
	{ -9.0f, 154.0f, 964.0f }, { 1.0f, 162.0f, 838.0f },
	{ 11.0f, 142.0f, 712.0f }, { 0.0f, 160.0f, 964.0f },
	{ 0.0f, 159.0f, 852.0f }, { 0.0f, 174.0f, 742.0f },
	{ 6.0f, 127.0f, 631.0f }, { 6.0f, 127.0f, 631.0f },
	{ -9.0f, 153.0f, 492.0f }, { 0.0f, 174.0f, 409.0f },
	{ 6.0f, 127.0f, 298.0f }, { 10.0f, 196.0f, 215.0f },
	{ -9.0f, 154.0f, 160.0f }, { 11.0f, 142.0f, 77.0f },
	{ 0.0f, 160.0f, -6.0f }, { 11.0f, 79.0f, -374.0f },
	{ 0.0f, 112.0f, -398.0f }, { 6.0f, 64.0f, -422.0f },
	{ 10.0f, 133.0f, -440.0f }, { -9.0f, 91.0f, -451.0f },
	{ 1.0f, 99.0f, -475.0f }, { 11.0f, 79.0f, -498.0f },
	{ 0.0f, 112.0f, -522.0f }, { 6.0f, 64.0f, -546.0f },
	{ 10.0f, 133.0f, -564.0f }, { -8.0f, 91.0f, -576.0f },
	{ -8.0f, 91.0f, -576.0f }, { 0.0f, 160.0f, 1500.0f },
	{ 0.0f, 160.0f, 1500.0f }, { 0.0f, 159.0f, 1374.0f },
	{ 0.0f, 174.0f, 1247.0f }, { 6.0f, 127.0f, 1122.0f },
	{ 10.0f, 196.0f, 1027.0f }, { -9.0f, 154.0f, 964.0f },
	{ 1.0f, 162.0f, 838.0f }, { 11.0f, 142.0f, 712.0f },
	{ 0.0f, 160.0f, 964.0f }, { 0.0f, 159.0f, 852.0f },
	{ 0.0f, 174.0f, 742.0f }, { 6.0f, 127.0f, 631.0f },
	{ 6.0f, 127.0f, 631.0f }, { -9.0f, 153.0f, 492.0f },
	{ 0.0f, 174.0f, 409.0f }, { 6.0f, 127.0f, 298.0f },
	{ 10.0f, 196.0f, 215.0f }, { -9.0f, 154.0f, 160.0f },
	{ 11.0f, 142.0f, 77.0f }, { 0.0f, 160.0f, -6.0f },
	{ 11.0f, 243.0f, -249.0f }, { 0.0f, 258.0f, -288.0f },
	{ 6.0f, 233.0f, -326.0f }, { 10.0f, 271.0f, -355.0f },
	{ -9.0f, 249.0f, -374.0f }, { 1.0f, 257.0f, -412.0f },
	{ 11.0f, 242.0f, -451.0f }, { 0.0f, 258.0f, -489.0f },
	{ 6.0f, 233.0f, -528.0f }, { 10.0f, 272.0f, -557.0f },
	{ -9.0f, 249.0f, -576.0f }, { -9.0f, 249.0f, -576.0f },
} ;
static const VEC3 op2_target0[66] = {
	{ 0.0f, 160.0f, 0.0f }, { 0.0f, 160.0f, 0.0f },
	{ 0.0f, 159.0f, -126.0f }, { 0.0f, 174.0f, -252.0f },
	{ 6.0f, 127.0f, -378.0f }, { 10.0f, 196.0f, -473.0f },
	{ -9.0f, 154.0f, -536.0f }, { 1.0f, 162.0f, -661.0f },
	{ 11.0f, 142.0f, -788.0f }, { 0.0f, 160.0f, -536.0f },
	{ 0.0f, 159.0f, -647.0f }, { 0.0f, 174.0f, -758.0f },
	{ 6.0f, 127.0f, -869.0f }, { 10.0f, 196.0f, -952.0f },
	{ -9.0f, 154.0f, -1007.0f }, { 0.0f, 174.0f, -1091.0f },
	{ 6.0f, 127.0f, -1201.0f }, { 10.0f, 196.0f, -1285.0f },
	{ -8.0f, 153.0f, -1340.0f }, { 11.0f, 142.0f, -1423.0f },
	{ 0.0f, 160.0f, -1506.0f }, { 11.0f, 79.0f, -1874.0f },
	{ 0.0f, 112.0f, -1898.0f }, { 6.0f, 64.0f, -1922.0f },
	{ 10.0f, 133.0f, -1939.0f }, { -9.0f, 91.0f, -1951.0f },
	{ 1.0f, 99.0f, -1975.0f }, { 11.0f, 79.0f, -1998.0f },
	{ 0.0f, 116.0f, -2022.0f }, { 6.0f, 64.0f, -2046.0f },
	{ 10.0f, 133.0f, -2064.0f }, { -9.0f, 91.0f, -2075.0f },
	{ -9.0f, 91.0f, -2075.0f }, { 0.0f, 160.0f, 0.0f },
	{ 0.0f, 160.0f, 0.0f }, { 0.0f, 159.0f, -126.0f },
	{ 0.0f, 174.0f, -252.0f }, { 6.0f, 127.0f, -378.0f },
	{ 10.0f, 196.0f, -473.0f }, { -9.0f, 154.0f, -536.0f },
	{ 1.0f, 162.0f, -661.0f }, { 11.0f, 142.0f, -788.0f },
	{ 0.0f, 160.0f, -536.0f }, { 0.0f, 159.0f, -647.0f },
	{ 0.0f, 174.0f, -758.0f }, { 6.0f, 127.0f, -869.0f },
	{ 10.0f, 196.0f, -952.0f }, { -9.0f, 154.0f, -1007.0f },
	{ 0.0f, 174.0f, -1091.0f }, { 6.0f, 127.0f, -1201.0f },
	{ 10.0f, 196.0f, -1285.0f }, { -8.0f, 153.0f, -1340.0f },
	{ 11.0f, 142.0f, -1423.0f }, { 0.0f, 160.0f, -1506.0f },
	{ 11.0f, 243.0f, -1749.0f }, { 0.0f, 258.0f, -1788.0f },
	{ 6.0f, 233.0f, -1826.0f }, { 10.0f, 272.0f, -1855.0f },
	{ -9.0f, 249.0f, -1874.0f }, { 1.0f, 257.0f, -1912.0f },
	{ 11.0f, 243.0f, -1951.0f }, { 0.0f, 258.0f, -1989.0f },
	{ 6.0f, 233.0f, -2027.0f }, { 10.0f, 272.0f, -2057.0f },
	{ -9.0f, 249.0f, -2076.0f }, { -9.0f, 249.0f, -2076.0f },
} ;
static const Uint32 op2_time0[66] = {
	26816993, 27145328, 27232884, 27320440, 27407996, 27473663,
	27517441, 27604997, 27692553, 28130360, 28230424, 28330488,
	28430552, 28505600, 28555632, 28630680, 28730744, 28805792,
	28855824, 28930872, 29005920, 29443726, 29495230, 29546734,
	29585362, 29611114, 29662618, 29714122, 29765626, 29817130,
	29855758, 29881510, 30319301, 30319302, 30656622, 30746574,
	30836526, 30926478, 30993942, 31038918, 31128870, 31218822,
	31668587, 31719987, 31771387, 31822787, 31861337, 31887037,
	31925587, 31976987, 32015537, 32041237, 32079787, 32118337,
	32568109, 32673933, 32779757, 32859125, 32912037, 33017861,
	33123685, 33229509, 33335333, 33414701, 33467613, 999999999,
} ;
static const Float op2_roll0[66] = {
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, -20.0f, -20.0f, -20.0f,
	-20.0f, -20.0f, -20.0f, 20.0f, 20.0f, 20.0f,
	20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
	20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
	20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
	20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
	20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
} ;
static const Uint32 op2_time1[9] = {
	27692572, 28130360, 29005938, 29443726, 29881514, 30319301,
	30319302, 34650255, 999999999,
} ;
static const VEC3 op2_eye1[9] = {
	{ 0.0f, 0.0f, 165.0f }, { 0.0f, 0.0f, 250.0f },
	{ 0.0f, 0.0f, 301.0f }, { 0.0f, 0.0f, 387.0f },
	{ 0.0f, 0.0f, 439.0f }, { 0.0f, 0.0f, 506.0f },
	{ 0.0f, 0.0f, 506.0f }, { 0.0f, 0.0f, 669.0f },
	{ 0.0f, 0.0f, 669.0f },
} ;
static const VEC3 op2_target1[9] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f },
} ;
static const Float op2_roll1[9] = {
	-10.0f, -14.16268f, -19.473684f, -23.636364f, -32.535885f, -40.0f,
	-3.0f, -20.0f, -20.0f,
} ;
static const VEC3 op3_eye0[46] = {
	{ 0.0f, 210.0f, 600.0f }, { 0.0f, 108.4178f, 360.9141f },
	{ 0.0f, 40.8057f, 201.594f }, { 0.0f, 18.7569f, 98.3806f },
	{ 0.0f, 16.3695f, 40.1726f }, { 0.0f, 15.7727f, 39.9935f },
	{ 0.0f, 15.3933f, 39.5456f }, { -0.0732f, 15.707f, 39.0977f },
	{ 0.2083f, 15.2124f, 38.6499f }, { -0.0132f, 15.2887f, 38.202f },
	{ 0.0333f, 15.4996f, 37.9333f }, { 0.0488f, 15.5705f, 26.8452f },
	{ 0.0632f, 15.6413f, 27.0605f }, { -0.095f, 15.1767f, 26.7013f },
	{ 0.0275f, 15.8453f, 26.341f }, { -0.0811f, 15.263f, 25.9807f },
	{ -0.0357f, 15.4017f, 25.8632f }, { 0.0125f, 15.5403f, 16.8015f },
	{ 0.0606f, 15.679f, 16.905f }, { 0.1492f, 15.9563f, 16.6639f },
	{ 0.0f, 15.261f, 16.0542f }, { -0.0818f, 15.7043f, 15.4446f },
	{ -0.036f, 15.5608f, 14.9562f }, { -0.0243f, 15.5249f, 12.9995f },
	{ -0.0126f, 15.489f, 13.085f }, { 0.0341f, 15.3454f, 12.535f },
	{ -0.0631f, 15.7145f, 11.8474f }, { 0.2517f, 15.16f, 11.1597f },
	{ 0.2419f, 15.6479f, 10.4719f }, { -0.3859f, 15.4165f, 9.7842f },
	{ -0.0069f, 15.6522f, 9.0965f }, { 0.0f, 15.967f, 7.7211f },
	{ 0.0f, 17.3138f, 6.0685f }, { 0.0f, 18.778f, 4.3456f },
	{ 0.0f, 20.2422f, 2.6228f }, { 0.0f, 21.915f, 0.9f },
	{ 0.0f, 25.4934f, -0.8229f }, { 0.0f, 32.6501f, -7.2431f },
	{ 0.0f, 36.2284f, -12.0894f }, { 0.0f, 39.8069f, -16.9356f },
	{ 0.0f, 43.3852f, -21.7819f }, { 0.0f, 46.9635f, -26.6282f },
	{ 0.0f, 50.5419f, -31.4744f }, { 0.0f, 54.1202f, -36.3207f },
	{ 0.0f, 55.5516f, -38.2592f }, { 0.0f, 55.5516f, -38.2592f },
} ;
static const VEC3 op3_target0[46] = {
	{ 0.0f, 172.4015f, 523.4484f }, { 0.0f, 65.7259f, 207.2067f },
	{ 0.0f, 22.7044f, 53.6872f }, { 0.0f, 20.0813f, 12.0186f },
	{ 0.0f, 15.5f, -61.2047f }, { 0.0f, 15.5f, -61.2145f },
	{ 0.0f, 15.5f, -61.239f }, { 0.0f, 15.5f, -61.2634f },
	{ 0.0f, 15.5f, -61.2878f }, { 0.0f, 15.5f, -61.3122f },
	{ 0.0f, 15.5f, -61.3269f }, { 0.0f, 15.5f, -61.3318f },
	{ 0.0f, 15.5f, -61.3367f }, { 0.0f, 15.5f, -61.3611f },
	{ 0.0f, 15.5f, -61.3855f }, { 0.0f, 15.5f, -61.41f },
	{ 0.0f, 15.5f, -61.4149f }, { 0.0f, 15.5f, -61.4197f },
	{ 0.0f, 15.5f, -61.4246f }, { 0.0f, 15.5f, -61.4344f },
	{ 0.0f, 15.5f, -61.4588f }, { 0.0f, 15.5f, -61.4833f },
	{ 0.0f, 15.5f, -61.5028f }, { 0.0f, 15.5f, -61.6031f },
	{ 0.0f, 15.5391f, -61.7032f }, { 0.0f, 15.7016f, -62.1036f },
	{ 0.0f, 15.9047f, -62.6041f }, { 0.0f, 16.1078f, -63.1057f },
	{ 0.0f, 16.3109f, -63.6052f }, { 0.0f, 16.514f, -64.1057f },
	{ 0.0f, 16.7171f, -64.6062f }, { 0.0f, 18.2847f, -65.6073f },
	{ 0.0f, 20.5523f, -66.8238f }, { 0.0f, 22.82f, -68.0952f },
	{ 0.0f, 26.3768f, -69.3667f }, { 0.0f, 36.3654f, -70.6382f },
	{ 0.0f, 46.354f, -71.9096f }, { 0.0f, 66.3312f, -74.9856f },
	{ 0.0f, 76.3198f, -78.9408f }, { 0.0f, 86.3085f, -82.896f },
	{ 0.0f, 96.297f, -86.8513f }, { 0.0f, 106.2856f, -90.8065f },
	{ 0.0f, 116.2742f, -94.7617f }, { 0.0f, 126.2629f, -98.717f },
	{ 0.0f, 130.2317f, -100.204f }, { 0.0f, 130.2317f, -100.204f },
} ;
static const Uint32 op3_time0[46] = {
	34816921, 34992871, 35098441, 35168821, 35309581, 35344771,
	35432746, 35520721, 35608696, 35696671, 35749456, 35749468,
	35782796, 35949436, 36116076, 36282716, 36316044, 36116077,
	36232690, 36266008, 36349303, 36432598, 36499234, 36515900,
	36537638, 36624590, 36733280, 36841970, 36950660, 37059350,
	37168040, 37385420, 37581080, 37723130, 37865180, 38007230,
	38149280, 38433380, 38575430, 38717480, 38859530, 39001580,
	39143630, 39285680, 39342500, 999999999,
} ;
static const Uint32 op3_cut[12] = {
	34816921, 35063251, 35291986, 35749468, 36116077, 36515900,
	37254992, 37428896, 37812578, 38327018, 39175844, 999999999,
} ;
static const Uint32 op3_time1[3] = {
	34816921, 37532281, 999999999,
} ;
static const VEC3 op3_eye1[3] = {
	{ 3.0f, 60.0f, 0.0f }, { 18.0f, 22.0f, 14.0f },
	{ 18.0f, 22.0f, 14.0f },
} ;
static const VEC3 op3_target1[3] = {
	{ 3.0f, 0.0f, -0.5f }, { 6.0f, 0.0f, 2.0f },
	{ 6.0f, 0.0f, 2.0f },
} ;
static const Float op3_roll1[3] = {
	-25.0f, 360.0f, 360.0f,
} ;
static const VEC3 op3_eye2[22] = {
	{ 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -1.0f },
	{ 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 1.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const VEC3 op3_target2[22] = {
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
	{ 0.0f, 0.0f, -5.0f }, { 0.0f, 0.0f, -5.0f },
} ;
static const Uint32 op3_time2[22] = {
	34839549, 35043201, 35269481, 35382621, 35495761, 35608901,
	35722041, 35835181, 35948321, 36061461, 36174601, 36287741,
	36400881, 36514021, 36627161, 36740301, 36853441, 36966581,
	37079721, 37192861, 37306001, 999999999,
} ;
static const VEC3 op4_eye0[32] = {
	{ -537.103f, 58.028f, 500.475f }, { -460.085f, 58.074f, 522.326f },
	{ -378.547f, 58.6591f, 538.6393f }, { -306.572f, 59.209f, 549.886f },
	{ -241.613f, 60.078f, 545.91f }, { -181.064f, 61.954f, 534.262f },
	{ -122.892f, 66.105f, 512.004f }, { -62.657f, 73.972f, 477.493f },
	{ -3.258f, 82.668f, 432.696f }, { 54.096f, 92.13f, 372.72f },
	{ 103.503f, 101.957f, 305.897f }, { 146.355f, 113.948f, 212.896f },
	{ 178.583f, 125.97f, 122.094f }, { 191.707f, 139.396f, 33.39f },
	{ 195.694f, 157.172f, -51.395f }, { 177.371f, 176.463f, -130.715f },
	{ 131.497f, 196.556f, -198.779f }, { 48.502f, 215.869f, -256.448f },
	{ -44.3482f, 234.899f, -308.439f }, { -144.287f, 256.093f, -320.096f },
	{ -238.35f, 278.501f, -289.856f }, { -331.143f, 302.108f, -220.179f },
	{ -397.223f, 327.339f, -132.501f }, { -447.191f, 354.74f, -38.144f },
	{ -461.658f, 386.519f, 52.893f }, { -450.198f, 427.588f, 150.288f },
	{ -417.066f, 493.698f, 251.345f }, { -358.785f, 603.928f, 361.42f },
	{ -279.15f, 742.533f, 463.889f }, { -148.839f, 923.62f, 561.056f },
	{ 0.0f, 1110.0f, 668.275f }, { 0.0f, 1110.0f, 668.275f },
} ;
static const VEC3 op4_target0[32] = {
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
	{ -300.0f, 0.0f, 0.0f }, { -300.0f, 0.0f, 0.0f },
} ;
static const Uint32 op4_time0[32] = {
	39342595, 39431495, 39520395, 39609295, 39698195, 39787095,
	39875995, 39964895, 40053795, 40142695, 40231595, 40320495,
	40409395, 40498295, 40587195, 40676095, 40764995, 40853895,
	40942795, 41031695, 41120595, 41209495, 41298395, 41387295,
	41476195, 41565095, 41653995, 41742895, 41831795, 41920695,
	42009595, 999999999,
} ;
static const Float op4_roll0[32] = {
	15.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
	15.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
	15.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
	15.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
	15.0f, 15.0f, 15.0f, 15.0f, 15.0f, 15.0f,
	15.0f, 15.0f,
} ;
static const VEC3 op5_eye0[26] = {
	{ 0.0f, 1110.0f, 668.27f }, { 0.0f, 1106.44f, 668.27f },
	{ 0.0f, 1090.8f, 668.27f }, { 0.0f, 1064.37f, 668.27f },
	{ 0.0f, 1028.43f, 668.27f }, { 0.0f, 984.07f, 668.27f },
	{ 0.0f, 932.35f, 668.27f }, { 0.0f, 874.34f, 668.27f },
	{ 0.0f, 811.07f, 668.27f }, { 0.0f, 743.61f, 668.27f },
	{ 0.0f, 673.01f, 668.27f }, { 0.0f, 600.38f, 668.27f },
	{ 0.0f, 527.72f, 668.27f }, { 0.0f, 593.05f, 668.27f },
	{ 0.0f, 665.82f, 668.27f }, { 0.0f, 736.67f, 668.27f },
	{ 0.0f, 804.5f, 668.27f }, { 0.0f, 868.23f, 668.27f },
	{ 0.0f, 926.82f, 668.27f }, { 0.0f, 979.21f, 668.27f },
	{ 0.0f, 1024.36f, 668.27f }, { 0.0f, 1061.19f, 668.27f },
	{ 0.0f, 1088.62f, 668.27f }, { 0.0f, 1105.42f, 668.27f },
	{ 0.0f, 1110.0f, 668.27f }, { 0.0f, 1110.0f, 668.27f },
} ;
static const VEC3 op5_target0[26] = {
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
} ;
static const Sint32 op5_frame0[26] = {
	1, 10, 20, 30, 40, 50, 60, 70, 80, 90,
	100, 110, 120, 130, 140, 150, 160, 170, 180, 190,
	200, 210, 220, 230, 240, 9999,
} ;
static const VEC3 op5_key1[12] = {
	{ 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f },
	{ 0.0f, -3.21f, 1.0f }, { 0.0f, 4.0f, 1.0f },
	{ 0.0f, 1.01f, 1.0f }, { 0.0f, -1.61f, 1.0f },
	{ 0.0f, 2.03f, 1.0f }, { 0.0f, -2.05f, 1.0f },
	{ 0.0f, 3.44f, 1.0f }, { 0.0f, -2.88f, 1.0f },
	{ 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f },
} ;
static const Sint32 op5_frame1[12] = {
	1, 60, 61, 62, 63, 64, 65, 66, 67, 68,
	69, 9999,
} ;

/****************************************************************/
/*			The opening: the time since the music started,		*/
/*			and the scene										*/
/****************************************************************/
void AdDemoMain( void )
{
	static void ( *opening_jmp[] )( void ) = {
		ad_demo_init,
		ad_demo_init_wait,
		ad_demo_move00,
		ad_demo_move01,
		ad_demo_move02,
		ad_demo_move03,
		ad_demo_move04,
		ad_demo_move05,
		ad_demo_move06,
		ad_demo_move07,
		ad_demo_move08,
		ad_demo_move09,
		ad_demo_move0a,
		ad_demo_move0b,
		ad_demo_exit,
	} ;
#ifndef TARGET_DC
	RTC_TIME tm ;
#endif

	if( Sys->r_no_2 >= 3 ){
		ck_sec = tmr_micro_get() ;
#ifdef TARGET_DC
		ck_sec = ( Sint32 )( ck_sec - keep_msec ) < 0 ? -( Sint32 )( ck_sec - keep_msec )
			: ( Sint32 )( ck_sec - keep_msec ) ;
#else
		ck_sec = ck_sec - keep_msec ;
#endif
	}
	opening_jmp[Sys->r_no_2]() ;
}

/*==============================================================*/
/*	The first part: set up once the loads are done				*/
/*==============================================================*/
static void ad_demo_init( void )
{
	RTC_TIME tm ;

	rtc_time_get( &tm ) ;
	if( LoadBusyCheck() ) return ;
	Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	Sys->cnt_2 = 0 ;
	screen_init() ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	keep_sec = 0 ;
	keep_usec = 0 ;
	now_sec = 0 ;
	now_usec = 0 ;
	keep_ck_sec = 0 ;
	ck_sec = 0 ;
	camera_init( 0 ) ;
	ad_cam_set( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 0 ) ;
	op_sound_load() ;
	Sys->r_no_2 ++ ;
#ifdef TARGET_DC
	Sys->cnt_2 = 240 ;
#else
	Sys->cnt_2 = 4 ;
#endif
}

/*==============================================================*/
/*	Its scene's data, then four frames							*/
/*==============================================================*/
static void ad_demo_init_wait( void )
{
	RTC_TIME tm ;

	rtc_time_get( &tm ) ;
#ifdef TARGET_DC
	if( Sys->cnt_2 == 240 ) scene_load( SCENE_OPENING_1 ) ;
	if( Sys->cnt_2 == 239 ){
		bgm_load( BGM_OPEN ) ;
		bgm_prepare() ;
	}
#else
	if( Sys->cnt_2 == 4 ) scene_load( SCENE_OPENING_1 ) ;
#endif
	if( -- Sys->cnt_2 <= 0 ){
		Sys->cnt_2 = 0 ;
		Sys->r_no_2 ++ ;
	}
}

/*==============================================================*/
/*	The music, and the time it starts							*/
/*==============================================================*/
static void ad_demo_move00( void )
{
	RTC_TIME tm ;

	rtc_time_get( &tm ) ;
	ad_demo_set00() ;
	ad_demo_set01() ;
	ad_demo_set02() ;
#ifdef TARGET_DC
	ad_demo_set03() ;
#endif
	Sys->cnt_0 = 1400 ;
#ifdef TARGET_DC
	bgm_start() ;
#else
	bgm_req( BGM_OPEN ) ;
#endif
	rtc_time_get( &tm ) ;
	keep_sec = tm.sec ;
	keep_usec = tm.usec ;
	keep_ck_sec = tm.sec * 1000000 + tm.usec ;
	keep_msec = tmr_micro_get() ;
	now_sec = 0 ;
	now_usec = 0 ;
	Sys->r_no_2 ++ ;
}

/*==============================================================*/
static void ad_demo_move01( void )
{
	Sys->cnt_2 ++ ;
	switch( Sys->r_no_6 ){
	case 0:
		if( ck_sec >= 3083578 ){
			CpSnd_sl_vo_Req( 0, 8, 0 ) ;
			Sys->r_no_6 ++ ;
		}
		break ;
	case 1:
		if( ck_sec >= 19499528 ){
			screen_fade_set( -1, 6, SCREEN_FADE_OUT ) ;
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 6 ;
		}
		break ;
	case 2:
		if( -- Sys->cnt_0 < 0 ) Sys->r_no_2 ++ ;
		break ;
	}
	ad_cam_set( 1 ) ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	Work_move( 3 ) ;
#ifdef TARGET_DC
	Work_move( 4 ) ;
#endif
	GameTransSet( scene_disp ) ;
}

/*==============================================================*/
/*	The second part												*/
/*==============================================================*/
static void ad_demo_move02( void )
{
	Sys->cnt_2 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	ad_cam_set( 2 ) ;
	bg_set( 0 ) ;
	fog_init( 2 ) ;
	scene_load( SCENE_OPENING_2 ) ;
	ad_demo_set10() ;
	ad_demo_set11() ;
	Sys->cnt_0 = 750 ;
	Sys->r_no_2 ++ ;
	Sys->r_no_6 = 0 ;
	screen_fade_set( -1, 4, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void ad_demo_move03( void )
{
	Sys->cnt_2 ++ ;
	switch( Sys->r_no_6 ){
	case 0:
		if( ck_sec >= 26650327 ){
			screen_fade_set( -1, 8, SCREEN_FADE_OUT ) ;
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 8 ;
		}
		break ;
	case 1:
		if( -- Sys->cnt_0 < 0 ) Sys->r_no_2 ++ ;
		break ;
	}
	ad_cam_set( 3 ) ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	fog_move() ;
	GameTransSet( scene_disp ) ;
}

/*==============================================================*/
/*	The third part: its cuts between two pairs of cameras		*/
/*==============================================================*/
static void ad_demo_move04( void )
{
	Sys->cnt_2 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	ad_cam_set( 4 ) ;
	bg_set( 0 ) ;
	fog_init( 2 ) ;
	scene_load( SCENE_OPENING_3 ) ;
	ad_demo_set20() ;
	ad_demo_set21() ;
	Sys->cnt_0 = 490 ;
	Sys->r_no_2 ++ ;
	Sys->r_no_7 = 0 ;
	Sys->r_no_6 = 0 ;
	screen_fade_set( -1, 4, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void ad_demo_move05( void )
{
	Sys->cnt_2 ++ ;
	switch( Sys->r_no_6 ){
	case 0:
		if( ck_sec >= 34650255 ){
			screen_fade_set( -1, 6, SCREEN_FADE_OUT ) ;
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 6 ;
		}
		break ;
	case 1:
		if( -- Sys->cnt_0 < 0 ) Sys->r_no_2 ++ ;
		break ;
	}
	ad_cam_set( 5 ) ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	Work_move( 4 ) ;
	fog_move() ;
	switch( Sys->r_no_7 ){
	case 0:
		if( ck_sec >= 27692572 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_a ) ;
		break ;
	case 1:
		if( ck_sec >= 28130360 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_b ) ;
		break ;
	case 2:
		if( ck_sec >= 29005938 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_a ) ;
		break ;
	case 3:
		if( ck_sec >= 29443726 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_b ) ;
		break ;
	case 4:
		if( ck_sec >= 29881514 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_a ) ;
		break ;
	case 5:
		if( ck_sec >= 30319302 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_b ) ;
		break ;
	case 6:
		if( ck_sec >= 31218826 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_a ) ;
		break ;
	case 7:
		if( ck_sec >= 31668587 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_b ) ;
		break ;
	case 8:
		if( ck_sec >= 32118348 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_a ) ;
		break ;
	case 9:
		if( ck_sec >= 32568109 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_b ) ;
		break ;
	case 10:
		if( ck_sec >= 33467633 ) Sys->r_no_7 ++ ;
		GameTransSet( scene_disp_a ) ;
		break ;
	case 11:
		GameTransSet( scene_disp_b ) ;
		break ;
	}
}

/*==============================================================*/
/*	The fourth part												*/
/*==============================================================*/
static void ad_demo_move06( void )
{
	Sys->cnt_2 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	ad_cam_set( 6 ) ;
	bg_set( 0 ) ;
	fog_init( 2 ) ;
	scene_load( SCENE_OPENING_4 ) ;
	ad_demo_set30() ;
	ad_demo_set31() ;
	ad_demo_set32() ;
	Sys->cnt_0 = 190 ;
	Sys->r_no_2 ++ ;
	Sys->r_no_6 = 0 ;
	screen_fade_set( -1, 4, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void ad_demo_move07( void )
{
	Sys->cnt_2 ++ ;
	switch( Sys->r_no_6 ){
	case 0:
		if( ck_sec >= 39175929 ){
			screen_fade_set( -1, 6, SCREEN_FADE_OUT ) ;
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 6 ;
		}
		break ;
	case 1:
		if( -- Sys->cnt_0 < 0 ) Sys->r_no_2 ++ ;
		break ;
	}
	ad_cam_set( 7 ) ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	Work_move( 3 ) ;
	fog_move() ;
#ifdef TARGET_DC
	GameTransSet( scene_disp_k ) ;
#else
	GameTransSet( scene_disp ) ;
#endif
}

/*==============================================================*/
/*	The fifth part												*/
/*==============================================================*/
static void ad_demo_move08( void )
{
	Sys->cnt_2 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	ad_cam_set( 8 ) ;
	bg_set( 0 ) ;
	fog_init( 1 ) ;
	scene_load( SCENE_OPENING_5 ) ;
	ad_demo_set40() ;
#ifdef TARGET_DC
	ad_demo_set41() ;
#endif
	Sys->cnt_0 = 220 ;
	Sys->r_no_2 ++ ;
	Sys->r_no_6 = 0 ;
	screen_fade_set( -1, 4, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void ad_demo_move09( void )
{
	Sys->cnt_2 ++ ;
	switch( Sys->r_no_6 ){
	case 0:
		if( ck_sec >= 41842929 ){
			screen_fade_set( -1, 6, SCREEN_FADE_OUT ) ;
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 6 ;
		}
		break ;
	case 1:
		if( -- Sys->cnt_0 < 0 ) Sys->r_no_2 ++ ;
		break ;
	}
	ad_cam_set( 9 ) ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	fog_move() ;
#ifdef TARGET_DC
	GameTransSet( scene_disp_j ) ;
#else
	GameTransSet( scene_disp ) ;
#endif
}

/*==============================================================*/
/*	The last part: the narrator, and after a second the			*/
/*	attract's messages											*/
/*==============================================================*/
static void ad_demo_move0a( void )
{
	Sys->cnt_2 = 0 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	camera_init( 0 ) ;
	ad_cam_set( 10 ) ;
	bg_set( 0 ) ;
	fog_init( 1 ) ;
	scene_load( SCENE_OPENING_6 ) ;
	ad_demo_set50() ;
	ad_demo_set51() ;
	Sys->cnt_0 = 590 ;
	Sys->r_no_2 ++ ;
	Sys->r_no_6 = 0 ;
	screen_fade_set( -1, 8, SCREEN_FADE_IN ) ;
}

/*==============================================================*/
static void ad_demo_move0b( void )
{
	if( ++ Sys->cnt_2 > 60 ){
		copyright_disp() ;
		GameTransSet( attract_disp ) ;
		demo_insert_disp() ;
		demo_credit_disp() ;
	}
	switch( Sys->r_no_6 ){
	case 0:
		if( ck_sec >= 42500000 ){
			CpSnd_sl_vo_Req( 4, 8, 0 ) ;
			Sys->r_no_6 ++ ;
		}
		break ;
	case 1:
		if( ck_sec >= 46016923 ){
			CpSnd_sl_vo_Req( 1, 8, 0 ) ;
			Sys->r_no_6 ++ ;
		}
		break ;
	case 2:
		if( ck_sec >= 49500000 ){
			if( Sys->country_flag == 0 ) CpSnd_sl_vo_Req( 2, 8, 0 ) ;
			else CpSnd_sl_vo_Req( 3, 8, 0 ) ;
			Sys->r_no_6 ++ ;
		}
		break ;
	case 3:
		if( -- Sys->cnt_0 < 0 ){
			screen_fade_set( -1, 8, SCREEN_FADE_OUT ) ;
			Sys->r_no_6 ++ ;
			Sys->cnt_0 = 8 ;
		}
		break ;
	case 4:
		if( -- Sys->cnt_0 < 0 ) Sys->r_no_2 ++ ;
		break ;
	}
	ad_cam_set( 11 ) ;
	Work_move( 0 ) ;
	Work_move( 1 ) ;
	Work_move( 5 ) ;
	fog_move() ;
	GameTransSet( scene_disp ) ;
}

/*==============================================================*/
/*	The end: the task's next step								*/
/*==============================================================*/
static void ad_demo_exit( void )
{
	Sys->r_no_1 ++ ;
	Sys->r_no_2 = Sys->r_no_3 = Sys->r_no_4 = Sys->r_no_5 = Sys->r_no_6 = Sys->r_no_7 = 0 ;
	screen_init() ;
}

/*==============================================================*/
/*	The cameras of each part: set up (the even numbers) and		*/
/*	moved through their keys (the odd); the tables are in		*/
/*	tenths of the world's units. The key routines take the		*/
/*	times as a plain pointer, so the const tables are cast		*/
/*	The statements under if( 0 ) are never run and compile to	*/
/*	no code; SHC still counts what they use when it hands out	*/
/*	the registers, so each program has its own					*/
/*==============================================================*/
static void ad_cam_set( int no )
{
	CAM_WORK *cw ;
	int n ;		/* the dead statements alone use n and f */
#ifdef TARGET_DC
	const VEC3 *eye ;	/* the eye keys two cameras start from */
#else
	Float f ;
#endif

	switch( no ){
	case 0:
#ifdef TARGET_DC
		eye = op0_eye0 ;
		cam_w[0].pos = *eye ;
#else
		cam_w[0].pos = op0_eye0[0] ;
#endif
		cam_w[0].tar = op0_target0[0] ;
		cam_w[0].ang = 60.0f ;
		cam_w[0].shift_y = 0.0f ;
#ifdef TARGET_DC
		cam_w[1].pos = *eye ;
		cam_w[1].tar = op0_target0[0] ;
		cam_w[1].ang = 60.0f ;
#else
		cam_w[1].pos = op0_eye1[0] ;
		cam_w[1].tar = op0_target1[0] ;
		cam_w[1].ang = 55.0f ;
#endif
		cam_w[1].shift_y = 0.0f ;
		cw = &cam_w[2] ;
		cw->pos = op0_eye2[0] ;
		cw->tar = op0_target2[0] ;
		cw->ang = 60.0f ;
#ifndef TARGET_DC
		if( 0 ){	/* left out of the build */
			n = Sys->r_no_5 ;
			Sys->r_no_6 = n * n * n * n * n * n * n * n * n * n * n ;
			n = Sys->r_no_5 ;
			Sys->r_no_7 = n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n ;
		}
#endif
		cw->shift_y = 0.0f ;
#ifdef TARGET_DC
		cw = &cam_w[3] ;
		cw->pos = op0_eye1[0] ;
		cw->tar = op0_target1[0] ;
		cw->ang = 55.0f ;
		cw->shift_y = 0.0f ;
#endif
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		break ;
	case 1:
		if( ck_sec >= op0_time0[Sys->r_no_3] ){
			cam_move_pos_tar_set( &cam_w[0], op0_eye0, op0_target0, ( Uint32 * )op0_time0, Sys->r_no_3 ) ;
			Sys->r_no_3 ++ ;
		} else cam_move_pos_tar2( &cam_w[0], op0_eye0, op0_target0, ( Uint32 * )op0_time0, Sys->r_no_3 ) ;
#ifndef TARGET_DC
		if( 0 ) f = op0_eye1[Sys->r_no_5].x ;	/* left out of the build */
#endif
		cam_w[0].pos.x *= 10.0f ;
		cam_w[0].pos.y *= 10.0f ;
		cam_w[0].pos.z *= 10.0f ;
		cam_w[0].tar.x *= 10.0f ;
		cam_w[0].tar.y *= 10.0f ;
		cam_w[0].tar.z *= 10.0f ;
#ifdef TARGET_DC
		/* the second camera follows the first; part 0's second keys move a fourth */
		cam_w[1].pos = cam_w[0].pos ;
		cam_w[1].tar = cam_w[0].tar ;
		if( ck_sec >= op0_time1[Sys->r_no_4] ){
			cam_move_pos_tar_set( &cam_w[3], op0_eye1, op0_target1, ( Uint32 * )op0_time1, Sys->r_no_4 ) ;
			Sys->r_no_4 ++ ;
		} else cam_move_pos_tar2( &cam_w[3], op0_eye1, op0_target1, ( Uint32 * )op0_time1, Sys->r_no_4 ) ;
#else
		if( ck_sec >= op0_time1[Sys->r_no_4] ){
			cam_move_pos_tar_set( &cam_w[1], op0_eye1, op0_target1, ( Uint32 * )op0_time1, Sys->r_no_4 ) ;
			Sys->r_no_4 ++ ;
		} else cam_move_pos_tar2( &cam_w[1], op0_eye1, op0_target1, ( Uint32 * )op0_time1, Sys->r_no_4 ) ;
#endif
		if( ck_sec >= op0_time2[Sys->r_no_5] ){
			cam_move_pos_tar_set( &cam_w[2], op0_eye2, op0_target2, ( Uint32 * )op0_time2, Sys->r_no_5 ) ;
			Sys->r_no_5 ++ ;
		} else cam_move_pos_tar2( &cam_w[2], op0_eye2, op0_target2, ( Uint32 * )op0_time2, Sys->r_no_5 ) ;
		cam_w[2].pos.x *= 10.0f ;
		cam_w[2].pos.y *= 10.0f ;
		cam_w[2].pos.z *= 10.0f ;
		cam_w[2].tar.x *= 10.0f ;
		cam_w[2].tar.y *= 10.0f ;
		cam_w[2].tar.z *= 10.0f ;
		break ;
	case 2:
		cam_w[0].pos = op1_eye0[0] ;
		cam_w[0].tar = op1_target0[0] ;
		cam_w[0].roll_deg = op1_roll0[0] ;
		cam_w[0].ang = 55.0f ;
		cam_w[0].shift_y = 0.0f ;
#ifndef TARGET_DC
		if( 0 ) f = op1_target0[Sys->r_no_5].x ;	/* left out of the build */
#else
		if( 0 ){	/* left out of the build */
			n = Sys->r_no_5 ;
			Sys->cnt_0 = 0 ;
			Sys->cnt_1 = 0 ;
			Sys->cnt_2 = 0 ;
			Sys->cnt_3 = 0 ;
			Sys->r_no_6 = n * n * n * n * n * n * n * n * n * n * n * n * n * n * n ;
			n = Sys->r_no_5 ;
			Sys->r_no_7 = n * n * n * n * n * n * n * n * n * n * n * n * n * n * n ;
		}
#endif
		cw = &cam_w[1] ;
		cw->pos = op1_eye1[0] ;
		cw->tar = op1_target1[0] ;
		cw->ang = 140.0f ;
		cw->shift_y = 0.0f ;
		cw->roll = DEG_ANG( 10.0f ) ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 3:
		if( ck_sec >= op1_time0[Sys->r_no_3] ){
			cam_move_pos_tar_set( &cam_w[0], op1_eye0, op1_target0, ( Uint32 * )op1_time0, Sys->r_no_3 ) ;
			cam_w[0].roll_deg = op1_roll0[Sys->r_no_3] ;
			Sys->r_no_3 ++ ;
		} else {
			cam_move_pos_tar2( &cam_w[0], op1_eye0, op1_target0, ( Uint32 * )op1_time0, Sys->r_no_3 ) ;
			cam_w[0].roll_deg = op1_roll0[Sys->r_no_3 - 1] + ( op1_roll0[Sys->r_no_3] - op1_roll0[Sys->r_no_3 - 1] )
				/ ( Float )( op1_time0[Sys->r_no_3] - op1_time0[Sys->r_no_3 - 1] ) * ( Float )( ck_sec - op1_time0[Sys->r_no_3 - 1] ) ;
		}
		cam_w[0].roll = DEG_ANG( cam_w[0].roll_deg ) ;
		cam_w[0].pos.x *= 10.0f ;
		cam_w[0].pos.y *= 10.0f ;
		cam_w[0].pos.z *= 10.0f ;
		cam_w[0].tar.x *= 10.0f ;
		cam_w[0].tar.y *= 10.0f ;
		cam_w[0].tar.z *= 10.0f ;
		if( ck_sec >= op1_time1[Sys->r_no_4] ){
			cam_move_pos_tar_set( &cam_w[1], op1_eye1, op1_target1, ( Uint32 * )op1_time1, Sys->r_no_4 ) ;
			Sys->r_no_4 ++ ;
		} else cam_move_pos_tar2( &cam_w[1], op1_eye1, op1_target1, ( Uint32 * )op1_time1, Sys->r_no_4 ) ;
		break ;
	case 4:
		cw = &cam_w[0] ;
		cw->pos = op2_eye0[0] ;
		cw->tar = op2_target0[0] ;
		cw->roll_deg = op2_roll0[0] ;
		cw->ang = 55.0f ;
		cw->shift_y = 0.0f ;
		cw = &cam_w[1] ;
		cw->pos = op2_eye1[0] ;
		cw->tar = op2_target1[0] ;
		cw->roll_deg = op2_roll1[0] ;
		cw->ang = 55.0f ;
		cw->shift_y = 0.0f ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 5:
		if( ck_sec >= op2_time0[Sys->r_no_3] ){
			cam_move_pos_tar_set( &cam_w[0], op2_eye0, op2_target0, ( Uint32 * )op2_time0, Sys->r_no_3 ) ;
			cam_w[0].roll_deg = op2_roll0[Sys->r_no_3] ;
			Sys->r_no_3 ++ ;
		} else {
			cam_move_pos_tar2( &cam_w[0], op2_eye0, op2_target0, ( Uint32 * )op2_time0, Sys->r_no_3 ) ;
			cam_w[0].roll_deg = op2_roll0[Sys->r_no_3 - 1] + ( op2_roll0[Sys->r_no_3] - op2_roll0[Sys->r_no_3 - 1] )
				/ ( Float )( op2_time0[Sys->r_no_3] - op2_time0[Sys->r_no_3 - 1] ) * ( Float )( ck_sec - op2_time0[Sys->r_no_3 - 1] ) ;
		}
		cam_w[0].roll = DEG_ANG( cam_w[0].roll_deg ) ;
		cam_w[0].pos.x *= 10.0f ;
		cam_w[0].pos.y *= 10.0f ;
		cam_w[0].pos.z *= 10.0f ;
		cam_w[0].tar.x *= 10.0f ;
		cam_w[0].tar.y *= 10.0f ;
		cam_w[0].tar.z *= 10.0f ;
		if( ck_sec >= op2_time1[Sys->r_no_4] ){
			cam_move_pos_tar_set( &cam_w[1], op2_eye1, op2_target1, ( Uint32 * )op2_time1, Sys->r_no_4 ) ;
			cam_w[1].roll_deg = op2_roll1[Sys->r_no_4] ;
			Sys->r_no_4 ++ ;
		} else {
			cam_move_pos_tar2( &cam_w[1], op2_eye1, op2_target1, ( Uint32 * )op2_time1, Sys->r_no_4 ) ;
			cam_w[1].roll_deg = op2_roll1[Sys->r_no_4 - 1] + ( op2_roll1[Sys->r_no_4] - op2_roll1[Sys->r_no_4 - 1] )
				/ ( Float )( op2_time1[Sys->r_no_4] - op2_time1[Sys->r_no_4 - 1] ) * ( Float )( ck_sec - op2_time1[Sys->r_no_4 - 1] ) ;
		}
#ifdef TARGET_DC
		if( 0 ){	/* left out of the build */
			n = Sys->r_no_5 ;
			Sys->test_test_flag = n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n ;
		}
#endif
		cam_w[1].roll = DEG_ANG( cam_w[1].roll_deg ) ;
		break ;
	case 6:
		cw = &cam_w[0] ;
		cw->pos = op3_eye0[0] ;
		cw->tar = op3_target0[0] ;
		cw->pos.x *= 10.0f ;
		cw->pos.y *= 10.0f ;
		cw->pos.z *= 10.0f ;
		cw->tar.x *= 10.0f ;
		cw->tar.y *= 10.0f ;
		cw->tar.z *= 10.0f ;
		cw->ang = 55.0f ;
		cw->shift_y = 0.0f ;
		cam_w[1].pos = op3_eye1[0] ;
		cam_w[1].tar = op3_target1[0] ;
		cam_w[1].roll_deg = op3_roll1[0] ;
		cam_w[1].ang = 55.0f ;
		cam_w[1].shift_y = 0.0f ;
		cw = &cam_w[2] ;
		cw->pos = op3_eye2[0] ;
		cw->tar = op3_target2[0] ;
		cw->ang = 55.0f ;
		cw->shift_y = 0.0f ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		Sys->r_no_5 = 0 ;
		break ;
	case 7:
		if( ck_sec >= op3_time0[Sys->r_no_3] ){
		key_0 :
			cam_move_pos_tar_set( &cam_w[0], op3_eye0, op3_target0, ( Uint32 * )op3_time0, Sys->r_no_3 ) ;
			Sys->r_no_3 ++ ;
			if( ck_sec >= op3_time0[Sys->r_no_3] ) goto key_0 ;	/* and every key passed since */
		} else cam_move_pos_tar2( &cam_w[0], op3_eye0, op3_target0, ( Uint32 * )op3_time0, Sys->r_no_3 ) ;
#ifndef TARGET_DC
		if( 0 ) f = op3_target0[Sys->r_no_3].x + op3_eye1[Sys->r_no_4].x + op3_target1[Sys->r_no_5].x
			+ op3_eye2[Sys->r_no_6].x + op3_target2[Sys->r_no_7].x ;	/* left out of the build */
#endif
		cam_w[0].pos.x = cam_w[0].pos.x * 10.0f ;	/* the first of the six, written out */
		cam_w[0].pos.y *= 10.0f ;
		cam_w[0].pos.z *= 10.0f ;
		cam_w[0].tar.x *= 10.0f ;
		cam_w[0].tar.y *= 10.0f ;
		cam_w[0].tar.z *= 10.0f ;
		if( ck_sec >= op3_time1[Sys->r_no_4] ){
		key_1 :
			cam_move_pos_tar_set( &cam_w[1], op3_eye1, op3_target1, ( Uint32 * )op3_time1, Sys->r_no_4 ) ;
			cam_w[1].roll_deg = op3_roll1[Sys->r_no_4] ;
			Sys->r_no_4 ++ ;
			if( ck_sec >= op3_time1[Sys->r_no_4] ) goto key_1 ;	/* and every key passed since */
		} else {
			cam_move_pos_tar2( &cam_w[1], op3_eye1, op3_target1, ( Uint32 * )op3_time1, Sys->r_no_4 ) ;
			cam_w[1].roll_deg = op3_roll1[Sys->r_no_4 - 1] + ( op3_roll1[Sys->r_no_4] - op3_roll1[Sys->r_no_4 - 1] )
				/ ( Float )( op3_time1[Sys->r_no_4] - op3_time1[Sys->r_no_4 - 1] ) * ( Float )( ck_sec - op3_time1[Sys->r_no_4 - 1] ) ;
		}
		cam_w[1].roll = DEG_ANG( cam_w[1].roll_deg ) ;
		if( ck_sec >= op3_time2[Sys->r_no_5] ){
		key_2 :
			cam_move_pos_tar_set( &cam_w[2], op3_eye2, op3_target2, ( Uint32 * )op3_time2, Sys->r_no_5 ) ;
			Sys->r_no_5 ++ ;
#ifdef TARGET_DC
		if( 0 ){	/* left out of the build */
			n = Sys->r_no_5 ;
			Sys->unk_23 = n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n ;
			n = Sys->r_no_5 ;
			Sys->no_bgm_flag = n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n * n ;
		}
#endif
			if( ck_sec >= op3_time2[Sys->r_no_5] ) goto key_2 ;	/* and every key passed since */
		} else cam_move_pos_tar2( &cam_w[2], op3_eye2, op3_target2, ( Uint32 * )op3_time2, Sys->r_no_5 ) ;
		break ;
	case 8:
#ifdef TARGET_DC
		/* the second camera starts where the first does */
		eye = op4_eye0 ;
		cam_w[0].pos = *eye ;
		cam_w[0].tar = op4_target0[0] ;
		cam_w[0].roll_deg = op2_roll0[0] ;
		cam_w[0].ang = 55.0f ;
		cam_w[0].shift_y = 0.0f ;
		cw = &cam_w[1] ;
		cw->pos = *eye ;
#else
		cw = &cam_w[0] ;
		cw->pos = op4_eye0[0] ;
#endif
		cw->tar = op4_target0[0] ;
		cw->roll_deg = op2_roll0[0] ;
		cw->ang = 55.0f ;
		cw->shift_y = 0.0f ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		break ;
	case 9:
		if( ck_sec >= op4_time0[Sys->r_no_3] ){
			cam_move_pos_tar_set( &cam_w[0], op4_eye0, op4_target0, ( Uint32 * )op4_time0, Sys->r_no_3 ) ;
			cam_w[0].roll_deg = op4_roll0[Sys->r_no_3] ;
			Sys->r_no_3 ++ ;
		} else {
			cam_move_pos_tar2( &cam_w[0], op4_eye0, op4_target0, ( Uint32 * )op4_time0, Sys->r_no_3 ) ;
			cam_w[0].roll_deg = op4_roll0[Sys->r_no_3 - 1] + ( op4_roll0[Sys->r_no_3] - op4_roll0[Sys->r_no_3 - 1] )
				/ ( Float )( op4_time0[Sys->r_no_3] - op4_time0[Sys->r_no_3 - 1] ) * ( Float )( ck_sec - op4_time0[Sys->r_no_3 - 1] ) ;
		}
		cam_w[0].roll = DEG_ANG( cam_w[0].roll_deg ) ;
		cam_w[0].pos.x *= 10.0f ;
		cam_w[0].pos.y *= 10.0f ;
		cam_w[0].pos.z *= 10.0f ;
		cam_w[0].tar.x *= 10.0f ;
		cam_w[0].tar.y *= 10.0f ;
		cam_w[0].tar.z *= 10.0f ;
#ifdef TARGET_DC
		/* the second camera follows the first */
		cam_w[1].pos.x = cam_w[0].pos.x ;
		cam_w[1].pos.y = cam_w[0].pos.y ;
		cam_w[1].pos.z = cam_w[0].pos.z ;
		cam_w[1].tar.x = cam_w[0].tar.x ;
		cam_w[1].tar.y = cam_w[0].tar.y ;
		cam_w[1].tar.z = cam_w[0].tar.z ;
		cam_w[1].roll = cam_w[0].roll ;
#else
		if( 0 ){	/* left out of the build */
			n = Sys->r_no_0 + Sys->r_no_1 + Sys->r_no_2 + Sys->r_no_3 + Sys->r_no_4 + Sys->r_no_5 + Sys->r_no_6
				+ Sys->r_no_7 + Sys->test_test_flag + Sys->unk_23 + Sys->no_bgm_flag + Sys->stop_flag + Sys->demo_loop_cnt ;
			f = cam_w[0].ang + cam_w[1].ang ;
		}
#endif
		break ;
	case 10:
		cam_w[0].pos = op5_eye0[0] ;
		cam_w[0].tar = op5_target0[0] ;
		cam_w[0].ang = 55.0f ;
		cam_w[0].shift_y = 0.0f ;
		cam_w[1].pos.x = 0.0f ;
		cam_w[1].pos.y = 0.0f ;
		cam_w[1].pos.z = 1.0f ;
		cam_w[1].tar.x = 0.0f ;
		cam_w[1].tar.y = 0.0f ;
		cam_w[1].tar.z = 0.0f ;
		cam_w[1].bob.y = op5_key1[0].y ;
		cam_w[1].ang = 90.0f ;
		cam_w[1].shift_y = 0.0f ;
		Sys->r_no_3 = 0 ;
		Sys->r_no_4 = 0 ;
		cam_w[0].timer0 = 0 ;
		cam_w[0].pos.x *= 10.0f ;
		cam_w[0].pos.y *= 10.0f ;
		cam_w[0].pos.z *= 10.0f ;
		cam_w[0].tar.x *= 10.0f ;
		cam_w[0].tar.y *= 10.0f ;
		cam_w[0].tar.z *= 10.0f ;
		break ;
	case 11:
		if( ( cam_w[0].bob.x += 0.6f ) >= 360.0f ) cam_w[0].bob.x -= 360.0f ;
		cam_w[0].pos.y = nlCos( DEG_ANG( cam_w[0].bob.x ) ) * 250.0f + 860.0f ;
		cam_w[0].pos.y *= 10.0f ;
		if( ++ cam_w[0].timer0 >= op5_frame0[Sys->r_no_3] ){
			Sys->r_no_3 ++ ;
			if( op5_frame0[Sys->r_no_3] == 9999 ){
				cam_w[0].timer0 = 1 ;
				Sys->r_no_3 = 1 ;
			}
		}
		if( op5_frame1[Sys->r_no_4] != 9999 ){
			if( cam_w[0].timer0 >= op5_frame1[Sys->r_no_4] ) Sys->r_no_4 ++ ;
			cam_w[1].bob.y = op5_key1[Sys->r_no_4 - 1].y + ( op5_key1[Sys->r_no_4].y - op5_key1[Sys->r_no_4 - 1].y )
				/ ( Float )( op5_frame1[Sys->r_no_4] - op5_frame1[Sys->r_no_4 - 1] ) * ( Float )( cam_w[0].timer0 - op5_frame1[Sys->r_no_4 - 1] ) ;
			cam_w[1].pos.y += cam_w[1].bob.y ;
			cam_w[1].tar.y += cam_w[1].bob.y ;
		}
		break ;
	}
}

/*==============================================================*/
/*	A camera at its key no										*/
/*==============================================================*/
static void cam_move_pos_tar_set( CAM_WORK *cw, const VEC3 *eye, const VEC3 *target, Uint32 *time, Sint8 no )
{
	cw->pos.x = eye[no].x ;
	cw->pos.y = eye[no].y ;
	cw->pos.z = eye[no].z ;
	cw->tar.x = target[no].x ;
	cw->tar.y = target[no].y ;
	cw->tar.z = target[no].z ;
}

/*==============================================================*/
/*	A camera between its keys no - 1 and no, at the time		*/
/*==============================================================*/
static void cam_move_pos_tar2( CAM_WORK *cw, const VEC3 *eye, const VEC3 *target, Uint32 *time, Sint8 no )
{
	cw->pos.x = eye[no - 1].x + ( eye[no].x - eye[no - 1].x ) * ( Float )( ck_sec - time[no - 1] ) / ( Float )( time[no] - time[no - 1] ) ;
	cw->pos.y = eye[no - 1].y + ( eye[no].y - eye[no - 1].y ) * ( Float )( ck_sec - time[no - 1] ) / ( Float )( time[no] - time[no - 1] ) ;
	cw->pos.z = eye[no - 1].z + ( eye[no].z - eye[no - 1].z ) * ( Float )( ck_sec - time[no - 1] ) / ( Float )( time[no] - time[no - 1] ) ;
	cw->tar.x = target[no - 1].x + ( target[no].x - target[no - 1].x ) * ( Float )( ck_sec - time[no - 1] ) / ( Float )( time[no] - time[no - 1] ) ;
	cw->tar.y = target[no - 1].y + ( target[no].y - target[no - 1].y ) * ( Float )( ck_sec - time[no - 1] ) / ( Float )( time[no] - time[no - 1] ) ;
	cw->tar.z = target[no - 1].z + ( target[no].z - target[no - 1].z ) * ( Float )( ck_sec - time[no - 1] ) / ( Float )( time[no] - time[no - 1] ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "opening.c" End of File	*/

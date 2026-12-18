/* The talk of the ending's first scene: the team, the words of each member and of the others, and
   the narrator's lines, set by keys of the camera and of each model; the team's size picks the
   lines. Without the ending reached, the other talk, which Start skips. */
#include "system.h"
#include "nl.h"
#include "work.h"
#include "scr.h"
#include "font.h"

/* a key of the camera: its frames, its place, the point it looks at, the narrator's line (-1
   none); set at once or moved to from the key before; a step past keys for the team (1: those of
   the members it lacks, 2: one or two more), and the screen faded as it starts */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the talk */
	Sint8	pos ;		/* 002 */
	Sint8	tgt ;		/* 003 */
	Sint8	na ;		/* 004 */
	Sint8	jump ;		/* 005 */
	Sint8	kind ;		/* 006 */
	Sint8	fade ;		/* 007 */
} END_TALK_CAM_KEY ;

/* a key of a model: its frames, its place, size and colour, set at once or moved to from the key
   before, and whether it is shown */
typedef struct {
	Sint16	time ;		/* 000: -1 ends the model */
	Sint8	pos ;		/* 002 */
	Sint8	scale ;		/* 003 */
	Sint8	unk_04 ;	/* 004 */
	Sint8	col ;		/* 005 */
	Sint8	jump ;		/* 006 */
	Sint8	disp ;		/* 007 */
} END_TALK_KEY ;

/* a model of the talk: its model in the scene, its keys, its kind, and its member or place */
typedef struct {
	Sint8	obj ;		/* 000: -1 after the last */
	Sint8	key ;		/* 001 */
	Sint8	kind ;		/* 002 */
	Sint8	member ;	/* 003 */
} END_TALK_OBJ ;

/* a line of the talk: its frames, its line, and the member that says it (0 none, -1 no line) */
typedef struct {
	Sint16	time ;		/* 000: -1 after the last */
	Uint8	no ;		/* 002 */
	Sint8	member ;	/* 003 */
} END_TALK_MSG ;

extern Sint32 CheckDemoCut( Sint32 mode ) ;
extern void ending_sl_vo_work_init( void ) ;
extern void ending_sl_vo_move( void ) ;
extern void dm_mes_put00( Sint32 no, Sint32 pos, Sint32 col ) ;
extern void EndingNameSet( PLAYER_WORK *w, int no ) ;

static void dm20_01_init( void ) ;
static void dm20_01_wait( void ) ;
static void dm20_01_move( void ) ;
static void dm20_01_exit( void ) ;
static void dm20_01_cam_init( void ) ;
static void dm20_01_cam_move( void ) ;
static void dm20_01_mes_init( void ) ;
static void dm20_01_mes_move( void ) ;
static void dm20_01_work_set( void ) ;
static void dm20_01_work_move( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_00( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_00_00( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_00_01( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_01( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_01_00( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_01_01( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_02( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_02_00( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_02_01( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_03( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_04( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_05( PLAYER_WORK *ew ) ;
static void dm20_01_work_move_06( PLAYER_WORK *ew ) ;
static void dm20_01_work_die( PLAYER_WORK *ew ) ;
static VEC3 dm20_01_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t ) ;
static float dm20_01_calc_point( float from, float to, Sint32 n, Sint32 t ) ;

static VEC3 end_talk_cam_pos[] = {
	{ 181.0f, -6.0f, -1173.0f },
	{ 181.0f, -6.0f, -1173.0f },
} ;
static VEC3 end_talk_cam_tgt[] = {
	{ -250.0f, 527.0f, -2600.0f },
	{ -204.0f, 850.0f, -2447.0f },
} ;
static float end_talk_cam_fov = 43.0f ;
static VEC3 end_talk_pos[] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 171.3284f, 0.0278f, -1204.5f },
	{ 164.7284f, 0.0278f, -1204.5f },
	{ 178.2884f, 0.0278f, -1204.5f },
	{ 251.4074f, 1371.57f, -3547.56f },
	{ -1282.6f, 1398.219f, -3099.0f },
	{ -485.123f, 1434.409f, -2563.84f },
	{ -485.162f, 1434.409f, -2563.84f },
	{ 35.5036f, 195.497f, -1875.0f },
	{ 54.5189f, 195.497f, -1875.0f },
	{ 73.5251f, 195.497f, -1875.0f },
	{ 92.5446f, 195.497f, -1875.0f },
	{ 111.5658f, 195.497f, -1875.0f },
	{ 130.5867f, 195.497f, -1875.0f },
	{ 149.6086f, 195.497f, -1875.0f },
	{ 168.64f, 195.497f, -1875.0f },
	{ 170.57f, 0.0278f, -1204.5f },
	{ 177.573f, 0.0278f, -1204.5f },
	{ 251.4074f, 1330.57f, -3550.0f },
	{ 0.0f, 250.0f, -3050.0f },
	{ 0.0f, 0.0f, -1183.78f },
	{ 0.0f, 0.0f, -1883.19f },
	{ 0.0f, 0.0f, -1481.2f },
	{ 0.0f, 0.0f, -1717.19f },
	{ 0.0f, 0.0f, -2550.0f },
	{ 0.0f, 0.0f, -2090.0f },
	{ 0.0f, 0.0f, -1186.0f },
#ifdef TARGET_DC
	{ 0.0f, 0.0f, -1882.42f },
	{ 0.0f, 0.0f, -1887.34f },
#else
	{ 0.0f, 0.0f, -1881.42f },
	{ 0.0f, 0.0f, -1886.34f },
#endif
	{ 0.0f, 0.0f, -1886.01f },
	{ 0.0f, 0.0f, -1976.6f },
	{ 0.0f, 0.0f, -1200.0f },
	{ 0.0f, 0.0f, -3816.56f },
	{ 0.0f, 0.0f, -1976.6f },
	{ 0.0f, 0.0f, -1886.0f },
	{ 0.0f, 0.0f, -3816.85f },
	{ 0.0f, 0.0f, -1481.2f },
	{ 0.0f, 0.0f, -0.01f },
} ;
static VEC3 end_talk_fall_pos[] = {
	{ 169.9007f, 18.3026f, -1197.51f },
	{ 179.9452f, 11.1055f, -1192.37f },
	{ 165.5489f, 14.4556f, -1191.07f },
	{ 152.8292f, 12.0324f, -1195.92f },
	{ 177.8962f, 8.8001f, -1188.82f },
	{ 172.4305f, 15.865f, -1195.51f },
	{ 151.864f, 22.1324f, -1197.49f },
	{ 181.3408f, 15.144f, -1198.67f },
	{ -167.187f, 9.7209f, -1186.44f },
} ;
static VEC3 end_talk_fly_pos[] = {
	{ -9.5648f, 618.8466f, -1728.77f },
	{ 36.9643f, 459.465f, -1420.55f },
	{ 265.3993f, 538.4825f, -1585.05f },
	{ -267.618f, 660.0189f, -1578.07f },
	{ 146.6642f, -119.405f, -1726.84f },
	{ 164.9517f, -142.472f, -1421.0f },
	{ 349.3919f, -101.279f, -1585.0f },
	{ -41.4338f, -127.904f, -1578.0f },
} ;
static NLCOLOR end_talk_col[] = {
	{ 0.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.0f, 0.0f, 0.0f },
	{ 1.0f, 1.0f, 0.5f, 0.5f },
	{ 1.0f, 0.5f, 0.5f, 1.0f },
	{ 1.0f, 1.0f, 1.0f, 0.5f },
	{ 1.0f, 1.0f, 1.0f, 1.0f },
	{ 1.0f, 0.3f, 0.3f, 0.5f },
	{ 1.0f, 0.3f, 0.4f, 0.5f },
	{ 1.0f, 0.5f, 0.5f, 0.5f },
	{ 1.0f, 0.5f, 0.6f, 0.7f },
	{ 1.0f, 0.5f, 0.6f, 0.7f },
	{ 1.0f, 0.8f, 0.8f, 0.8f },
	{ 1.0f, 0.5f, 0.6f, 0.7f },
	{ 1.0f, 0.4f, 0.5f, 0.6f },
	{ 1.0f, 0.4f, 0.4f, 0.5f },
	{ 1.0f, 0.2f, 0.3f, 0.4f },
} ;
static VEC3 end_talk_scale[] = {
	{ 1.0f, 1.0f, 1.0f },
	{ 0.0f, 0.0f, 1.0f },
	{ 2.0f, 1.0f, 1.0f },
	{ 1.5f, 1.0f, 1.0f },
	{ 3.0f, 2.0f, 1.0f },
} ;
static END_TALK_CAM_KEY end_talk_cam_key0[] = {
	{     1,   0,   0,   0,   1,   0,   0 },
	{  1239,   0,   0,  -1,   1,   0,   0 },
	{   180,   0,   0,  -1,   1,   1,   0 },
	{   360,   0,   0,  -1,   1,   2,   0 },
	{   540,   0,   0,  -1,   1,   2,   0 },
	{    20,   0,   0,  -1,   1,   0,   1 },
	{    -1,   0,   0,  -1,   1,   0,   0 },
} ;
static END_TALK_CAM_KEY end_talk_cam_key1[] = {
	{     1,   0,   0,   0,   1,   0,   0 },
	{   429,   0,   0,  -1,   1,   0,   0 },
	{    36,   0,   0,   5,   1,   0,   0 },
	{    34,   0,   0,   6,   1,   0,   0 },
	{     1,   0,   0,   7,   1,   0,   0 },
	{    19,   0,   0,  -1,   1,   0,   0 },
	{    70,   0,   0,  -1,   1,   0,   0 },
	{   210,   1,   1,  -1,   0,   0,   0 },
	{    20,   1,   1,  -1,   1,   0,   1 },
	{    -1,   0,   0,   1,   0,   0,   0 },
} ;
static END_TALK_CAM_KEY *end_talk_cam_key[] = { end_talk_cam_key0, end_talk_cam_key1, } ;
static END_TALK_KEY end_talk_key0[] = {
	{  1800,   0,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key1[] = {
	{  1800,   1,   0,   0,   6,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key2[] = {
	{   780,  28,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key3[] = {
	{   780,  28,   0,   0,   1,   1,   0 },
	{  1020,  28,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key4[] = {
	{   780,   8,   0,   0,  11,   1,   0 },
	{  1020,   8,   0,   0,  11,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key5[] = {
	{  1800,  37,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key6[] = {
	{   780,  21,   0,   0,  13,   1,   0 },
	{  1020,  21,   0,   0,  13,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key7[] = {
	{  1800,  19,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key8[] = {
	{  1800,  26,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key9[] = {
	{  1800,  27,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key10[] = {
	{  1800,  22,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key11[] = {
	{  1800,  23,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key12[] = {
	{  1800,  25,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key13[] = {
	{  1800,  32,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key14[] = {
	{  1800,  31,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key15[] = {
	{  1800,  33,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key16[] = {
	{  1800,  29,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key17[] = {
	{  1800,  30,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key18[] = {
	{   990,   0,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key19[] = {
	{   500,   1,   0,   0,   6,   1,   1 },
	{    20,   1,   0,   0,   7,   1,   1 },
	{   400,   1,   0,   0,   8,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
	{   500,   2,   0,   0,   6,   1,   1 },
	{    20,   2,   0,   0,   7,   1,   1 },
	{   400,   2,   0,   0,   8,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
	{   500,   3,   0,   0,   6,   1,   1 },
	{    20,   3,   0,   0,   7,   1,   1 },
	{   400,   3,   0,   0,   8,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key20[] = {
	{   500,   0,   0,   0,   1,   1,   1 },
	{    20,   0,   0,   0,   9,   1,   1 },
	{   400,   0,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key21[] = {
	{   430,   4,   1,   0,   1,   1,   0 },
	{     2,   4,   0,   0,   1,   0,   1 },
	{     2,   4,   0,   0,   1,   1,   1 },
	{     2,   4,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key22[] = {
	{   433,   4,   1,   0,   1,   1,   0 },
	{     2,   4,   0,   0,   1,   0,   1 },
	{     2,   4,   0,   0,   1,   1,   1 },
	{     2,   4,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key23[] = {
	{   430,  18,   1,   0,   1,   1,   0 },
	{     2,  18,   2,   0,   1,   0,   1 },
	{     2,  18,   2,   0,   1,   1,   1 },
	{     2,  18,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key24[] = {
	{   466,   5,   1,   0,   1,   1,   0 },
	{     2,   5,   0,   0,   1,   0,   1 },
	{     2,   5,   0,   0,   1,   1,   1 },
	{     2,   5,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key25[] = {
	{   463,   5,   1,   0,   1,   1,   0 },
	{     2,   5,   3,   0,   1,   0,   1 },
	{     2,   5,   3,   0,   1,   1,   1 },
	{     2,   5,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key26[] = {
	{   500,   6,   1,   0,   1,   1,   0 },
	{     2,   6,   3,   0,   1,   0,   1 },
	{     2,   6,   3,   0,   1,   1,   1 },
	{     2,   6,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key27[] = {
	{   512,   6,   1,   0,   1,   1,   0 },
	{     2,   6,   3,   0,   1,   0,   1 },
	{     2,   6,   3,   0,   1,   1,   1 },
	{     2,   6,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key28[] = {
	{   514,   6,   1,   0,   1,   1,   0 },
	{     2,   6,   3,   0,   1,   0,   1 },
	{     2,   6,   3,   0,   1,   1,   1 },
	{     2,   6,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key29[] = {
	{   510,   7,   1,   0,   1,   1,   0 },
	{     2,   7,   4,   0,   1,   0,   1 },
	{     2,   7,   4,   0,   1,   1,   1 },
	{     2,   7,   1,   0,   1,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key30[] = {
	{   500,  29,   0,   0,   1,   1,   1 },
	{    20,  29,   0,   0,  11,   1,   1 },
	{   400,  29,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key31[] = {
	{   500,  30,   0,   0,   1,   1,   1 },
	{    20,  30,   0,   0,  13,   1,   1 },
	{   400,  30,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key32[] = {
	{   500,  22,   0,   0,   1,   1,   1 },
	{    20,  22,   0,   0,  14,   1,   1 },
	{   400,  22,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key33[] = {
	{   500,  23,   0,   0,   1,   1,   1 },
	{    20,  23,   0,   0,  14,   1,   1 },
	{   400,  23,   0,   0,  15,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key34[] = {
	{   500,  19,   0,   0,   1,   1,   1 },
	{    20,  19,   0,   0,   1,   1,   0 },
	{   400,  19,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key35[] = {
	{   500,  19,   0,   0,   1,   1,   0 },
	{    20,  19,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key36[] = {
	{   500,  25,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key37[] = {
	{   500,  25,   0,   0,   1,   1,   0 },
	{    20,  25,   0,   0,   1,   1,   1 },
	{   400,  25,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key38[] = {
	{   500,  27,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key39[] = {
	{   500,  27,   0,   0,   1,   1,   0 },
	{    20,  27,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key40[] = {
	{   500,  31,   0,   0,   1,   1,   1 },
	{    20,  31,   0,   0,   7,   1,   1 },
	{   400,  31,   0,   0,   8,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key41[] = {
	{   500,  26,   0,   0,   1,   1,   1 },
	{    20,  26,   0,   0,   1,   1,   0 },
	{   400,  26,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key42[] = {
	{   500,  26,   0,   0,   1,   1,   0 },
	{    20,  26,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key43[] = {
	{   500,  33,   0,   0,   1,   1,   1 },
	{    20,  33,   0,   0,  11,   1,   1 },
	{   400,  33,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key44[] = {
	{   500,  28,   0,   0,   0,   1,   0 },
	{    20,  28,   0,   0,   0,   1,   0 },
	{   400,  28,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key45[] = {
	{   500,  20,   0,   0,   1,   1,   0 },
	{    20,  20,   0,   0,   1,   1,   0 },
	{     8,  20,   0,   0,   1,   1,   1 },
	{    30,  20,   0,   0,   0,   0,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key46[] = {
	{   500,  37,   0,   0,   1,   1,   1 },
	{    20,  37,   0,   0,   1,   1,   1 },
	{    70,  37,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key47[] = {
	{   500,  28,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key48[] = {
	{   500,  32,   0,   0,   1,   1,   1 },
	{    20,  32,   0,   0,   1,   1,   0 },
	{   400,  32,   0,   0,  12,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key49[] = {
	{   500,  35,   0,   0,   1,   1,   0 },
	{    20,  35,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY end_talk_key50[] = {
	{   500,  28,   0,   0,   1,   1,   0 },
	{    20,  28,   0,   0,   1,   1,   1 },
	{    -1,   0,   0,   0,   0,   0,   0 },
} ;
static END_TALK_KEY *end_talk_key_tbl0[] = {
	end_talk_key0, end_talk_key1, end_talk_key2, end_talk_key3,
	end_talk_key4, end_talk_key5, end_talk_key6, end_talk_key7,
	end_talk_key8, end_talk_key9, end_talk_key10, end_talk_key11,
	end_talk_key12, end_talk_key13, end_talk_key14, end_talk_key15,
	end_talk_key16, end_talk_key17,
} ;
static END_TALK_KEY *end_talk_key_tbl1[] = {
	end_talk_key18, end_talk_key19, end_talk_key19, end_talk_key19,
	end_talk_key20, end_talk_key21, end_talk_key22, end_talk_key23,
	end_talk_key24, end_talk_key25, end_talk_key26, end_talk_key27,
	end_talk_key28, end_talk_key29, end_talk_key30, end_talk_key31,
	end_talk_key32, end_talk_key33, end_talk_key34, end_talk_key35,
	end_talk_key36, end_talk_key37, end_talk_key38, end_talk_key39,
	end_talk_key40, end_talk_key41, end_talk_key42, end_talk_key43,
	end_talk_key44, end_talk_key45, end_talk_key46, end_talk_key47,
	end_talk_key48, end_talk_key49, end_talk_key50,
} ;
static END_TALK_KEY **end_talk_key_tbl[] = { end_talk_key_tbl0, end_talk_key_tbl1, } ;
static END_TALK_OBJ end_talk_obj0[] = {
	{  16,   2,   0,   0 },
	{  17,   3,   6,   0 },
	{  18,   6,   0,   0 },
	{  19,  16,   0,   0 },
	{  20,  17,   0,   0 },
	{  21,  10,   0,   0 },
	{  22,  11,   0,   0 },
	{  23,   7,   0,   0 },
	{  25,  12,   0,   0 },
	{  26,  14,   0,   0 },
	{  27,  13,   0,   0 },
	{  28,   8,   0,   0 },
	{  29,   9,   0,   0 },
	{  32,  15,   0,   0 },
	{  10,   1,   3,   0 },
	{  11,   1,   3,   1 },
	{  12,   1,   3,   2 },
	{  14,   0,   2,   0 },
	{  14,   0,   2,   1 },
	{  14,   0,   2,   2 },
	{  14,   0,   2,   3 },
	{  14,   0,   2,   4 },
	{  14,   0,   2,   5 },
	{  14,   0,   2,   6 },
	{  14,   0,   2,   7 },
	{  13,   0,   1,   0 },
	{  13,   0,   1,   1 },
	{  13,   0,   1,   2 },
	{  13,   0,   1,   3 },
	{  13,   0,   1,   4 },
	{  13,   0,   1,   5 },
	{  13,   0,   1,   6 },
	{  13,   0,   1,   7 },
	{  13,   0,   1,   8 },
	{  46,   4,   4,   0 },
	{  47,   4,   4,   1 },
	{  48,   4,   4,   2 },
	{  49,   4,   4,   3 },
	{  50,   4,   4,   4 },
	{  51,   4,   4,   5 },
	{  52,   4,   4,   6 },
	{  53,   4,   4,   7 },
	{  54,   5,   0,   0 },
	{  -1,   0,   0,   0 },
} ;
static END_TALK_OBJ end_talk_obj1[] = {
	{  10,   1,   3,   0 },
	{  11,   1,   3,   1 },
	{  12,   1,   3,   2 },
	{  16,  31,   0,   0 },
	{   3,  34,   5,   0 },
	{  45,  28,   0,   0 },
	{  19,  14,   0,   0 },
	{  20,  15,   0,   0 },
	{  26,  24,   0,   0 },
	{  32,  27,   0,   0 },
	{  28,  25,   0,   0 },
	{  31,  26,   0,   0 },
	{  24,  21,   0,   0 },
	{  25,  20,   0,   0 },
	{  23,  18,   0,   0 },
	{  30,  19,   0,   0 },
	{  21,  16,   0,   0 },
	{  22,  17,   0,   0 },
	{  27,  32,   0,   0 },
	{  34,  33,   0,   0 },
	{  29,  22,   0,   0 },
	{  33,  23,   0,   0 },
	{  36,   5,   0,   0 },
	{  37,   6,   0,   0 },
	{  38,   7,   0,   0 },
	{  39,   8,   0,   0 },
	{  40,   9,   0,   0 },
	{  41,  10,   0,   0 },
	{  42,  11,   0,   0 },
	{  43,  12,   0,   0 },
	{  44,  13,   0,   0 },
	{  14,   4,   2,   0 },
	{  14,   4,   2,   1 },
	{  14,   4,   2,   2 },
	{  14,   4,   2,   3 },
	{  14,   4,   2,   4 },
	{  14,   4,   2,   5 },
	{  14,   4,   2,   6 },
	{  14,   4,   2,   7 },
	{  13,   4,   1,   0 },
	{  13,   4,   1,   1 },
	{  13,   4,   1,   2 },
	{  13,   4,   1,   3 },
	{  13,   4,   1,   4 },
	{  13,   4,   1,   5 },
	{  13,   4,   1,   6 },
	{  13,   4,   1,   7 },
	{  13,   4,   1,   8 },
	{   1,  29,   0,   0 },
	{  54,  30,   0,   0 },
	{  -1,   0,   0,   0 },
} ;
static END_TALK_OBJ *end_talk_obj_tbl[] = { end_talk_obj0, end_talk_obj1, } ;
static END_TALK_MSG end_talk_msg0[] = {
	{   300, 240,  0 },
	{   300, 241,  0 },
	{   180, 242,  0 },
	{   180, 243,  1 },
	{   240, 246,  0 },
	{   240, 247,  0 },
	{    -1,   0,  0 },
} ;
static END_TALK_MSG end_talk_msg1[] = {
	{   300, 240,  0 },
	{   300, 241,  0 },
	{   180, 242,  0 },
	{   180, 244,  1 },
	{   180, 244,  2 },
	{   240, 246,  0 },
	{   240, 247,  0 },
	{    -1,   0,  0 },
} ;
static END_TALK_MSG end_talk_msg2[] = {
	{   300, 240,  0 },
	{   300, 241,  0 },
	{   180, 242,  0 },
	{   180, 245,  1 },
	{   180, 245,  2 },
	{   180, 245,  3 },
	{   240, 246,  0 },
	{   240, 247,  0 },
	{    -1,   0,  0 },
} ;
static END_TALK_MSG end_talk_msg3[] = {
	{   240, 240,  0 },
	{   240, 241,  0 },
	{    20, 242,  0 },
	{    90,   0,  0 },
	{    -1,   0,  0 },
} ;
static END_TALK_MSG *end_talk_msg_tbl[] = { end_talk_msg0, end_talk_msg1, end_talk_msg2, end_talk_msg3, } ;

/****************************************************************/
/*			The talk: 1 once it has ended						*/
/****************************************************************/
Sint32 Dm20_01_set( void )
{
	static void ( *end_talk_jmp[] )( void ) = {
		dm20_01_init, dm20_01_wait, dm20_01_move, dm20_01_exit,
	} ;

	end_talk_jmp[Sys->r_no_7]() ;
	if( Sys->r_no_7 == 0 ) return 1 ;
	if( Sys->cnt_3 == 1 && CheckDemoCut( 2 ) ) Sys->r_no_7 = 3 ;
	if( !Sys->demo_cut_flag ){
		Work_move( 3 ) ;
		Work_move( 6 ) ;
	}
	fog_move() ;
	GameTransSet( scene_disp_c ) ;
	return 0 ;
}

/* the talk by the ending (Sys's cnt_3), its camera and lines, and its files; none once skipped */
static void dm20_01_init( void )
{
	if( Sys->demo_cut_flag ){
		Sys->r_no_7 = 0 ;
		return ;
	}
	Sys->r_no_7 ++ ;
	Sys->cnt_2 = Sys->cnt_1 = Sys->cnt_3 = Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6 = 0 ;
	if( Sys->next_ending ) Sys->cnt_3 = 0 ;
	else Sys->cnt_3 = 1 ;
	Palette_Init() ;
	Texture_Init() ;
	Work_init_all() ;
	load_init() ;
	camera_init( 0 ) ;
	bg_set( 0 ) ;
	fog_init( 3 ) ;
	light_set( 0 ) ;
	dm20_01_cam_init() ;
	dm20_01_mes_init() ;
	ending_sl_vo_work_init() ;
	scene_file_set( SCENE_END_TALK ) ;
	country_file2_load() ;
	scene_sound_load( 0 ) ;
#ifdef CVS2_REV2
	if( Sys->back_load_flag ){
		scene_file_req( SCENE_VS ) ;
		scene_file_req( SCENE_STAGE ) ;
		load_req_player_face( 1 << ( 1 - Sys->win_player ) ) ;
	}
#endif
}

/* once the files are in: the models, the fade in, the song and the first key's line */
static void dm20_01_wait( void )
{
	if( LoadBusyCheck() ) return ;
	Sys->r_no_7 ++ ;
	dm20_01_work_set() ;
	screen_init() ;
	screen_fade_set( -1, 20, SCREEN_FADE_IN ) ;
	sdStreamStopN() ;
#ifdef TARGET_DC
	bgm_load( BGM_END1 ) ;
#else
	bgm_req( BGM_END1 ) ;
#endif
	if( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].na >= 0 ) {
		CpSnd_sl_vo_Req( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].na, 8, 0 ) ;
	}
}

/* the camera's keys, to the last */
static void dm20_01_move( void )
{
	END_TALK_CAM_KEY *keys ;

	if( Sys->demo_cut_flag ) return ;
	if( -- Sys->cnt_4 <= 0 ){
		Sys->cnt_5 ++ ;
		if( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].kind == 1 ){
			Sys->cnt_5 += player_work[Sys->win_player].team_cnt - 1 ;
		} else if( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].kind == 2 ){
			Sys->cnt_5 ++ ;
			if( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].kind == 2 ) Sys->cnt_5 ++ ;
		}
		keys = end_talk_cam_key[Sys->cnt_3] ;
		Sys->cnt_4 = keys[Sys->cnt_5].time ;
		if( keys[Sys->cnt_5].fade ) screen_fade_set( -1, 20, SCREEN_FADE_OUT ) ;
		if( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].na >= 0 ) {
			CpSnd_sl_vo_Req( end_talk_cam_key[Sys->cnt_3][Sys->cnt_5].na, 8, 0 ) ;
		}
		if( Sys->cnt_3 == 1 && Sys->cnt_5 == 7 ) sdStreamFadeOutN( 60 ) ;
		if( Sys->cnt_4 == -1 ){
			Sys->r_no_7 ++ ;
			return ;
		}
	}
	ending_sl_vo_move() ;
	dm20_01_cam_move() ;
	dm20_01_mes_move() ;
}

/* the fade out: the models freed */
static void dm20_01_exit( void )
{
	if( screen_fade_ck() ) return ;
	Sys->r_no_7 = 0 ;
	Sys->cnt_2 = Sys->cnt_1 = Sys->cnt_3 = Sys->cnt_4 = Sys->cnt_5 = Sys->cnt_6 = 0 ;
	Work_chain_init( 5 ) ;
	Work_chain_init( 3 ) ;
	if( Sys->cnt_3 == 1 && Sys->demo_cut_flag ){
		sdStreamStopN() ;
		CpSnd_sl_vo_Req( 1, 8, 0 ) ;
	}
}

/****************************************************************/
/*			The camera											*/
/****************************************************************/
static void dm20_01_cam_init( void )
{
	END_TALK_CAM_KEY *keys ;
	int pos, tgt, time ;

	Sys->cnt_5 = 0 ;
	keys = end_talk_cam_key[Sys->cnt_3] ;
	pos = keys[Sys->cnt_5].pos ;
	tgt = keys[Sys->cnt_5].tgt ;
	time = keys[Sys->cnt_5].time ;
	cam_w[0].pos = end_talk_cam_pos[pos] ;
	cam_w[0].tar = end_talk_cam_tgt[tgt] ;
	cam_w[0].ang = end_talk_cam_fov ;
	Sys->cnt_4 = time ;
}

static void dm20_01_cam_move( void )
{
	END_TALK_CAM_KEY *keys, *key, *old ;
	Sint32 n, t ;
	int j, i ;
	VEC3 *tbl ;

	keys = end_talk_cam_key[Sys->cnt_3] ;
	key = &keys[Sys->cnt_5] ;
	if( key->jump ){
		cam_w[0].pos = end_talk_cam_pos[key->pos] ;
		cam_w[0].tar = end_talk_cam_tgt[key->tgt] ;
		cam_w[0].ang = end_talk_cam_fov ;
		return ;
	}
	old = &keys[Sys->cnt_5 - 1] ;
	key = &keys[Sys->cnt_5] ;
	n = key->time ;
	t = key->time - Sys->cnt_4 ;
	if( old->pos != key->pos ){
		i = old->pos ;
		j = key->pos ;
		tbl = end_talk_cam_pos ;
		cam_w[0].pos = dm20_01_calc_point3( &tbl[i], &tbl[j], n, t ) ;
	}
	if( old->tgt != key->tgt ){
		i = old->tgt ;
		j = key->tgt ;
		tbl = end_talk_cam_tgt ;
		cam_w[0].tar = dm20_01_calc_point3( &tbl[i], &tbl[j], n, t ) ;
	}
}

/****************************************************************/
/*			The lines, by the team's size						*/
/****************************************************************/
static void dm20_01_mes_init( void )
{
	int no ;

	if( Sys->cnt_3 == 1 ) no = 3 ;
	else no = player_work[Sys->win_player].team_cnt - 1 ;
	Sys->cnt_2 = 0 ;
	Sys->cnt_1 = end_talk_msg_tbl[no][Sys->cnt_2].time ;
	Sys->pic_no = player_work[Sys->win_player].pl_id * 3 ;
	nfInit( 0 ) ;
}

/* each line in its turn, and the picture of the member that says it */
static void dm20_01_mes_move( void )
{
	PLAYER_WORK *pl ;
	Sint16 no, line ;
	Sint8 chr ;
	Sint8 m ;

	if( Sys->cnt_3 == 1 ) no = 3 ;
	else no = player_work[Sys->win_player].team_cnt - 1 ;
	if( Sys->cnt_1 < 0 ) return ;
	if( -- Sys->cnt_1 == 0 ){
		Sys->cnt_2 ++ ;
		Sys->cnt_1 = end_talk_msg_tbl[no][Sys->cnt_2].time ;
		if( Sys->cnt_1 < 0 ) return ;
		if( end_talk_msg_tbl[no][Sys->cnt_2].member - 1 > 0 ){
			m = end_talk_msg_tbl[no][Sys->cnt_2].member ;
			m = m - 1 ;
			chr = player_work[Sys->win_player].team_pl_type[0] ;	/* not used */
			pl = &player_work[Sys->win_player] ;
			Sys->pic_no = pl->pl_id * 3 + m ;
			reload_flag = 9 ;
		}
	}
	if( end_talk_msg_tbl[no][Sys->cnt_2].member >= 0 ){
		line = end_talk_msg_tbl[no][Sys->cnt_2].no ;
		dm_mes_put00( line, 1, 0 ) ;
	}
}

/****************************************************************/
/*			The models											*/
/****************************************************************/
static void dm20_01_work_set( void )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; ; i ++ ){
		if( end_talk_obj_tbl[Sys->cnt_3][i].obj < 0 ) return ;
		if( end_talk_obj_tbl[Sys->cnt_3][i].obj == 54 ){
			if( ( ew = Pull_work( NULL, 6, 0 ) ) == NULL ) return ;
		} else {
			if( ( ew = Pull_work( NULL, 3, 0 ) ) == NULL ) return ;
		}
		ew->jmp_addr = dm20_01_work_move ;
		ew->rate_gy = i ;
		/* a model's bytes: id its member, type its routine (dm20_01_work_move_jp), dir its model */
		ew->id = end_talk_obj_tbl[Sys->cnt_3][i].member ;
		ew->type = end_talk_obj_tbl[Sys->cnt_3][i].kind ;
		ew->dir = end_talk_obj_tbl[Sys->cnt_3][i].obj ;
		ew->in_screen = 0 ;
	}
}

/* its keys while the talk runs, then its kind's move */
static void dm20_01_work_move( PLAYER_WORK *ew )
{
	static void ( *dm20_01_work_move_jp[] )( PLAYER_WORK *ew ) = {
		dm20_01_work_move_00, dm20_01_work_move_01, dm20_01_work_move_02, dm20_01_work_move_03,
		dm20_01_work_move_04, dm20_01_work_move_05, dm20_01_work_move_06,
	} ;
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;

	if( Sys->r_no_7 > 2 ){
		ew->in_screen = 0 ;
		dm20_01_work_die( ew ) ;
		return ;
	}
	if( ew->routine_0 ){
		obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
		keys = end_talk_key_tbl[Sys->cnt_3] ;
		if( -- ew->timer0 <= 0 ){
			ew->rate_gx ++ ;
			key = &keys[obj->key][ew->rate_gx] ;
			ew->timer0 = key->time ;
			if( ew->timer0 < 0 ){
				ew->in_screen = 0 ;
				dm20_01_work_die( ew ) ;
				return ;
			}
			ew->in_screen = key->disp ;
		}
	}
	dm20_01_work_move_jp[ew->type]( ew ) ;
}

/* a model set and moved by its keys */
static void dm20_01_work_move_00( PLAYER_WORK *ew )
{
	static void ( *dm20_01_work_move00_jp[] )( PLAYER_WORK *ew ) = {
		dm20_01_work_move_00_00, dm20_01_work_move_00_01,
	} ;

	dm20_01_work_move00_jp[ew->routine_0]( ew ) ;
}

static void dm20_01_work_move_00_00( PLAYER_WORK *ew )
{
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;

	ew->rate_gx = 0 ;
	ew->routine_0 ++ ;
	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	ew->pos = end_talk_pos[key->pos] ;
	ew->scale = end_talk_scale[key->scale] ;
	ew->col = end_talk_col[key->pos] ;	/* by its place, not its colour */
	ew->draw_type = OBJ_POS | OBJ_SCALE | OBJ_FADE ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer0 = key->time ;
	ew->in_screen = key->disp ;
}

/* at its key, or moved to its size and colour from the key before */
static void dm20_01_work_move_00_01( PLAYER_WORK *ew )
{
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key, *old ;
	Sint32 n, t ;
	VEC3 *tbl ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	if( key->jump ){
		ew->pos = end_talk_pos[key->pos] ;
		ew->col = end_talk_col[key->col] ;
		ew->scale = end_talk_scale[key->scale] ;
		return ;
	}
	key = &keys[obj->key][ew->rate_gx] ;
	old = &keys[obj->key][ew->rate_gx - 1] ;
	n = key->time ;
	t = key->time - ew->timer0 ;
	if( old->scale != key->scale ){
		tbl = end_talk_scale ;
		ew->scale = dm20_01_calc_point3( &tbl[old->scale], &tbl[key->scale], n, t ) ;
	}
	if( old->col != key->col ){
		ew->draw_type |= OBJ_TRNSL | OBJ_FADE ;
		ew->col.a = dm20_01_calc_point( end_talk_col[old->col].a, end_talk_col[key->col].a, n, t ) ;
		ew->col.r = dm20_01_calc_point( end_talk_col[old->col].r, end_talk_col[key->col].r, n, t ) ;
		ew->col.g = dm20_01_calc_point( end_talk_col[old->col].g, end_talk_col[key->col].g, n, t ) ;
		ew->col.b = dm20_01_calc_point( end_talk_col[old->col].b, end_talk_col[key->col].b, n, t ) ;
	}
}

/* a piece that falls, turning, from its place again and again */
static void dm20_01_work_move_01( PLAYER_WORK *ew )
{
	static void ( *dm20_01_work_move01_jp[] )( PLAYER_WORK *ew ) = {
		dm20_01_work_move_01_00, dm20_01_work_move_01_01,
	} ;

	dm20_01_work_move01_jp[ew->routine_0]( ew ) ;
}

static void dm20_01_work_move_01_00( PLAYER_WORK *ew )
{
	Sint8 col[12] = { 3, 5, 4, 3, 4, 5, 3, 5, 3, 4, 5, 5 } ;
	Sint8 time[12] = { 0, 8, 20, 8, 16, 42, 18, 24, 36, 0, 0, 0 } ;
	Sint8 rot[12] = { 0, 5, 10, 15, 20, 4, 8, 12, 16, 2, 7, 18 } ;
	VEC3 spd[1] = { { -1.0f / 30.0f, -0.125f, -0.05f } } ;	/* the fall's speed, a table of one */
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;

	ew->routine_0 ++ ;
	ew->rate_gx = 0 ;
	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	ew->draw_type = OBJ_POS | OBJ_ROT_X | OBJ_FADE ;
	ew->pos = end_talk_fall_pos[ew->id] ;
	ew->spd = spd[0] ;
	ew->rate_y = col[ew->id] ;
	ew->col = end_talk_col[ew->rate_y] ;
	ew->rot.x = rot[ew->id] * 18 ;
	ew->rot.y = 18.0f ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->timer1 = time[ew->id] ;
	ew->rate_x = 180 ;
	ew->timer0 = key->time ;
	ew->in_screen = key->disp ;
}

static void dm20_01_work_move_01_01( PLAYER_WORK *ew )
{
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	if( -- ew->timer1 <= 0 ){
		ew->timer1 = ew->rate_x ;
		ew->pos = end_talk_fall_pos[ew->id] ;
	}
	ew->col = end_talk_col[key->col] ;
	ew->col.r = ew->col.r * end_talk_col[ew->rate_y].r ;
	ew->col.g = ew->col.g * end_talk_col[ew->rate_y].g ;
	ew->col.b = ew->col.b * end_talk_col[ew->rate_y].b ;
	ew->pos.x = ew->pos.x + ew->spd.x ;
	ew->pos.y = ew->pos.y + ew->spd.y ;
	ew->pos.z = ew->pos.z + ew->spd.z ;
	ew->rot.x += ew->rot.y ;
	if( ew->rot.x > 360.0f ) ew->rot.x -= 360.0f ;
}

/* a bird that flies across, its wings beating, again and again */
static void dm20_01_work_move_02( PLAYER_WORK *ew )
{
	static void ( *dm20_01_work_move02_jp[] )( PLAYER_WORK *ew ) = {
		dm20_01_work_move_02_00, dm20_01_work_move_02_01,
	} ;

	dm20_01_work_move02_jp[ew->routine_0]( ew ) ;
}

static void dm20_01_work_move_02_00( PLAYER_WORK *ew )
{
	VEC3 spd = { -0.25f, -0.9375f, -0.375f } ;
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;
	Sint16 i ;
	int time ;

	ew->routine_0 ++ ;
	ew->rate_gx = 0 ;
	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	i = ew->id % 4 ;
	ew->draw_type = OBJ_POS | OBJ_FADE ;
	ew->pos = end_talk_fly_pos[i] ;
	ew->spd = spd ;
	ew->type0 = obj->obj ;
	ew->col = end_talk_col[key->col] ;
	ew->obj_no = obj->obj ;
	ew->obj = scene_head->obj[obj->obj] ;
	ew->rate_x = 600 ;
	ew->timer0 = key->time ;
	ew->in_screen = key->disp ;
	if( ew->id < 4 ){
		ew->timer1 = ew->rate_x ;
	} else {
		ew->timer1 = ew->rate_x / 2 ;
		ew->in_screen = 0 ;
	}
	time = 280 ;
	ew->timer1 -= time ;
	ew->pos.x = ew->spd.x * time + ew->pos.x ;
	ew->pos.y = ew->spd.y * time + ew->pos.y ;
	ew->pos.z = ew->spd.z * time + ew->pos.z ;
	ew->utimer = ew->id * 6 ;
}

static void dm20_01_work_move_02_01( PLAYER_WORK *ew )
{
	Sint8 model[4] = { 14, 15, 2, 15 } ;
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;
	Sint8 i ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	if( -- ew->timer1 <= 0 ){
		ew->timer1 = ew->rate_x ;
		i = ew->id % 4 ;
		ew->pos = end_talk_fly_pos[i] ;
		ew->in_screen = 1 ;
	}
	ew->pos.x = ew->pos.x + ew->spd.x ;
	ew->pos.y = ew->pos.y + ew->spd.y ;
	ew->pos.z = ew->pos.z + ew->spd.z ;
	ew->col = end_talk_col[key->col] ;
	ew->utimer ++ ;
	ew->obj_no = model[ew->utimer / 8 % 4] ;
	ew->obj = scene_head->obj[model[ew->utimer / 8 % 4]] ;
}

/* a member of the team, shown at the place for its size */
static void dm20_01_work_move_03( PLAYER_WORK *ew )
{
	static Sint8 end_talk_member_pos[][4] = { { 1, 0, 0, 0 }, { 16, 17, 0, 0 }, { 1, 2, 3, 0 } } ;
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;
	Sint16 n ;
	Sint16 win ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->rate_gx = 0 ;
		win = Sys->win_player ;
		n = player_work[win].team_cnt - 1 ;
		if( ew->id > n ){
			ew->in_screen = 0 ;
			ew->routine_0 ++ ;
			return ;
		}
		ew->draw_type = OBJ_POS | OBJ_FADE ;
		ew->pos = end_talk_pos[end_talk_member_pos[n][ew->id]] ;
		ew->timer0 = key->time ;
		ew->obj_no = ew->dir ;
		ew->obj = scene_head->obj[ew->dir] ;
	case 1 :
		ew->col = end_talk_col[key->col] ;
		ew->in_screen = key->disp ;
		break ;
	}
}

/* the name of the member that speaks, once shown */
static void dm20_01_work_move_04( PLAYER_WORK *ew )
{
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;
	Sint16 member ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	member = end_talk_msg_tbl[player_work[Sys->win_player].team_cnt - 1][Sys->cnt_2].member - 1 ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->rate_gx = 0 ;
		ew->master_add = &player_work[Sys->win_player] ;
		ew->draw_type = OBJ_POS | OBJ_FADE | OBJ_UV_SCROLL ;
		ew->pos = end_talk_pos[key->pos + ew->id] ;
		ew->timer0 = key->time ;
		ew->obj_no = ew->dir ;
		ew->obj = scene_head->obj[ew->dir] ;
	case 1 :
		ew->col = end_talk_col[key->col] ;
		ew->in_screen = key->disp ;
		if( !ew->in_screen ) break ;
		ew->routine_0 ++ ;
	case 2 :
		if( member < 0 ){
			ew->routine_0 ++ ;
			return ;
		}
		EndingNameSet( ew, member ) ;
		break ;
	}
}

/* a model that bobs up and down while shown */
static void dm20_01_work_move_05( PLAYER_WORK *ew )
{
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->rate_gx = 0 ;
		ew->draw_type = OBJ_POS ;
		ew->pos = end_talk_pos[key->pos] ;
		ew->timer0 = key->time ;
		ew->timer1 = 0 ;
		ew->obj_no = ew->dir ;
		ew->obj = scene_head->obj[ew->dir] ;
	case 1 :
		ew->in_screen = key->disp ;
		if( ew->in_screen ){
			ew->timer1 ++ ;
			ew->pos.y = ew->timer1 / 2 % 2 * 2 ;
		}
		break ;
	}
}

/* a model in its colour */
static void dm20_01_work_move_06( PLAYER_WORK *ew )
{
	END_TALK_OBJ *obj ;
	END_TALK_KEY **keys, *key ;

	obj = &end_talk_obj_tbl[Sys->cnt_3][ew->rate_gy] ;
	keys = end_talk_key_tbl[Sys->cnt_3] ;
	key = &keys[obj->key][ew->rate_gx] ;
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		ew->rate_gx = 0 ;
		ew->draw_type = OBJ_POS | OBJ_FADE ;
		ew->pos = end_talk_pos[key->pos] ;
		ew->col = end_talk_col[key->col] ;
		ew->timer0 = key->time ;
		ew->timer1 = 0 ;
		ew->obj_no = ew->dir ;
		ew->obj = scene_head->obj[ew->dir] ;
	case 1 :
		ew->in_screen = key->disp ;
		if( ew->in_screen ){
		}
		break ;
	}
}

static void dm20_01_work_die( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/* the place t frames of n from one place to another */
static VEC3 dm20_01_calc_point3( VEC3 *from, VEC3 *to, Sint32 n, Sint32 t )
{
	VEC3 v ;
	float fn, ft ;

	fn = n ;
	ft = t ;
	v.x = ( to->x - from->x ) / fn * ft + from->x ;
	v.y = ( to->y - from->y ) / fn * ft + from->y ;
	v.z = ( to->z - from->z ) / fn * ft + from->z ;
	return v ;
}

/* and a value */
static float dm20_01_calc_point( float from, float to, Sint32 n, Sint32 t )
{
	float fn, ft, v ;

	fn = n ;
	ft = t ;
	v = ( to - from ) / fn * ft + from ;
	return v ;
}

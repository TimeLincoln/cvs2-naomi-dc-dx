/* The network menus' common routines: their works made and placed, their blinks and flashes, the
   choices and cursors moved by the pads and the keyboard, the keyboard read, and their sounds. */
#include "dc.h"
#include "net_wk.h"
#include "shinobi.h"
#include "scr.h"

extern Sint8 USER_PL_ID ;	/* in a network game, the side that is this console's */
extern void net_item00_set( void ) ;
extern void sdStreamFadeOutN( Uint16 timer ) ;
extern void s3l_fade_in_set( Uint16 time ) ;

extern Uint8 dialog_act, kbd_act_flag ;
extern Uint8 bg_set_flag ;	/* the background is up */

Sint16 rank_set_tbl[20] = {	/* the modes' names' models */
	88, 87, 86, 85, 84, 83, 82, 81, 80, 79,
	78, 77, 76, 75, 74, 73, 72, 71, 70, 69,
} ;

Sint16 tk_sw_on_ck( int key ) ;
Sint16 tk_sw_new_ck( int key ) ;
Sint16 net_side_trg_ck( Uint8 side, int key ) ;
Sint16 net_side_on_ck( Uint8 side, int key ) ;
void Sound_Heart_SYSTEM( int side, int no ) ;

/* the routine of a work that only sits there */
void tk_eff_dummy( PLAYER_WORK *w )
{
}

/* a work's place, by its model's number in a menu's set */
void nwSet_ModelDefaultPos( PLAYER_WORK *w, Sint8 kind, Sint16 no )
{
	/* the menus' works' places, by their models' numbers, in each set */
	static VEC3 dc20_model_pos_tbl[54] = {
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 0.0f, 2.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.15f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.5f, 0.05f },
		{ -14.5f, -176.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, -1.5f, 0.1f },
		{ 68.77f, -0.5f, 0.1f },
		{ -87.0f, 1.25f, 0.1f },
		{ 68.77f, -0.5f, 0.1f },
		{ -109.5f, 1.25f, 0.1f },
		{ 150.0f, -94.75f, 0.8f },
		{ 0.0f, 0.0f, 2.6f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 30.0f, 105.2f },
	} ;
	static VEC3 dc21_model_pos_tbl[233] = {
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 0.0f, 2.5f },
		{ 0.0f, 0.0f, -7.5f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.15f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 2.6f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 5.1f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 0.0f, 0.0f },
		{ -223.0f, -207.0f, 0.25f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 0.0f, 105.2f },
		{ 0.0f, 0.0f, 1.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.15f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.3f },
		{ 0.0f, 0.0f, 0.15f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.86f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.51f },
		{ 0.0f, 0.0f, 0.52f },
		{ 0.0f, 0.0f, 0.53f },
		{ 0.0f, 0.0f, 0.54f },
		{ 0.0f, 0.0f, 0.55f },
		{ 0.0f, 0.0f, 0.56f },
		{ 0.0f, 0.0f, 0.57f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.51f },
		{ 0.0f, 0.0f, 0.52f },
		{ 0.0f, 0.0f, 0.53f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.51f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.41f },
		{ 0.0f, 0.0f, 0.42f },
		{ 0.0f, 0.0f, 0.43f },
		{ 0.0f, 0.0f, 0.44f },
		{ 0.0f, 0.0f, 0.45f },
		{ 0.0f, 0.0f, 0.46f },
		{ 0.0f, 0.0f, 0.47f },
		{ 0.0f, 0.0f, 0.3f },
		{ 0.0f, 0.0f, 0.7f },
		{ 0.0f, 0.0f, 0.71f },
		{ 0.0f, 0.0f, 0.72f },
		{ 0.0f, 0.0f, 0.73f },
		{ 0.0f, 0.0f, 0.74f },
		{ 0.0f, 0.0f, 0.75f },
		{ 0.0f, 0.0f, 0.76f },
		{ 0.0f, 0.0f, 0.77f },
		{ 0.0f, 0.0f, 0.78f },
		{ 0.0f, 0.0f, 0.79f },
		{ 0.0f, 0.0f, 0.8f },
		{ 0.0f, 0.0f, 0.81f },
		{ 0.0f, 0.0f, 0.82f },
		{ 0.0f, 0.0f, 0.83f },
		{ 0.0f, 0.0f, 0.84f },
		{ 0.0f, 0.0f, 0.85f },
		{ 0.0f, 0.0f, 0.6f },
		{ 0.0f, 0.0f, 0.6f },
		{ 0.0f, 0.0f, -0.1f },
		{ 0.0f, 0.0f, 0.35f },
		{ 0.0f, 0.0f, 0.35f },
		{ 0.0f, 0.0f, 0.55f },
		{ 0.0f, 0.0f, 0.55f },
		{ 0.0f, 0.0f, 0.35f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 3.2f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 2.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 3.0f },
		{ 0.0f, 0.0f, 3.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
	} ;
	static VEC3 dc22_model_pos_tbl[89] = {
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 1.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 2.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, -0.05f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.8f },
		{ 0.0f, 0.0f, 1.8f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 1.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 2.6f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.15f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
		{ 0.0f, 0.0f, 0.4f },
	} ;
	static VEC3 dc23_model_pos_tbl[54] = {
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 0.0f, 105.0f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 0.0f, 2.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, -160.0f, -15.0f },
		{ -170.0f, 80.0f, -14.0f },
		{ -170.0f, 80.0f, -12.0f },
		{ -170.0f, 80.0f, -13.0f },
		{ -170.0f, 80.0f, -11.0f },
		{ 0.0f, 0.0f, -15.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.15f },
		{ 0.0f, 30.0f, 105.2f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.5f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.2f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 2.6f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 5.0f },
		{ 0.0f, 0.0f, 4.8f },
		{ 0.0f, 30.0f, 105.2f },
	} ;
	static VEC3 dc25_model_pos_tbl[28] = {
		{ 0.0f, 0.0f, -0.1f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.05f },
	} ;
	static VEC3 dc26_model_pos_tbl[44] = {
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -0.1f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -0.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -0.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 2.5f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, -1.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.05f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 2.6f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.1f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 0.25f },
	} ;

	switch( kind ){
	case 0 :
		w->pos = dc20_model_pos_tbl[no] ;
		break ;
	case 1 :
		w->pos = dc21_model_pos_tbl[no] ;
		break ;
	case 2 :
		w->pos = dc22_model_pos_tbl[no] ;
		break ;
	case 3 :
		w->pos = dc23_model_pos_tbl[no] ;
		break ;
	case 4 :
		w->pos = dc21_model_pos_tbl[no] ;
		break ;
	case 5 :
		w->pos = dc25_model_pos_tbl[no] ;
		break ;
	case 6 :
		w->pos = dc26_model_pos_tbl[no] ;
		break ;
	}
}

/* a menu's work made: its model no of the scene, put where the set kind places it, run by func */
PLAYER_WORK *tk_eff_set( Sint8 kind, Sint16 no, void ( *func )( PLAYER_WORK *w ) )
{
	PLAYER_WORK *w ;

	if( !( w = Pull_work( NULL, 3, 1 ) ) ) return NULL ;
	w->in_screen = 1 ;
	w->jmp_addr = func ;
	w->draw_type = 1 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->obj_no = no ;
	w->obj = scene_head->obj[no] ;
	nwSet_ModelDefaultPos( w, kind, no ) ;
	return w ;
}

/* the same with a model of the second scene, left where it is */
PLAYER_WORK *tk_eff_set2( Sint16 no, void ( *func )( PLAYER_WORK *w ) )
{
	PLAYER_WORK *w ;

	if( !( w = Pull_work( NULL, 3, 0 ) ) ) return NULL ;
	w->in_screen = 1 ;
	w->jmp_addr = func ;
	w->draw_type = 1 ;
	w->col.r = 1.0f ;
	w->col.g = 1.0f ;
	w->col.b = 1.0f ;
	w->obj_no = no ;
	w->obj = join_head->obj[no] ;
	return w ;
}

/* the model drawn */
void tk_eff_change( PLAYER_WORK *w, Sint16 no )
{
	w->obj_no = no ;
	w->obj = scene_head->obj[no] ;
}

/* and of the second scene */
void tk_eff_change2( PLAYER_WORK *w, Sint16 no )
{
	w->obj_no = no ;
	w->obj = join_head->obj[no] ;
}

void tk_eff_release( PLAYER_WORK *w )
{
	Push_work( w ) ;
}

/* the mode's name put up */
void tk_rank_set( Sint8 no, Float x, Float y )
{
	PLAYER_WORK *w ;

	if( no >= 20 ) no = 19 ;
	w = tk_eff_set( 1, rank_set_tbl[no], tk_eff_dummy ) ;
	w->pos.x = x ;
	w->pos.y = y ;
}

/* the game's winner: a side, or -1 none */
Sint32 win_player_ck( void )
{
	return Sys->win_player ;
}

/* the blink or flash started again */
void netInit_Cursor( PLAYER_WORK *w )
{
	NET_OBJ *ow = NET_OBJ_WK( w ) ;

	ow->step = 0 ;
	ow->timer = 0 ;
}

/* a work's slow blink, its colour from half to whole and back */
void tk_bright_sub( PLAYER_WORK *w )
{
	NET_OBJ *ow = NET_OBJ_WK( w ) ;

	switch( ow->step ){
	case 0 :
		ow->step ++ ;
		ow->timer = 0 ;
		w->draw_type |= OBJ_FADE ;
		w->col.r = w->col.g = w->col.b = 0.5f ;
	}
	ow->timer ++ ;
	w->col.r = w->col.g = w->col.b = 0.5f * nlSin( ( Sint32 )( ( Float )( ow->timer * 0x800 ) * 360.0f / 65536.0f * 65536.0f / 360.0f + 0.5f ) & 0xffff ) + 0.5f ;
}

/* a work's flash once chosen: 1 once it has flashed */
Sint32 tk_kettei_sub( PLAYER_WORK *w )
{
	NET_OBJ *ow = NET_OBJ_WK( w ) ;

	switch( ow->step ){
	case 0 :
		ow->step ++ ;
		ow->timer = 16 ;
		w->draw_type |= OBJ_FADE ;
		break ;
	case 1 :
		ow->timer -- ;
		if( ow->timer & 1 ) w->col.r = w->col.g = w->col.b = 0.5f ;
		else w->col.r = w->col.g = w->col.b = 1.0f ;
		if( ow->timer ) break ;
		ow->step ++ ;
		return 1 ;
	case 2 :
		ow->timer -- ;
		if( ow->timer & 1 ) w->col.r = w->col.g = w->col.b = 0.5f ;
		else w->col.r = w->col.g = w->col.b = 1.0f ;
		return 1 ;
	}
	return 0 ;
}

/* a choice from 0 to max moved by the pad, up and down (mode 0 and 2) or left and right (1 and 3),
   round from one end to the other (0 and 1) or stopped there (2 and 3): 1 when it moved */
Sint32 tk_lever_ck( Uint8 *p, Uint8 max, Uint8 mode )
{
	static Sint16 wait ;	/* the frames before the key repeats */
	int key[2] ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( tk_sw_on_ck( key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	else if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( !tk_sw_new_ck( key[1] ) ) return 0 ;
	wait = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p != max ) ( *p ) ++ ;
		else return 0 ;
	}
	goto moved ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
moved :
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	return 1 ;
}

/* the same, without the sound */
Sint32 tk_ns_lever_ck( Uint8 *p, Uint8 max, Uint8 mode )
{
	static Sint16 wait ;
	int key[2] ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( tk_sw_on_ck( key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	else if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( !tk_sw_new_ck( key[1] ) ) return 0 ;
	wait = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p == max ) return 0 ;
		else ( *p ) ++ ;
	}
	return 1 ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
	return 1 ;
}

/* the same, by a side's pad */
Sint32 net_sel_move_side( Uint8 side, Uint8 *p, Uint8 max, Uint8 mode )
{
	static Sint16 wait ;
	int key[2] ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( net_side_trg_ck( side, key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( net_side_trg_ck( side, key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	else if( wait ){
		wait -- ;
		return 0 ;
	}
	if( net_side_on_ck( side, key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( !net_side_on_ck( side, key[1] ) ) return 0 ;
	wait = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p != max ) ( *p ) ++ ;
		else return 0 ;
	}
	goto moved ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
moved :
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( side, NET_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( side, NET_SE_CURSOR ) ;
	return 1 ;
}

/* the same, by the pad or the keyboard's arrows */
Sint32 tk_lever_ck3( Uint8 *p, Uint8 max, Uint8 mode )
{
	static Uint16 wait[2] ;
	int key[4] ;
	Uint16 *t ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
		key[2] = PDD_KEYUS_UP ;
		key[3] = PDD_KEYUS_DOWN ;
		t = &wait[0] ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
		key[2] = PDD_KEYUS_LEFT ;
		key[3] = PDD_KEYUS_RIGHT ;
		t = &wait[1] ;
	}
	if( tk_sw_on_ck( key[0] ) || net_kbd.key == key[2] ){
		*t = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) || net_kbd.key == key[3] ){
		*t = 20 ;
		goto inc ;
	}
	else if( *t ){
		*t = *t - 1 ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) || net_kbd.now == key[2] ){
		*t = 10 ;
		goto dec ;
	}
	if( !( tk_sw_new_ck( key[1] ) || net_kbd.now == key[3] ) ) return 0 ;
	*t = 10 ;
inc :
	if( mode < SEL_UD_STOP ){
		if( *p == max ) *p = 0 ;
		else ( *p ) ++ ;
	}
	else {
		if( *p != max ) ( *p ) ++ ;
		else return 0 ;
	}
	goto moved ;
dec :
	if( mode < SEL_UD_STOP ){
		if( !*p ) *p = max ;
		else ( *p ) -- ;
	}
	else {
		if( !*p ) return 0 ;
		else ( *p ) -- ;
	}
moved :
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	return 1 ;
}

/* a choice from 0 to max moved up and down, round, by the pad, the arrows or the tab key */
Sint32 net_sel_move_tab( Sint8 *p, Sint8 max )
{
	static Sint16 wait ;
	if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP || net_kbd.key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN || net_kbd.key == PDD_KEYUS_TAB ){
		wait = 20 ;
		goto inc ;
	}
	if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( KEY_UP ) || net_kbd.now == PDD_KEYUS_UP || net_kbd.now == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
		wait = 10 ;
		goto dec ;
	}
	if( tk_sw_new_ck( KEY_DOWN ) || net_kbd.now == PDD_KEYUS_DOWN || net_kbd.now == PDD_KEYUS_TAB ){
		wait = 10 ;
		goto inc ;
	}
	return 0 ;
inc :
	if( *p == max ) *p = 0 ;
	else ( *p ) ++ ;
	goto moved ;
dec :
	if( !*p ) *p = max ;
	else ( *p ) -- ;
moved :
	Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	return 1 ;
}

/* a cursor on a grid two wide, moved by the pad, the arrows or the tab key, past the places shut:
   1 when it moved */
Sint32 tk_lever_ck_tou( Uint8 *x, Uint8 *y, Uint8 cols, Uint8 rows, Sint8 *shut )
{
	static Sint16 wait[3] ;
	int key ;
	Uint8 no ;
	Uint8 old ;
	Uint8 last ;
	int i ;
	int n ;

	key = net_kbd.key ;
	if( ( n = cols * rows - 1 ), key == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){	/* n is set before the test */
		wait[0] = 20 ;
		i = 0 ;
		no = *y * 2 + *x ;
		old = no ;
		last = cols * rows - 1 ;
		goto back ;
	}
	if( key == PDD_KEYUS_TAB ){
		wait[0] = 20 ;
		no = *y * 2 + *x ;
		i = 0 ;
		old = no ;
		goto next ;
	}
	if( wait[0] ) wait[0] -- ;
	else {
		if( ( key = net_kbd.now ) == PDD_KEYUS_TAB && net_kbd.shift & KB_SHIFT ){
			wait[0] = 10 ;
			i = 0 ;
			no = *y * 2 + *x ;
			old = no ;
			last = cols * rows - 1 ;
			goto back ;
		}
		if( key != PDD_KEYUS_TAB ) goto stick ;
		wait[0] = 10 ;
		no = *y * 2 + *x ;
		i = 0 ;
		old = no ;
		goto next ;
	}
stick :
	if( tk_sw_on_ck( KEY_UP ) || net_kbd.key == PDD_KEYUS_UP ){
		wait[1] = 20 ;
		goto up ;
	}
	if( tk_sw_on_ck( KEY_DOWN ) || net_kbd.key == PDD_KEYUS_DOWN ){
		wait[1] = 20 ;
		goto down ;
	}
	if( wait[1] ) wait[1] -- ;
	else if( tk_sw_new_ck( KEY_UP ) || net_kbd.now == PDD_KEYUS_UP ){
		wait[1] = 10 ;
		goto up ;
	}
	else if( tk_sw_new_ck( KEY_DOWN ) || net_kbd.now == PDD_KEYUS_DOWN ){
		wait[1] = 10 ;
		goto down ;
	}
	if( tk_sw_on_ck( KEY_LEFT ) || net_kbd.key == PDD_KEYUS_LEFT ){
		wait[2] = 20 ;
		goto left ;
	}
	if( tk_sw_on_ck( KEY_RIGHT ) || net_kbd.key == PDD_KEYUS_RIGHT ){
		wait[2] = 20 ;
		goto right ;
	}
	if( wait[2] ){
		if( 0 ) i = 20 ;	/* left out of the build */
		wait[2] -- ;
		if( 0 ) goto back ;	/* left out of the build */
		return 0 ;
	}
	if( tk_sw_new_ck( KEY_LEFT ) || net_kbd.now == PDD_KEYUS_LEFT ){
		wait[2] = 10 ;
		goto left ;
	}
	if( !( tk_sw_new_ck( KEY_RIGHT ) || net_kbd.now == PDD_KEYUS_RIGHT ) ) return 0 ;
	wait[2] = 10 ;
	goto right ;
next :
	for( ;; ){
		if( no >= n ) no = 0 ;
		else no ++ ;
		if( !shut[no] ) goto found ;
		i ++ ;
		if( i > n ) goto found ;
	}
	if( no == 0 ) ;	/* never reached: the loop leaves by its gotos */
	goto found ;
back :
	for( ;; ){
		if( !no ) no = last ;
		else no -- ;
		if( !shut[no] ) break ;
		i ++ ;
		if( i > n ) break ;
	}
found :
	if( old == no ) return 0 ;
	*x = no & 1 ;
	*y = no >> 1 ;
	goto moved ;
down :
	if( *y == rows - 1 ) *y = 0 ;
	else {
		( *y ) ++ ;
		no = *y * 2 + *x ;
		if( shut[no] ){
			*x = 0 ;
			goto moved ;
		}
	}
	goto moved ;
none :
	return 0 ;
up :
	if( !*y ) *y = rows - 1 ;
	else {
		( *y ) -- ;
		goto check ;
	}
	goto moved ;
right :
	if( 0 ) shut ++ ;	/* left out of the build */
	if( *x == cols - 1 ) *x = 0 ;
	else {
		( *x ) ++ ;
check :
		no = *y * 2 + *x ;
		if( shut[no] != 0 ) *x = 0 ;
	}
	goto moved ;
left :
	if( !*x ) *x = cols - 1 ;
	else ( *x ) -- ;
moved :
	Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	return 1 ;
}

/* a choice from 0 to max moved by the pad as tk_lever_ck's, past those shut */
Sint32 tk_lever_ck4( Uint8 *p, Uint8 max, Uint8 mode, Sint8 *shut )
{
	static Sint16 wait ;
	int key[2] ;
	Uint8 no ;
	int i ;

	if( ( mode == SEL_UD_STOP ) | ( mode == SEL_UD ) ){
		key[0] = KEY_UP ;
		key[1] = KEY_DOWN ;
	}
	else {
		key[0] = KEY_LEFT ;
		key[1] = KEY_RIGHT ;
	}
	if( tk_sw_on_ck( key[0] ) ){
		wait = 20 ;
		goto dec ;
	}
	if( tk_sw_on_ck( key[1] ) ){
		wait = 20 ;
		goto inc ;
	}
	if( wait ){
		wait -- ;
		return 0 ;
	}
	if( tk_sw_new_ck( key[0] ) ){
		wait = 10 ;
		goto dec ;
	}
	if( tk_sw_new_ck( key[1] ) ){
		wait = 10 ;
		goto inc ;
	}
	return 0 ;
inc :
	i = 0 ;
	no = *p ;
	if( mode < SEL_UD_STOP ){
		for( ;; ){
			if( no == max ) no = 0 ;
			else no ++ ;
			if( !shut[no] ) break ;
			i ++ ;
			if( i > max ) break ;
		}
	}
	else {
		for( ;; ){
			if( no == max ) no = max ;
			else no ++ ;
			if( !shut[no] ) break ;
			i ++ ;
			if( i > max ) break ;
		}
	}
	if( *p == no ) return 0 ;
	goto found ;
dec :
	i = 0 ;
	no = *p ;
	if( mode < SEL_UD_STOP ){
		for( ;; ){
			if( !no ) no = max ;
			else no -- ;
			if( !shut[no] ) break ;
			i ++ ;
			if( i > max ) break ;
		}
	}
	else {
		for( ;; ){
			if( !no ) return 0 ;
			no -- ;
			if( !shut[no] ) break ;
			i ++ ;
			if( i > max ) break ;
		}
	}
	if( *p == no ) return 0 ;
found :
	*p = no ;
	if( mode & SEL_LR ) Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	else Sound_Heart_SYSTEM( 0, NET_SE_CURSOR ) ;
	return 1 ;
}

/* the menus' background put up, once */
void tk_bg_set( void )
{
	PLAYER_WORK *w ;

	if( !bg_set_flag ){
		bg_set_flag = 1 ;
		net_item00_set() ;
		w = tk_eff_set( 1, 10, tk_eff_dummy ) ;
		w->pos.z = -1.0f ;
	}
}

void net_sub_dummy_0( void )
{
}

/* the choice made: a decide button or the enter key */
Sint32 tk_sw_OK_ck( void )
{
	if( net_pad[0].trg & 0x1010 || net_kbd.key == PDD_KEYUS_RETURN ) return 1 ;
	return 0 ;
}

/* the cancel button or the escape key */
Sint32 tk_sw_CANCEL_ck( void )
{
	if( net_pad[0].trg & KEY_MK || net_kbd.key == PDD_KEYUS_ESC ) return 1 ;
	return 0 ;
}

/* the buttons key pressed this frame */
Sint16 tk_sw_on_ck( int key )
{
	if( net_pad[0].trg & key ) return 1 ;
	return 0 ;
}

/* and held */
Sint16 tk_sw_new_ck( int key )
{
	if( net_pad[0].on & key ) return 1 ;
	return 0 ;
}

/* only those held */
Sint16 net_on_only_ck( int key )
{
	if( net_pad[0].on == key ) return 1 ;
	return 0 ;
}

/* a side's pressed */
Sint16 net_side_trg_ck( Uint8 side, int key )
{
	if( net_pad[side].trg & key ) return 1 ;
	return 0 ;
}

/* and held */
Sint16 net_side_on_ck( Uint8 side, int key )
{
	if( net_pad[side].on & key ) return 1 ;
	return 0 ;
}

/* the keyboard read */
void kbdExecServer( void )
{
	const PDS_KEYBOARDINFO *kbd ;

	net_kbd.old = net_kbd.now ;
	net_kbd.shift_old = net_kbd.shift ;
	net_kbd.shift = 0 ;
	net_kbd.now = 0 ;
	net_kbd.key = 0 ;
	kbd = pdKbdGetData( PDD_PORT_D0 ) ;
	if( kbd ){
		net_kbd.shift = kbd->ctrl ;
		net_kbd.now = kbd->key[0] ;
		if( net_kbd.now != 0 && net_kbd.now != net_kbd.old ){
			net_kbd.key = net_kbd.now ;
		}
		net_kbd.shift_new = net_kbd.shift & ~net_kbd.shift_old ;
	}
}

void net_sub_dummy_1( void )
{
}

void net_sub_dummy_2( void )
{
}

void net_sub_dummy_3( void )
{
}

void net_sub_dummy_4( void )
{
}

/* this side */
Sint8 net_side_get( void )
{
	return USER_PL_ID ;
}

/* the menus' works taken away */
void Dcon_Work_Init( void )
{
	dialog_act = 0 ;
	kbd_act_flag = 0 ;
	bg_set_flag = 0 ;
	Work_chain_init( 3 ) ;
	Work_chain_init( 5 ) ;
	bg_set( 0 ) ;
}

void CpSnd_BGM_fade_out( Uint16 time )
{
	sdStreamFadeOutN( time ) ;
}

void CpSnd_BGM_fade_out2( Uint16 time )
{
	sdStreamFadeOutN( time ) ;
}

void CpSnd_BGM_fade_in( Uint16 time )
{
	s3l_fade_in_set( time ) ;
}

/* a menu's sound */
void Sound_Heart_SYSTEM( int side, int no )
{
	CpSnd_na_vo_Req( no, 8 ) ;
}

void net_sub_dummy_5( void )
{
}

void net_sub_dummy_6( void )
{
}

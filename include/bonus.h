/* The bonus messages and the round's bonuses (bonus.c). */
#ifndef BONUS_H
#define BONUS_H

#include "pl_work.h"

/* bonus.c: the bonus messages, each side's three lines of them, and the round's bonuses */
extern void bonus_gp_calc( PLAYER_WORK *w, Sint32 pts ) ;	/* the finishing hit's points, for a player's side */
extern void PullSign( void ) ;	/* each side's work and its three lines */
extern int next_score_ck( void ) ;	/* 1 when the round is over, by a beaten fighter or the time, and the win pose taken */
extern void ClearBonusCalc( Sint8 side ) ;	/* a side's bonuses for the round won, in its score */
extern void SignBoardSet( Sint8 side, Uint8 last ) ;	/* their messages: the first ones, or the last (last != 0) */
extern void SignBoardErase( Sint8 side ) ;	/* a side's lines ended */

#endif

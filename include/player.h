/* The player's shared definitions: a player's routine_0 and the super combo gauge's level. */
#ifndef PLAYER_H
#define PLAYER_H

#include "types.h"
#include "system.h"
#include "work.h"
#include "pl_work.h"

/* a player's routine_0 */
#define PL_APPEAR	0	/* the entrance */
#define PL_FIGHT	1	/* the fight */

/* the super combo gauge's level (gauge) */
#ifdef CVS2_REV2
#define PL_GAUGE_LV	56
#else
#define PL_GAUGE_LV	48
#endif

#endif

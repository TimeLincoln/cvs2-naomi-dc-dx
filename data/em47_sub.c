/* Rolento (fighter 47): the computer's play, the scripts CMD_SUB runs and SUB_RETURN leaves. A part
   of EM2F_DAT.BIN on the Dreamcast; PL_ADRS's bin_eml points here.

   em47_sub_tbl  a script for each number CMD_SUB takes (em_readc)
   em47_sub_NN   a script, in cpu_cmd.h's commands: first what it does when the fighter gets up
                 (RC_), last the command that says what runs next (GO_, or SUB_RETURN), then
                 CMD_FILL to four bytes */
#include "work.h"
#include "cpu_cmd.h"

extern const Uint16 *const em47_sub_tbl[];
extern const Uint16 em47_sub_00[], em47_sub_01[], em47_sub_02[], em47_sub_03[], em47_sub_04[], em47_sub_05[],
	em47_sub_06[], em47_sub_07[], em47_sub_08[], em47_sub_09[], em47_sub_10[], em47_sub_11[], em47_sub_12[],
	em47_sub_13[], em47_sub_14[], em47_sub_15[], em47_sub_16[];

const Uint16 *const em47_sub_tbl[] = {
	em47_sub_00, em47_sub_01, em47_sub_02, em47_sub_03,
	em47_sub_04, em47_sub_05, em47_sub_06, em47_sub_07,
	em47_sub_08, em47_sub_09, em47_sub_10, em47_sub_11,
	em47_sub_12, em47_sub_13, em47_sub_14, em47_sub_15,
	em47_sub_16,
};

/* CMD_SUB( 0 ) */
const Uint16 em47_sub_00[] = {
	ANSWER_START,
	CMD_IF( IS_LEVEL_LE( 4 ) ),
		CMD_IF( IS_CHANCE( 2 ) ),
			CMD_GUARD,
		CMD_ENDIF,
	CMD_ELSE,
		CMD_IF( IS_LEVEL_LE( 8 ) ),
			CMD_IF( IS_CHANCE( 4 ) ),
				CMD_GUARD,
			CMD_ENDIF,
		CMD_ELSE,
			CMD_IF( IS_LEVEL_LE( 12 ) ),
				CMD_IF( IS_RANDOM_4 ),
					CMD_GUARD,
				CMD_ENDIF,
			CMD_ELSE,
				CMD_IF( IS_LEVEL_LE( 16 ) ),
					CMD_IF( IS_CHANCE( 14 ) ),
						CMD_GUARD,
					CMD_ENDIF,
				CMD_ELSE,
					CMD_IF( IS_LEVEL_LE( 20 ) ),
						CMD_IF( IS_CHANCE( 18 ) ),
							CMD_GUARD,
						CMD_ENDIF,
					CMD_ELSE,
						CMD_IF( IS_LEVEL_LE( 24 ) ),
							CMD_IF( IS_CHANCE( 24 ) ),
								CMD_GUARD,
							CMD_ENDIF,
						CMD_ELSE,
							CMD_IF( IS_LEVEL_LE( 28 ) ),
								CMD_IF( IS_CHANCE( 26 ) ),
									CMD_GUARD,
								CMD_ENDIF,
							CMD_ELSE,
								CMD_IF( IS_CHANCE( 30 ) ),
									CMD_GUARD,
								CMD_ENDIF,
							CMD_ENDIF,
						CMD_ENDIF,
					CMD_ENDIF,
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	ONE_WAIT,
	ANSWER_STOP,
	SUB_RETURN,
};

/* CMD_SUB( 1 ) */
const Uint16 em47_sub_01[] = {
	CMD_IF( IS_GROOVE( 3 ) ),
		CMD_CHARGE( 64 ),
	CMD_ELSE,
		CMD_IF( IS_GROOVE( 4 ) ),
			CMD_MAX( 0x0000 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 2 ) */
const Uint16 em47_sub_02[] = {
	CMD_IF( IS_NEAR( 40 ) ),
		CMD_IF( IS_EM_ATCK_OUT ),
			CMD_IF( IS_RANDOM ),
				CMD_THROW( 0x0000 ),
			CMD_ELSE,
				CMD_THROW( 0x0100 ),
			CMD_ENDIF,
			CMD_IF( IS_GROOVE( 3 ) ),
				CMD_CHARGE( 64 ),
			CMD_ELSE,
				CMD_IF( IS_GROOVE( 4 ) ),
					CMD_MAX( 0x0000 ),
				CMD_ENDIF,
			CMD_ENDIF,
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 3 ) */
const Uint16 em47_sub_03[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2850 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4850 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0850 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 4 ) */
const Uint16 em47_sub_04[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2851 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4851 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0851 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 5 ) */
const Uint16 em47_sub_05[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2852 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4852 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0852 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 6 ) */
const Uint16 em47_sub_06[] = {
	CMD_IF( IS_RANDOM ),
		CMD_SPECIAL( 0x2854 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4854 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x0854 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 7 ) */
const Uint16 em47_sub_07[] = {
	CMD_SPECIAL( 0x4835 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 8 ) */
const Uint16 em47_sub_08[] = {
	CMD_SPECIAL( 0x4870 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 9 ) */
const Uint16 em47_sub_09[] = {
	CMD_SPECIAL( 0x4872 ),
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 10 ) */
const Uint16 em47_sub_10[] = {
	CMD_IF( IS_NEAR( 192 ) ),
		CMD_SPECIAL( 0x2843 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4843 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 11 ) */
const Uint16 em47_sub_11[] = {
	CMD_IF( IS_NEAR( 192 ) ),
		CMD_SPECIAL( 0x2842 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4842 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 12 ) */
const Uint16 em47_sub_12[] = {
	CMD_IF( IS_NEAR( 192 ) ),
		CMD_SPECIAL( 0x2843 ),
	CMD_ELSE,
		CMD_SPECIAL( 0x4843 ),
	CMD_ENDIF,
	SUB_RETURN,
};

/* CMD_SUB( 13 ) */
const Uint16 em47_sub_13[] = {
	CMD_IF( IS_EM_DOWN ),
		CMD_SPECIAL( 0x0861 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4861 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2861 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 14 ) */
const Uint16 em47_sub_14[] = {
	CMD_IF( IS_EM_DOWN ),
		CMD_SPECIAL( 0x0861 ),
	CMD_ELSE,
		CMD_IF( IS_RANDOM ),
			CMD_SPECIAL( 0x4861 ),
		CMD_ELSE,
			CMD_SPECIAL( 0x2861 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 15 ) */
const Uint16 em47_sub_15[] = {
	CMD_IF( IS_FAR( 256 ) ),
		CMD_SUPER( 0x5000 ),
	CMD_ELSE,
		CMD_IF( IS_FAR( 160 ) ),
			CMD_SUPER( 0x3000 ),
		CMD_ELSE,
			CMD_SUPER( 0x1000 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN, CMD_FILL,
};

/* CMD_SUB( 16 ) */
const Uint16 em47_sub_16[] = {
	CMD_IF( IS_LEVEL_GE( 24 ) ),
		CMD_SUPER( 0x5010 ),
	CMD_ELSE,
		CMD_IF( IS_LEVEL_GE( 16 ) ),
			CMD_SUPER( 0x3010 ),
		CMD_ELSE,
			CMD_SUPER( 0x1010 ),
		CMD_ENDIF,
	CMD_ENDIF,
	SUB_RETURN,
};

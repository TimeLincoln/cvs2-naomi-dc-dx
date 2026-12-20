/* state_dx.c  This fork's own variables for rollback, past state_min.c's (which a tool makes, from traces of play without them).
   The first ones start at a value of their own, so they are in the program's data, which rollback keeps only by name: a press
   in the mode menu run again would count twice. The others are kept anyway, and are here to be in the checksum, so that two
   sides whose assists or tagged-out fighters differ find it out. The ids are state_syms.txt's (a build's gen/dc), by module
   and name: a variable renamed, or moved to another file, needs its new one, and a new one that starts past 0 a line. */

#include "naomi_state.h"

const char state_dx_text[] =
    "sym 088d2734 0 4\n"     /* home_menu:team_kind */
    "sym 04708eb8 0 1\n"     /* home_menu:setup_kind */
    "sym aec782ab 0 1\n"     /* home_menu:setup_assist */
    "sym 6bb30066 0 1\n"     /* home_menu:setup_dmg */
    "sym a402716b 0 1\n"     /* home_menu:setup_meter */
    "sym b7c541a6 0 3\n"     /* surv:surv_orig */
    "sym 815db76f 0 1\n"     /* home_menu:setup_red */
    "sym 8cc9e80d 0 1\n"     /* home_menu:vs_match */
    "sym 8081d6c3 0 1\n"     /* home_menu:surv_endless */
    "sym 16f3f0f2 0 6\n"     /* sel_side:tag_assist */
    "sym 24f8db16 0 6\n"     /* sel_side:mix_gr */
    "sym c4c320ef 0 2\n"     /* surv:surv_lost */
    "sym 7d7d856d 0 6\n"     /* surv:surv_hp */
    "sym 8e82d393 0 8952\n"     /* pl_main:assist_work */
    "sym 6cc410a1 0 2616\n"     /* pl_main:assist_st */
    "sym 9bdbaa96 0 64\n"     /* hit:assist_hit */
    "sym 01393724 0 126\n"     /* pl_main:assist_sw */
    "sym e3ade3ab 0 6\n"     /* pl_main:assist_pick */
    "sym 6ba351d4 0 4\n"     /* pl_main:assist_gap */
    "sym 6cf242e1 0 12\n"     /* pl_main:tag_hp */
    "sym f0212ed2 0 12\n"     /* pl_main:tag_red */
    "sym 7993ce24 0 12\n"     /* pl_main:tag_wait */
    "sym 1ee5a8e1 0 12\n"     /* pl_main:tag_beat */
    "sym 7c824e7d 0 2\n"     /* pl_main:tag_air */
    "sym d1d87e01 0 2\n"     /* pl_main:tag_entry */
    "sym 24aa56e1 0 6\n"     /* pl_main:tag_leaving */
    "sym 445514e2 0 6\n"     /* pl_main:tag_seen */
    "sym 769c88e3 0 2\n"     /* pl_main:assist_used */
    "sym 0905a6f4 0 2\n"     /* pl_main:assist_again */
    "sym 486ae7b2 0 16\n"     /* pl_main:snap_com */
    "sym 48b75a21 0 2\n"     /* pl_main:snap_want */
    "sym 53c86ee5 0 2\n"     /* pl_main:snap_step */
    "sym 82293180 0 12\n"     /* pl_main:snap_lock */
    "sym 94c66d1d 0 2\n"     /* pl_main:snap_ok */
    "sym b71ea160 0 2\n"     /* pl_main:snap_in */
    "sym ba31018b 0 2\n"     /* pl_main:snap_out */
    "sym d9b3620f 0 64\n"     /* pl_main:snap_data */
    "sym eea33f29 0 2\n"     /* pl_main:snap_free */
    "sym 94431eff 0 8\n"     /* pl_main:tag_point */
    "sym b85d7954 0 2\n"     /* pl_main:tag_pose */
    "sym 0d0c32da 0 2\n"     /* pl_main:tag_posed */
    "sym 8aeba3f7 0 4\n"     /* pl_main:tag_ko */
    ;

/* FILE 1 ONLY | include > enums > act_neptune_shark.h */
/* Made by tools/enums.py from config/enums/act_neptune_shark.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_NEPTUNE_SHARK_H
#define ENUMS_ACT_NEPTUNE_SHARK_H

/* The actions of the enemy in src/game/enemies/neptune_shark: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum NeptuneSharkAction {
    NEPTUNE_SHARK_ACT_INIT = 0, /* File 1. step_tables_f1.c: entry 0 of the action table D_006FC480 is Neptune_Init */
    NEPTUNE_SHARK_ACT_MOVE = 1, /* File 1. step_tables_f1.c: entry 1 of the action table D_006FC480 is Neptune_Move */
    /* File 1. step_tables_f1.c: entry 2 of the action table D_006FC480 is Neptune_Attack */
    NEPTUNE_SHARK_ACT_ATTACK = 2,
    NEPTUNE_SHARK_ACT_HURT = 3, /* File 1. step_tables_f1.c: entry 3 of the action table D_006FC480 is Neptune_Hurt */
    /* File 1. step_tables_f1.c: entry 4 of the action table D_006FC480 is Neptune_DieAndFloat */
    NEPTUNE_SHARK_ACT_DIE_AND_FLOAT = 4
};

/* Not named yet: leads, to be proven before anyone uses them.
   5 NEPTUNE_SHARK_ACT_RUN_CHASE_ACTION? step_tables_f1.c: entry 5 of the action table D_006FC480 is
     Neptune_RunChaseAction (a name marked guess) */

#endif

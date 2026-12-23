/* FILE 1 ONLY | include > enums > act_leechman.h */
/* Made by tools/enums.py from config/enums/act_leechman.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_LEECHMAN_H
#define ENUMS_ACT_LEECHMAN_H

/* The actions of the enemy in src/game/enemies/leechman: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum LeechmanAction {
    LEECHMAN_ACT_INIT = 0, /* File 1. step_tables_f1.c: entry 0 of the action table D_006D6F20 is Leechman_Init */
    LEECHMAN_ACT_ATTACK = 2, /* File 1. step_tables_f1.c: entry 2 of the action table D_006D6F20 is Leechman_Attack */
    LEECHMAN_ACT_HURT = 3, /* File 1. step_tables_f1.c: entry 3 of the action table D_006D6F20 is Leechman_Hurt */
    LEECHMAN_ACT_DOWN = 4, /* File 1. step_tables_f1.c: entry 4 of the action table D_006D6F20 is Leechman_Down */
    LEECHMAN_ACT_HIDDEN = 5 /* File 1. step_tables_f1.c: entry 5 of the action table D_006D6F20 is Leechman_Hidden */
};

/* Not named yet: leads, to be proven before anyone uses them.
   1 LEECHMAN_ACT_RUN_ACTION1? step_tables_f1.c: entry 1 of the action table D_006D6F20 is Leechman_RunAction1 (a name
     marked guess) */

#endif

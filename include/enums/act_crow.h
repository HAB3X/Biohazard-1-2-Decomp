/* BOTH GAMES | include > enums > act_crow.h */
/* Made by tools/enums.py from config/enums/act_crow.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_CROW_H
#define ENUMS_ACT_CROW_H

/* The actions of the enemy in src/game/enemies/crow: act[0], the row of its action table. Made by tools/enums.py
   --actions from the tables in its step_tables files: an action is named after the function in its row, so a better
   function name gives a better action name. Rows whose function has no proper name yet are not listed. */
enum CrowAction {
    /* File 1. step_tables_f1.c: entry 1 of the action table D_006D7F90 is Crow_RunMoveAction */
    CROW_ACT_RUN_MOVE_ACTION = 1,
    /* File 1. step_tables_f1.c: entry 3 of the action table D_006D7F90 is Crow_RunHurtAction */
    CROW_ACT_RUN_HURT_ACTION = 3,
    CROW_ACT_DOWN = 4, /* File 1. step_tables_f1.c: entry 4 of the action table D_006D7F90 is Crow_Down */
    CROW_ACT_WAITING = 5, /* File 1. step_tables_f1.c: entry 5 of the action table D_006D7F90 is Crow_Waiting */
#ifdef VERSION_F1
    CROW_ACT_ATTACK = 2 /* File 1. step_tables_f1.c: entry 2 of the action table D_006D7F90 is Crow_Attack */
#else
    CROW_ACT_ATTACK_F2 = 2 /* File 2. step_tables_f2.c: entry 2 of the action table gCrowActions is Crow_AttackF2 */
#endif
};

/* Not named yet: leads, to be proven before anyone uses them.
   1 CROW_ACT_STEP_WITH_INTEREST10? step_tables_f2.c: entry 1 of the action table gCrowActions is
     Enemy_StepWithInterest10 (a name marked guess) */

#endif

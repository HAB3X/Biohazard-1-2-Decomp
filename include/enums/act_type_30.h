/* BOTH GAMES | include > enums > act_type_30.h */
/* Made by tools/enums.py from config/enums/act_type_30.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_TYPE_30_H
#define ENUMS_ACT_TYPE_30_H

/* The actions of the enemy in src/game/enemies/type_30: act[0], the row of its action table. Made by tools/enums.py
   --actions from the tables in its step_tables files: an action is named after the function in its row, so a better
   function name gives a better action name. Rows whose function has no proper name yet are not listed. */
enum Type30Action {
    /* step_tables_f1.c: entry 0 of the action table gEnemy30Actions is Enemy30_Init; File 2: step_tables_f2.c:
       entry 0 of the action table gEnemy30ActionsF2 is Enemy30_Init */
    TYPE_30_ACT_INIT = 0,
    /* step_tables_f1.c: entry 2 of the action table gEnemy30Actions is Enemy30_Attack; File 2: step_tables_f2.c:
       entry 2 of the action table gEnemy30ActionsF2 is Enemy30_Attack */
    TYPE_30_ACT_ATTACK = 2,
    /* step_tables_f1.c: entry 3 of the action table gEnemy30Actions is Enemy30_RunHurtAction; File 2:
       step_tables_f2.c: entry 3 of the action table gEnemy30ActionsF2 is Enemy30_RunHurtAction */
    TYPE_30_ACT_RUN_HURT_ACTION = 3,
    /* step_tables_f1.c: entry 4 of the action table gEnemy30Actions is Enemy30_RunDownAction; File 2:
       step_tables_f2.c: entry 4 of the action table gEnemy30ActionsF2 is Enemy30_RunDownAction */
    TYPE_30_ACT_RUN_DOWN_ACTION = 4,
    /* File 1. step_tables_f1.c: entry 5 of the action table gEnemy30Actions is Enemy30_ComeBack */
    TYPE_30_ACT_COME_BACK = 5
};

/* Not named yet: leads, to be proven before anyone uses them.
   5 TYPE_30_ACT_COME_BACK? step_tables_f2.c: entry 5 of the action table gEnemy30ActionsF2 is Enemy30_ComeBackF2 (a
     name marked guess) */

#endif

/* BOTH GAMES | include > enums > act_regis_licker.h */
/* Made by tools/enums.py from config/enums/act_regis_licker.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_REGIS_LICKER_H
#define ENUMS_ACT_REGIS_LICKER_H

/* The actions of the enemy in src/game/enemies/regis_licker: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum RegisLickerAction {
    /* File 1. step_tables_f1.c: entry 0 of the action table D_006D6490 is RegisLicker_Init */
    REGIS_LICKER_ACT_INIT = 0,
    /* step_tables_f1.c: entry 1 of the action table D_006D6490 is RegisLicker_RunIdleAction; File 2:
       step_tables_f2.c: entry 1 of the action table D_006D6490 is RegisLicker_RunIdleAction */
    REGIS_LICKER_ACT_RUN_IDLE_ACTION = 1,
    /* step_tables_f1.c: entry 2 of the action table D_006D6490 is RegisLicker_RunAttackAction; File 2:
       step_tables_f2.c: entry 2 of the action table D_006D6490 is RegisLicker_RunAttackAction */
    REGIS_LICKER_ACT_RUN_ATTACK_ACTION = 2,
    /* step_tables_f1.c: entry 3 of the action table D_006D6490 is RegisLicker_RunHurtAction; File 2:
       step_tables_f2.c: entry 3 of the action table D_006D6490 is RegisLicker_RunHurtAction */
    REGIS_LICKER_ACT_RUN_HURT_ACTION = 3,
    /* File 1. step_tables_f1.c: entry 4 of the action table D_006D6490 is RegisLicker_RunDownAction */
    REGIS_LICKER_ACT_RUN_DOWN_ACTION = 4
};

#endif

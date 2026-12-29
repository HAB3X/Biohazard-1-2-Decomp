/* BOTH GAMES | include > enums > act_severed_arms.h */
/* Made by tools/enums.py from config/enums/act_severed_arms.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_SEVERED_ARMS_H
#define ENUMS_ACT_SEVERED_ARMS_H

/* The actions of the enemy in src/game/enemies/severed_arms: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum SeveredArmsAction {
    /* step_tables_f1.c: entry 0 of the action table gSeveredArmsActions is SeveredArms_Init; File 2:
       step_tables_f2.c: entry 0 of the action table gSeveredArmsActions is SeveredArms_Init */
    SEVERED_ARMS_ACT_INIT = 0,
    /* step_tables_f1.c: entry 1 of the action table gSeveredArmsActions is SeveredArms_RunWaitAction; File 2:
       step_tables_f2.c: entry 1 of the action table gSeveredArmsActions is SeveredArms_RunWaitAction */
    SEVERED_ARMS_ACT_RUN_WAIT_ACTION = 1,
    /* step_tables_f1.c: entry 2 of the action table gSeveredArmsActions is SeveredArms_RunAttackAction; File 2:
       step_tables_f2.c: entry 2 of the action table gSeveredArmsActions is SeveredArms_RunAttackAction */
    SEVERED_ARMS_ACT_RUN_ATTACK_ACTION = 2,
    /* step_tables_f1.c: entry 3 of the action table gSeveredArmsActions is SeveredArms_Hurt; File 2:
       step_tables_f2.c: entry 3 of the action table gSeveredArmsActions is SeveredArms_Hurt */
    SEVERED_ARMS_ACT_HURT = 3,
    /* step_tables_f1.c: entry 5 of the action table gSeveredArmsActions is SeveredArms_RunPutAwayAction; File 2:
       step_tables_f2.c: entry 5 of the action table gSeveredArmsActions is SeveredArms_RunPutAwayAction */
    SEVERED_ARMS_ACT_RUN_PUT_AWAY_ACTION = 5
};

/* Not named yet: leads, to be proven before anyone uses them.
   4 SEVERED_ARMS_ACT_RUN_STEP? step_tables_f1.c: entry 4 of the action table gSeveredArmsActions is
     SeveredArms_RunDeadAction (a name marked guess)
   4 SEVERED_ARMS_ACT_RUN_STEP? step_tables_f2.c: entry 4 of the action table gSeveredArmsActions is
     SeveredArms_RunDeadAction (a name marked guess) */

#endif

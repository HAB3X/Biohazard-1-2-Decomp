/* BOTH GAMES | include > enums > act_rusted_rods.h */
/* Made by tools/enums.py from config/enums/act_rusted_rods.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_RUSTED_RODS_H
#define ENUMS_ACT_RUSTED_RODS_H

/* The actions of the enemy in src/game/enemies/rusted_rods: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum RustedRodsAction {
    /* step_tables_f1.c: entry 5 of the action table gRustedRodsActions is RustedRods_Hide; File 2: step_tables_f2.c: entry
       5 of the action table gRustedRodsActions is RustedRods_Hide */
    RUSTED_RODS_ACT_HIDE = 5
};

/* Not named yet: leads, to be proven before anyone uses them.
   0 RUSTED_RODS_ACT_SET_UP_FROM_PARENT? step_tables_f1.c: entry 0 of the action table gRustedRodsActions is
     RustedRods_SetUp (a name marked guess)
   0 RUSTED_RODS_ACT_SET_UP_FROM_PARENT? step_tables_f2.c: entry 0 of the action table gRustedRodsActions is
     RustedRods_SetUp (a name marked guess)
   1 RUSTED_RODS_ACT_RUN_FIRST_STEP_TABLE? step_tables_f1.c: entry 1 of the action table gRustedRodsActions is
     RustedRods_FollowQueenLeech (a name marked guess)
   1 RUSTED_RODS_ACT_RUN_FIRST_STEP_TABLE? step_tables_f2.c: entry 1 of the action table gRustedRodsActions is
     RustedRods_FollowQueenLeech (a name marked guess)
   2 RUSTED_RODS_ACT_RUN_SECOND_STEP_TABLE? step_tables_f1.c: entry 2 of the action table gRustedRodsActions is
     RustedRods_RunFallAction (a name marked guess)
   2 RUSTED_RODS_ACT_RUN_SECOND_STEP_TABLE? step_tables_f2.c: entry 2 of the action table gRustedRodsActions is
     RustedRods_RunFallAction (a name marked guess)
   3 RUSTED_RODS_ACT_START_DROP_AHEAD? step_tables_f1.c: entry 3 of the action table gRustedRodsActions is
     RustedRods_StartDropAhead (a name marked guess)
   3 RUSTED_RODS_ACT_START_DROP_AHEAD? step_tables_f2.c: entry 3 of the action table gRustedRodsActions is
     RustedRods_StartDropAhead (a name marked guess)
   4 RUSTED_RODS_ACT_PLAY_HOLD_MOTION_STEP? step_tables_f1.c: entry 4 of the action table gRustedRodsActions is
     RustedRods_HoldMotion (a name marked guess)
   4 RUSTED_RODS_ACT_PLAY_HOLD_MOTION_STEP? step_tables_f2.c: entry 4 of the action table gRustedRodsActions is
     RustedRods_HoldMotion (a name marked guess) */

#endif

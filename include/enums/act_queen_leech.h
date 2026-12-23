/* BOTH GAMES | include > enums > act_queen_leech.h */
/* Made by tools/enums.py from config/enums/act_queen_leech.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_QUEEN_LEECH_H
#define ENUMS_ACT_QUEEN_LEECH_H

/* The actions of the enemy in src/game/enemies/queen_leech: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum QueenLeechAction {
    /* step_tables.c: entry 0 of the action table D_006FB870 is QueenLeech_Init; File 2: step_tables.c: entry 0 of
       the action table D_006FB870 is QueenLeech_Init */
    QUEEN_LEECH_ACT_INIT = 0,
    /* step_tables.c: entry 1 of the action table D_006FB870 is QueenLeech_RunMovingAction; File 2: step_tables.c:
       entry 1 of the action table D_006FB870 is QueenLeech_RunMovingAction */
    QUEEN_LEECH_ACT_RUN_MOVING_ACTION = 1,
    /* step_tables.c: entry 2 of the action table D_006FB870 is QueenLeech_RunAttackAction; File 2: step_tables.c:
       entry 2 of the action table D_006FB870 is QueenLeech_RunAttackAction */
    QUEEN_LEECH_ACT_RUN_ATTACK_ACTION = 2,
    /* step_tables.c: entry 3 of the action table D_006FB870 is QueenLeech_RunHurtAction; File 2: step_tables.c:
       entry 3 of the action table D_006FB870 is QueenLeech_RunHurtAction */
    QUEEN_LEECH_ACT_RUN_HURT_ACTION = 3,
    /* step_tables.c: entry 4 of the action table D_006FB870 is QueenLeech_PlayDeath; File 2: step_tables.c: entry 4
       of the action table D_006FB870 is QueenLeech_PlayDeath */
    QUEEN_LEECH_ACT_PLAY_DEATH = 4,
    /* step_tables.c: entry 5 of the action table D_006FB870 is QueenLeech_GlideToSavedSpotStep; File 2:
       step_tables.c: entry 5 of the action table D_006FB870 is QueenLeech_GlideToSavedSpotStep */
    QUEEN_LEECH_ACT_GLIDE_TO_SAVED_SPOT_STEP = 5
};

#endif

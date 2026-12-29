/* BOTH GAMES | include > enums > act_g_mutant.h */
/* Made by tools/enums.py from config/enums/act_g_mutant.tsv:
   change that file and run the tool, not this header. */
#ifndef ENUMS_ACT_G_MUTANT_H
#define ENUMS_ACT_G_MUTANT_H

/* The actions of the enemy in src/game/enemies/g_mutant: act[0], the row of its action table. Made by
   tools/enums.py --actions from the tables in its step_tables files: an action is named after the function in its
   row, so a better function name gives a better action name. Rows whose function has no proper name yet are not
   listed. */
enum GMutantAction {
    G_MUTANT_ACT_INIT = 0, /* File 1. step_tables_f1.c: entry 0 of the action table gGMutantActions is GMutant_Init */
    /* step_tables_f1.c: entry 1 of the action table gGMutantActions is GMutant_Move; File 2: step_tables_f2.c:
       entry 1 of the action table gGMutantActions is GMutant_Move */
    G_MUTANT_ACT_MOVE = 1,
    /* step_tables_f1.c: entry 2 of the action table gGMutantActions is GMutant_Attack; File 2: step_tables_f2.c:
       entry 2 of the action table gGMutantActions is GMutant_Attack */
    G_MUTANT_ACT_ATTACK = 2,
    /* step_tables_f1.c: entry 3 of the action table gGMutantActions is GMutant_Hurt; File 2: step_tables_f2.c:
       entry 3 of the action table gGMutantActions is GMutant_Hurt */
    G_MUTANT_ACT_HURT = 3,
    /* step_tables_f1.c: entry 4 of the action table gGMutantActions is GMutant_Dead; File 2: step_tables_f2.c:
       entry 4 of the action table gGMutantActions is GMutant_Dead */
    G_MUTANT_ACT_DEAD = 4,
    /* step_tables_f1.c: entry 5 of the action table gGMutantActions is GMutant_FollowTarget; File 2:
       step_tables_f2.c: entry 5 of the action table gGMutantActions is GMutant_FollowTarget */
    G_MUTANT_ACT_FOLLOW_TARGET = 5,
    /* step_tables_f1.c: entry 6 of the action table gGMutantActions is GMutant_GlideToSentPose; File 2:
       step_tables_f2.c: entry 6 of the action table gGMutantActions is GMutant_GlideToSentPose */
    G_MUTANT_ACT_GLIDE_TO_SENT_POSE = 6
};

#endif

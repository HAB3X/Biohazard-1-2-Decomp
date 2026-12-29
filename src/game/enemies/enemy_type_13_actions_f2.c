// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_13_actions_f2.c */
/* File 2's enemy type 13: running its idle and hurt actions, and one step of each. */

#include "common.h"
#include "enemy_type_13_actions_f2.h"

/* Action 1: at its start the enemy is shown in full colour, then the step runs.
   Runs as entry 1 of the table that Enemy13_Update reads. */
void Enemy13_RunIdleAction(ActorF2 *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkCE6 = 0xFF;
        t->unkCE5 = 0xFF;
        t->unkCE4 = 0xFF;
        t->unkCE7 = 0xFF;
    }
    gEnemy13IdleSteps[t->act[1]](t);
}

/* Stands in one of motions 0x64 to 0x66 after another, by chance, until its timer runs out, and then goes to action 2.
   Runs as entry 0 of the table that Enemy13_RunIdleAction reads. */
void Enemy13_Idle(ActorF2 *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_StartMotionIfNew(t, t->act[3] + 0x64);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Actor_StartMotionIfNew(t, random_number(1) % 3 + 0x64);
        } else if (--t->timer1 < 0) {
            Enemy13_SetAction(t, 2, 0);
        }
        break;
    }
}

/* Action 3: at its start the enemy is shown in full colour, then the step runs.
   Runs as entry 3 of the table that Enemy13_Update reads. */
void Enemy13_RunHurtAction(ActorF2 *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->unkCE6 = 0xFF;
        t->unkCE5 = 0xFF;
        t->unkCE4 = 0xFF;
        t->unkCE7 = 0xFF;
    }
    gEnemy13HurtSteps[t->act[1]](t);
}

/* Plays the hurt motion of its variant (act[3]), then goes back to action 1, or to its death when it has no health
   left.
   Runs as entry 0 of the table that Enemy13_RunHurtAction reads. */
void Enemy13_PlayHurtMotion(ActorF2 *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        Actor_StartMotionIfNew(t, t->act[3] + 0x12C);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                Enemy13_SetAction(t, 1, 0);
            } else {
                Enemy13_SetAction(t, 4, 2);
            }
        }
        break;
    }
}

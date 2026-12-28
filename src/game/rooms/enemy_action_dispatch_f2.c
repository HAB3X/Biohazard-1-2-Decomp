/* FILE 2 ONLY | game > rooms > enemy_action_dispatch_f2.c */
/* Enemy action steps of File 2 that the game reaches through a table, not through a C call.

   - run_enemy_action_handler is the frame update of enemy type 54: it runs the handler that the enemy's current
     action names (gEnemyActionHandlers, one function for each action number) and tells the other players' machines
     what changed;
   - tick_enemy_wait_step is a piece of a zombie's route walk: it counts the zombie's wait at a stop down and ticks
     the animation.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_steps_f2.h"

/* Runs the handler for an enemy's action and tells the other players' machines what changed (Enemy_SendChangedMessage,
   with what the handler marked in tellOthers); an enemy that has been hit goes to action 2 (being hit) first when this
   machine runs it.
   What the player sees: the enemy acts; when it is hit, it reacts at once.
   When the game runs it: every frame for each enemy of type 54 (its row in File 2's enemy update table,
   update_slots_f2.c; which enemy type 54 is has not been named yet).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void run_enemy_action_handler(Thing *t) {
    /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, mark 0x10 (not known yet) */
    t->moveFlags = 0x17;
    t->noHitTimer = 0; /* it can be hit again at once */
    t->tellOthers = 0; /* nothing to tell the other machines yet this frame */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    if (Enemy_IsRunByThisMachine(t) != 0 && t->hitPending != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        t->noHitTimer = 0xFF; /* nothing can hit it */
    }
    gEnemyActionHandlers[t->act[0]](t);
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Counts down a zombie's wait at a stop on its route (timer0, counted once a frame at 30 a second). When the wait runs
   out, a zombie with mark 0x800 in its enemy flags starts wandering (Zombie_StartWander), and any other goes on to
   piece 1 of its route walk (act[2]); every call also ticks its animation at the speed of its row in gEnemySpeeds
   (the enemies' animation speeds).
   What the player sees: a zombie stands at a point of its route for a moment, then walks on or starts to wander.
   When the game runs it: once a frame as piece 2 of a zombie's route walk in File 2 (gZombieWalkRoutePieces,
   substeps_f2.c).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void tick_enemy_wait_step(Thing *t) {
    if (--t->timer0 < 0) {
        if (t->enemyFlags & 0x800) {
            Zombie_StartWander(t);
        } else {
            t->act[2] = 1;
        }
    }
    /* move the animation on by one frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
}

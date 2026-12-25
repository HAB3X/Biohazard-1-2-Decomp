/* BOTH GAMES | game > enemies > severed arms > severed_arms_start_action.c */
/* The pair of severed arms (enemy type 59): starting an action.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "game_enemies_severed_arms_decls.h"
#include "enums/act_severed_arms.h"

/* NOT USED BY FILE 2: its own is in game/enemies/severed_arms/severed_arms_let_go_f2.c. */
/* Starts an action and step from their beginning.

   In: t, the arms; act, the action; step, the step. Out: nothing; the action they were in is kept in prevAct, the new
   step's wait is set, and (online) the other players are told.
   When the game runs it: whenever one of the arms' steps hands over to the next.
   Name: worked out from what it does.

   How the games differ: File 2's copy is in severed_arms_let_go_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    SeveredArms_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Puts the arms in action 4 (dead), step 0, from its first piece. It leaves act[3] as it was.
   When the game runs it: from SeveredArms_TakeHit, when a hit kills the arms.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_StartDeadAction(Thing *t) {
    t->act[0] = 4;
    t->act[1] = 0;
    t->act[2] = 0;
}

/* NOT USED BY FILE 2: its own is in game/enemies/severed_arms/severed_arms_f2.c. */
/* After a hit: puts the arms in action 3 (hurt).

   In: t, the arms. hitStrength is how strong the hit was. Out: 1 when the hit was of strength 0 to 2 (the arms start
   the hurt step 0); 0 for any other (the step number stays as it was). Only the hit's strength is tested.
   When the game runs it: from SeveredArms_TakeHit, when a hit hurts the arms but does not kill them.
   Name: worked out from what it does.

   How the games differ: File 2's (severed_arms_f2.c) always starts step 0.

   Games: File 1 only.
   Versions: Japanese. */
s32 SeveredArms_StartHurtAction(Thing *t) {
    s32 r = 0;

    t->act[0] = SEVERED_ARMS_ACT_HURT;
    switch (t->hitStrength) {
    case 0:
    case 1:
    case 2:
        t->act[1] = 0;
        r = 1;
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return r;
}

/* BOTH GAMES | game > enemies > thanatos > thanatos_hide.c */
/* Thanatos Tyrant (type 43). Its actions are listed at the top of thanatos_f1.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"



/* NOT USED BY FILE 2: its own is in game/scripts/scripts_f2.c. */
/* Picks its next action anew and gives it back its usual shadow and collision sphere; one that another player's console
   runs waits instead.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in scripts_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Thanatos_ChooseNext(Thing *t) {
    t->unkD65 = 0;
    t->unkD68 = 0;
    t->knockDown = 0;
    Thanatos_PickCalmAction(t);
    t->shadowDef = D_00707D70[0];
    t->hitShape = D_0023B318[0];
    t->postureQuat = **D_006F4D2C[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    Thanatos_WaitIfNotRoomOwner(t);
}

/* Starts action 10: hidden, without a shadow and out of play.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Thanatos_Hide(Thing *t) {
    t->act[0] = THANATOS_ACT_HIDDEN;
    t->act[1] = 0;
    t->act[2] = 1;
    t->act[3] = 0;
    t->visible = 0; /* not drawn */
    t->shadow = 0;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
}

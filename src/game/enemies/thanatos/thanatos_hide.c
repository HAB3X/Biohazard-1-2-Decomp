/* BOTH GAMES | game > enemies > thanatos > thanatos_hide.c */
/* Thanatos Tyrant (enemy type 43): choosing its next action afresh, and hiding it. Its actions are listed at the top
   of thanatos.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "game_enemies_thanatos_decls.h"
#include "enums/act_thanatos.h"



/* NOT USED BY FILE 2: its own is in game/scripts/scripts_f2.c. */
/* Thanatos chooses what to do next, afresh: it clears its "hold back" byte (unkD65, which Thanatos_PickSpottedAction
   sets for a wait) and unkD68 (which stops Thanatos_Chase aiming at the player; what sets it is not known yet), and
   its knock-down count; picks a calm action (Thanatos_PickCalmAction); and gets back its usual shadow (D_00707D70),
   hit shape (D_0023B318) and collision sphere (from D_006F4D2C: four numbers, centre and size, kept in postureQuat
   and copied to this and last frame's sphere, quat and prevQuat here). On a machine that does not run it, it waits
   instead (Thanatos_WaitIfNotRoomOwner).
   Called when a step ends: after a hit, a wait, an entrance, a swing and more (File 1).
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

/* Hides Thanatos: it starts action 10, is not drawn, has no shadow and nothing can hit it.
   Called by Thanatos_Update when Thanatos's enemy set is in another room than the one being played; you no longer
   see it.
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

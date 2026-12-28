/* BOTH GAMES | game > enemies > regis licker > regis_licker_snare.c */
/* The Regis Licker (enemy type 20): catching a target that walks right under it.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "regis_licker.h"
#include "actor_steps_f2.h"
#include "enums/act_regis_licker.h"


/* Lets the Regis Licker shoot its tongue at a target that is close below it.

   What the player sees: a character who comes within 100 game units under the licker is snatched at with its tongue,
   whatever the licker was doing.
   When the game runs it: once a frame from the licker's update.
   In: t, the licker. Out: 1 when the tongue attack was started (action 2, step 1); 0 when not. Not while it is dead,
   has no target, is below its target, waits safe from hits, or is in an attack other than the first. Players who are
   above its head are taken off its target order (unkBB6, four player numbers) for this: their entry becomes 0, which
   is player 1's number, so player 1 takes that place (whether the game means that is not known).
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 RegisLicker_TryCloseSnare(Thing *t) {
    DrawObjFull *target = t->target;
    s32 i;

    if (t->hp <= 0) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    if (t->pos[1] < target->unk38[1]) {
        return 0;
    }
    if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION && t->act[1] == 2) {
        return 0;
    }
    if (t->act[0] == REGIS_LICKER_ACT_RUN_IDLE_ACTION || t->act[0] == REGIS_LICKER_ACT_RUN_HURT_ACTION ||
        (t->act[0] == REGIS_LICKER_ACT_RUN_ATTACK_ACTION && t->act[1] == 0)) {
        f32 tongueY = ((RegisBones *)t->model)->headBone->world[3][1];

        /* Players above the height of its head: their entry in the target order becomes 0 (player 1's number). */
        for (i = 0; i < 4; i++) {
            if (!(gPlayers[t->unkBB6[i]].unk38[1] <= tongueY)) {
                t->unkBB6[i] = 0;
            }
        }
        /* Bring its interest in the players up to date, pick a target, and test whether that target is within 100 game
           units
           and in reach. */
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xE);
        Enemy_PickTarget(t, 250);
        if (Npc_MayInteractWith(t, target, 0x10000, 0xE, 100.0f) != 0) {
            RegisLicker_SetAction(t, 2, 1);
            t->contactFlags |= 1;
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
            return 1;
        }
    }
    return 0;
}

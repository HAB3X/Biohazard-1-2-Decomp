/* BOTH GAMES | game > enemies > regis licker > regis_licker_snare.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "regis_licker.h"
#include "actor_steps_f2.h"
#include "enums/act_regis_licker.h"


/* Checks whether a target below the Regis Licker is within 100 units and starts the tongue snare (action 2, step 1).
   Both games. */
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

        for (i = 0; i < 4; i++) {
            if (!(gPlayers[t->unkBB6[i]].unk38[1] <= tongueY)) {
                t->unkBB6[i] = 0;
            }
        }
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0xE);
        Enemy_PickTarget(t, 250);
        if (Npc_MayInteractWith(t, target, 0x10000, 0xE, 100.0f) != 0) {
            RegisLicker_SetAction(t, 2, 1);
            t->contactFlags |= 1;
            Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
            return 1;
        }
    }
    return 0;
}

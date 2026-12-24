/* FILE 2 ONLY | game > enemies > tentacle tip > tentacle_tip_check_saved_pose_f2.c */
/* File 2's tentacle tip (the end of a tentacle that reaches for characters): keeping in step online.

   Online, each enemy is run by one player's machine, which sends the others where the enemy is and what it is doing.
   The function here decides whether this machine's copy of the tentacle can slide smoothly to the place that was sent.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"

void Vec3_Sub();

/* Can the tentacle tip slide to the place another player's machine sent for it?

   What the player sees: online, a tentacle that has drifted from where the other machine has it slides across smoothly;
   if it is too far away it does not slide (the caller then handles it another way).
   When the game runs it: when a place and action for the tentacle arrive from another machine.
   In: t, the tentacle tip, holding the place, heading and action that were sent.
   Out: 1 when it can slide there, 0 when it cannot. It also notes, in the tentacle, the way to the place, how far it
   must turn, and whether the place is over 200 units away.

   It can slide when the action sent is action 1 at one of its steps 0 to 6, and the place is more than 10 and less than
   500 units away.

   Games: File 2 only.
   Versions: Japanese. */
s32 TentacleTip_CheckSavedPose(Thing *t) {
    /* the same tentacle, seen as the record of what was sent (its fields keep older, numbered names) */
    SavedPlace *v = (SavedPlace *)t;
    s32 r = 0; /* the answer: 0 until proven otherwise */
    f32 d; /* how far away the sent place is */

    /* unkCC2 is the action that was sent: [0] the action, [1] its step. Only action 1, steps 0 to 6. */
    if (v->unkCC2[0] == 1) {
        switch (v->unkCC2[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            /* The way from where the tentacle is to the sent place (unkCA4), kept in unkCB0, and its length. */
            Vec3_Sub(&v->unkCB0, &v->unkCA4, (Vec3 *)t->pos);
            d = flvecCalcLength(&v->unkCB0);
            v->unkCC0 = v->unkCBE - t->rot[1]; /* how far it must turn: the sent heading less its own */
            /* Too near to bother (10 or less) or too far to slide (500 or more): no. */
            if (d <= 10.0f || !(d < 500.0f)) {
                r = 0;
            } else {
                /* Yes. Note which range: 0 up to 200 units, 1 beyond. */
                if (d <= 200.0f) {
                    v->unkCCA = 0;
                } else {
                    v->unkCCA = 1;
                }
                r = 1;
            }
            break;
        }
    }
    return r;
}

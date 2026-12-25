/* BOTH GAMES | game > enemies > tentacle tip > tentacle_tip_turn_wait.c */
/* The tentacle tip (enemy type 55): turning on the spot.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
#include "enemy_update.h"
#include "enemy_ai.h"

s32 TentacleTip_PickTarget(DrawObjFull *o);
void Enemy_StartRandomAction1Step(DrawObjFull *o);
void TentacleTip_ChooseAction(DrawObjFull *o);
void Variant_KeepOrPickMotion(DrawObjFull *o, s32 motion, f32 start);

/* Move, step 2: the tentacle tip turns on the spot.

    What the player sees: it turns left or right, about 4 degrees a frame (120 degrees a second), until its wait runs
   out.
   Runs every frame while it is in action 1, step 2.
   In: o, the tentacle tip. act[3] says which way (not 0: animation 4 and one way; 0: animation 3 and the other).
   Out: nothing; when the wait runs out it starts one of the move steps at random; if it finds a target first, it
    chooses its action for that target.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_TurnInPlace(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] != 0) {
            /* 0x16C (364) is about 2 degrees (0x10000 is a full turn); times gFrameStep (2) it is about 4 degrees a
               frame */
            ((Thing *)o)->turnStep = gFrameStep * 0x16C;
            Variant_KeepOrPickMotion(o, 4, 0.0f);
        } else {
            ((Thing *)o)->turnStep = gFrameStep * -0x16C;
            Variant_KeepOrPickMotion(o, 3, 0.0f);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        o->rot[1] += ((Thing *)o)->turnStep;
        if (--o->timer1 < 0) {
            Enemy_StartRandomAction1Step(o);
        } else if (TentacleTip_PickTarget(o) != 0) {
            TentacleTip_ChooseAction(o);
        }
        /* move the animation on by one frame, at the first speed of its speed row. This function sees the enemy as
           a character record, where its speedRow byte is the second byte of status. */
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[*((u8 *)&o->status + 1)][0]);
        break;
    }
}

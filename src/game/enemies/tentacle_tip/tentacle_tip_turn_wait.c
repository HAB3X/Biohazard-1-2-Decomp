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

   What the player sees: it turns left or right, 2 degrees for each frame of game time, until its wait runs out.
   When the game runs it: once a frame while it is in action 1, step 2.
   In: o, the tentacle tip. act[3] says which way (not 0: animation 4 and one way; 0: animation 3 and the other).
   Out: nothing; when the wait runs out it starts one of the move steps at random; if it finds a target first, it
   chooses its action for that target.

   Games: Both games.
   Versions: Japanese. */
void TentacleTip_TurnInPlace(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] != 0) {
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
        Actor_AdvanceMotionTracks(o, gEnemySpeeds[*((u8 *)&o->status + 1)][0]); /* move the animation on by one frame */
        break;
    }
}

/* FILE 2 ONLY | game > enemies > dog > dog_recoil_and_twitch_f2.c */
/* The dog, File 2: lying on the ground and twitching after it is knocked down.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "model.h"
#include "actord.h"
#include "dog_recoil_and_twitch_f2_decls.h"

/* A dog lies on the ground and twitches.

   What the player sees: the dog lies where it fell. Now and then it twitches. A dog that is only stunned gets up when
   its time is over; a dead dog stays down.
   When the game runs it: once a frame while the dog is in this step.
   In: t, the dog. timer1 is how long it stays down; below 0 it is dead. Out: nothing.

   The pieces, in the order the step runs them:
        0     turn the body to suit the animation it fell with, start the lying animation (0x24) from its frame 102,
              forget its targets; the first twitch comes in half a second to a second
        1     stunned: count down; at 0 get up (action 4, step 2); now and then a twitch (piece 3)
        2     dead: now and then a twitch (piece 4). It gets up again only when its set's wait timer has stopped, on
              the machine that owns the room, and never when its set is one that does not come back (its "respawn"
              value is 2)
        3, 4  the twitch (animation 0x20); then back to piece 1 or 2, with 1 to 3 seconds to the next twitch
        5     back to lying, as piece 2
   While it lies still (pieces 1 and 2) its animation is held on its frame (speed 0).
   Name: worked out from what it does.

   How the games differ: File 1's copy is Dog_LieDownAndTwitch.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_LieDownAndTwitchF2(ActorD *actor) {
    Thing *t = (Thing *)actor;
    /* Every frame: partners ignore it and nothing can hit it. */
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->motion == 0x1A) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == 0x1E) {
            t->rot[1] += 0x16C1;
        } else if (t->motion == 0x15 || t->motion == 0x16) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        Dog_ChangeMotion(t, 0x24, 102.0f);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            t->act[2] = 2;
            t->hp = 0; /* no health left */
        }
        t->timer3 = ((random_number(1) % 30) + 30) / gFrameStep;
        break;
    case 1:
        if (--t->timer1 < 0) {
            Dog_StartAction(t, 4, 2);
        } else if (--t->timer3 < 0) {
            t->act[2] = 3;
            Dog_ChangeMotion(t, 0x20, 0.0f);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: the animation is held still on its frame */
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            Dog_ChangeMotion(t, 0x20, 0.0f);
        }
        if (D_0071A074[t->set * 0x60] != 2) {
            if (*(u8 *)0x4912BD == get_first_room_owner(t->room)
                && gEnemySetTimer[t->set] == 0xFF) {
                Dog_StartAction(t, 4, 2);
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: the animation is held still on its frame */
        break;
    case 3:
    case 4:
        t->timer1--;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
            Dog_ChangeMotion(t, 0x24, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        Dog_ChangeMotion(t, 0x24, 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / gFrameStep;
        break;
    }
}

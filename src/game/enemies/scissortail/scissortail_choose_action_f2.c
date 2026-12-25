/* FILE 2 ONLY | game > enemies > scissortail > scissortail_choose_action_f2.c */
/* The scissortail, File 2: choosing its next move from where its target is.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "actord.h"
#include "scissortail.h"


/* Chooses the scissortail's next action and step.

   In: actor, the scissortail. Out: nothing; act[0] and act[1] are set. Without a target, nothing changes.
        the target cannot be attacked (its status marks 0x8DC8; which states, not known yet): action 1, step 5 when
        in reach, step 4 when not
        on the floor (posture 0): within reach, attack (action 2, step 0); within 700 game units, the lunge (action 2,
        step 1) if the target is within 60 degrees of straight ahead and at the same height, else step 6 of
        action 1; further away, action 1, step 7
        on a wall (posture 1): the drop attack (action 2, step 2) when the target is 200 to 500 game units away, roughly
        ahead, and the scissortail is 200 to 500 above the floor; otherwise action 1, step 6 or 4 at random
        any other posture: action 1, step 4
   "Reach" is 180 game units past bone 25 of its skeleton.
   When the game runs it: as it picks its response to its target (choose_response_action).
   Name: worked out from what it does (the "// src: BEHAVIOUR" line below is the tag our naming check reads).

   How the games differ: File 1 tests another flag (0x02000000) and lunges only within 11 degrees of straight ahead.

   Games: File 2 only.
   Versions: Japanese. */
// src: BEHAVIOUR (target distance and bearing choice)
void Scissortail_ChooseTargetActionF2(ActorD *actor) {
    Thing *t = (Thing *)actor;
    ScissortailWork *sw = (ScissortailWork *)t;
    Vec3 ofs = D_006DE720;
    Thing *target = t->target;
    s16 yawErr;
    f32 dy;

    if (target == NULL) {
        return;
    }
    if (((ScissortailTargetView *)target)->targetFlags & VER(0x02000000, 0x8DC8)) {
        t->act[0] = 1;
        if (t->targetDist <= t->chaseRange) {
            t->act[1] = 5;
        } else {
            t->act[1] = 4;
        }
        return;
    }
    t->chaseRange = 180.0f + flvecCalcDistance(t->pos, ((FlBone **)t->model->blockTable)[25]->world[3]);
    switch (t->posture) {
    case 0:
        if (t->targetDist <= t->chaseRange) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if (t->targetDist <= 700.0f) {
            if (t->targetAngle > VER(-0x800, -0x2AAB) && t->targetAngle < VER(0x800, 0x2AAB) &&
                flAbs(target->pos[1] - t->pos[1]) < 20.0f) {
                t->act[0] = 2;
                t->act[1] = 1;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 7;
        }
        break;
    case 1:
        Vec3_Add(&ofs.x, &ofs.x, t->pos);
        yawErr = heading_to_target_aligned((HeadingView *)t, &ofs.x) - t->rot[1];
        dy = t->pos[1] - sw->floorY;
        if (yawErr >= -0x2000 && yawErr <= 0x2000 &&
            !(t->targetDist < 200.0f) && t->targetDist <= 500.0f && dy > 200.0f && dy < 500.0f) {
            t->act[0] = 2;
            t->act[1] = 2;
            break;
        }
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 6;
        } else {
            t->act[1] = 4;
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    }
}

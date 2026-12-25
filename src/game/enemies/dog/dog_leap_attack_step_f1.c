/* FILE 1 ONLY | game > enemies > dog > dog_leap_attack_step_f1.c */
/* The dog, File 1: its leaping attack.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
#include "dog.h"
#include "enemy_update.h"
#include "model.h"
#include "vu0.h"
#include "dog_leap_attack_step_f1_decls.h"


/* Action 2, step 0: the dog leaps at its target.

   What the player sees: the dog jumps at the character. If it hits them, or a wall, it bounces back and drops to the
   ground; if it misses, it lands past them. Then it goes back to chasing.
   When the game runs it: once a frame while the dog is in action 2, step 0.
   In: enemy, the dog. Out: nothing. Without a target, nothing happens.

   The pieces, in the order the step runs them:
        0       its bite can hurt; start the leap animation (0x14) with sound 8 of its sound set
        1       the leap. Once it is over 122 game units off the floor: touching a character, bounce off them (piece 2);
                a wall within 120 game units, bounce off it (piece 3). If the animation ends first: a miss (piece 10)
        2, 3    the bounce (animation 0xC), sinking back to the floor; in piece 2 nothing can hit it
        4, 5    land (animation 0x15); then rush at the target again (action 1, step 5)
        10, 11  the landing after a miss; then rush at the target again
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Dog_LeapAttackStep(Thing *enemy) {
    DogLeapView *t = (DogLeapView *)enemy;
    Vec3 push;
    Thing *target = t->e.target;
    f32 floorY;
    f32 boneY;
    f32 groundY;

    if (target == NULL) {
        return;
    }
    t->e.moveFlags |= 8;
    t->e.noFloor = 1;
    switch (t->e.act[2]) {
    case 0:
        t->e.act[2]++;
        t->hitOff &= ~1;
        Dog_ChangeMotion((Thing *)t, 0x14, 0.0f);
        Sound_StartFromBank((SndOwner *)t, 8, 1);
        break;
    case 1:
        floorY = t->e.floorY;
        boneY = ((FlBone **)((Slot1468 *)t->e.model)->blockTable)[2]->world[3][1];
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->e.act[2] = 10;
        } else if (boneY - floorY > 122.0f) {
            if (Enemy_HasTouchedCharacter((Thing *)t)) {
                /* The bounce off a character: its bite stops hurting; it is put just short of the target, turned half
                   round, and set to sink to the floor over 36 / frame step frames (18 frames, about two thirds of a
                   second, at the normal 30 a second). */
                push = gDogBounceOffset;
                t->e.act[2] = 2;
                t->hitOff |= 1;
                flvecRotY(&push.x, kTwoPi * (f32)(s32)(u16)t->e.rot[1] / 65536.0f);
                t->e.pos[0] = target->pos[0] + push.x;
                t->e.pos[1] = boneY;
                t->e.pos[2] = target->pos[2] + push.z;
                t->e.rot[1] += -0x8000;
                t->dropStepY = (f32)gFrameStep * ((122.0f - (t->e.pos[1] - floorY)) / 36.0f);
                if (t->dropStepY > 0.0f) {
                    t->dropStepY = 0.0f;
                }
                t->pushActive = 1;
                t->e.moveFlags |= 4;
                Dog_ChangeMotion((Thing *)t, 0xC, 0.0f);
            } else if (Dog_IsPathBlocked((Thing *)t, 120.0f)) {
                t->e.act[2] = 3;
                t->hitOff |= 1;
                t->e.rot[1] += -0x8000;
                t->e.pos[1] = boneY;
                t->dropStepY = (f32)gFrameStep * ((122.0f - (t->e.pos[1] - floorY)) / 36.0f);
                if (t->dropStepY > 0.0f) {
                    t->dropStepY = 0.0f;
                }
                t->pushActive = 1;
                Dog_ChangeMotion((Thing *)t, 0xC, 0.0f);
            }
        }
        if (t->e.pos[1] < floorY) {
            t->e.pos[1] = floorY;
        }
        break;
    case 2:
        t->e.moveFlags |= 4;
        /* No "break": piece 3 follows at once. */
    case 3:
        t->e.pos[1] += t->dropStepY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->e.act[2] = 4;
        }
        break;
    case 4:
        t->e.act[2]++;
        t->e.pos[1] = t->e.floorY;
        Dog_ChangeMotion((Thing *)t, 0x15, 0.0f);
        break;
    case 5:
        groundY = t->e.floorY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->e.pos[1] = groundY;
            Dog_StartAction((Thing *)t, 1, 5);
        }
        if (t->e.pos[1] < groundY) {
            t->e.pos[1] = groundY;
        }
        break;
    case 10:
        t->e.act[2]++;
        Dog_ChangeMotion((Thing *)t, 0x15, 0.0f);
        break;
    case 11:
        groundY = t->e.floorY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->e.pos[1] = groundY;
            t->hitOff |= 1;
            Dog_StartAction((Thing *)t, 1, 5);
        }
        if (t->e.pos[1] < groundY) {
            t->e.pos[1] = groundY;
        }
        break;
    }
}

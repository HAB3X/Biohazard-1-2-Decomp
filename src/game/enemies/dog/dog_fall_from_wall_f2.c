// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > dog > dog_fall_from_wall_f2.c */
/* File 2's dogs: running the attack action, and its first step, a leap that is over when the dog comes down. */

#include "common.h"
#include "dog_fall_from_wall_f2.h"

/* Action 2: at its start the dog is shown in full colour with its shadow, then the step runs.
   Runs as entry 2 of the table that Dog_Update reads. */
void Dog_RunAttackActionF2(ActorF2 *t) {
    if (t->act[2] == 0) {
        t->visible = 1;
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->shadowDef = gDogShadowDefs[0];
    }
    gDogAttackSteps[t->act[1]](t);
}

/* Leaps; when it touches a character or something is in its way in the air it turns round and falls to the floor
   there, else it lands where the leap ends. A dog that is tilted, or on a slope (floor kind 1), does not turn round.
   Runs as entry 0 of the table that Dog_RunAttackActionF2 reads. */
void Dog_LeapAndFallStepF2(ActorF2 *t) {
    Vec3 back;
    ActorF2 *by;
    DogFall *d = (DogFall *)t;
    f32 floor;
    f32 boneY;
    f32 height;

    height = 122.0f * t->scaleY;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->contactFlags &= ~1;
        Dog_ChangeMotion((Thing *)t, 0x10, 0.0f);
        Attack_StartFromList(t, 8, 1);
        d->lowestFloor = t->floorY;
        break;
    case 1:
        if (t->floorKind != FLOOR_KIND_NONE) {
            floor = t->floorY;
        } else {
            floor = d->lowestFloor;
        }
        boneY = ((DogModel *)t->model)->bone[2][3][1];
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 10;
        } else if (!(boneY - floor <= height) && t->rot[0] == 0 && t->floorKind != 1) {
            if (Enemy_HasTouchedCharacter(t)) {
                back = gDogBounceOffset;
                t->act[2] = 2;
                t->contactFlags |= 1;
                if (t->touch2Index != 0xFF) {
                    by = Char_Get(t->touch2Type, t->touch2Index);
                } else {
                    by = Char_Get(t->touch1Type, t->touch1Index);
                }
                if (by != NULL) {
                    flvecRotY(&back.x, D_0024928C * (f32)(s32)(u16)t->rot[1] / 65536.0f);
                    t->pos[0] = by->pos[0] + back.x;
                    t->pos[1] = boneY;
                    t->pos[2] = by->pos[2] + back.z;
                }
                t->rot[1] += -0x8000;
                d->fallStep = (height - (t->pos[1] - floor)) / 36.0f * gFrameStep;
                if (d->fallStep > 0.0f) {
                    d->fallStep = 0.0f;
                }
                t->skipRootMotion = 1;
                t->moveFlags |= 4;
                Dog_ChangeMotion((Thing *)t, 10, 0.0f);
            } else if (Dog_IsPathBlockedF2((ActorD *)t, 120.0f)) {
                t->act[2] = 3;
                t->contactFlags |= 1;
                t->rot[1] += -0x8000;
                t->pos[1] = boneY;
                d->fallStep = (height - (t->pos[1] - floor)) / 36.0f * gFrameStep;
                if (d->fallStep > 0.0f) {
                    d->fallStep = 0.0f;
                }
                t->skipRootMotion = 1;
                Dog_ChangeMotion((Thing *)t, 10, 0.0f);
            }
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    case 2:
        t->moveFlags |= 4;
        /* No "break": piece 3 follows at once. */
    case 3:
        t->pos[1] += d->fallStep;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 4;
        }
        break;
    case 4:
        t->act[2]++;
        t->pos[1] = t->floorY;
        Dog_ChangeMotion((Thing *)t, 0x11, 0.0f);
        break;
    case 5:
        floor = t->floorY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = floor;
            Dog_StartAction(t, 1, 4);
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    case 10:
        t->act[2]++;
        Dog_ChangeMotion((Thing *)t, 0x11, 0.0f);
        break;
    case 11:
        floor = t->floorY;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = floor;
            t->contactFlags |= 1;
            Dog_StartAction(t, 1, 4);
        }
        if (t->pos[1] < floor) {
            t->pos[1] = floor;
        }
        break;
    }
}

/* The dog's attacks: leap and fall, turn and lunge, bite, leap. */
void (*gDogAttackSteps[4])() = {
    Dog_LeapAndFallStepF2, Dog_StepTurnAndLunge, Dog_BiteHeldTarget, Dog_StepLeap,
};

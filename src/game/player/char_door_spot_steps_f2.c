// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_door_spot_steps_f2.c */
/* Steps of File 2's characters that go to a door's spot and then do something there. */

#include "common.h"
#include "enums/condition.h"
#include "char_door_spot_steps_f2.h"

/* Stands the character up again: action 1, step 0, with its standing motion.
   File 2 only. */
static inline void stand_again(DrawObjFull *o, f32 blend) {
    ActorF2 *a = (ActorF2 *)o;

    a->motionKind = 0;
    o->actionFlags &= ~1;
    a->act[0] = 1;
    a->act[1] = 0;
    a->act[2] = 1;
    a->act[3] = 0;
    Char_SaveStart(o);
    Char_StartMotion(o, 0x2050, 0.0f, blend);
    Actor_SetTrackRestartMarks(o);
}

/* How long a motion is mixed in, by the condition.
   File 2 only. */
static inline f32 Char_GetBlendByCondition(DrawObjFull *o) {
    if (o->condition == CONDITION_DANGER) {
        return -16.0f;
    }
    return -8.0f;
}

/* Steps 0x71 to 0x73: goes to the door's spot and opens it, sliding it or swinging it, with a motion.
   File 2 only. */
void Char_GoToDoorAndStartModelF2(DrawObjFull *o) {
    u16 n;
    f32 blend;

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2C;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        o->moveStart[0] = ((ActorF2 *)o)->standPos[0];
        o->moveStart[2] = ((ActorF2 *)o)->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = ((ActorF2 *)o)->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        switch (o->act[1]) {
        case 0x71:
            n = 0;
            start_door_slide_along_z_task(o, ((u8 *)o)[0xABB], 0);
            break;
        case 0x72:
            n = 1;
            Player_StartYawModelTask(o, ((u8 *)o)[0xABB], 0);
            break;
        }
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            if (o->condition == CONDITION_DANGER) {
                blend = -16.0f;
            } else {
                blend = -8.0f;
            }
            Char_StartMotionRef(o, 0.0f, blend, &D_0071DC90[n]);
            break;
        default:
            Char_StartMotionRef(o, 0.0f, 20.0f, &D_0071DC90[n]);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        stand_again(o, 10.0f);
        break;
    }
}

/* Step 0x1D: goes to the door's spot and goes through two motions there, which turn it round; one of three pairs by
   `act[3]`.
   File 2 only. */
void Char_StepTurnRoundAtDoor(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xF;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->act[3] = 0;
        o->moveStart[0] = ((ActorF2 *)o)->standPos[0];
        o->moveStart[2] = ((ActorF2 *)o)->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = ((ActorF2 *)o)->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2] = 10;
    case 10:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        switch (o->act[3]) {
        case 0:
        default:
            Char_StartMotion(o, 0x203A, 0.0f, Char_GetBlendByCondition(o));
            break;
        case 1:
            Char_StartMotion(o, 0x203D, 0.0f, Char_GetBlendByCondition(o));
            break;
        case 2:
            Char_StartMotion(o, 0x2040, 0.0f, Char_GetBlendByCondition(o));
            break;
        }
        break;
    case 11:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->act[2] = 20;
        o->motionSpeed = 1.0f;
        switch (o->act[3]) {
        default:
            Char_StartMotion(o, 0x203B, 0.0f, 0.0f);
            break;
        case 1:
            Char_StartMotion(o, 0x203E, 0.0f, 0.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2041, 0.0f, 0.0f);
            break;
        }
        Actor_SetTrackRestartMarks(o);
        o->rot[1] += -0x8000;
        break;
    case 20:
        Actor_AdvanceMotionTracks((ActorF2 *)o, o->motionSpeed);
        break;
    }
}

/* Steps 0xCE and 0xCF: goes to the door's spot, goes through three motions there, which turn it by a quarter to one
   side, and goes on with step 0xCD.
   File 2 only. */
void Char_PlayQuarterTurnAtSpotF2(DrawObjFull *o) {
    s32 n;
    f32 blend;

    o->moveFlags |= 0x1F;
    o->status |= 0x2000;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x27;
        ((ActorF2 *)o)->unkD14 = 1;
        Char_SaveStart(o);
        o->moveStart[0] = ((ActorF2 *)o)->standPos[0];
        o->moveStart[2] = ((ActorF2 *)o)->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = ((ActorF2 *)o)->standHeading;
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0x27;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        n = 2;
        if (o->act[1] == 0xCE) {
            n = 1;
        }
        if (o->condition == CONDITION_DANGER) {
            blend = -16.0f;
        } else {
            blend = -8.0f;
        }
        Char_StartMotionRef(o, 0.0f, blend, &D_006D57D0[n]);
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((ActorF2 *)o, o->motionSpeed) != 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        o->rot[1] += (s16)(o->act[1] == 0xCE ? 0x4000 : 0xC000);
        if (o->act[1] == 0xCE) {
            n = 3;
        } else {
            n = 4;
        }
        Char_StartMotionRef(o, 0.0f, 0.0f, &D_006D57D0[n]);
        Actor_SetTrackRestartMarks(o);
        break;
    case 4:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, o->motionSpeed) == 1) {
            o->act[2]++;
        }
        break;
    case 5:
        if ((s8)Actor_AdvanceMotionTracks((ActorF2 *)o, o->motionSpeed) == 1) {
            o->act[2] = 0xFF;
            or_primary_motion_track_flags_82(o);
        }
        break;
    case 0xFF:
        o->act[0] = 1;
        o->act[1] = 0xCD;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

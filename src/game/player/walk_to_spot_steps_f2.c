// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > walk_to_spot_steps_f2.c */
/* File 2's characters who walk to a spot and do something there. */

#include "common.h"
#include "walk_to_spot_steps_f2.h"

/* Walks to its spot, sets the event flag it was given, and slides to where its motion is to start.
   Runs as entry 218 of the table that Char_RunKindStep reads.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        stop_root(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0x10;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_006D54C8);
        if (*(u16 *)o->unkAD6 < 0x200 && (o->kind == gGamePlayerNo[0] || is_session_offline() == 1)) {
            EvFlag_PutAsOurs(*(u16 *)o->unkAD6, 1);
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->easeHeading = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]);
        add_to_goal(o, v);
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->easeHeading, &o->moveHeading, nf - (f32)o->timer3, nf);
            stop_root(o);
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        stand_again(o, 10.0f);
        break;
    }
}

/* Step 0xC3: walks to its spot, waits there for five seconds unless it is told to go on, then plays the way out in two
   motions.
   Runs as entry 195 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Char_WalkToSpotAndWaitThere(DrawObjFull *o) {
    f32 v[3];

    o->moveFlags |= 0x1F;
    o->noHitTimer = 0xFF;
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x30;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->status |= 0x8000000;
        stop_root(o);
        goal_from_spot(o);
        v[0] = 10.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        add_to_goal(o, v);
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->timer0 = gOptions.halfRate ? 150 : 300;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2001, 0.0f, Char_GetBlendByCondition(o));
        start_ease(o);
        break;
    case 2:
        ease_to_goal(o);
        if (--o->timer0 == 0) {
            o->act[2] = 0xFF;
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 3:
        o->act[2]++;
        place_at_goal(o);
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006D5978);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 5:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 0.0f, D_006D5990);
        o->rot[1] += -0x4000;
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
    case 0xFF:
        o->status &= ~0x8000000;
        stand_again(o, 10.0f);
        break;
    }
}

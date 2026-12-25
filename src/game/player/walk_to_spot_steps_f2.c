// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > walk_to_spot_steps_f2.c */
/* File 2's characters who walk to a spot and do something there. */

#include "common.h"
#include "walk_to_spot_steps_f2.h"

/* Walks to its spot, sets the event flag it was given, and slides to where its motion is to start.
   File 2 only. */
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
   File 2 only. */
void align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion(DrawObjFull *o) {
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

/* Step 0xBE: walks to its spot and plays a motion, and at its frame 130 goes on with one of three steps.
   File 2 only. */
void Char_SlideIntoSpotThenEndAction(DrawObjFull *o) {
    f32 v[3];
    f32 w[3];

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
        stop_root(o);
        goal_from_spot(o);
        v[0] = 10.0f;
        v[2] = 0.0f;
        v[1] = 0.0f;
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
            o->timer0 = 300;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), D_00717950);
        start_ease(o);
        flCalcTransVelocity(0.0f, 20.0f, w, ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]);
        add_to_goal(o, w);
        break;
    case 2:
        ease_to_goal(o);
        if (((ActorF2 *)o)->motionTracks >= 130.0f) {
            start_step(o, 1, 0xC1);
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 3:
        ease_to_goal(o);
        if (((ActorF2 *)o)->motionTracks >= 130.0f) {
            start_step(o, 1, 0xBF);
            Char_SendUpdate(o, 1);
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    case 4:
        ease_to_goal(o);
        if (((ActorF2 *)o)->motionTracks >= 130.0f) {
            start_step(o, 1, 0xC0);
            Char_SendUpdate(o, 1);
            break;
        }
        Actor_AdvanceMotionTracks(o, 1.0f);
        break;
    }
}

/* Step 0x88: walks to its place at a door, plays the motion for that door, then waits at it (step 0x89).
   File 2 only. */
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o) {
    u8 row = o->doorAction == 0x18 ? 0 : 5;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x32;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        stop_root(o);
        goal_from_spot(o);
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
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, Char_GetBlendByCondition(o), &D_006DC220[row]);
        start_ease(o);
        break;
    case 2:
        ease_to_goal(o);
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        start_step(o, 1, 0x89);
        Char_SendUpdate(o, 1);
        break;
    case 4:
        stand_again(o, 10.0f);
        break;
    }
}

/* Step 0x1A: walks to a spot, bends down to it and searches; the menu of what lies there comes up while it does.
   File 2 only. */
void Char_AlignAndHoldForPickUpConfirm(DrawObjFull *o) {
    f32 v[3];

    o->moveFlags |= 0xD;
    o->flags |= 0x40;
    o->noHitTimer = 0xFF;
    o->status |= 0x800;
    if (Char_TakeMotionChange(o)) {
        if (o->act[2] >= 20) {
            o->act[2] = 20;
        } else {
            o->act[2] = 0;
        }
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xD;
        o->unkD10[0] = 0;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        goal_from_spot(o);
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
        o->act[2] = 10;
    case 10:
        o->act[2]++;
        o->motionKind = 0xD;
        o->motionSpeed = 1.0f;
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x204A, 0.0f, Char_GetBlendByCondition(o));
        start_ease(o);
        flCalcTransVelocity(0.0f, 20.0f, v, ((FlBone **)((Slot1468 *)o->model)->blockTable)[1]);
        add_to_goal(o, v);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(15, 0, 0);
        }
        break;
    case 11:
        ease_to_goal(o);
        if (Actor_AdvanceMotionTracks(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 12:
        o->act[2] = 20;
        o->rot[1] += 0x4000;
        Char_SendUpdate(o, 1);
    case 20:
        o->act[2]++;
        o->motionKind = 0xD;
        o->motionSpeed = 1.0f;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2025, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 21:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    case 30:
        o->act[2]++;
        o->motionKind = 9;
        break;
    case 31:
        if (is_session_submode_1_or_2() == 1 && o->kind != gGame.playerNo) {
            break;
        }
        if (pickup_confirmation_ui_service(o)) {
            o->act[2]++;
            o->motionKind = 0xD;
            Char_SendUpdate(o, 1);
        }
        break;
    case 32:
        o->act[2]++;
        Char_StartMotion(o, 0x2025, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o);
        break;
    case 33:
        Actor_AdvanceMotionTracks(o, o->motionSpeed);
        break;
    }
}

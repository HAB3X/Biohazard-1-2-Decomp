// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_door_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): coming into the room by a door.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "alpha_hunter_door_f2.h"
#include "alpha_hunter_door_f2_names.h"

/* Puts the hunter a little back from the spot in front of the door, facing it.
   File 2 only. */
#define STAND_BEFORE_DOOR()                                                    \
    t->rot[1] = t->standHeading;                                               \
    back = gHunterDoorWaitOffset;                                                         \
    flvecRotY(&back, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);             \
    Vec3_Add(t->standPos, t->standPos, (f32 *)&back);                          \
    *(Vec3 *)t->pos = *(Vec3 *)t->standPos

/* The hunter comes into the room by the door of its enemy set: it waits before it while the door is shut, opens it or
   works its switch, and walks through.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the door's number is kept
   twice, as a byte for most calls and as an int for Char_StartDoorOrPose and Char_FindPosePlace.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ComeThroughDoor(Thing *t) {
    u8 kind;
    u8 room;
    u8 bit;
    Vec3 ahead;
    Vec3 way;
    Vec3 back;
    Vec3 step;
    u8 door;
    s32 place;
    s32 status;

    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 1; /* drawn */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        place = door = D_0071A054[t->set].v;
        if (read_zone_link_endpoint(door, &kind, &room, &bit) == 0) {
            return;
        }
        if (kind != 0) {
            Char_StartDoorOrPose(1, place, (DrawObjFull *)t);
            STAND_BEFORE_DOOR();
        } else {
            if (Char_FindPosePlace(place, (DrawObjFull *)t, (Vec3 *)t->standPos, &t->standHeading, 0) == 0) {
                return;
            }
            STAND_BEFORE_DOOR();
            ahead.x = 0.0f;
            ahead.y = 0.0f;
            ahead.z = 120.0f;
            Actor_RotateVector(t, (f32 *)&ahead, (f32 *)&way);
            ahead.x = t->pos[0] + way.x;
            ahead.y = t->pos[1] + way.y;
            ahead.z = t->pos[2] + way.z;
            t->doorPending = 0;
            t->doorAction = 0;
            Zone_Trigger(50.0f, (f32 *)&ahead, (DrawObjFull *)t, 4);
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 0:
                return;
            case 7:
                t->act[2] = 11;
                return;
            case 26:
            case 41:
                switch (Switch_GetStatus((u8)door)) {
                case 1:
                case 6:
                    t->act[2] = 11;
                    return;
                case 5:
                    t->act[2] = 3;
                    return;
                case 4:
                    t->act[2] = 5;
                    return;
                default:
                    t->act[2] = 7;
                    return;
                }
                return;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 39:
            case 40:
                t->act[2] = 7;
                return;
            }
        }
        break;
    case 1:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 50;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 1);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Switch_SetUpFromZone((s32)t, D_0071A054[t->set].v);
        return;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    case 3:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        return;
    case 4:
        switch (Switch_GetStatus(D_0071A054[t->set].v)) {
        case 1:
        case 6:
            t->act[2] = 11;
            break;
        case 4:
            t->act[2] = 5;
            break;
        case 5:
            break;
        }
        break;
    case 5:
        t->act[2]++; /* on to the next piece */
        t->timer1 = 30;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Actor_StartDoorModelProgram(t, t->doorModel);
        return;
    case 6:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 7:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->contactFlags &= ~1;
        return;
    case 8:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->doorPending = 0;
        t->doorAction = 0;
        place = door = D_0071A054[t->set].v;
        Char_StartDoorOrPose(1, place, (DrawObjFull *)t);
        STAND_BEFORE_DOOR();
        status = Switch_GetStatus((u8)door);
        if (status == 1 || status == 6) {
            t->act[2]++; /* on to the next piece */
            t->contactFlags |= 1;
            return;
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 7:
                t->act[2]++; /* on to the next piece */
                t->contactFlags |= 1;
                return;
            }
        }
        break;
    case 9:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 30;
            AlphaHunter_ChangeMotionF2(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        return;
    case 10:
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 11:
        t->act[2]++; /* on to the next piece */
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0x13);
        t->contactFlags &= ~1;
        return;
    case 12:
        if (*(f32 *)t->motionTracks <= 56.0f) {
            step = gHunterDoorStep;
            flvecRotY(&step, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] += step.x;
            t->pos[2] += step.z;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    }
}

/* As AlphaHunter_ComeThroughDoor, for a door that is always one of this room.
   File 2 only. */
void AlphaHunter_ComeThroughDoorB(Thing *t) {
    Vec3 back;
    Vec3 step;
    u8 door;
    s32 place;
    s32 status;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->noFloor = 0;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        t->doorPending = 0;
        t->doorAction = 0;
        place = door = D_0071A054[t->set].v;
        Char_StartDoorOrPose(1, place, (DrawObjFull *)t);
        STAND_BEFORE_DOOR();
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 0:
                return;
            case 7:
                t->act[2] = 11;
                return;
            case 26:
            case 41:
                switch (Switch_GetStatus((u8)door)) {
                case 1:
                case 6:
                    t->act[2] = 11;
                    return;
                case 5:
                    t->act[2] = 3;
                    return;
                case 4:
                    t->act[2] = 5;
                    return;
                default:
                    t->act[2] = 7;
                    return;
                }
                return;
            case 1:
            case 3:
            case 2:
            case 4:
            case 5:
            case 6:
            case 39:
            case 40:
                t->act[2] = 7;
                return;
            }
        }
        break;
    case 1:
        t->act[2]++;
        t->timer1 = 50;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 1);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        Switch_SetUpFromZone((s32)t, D_0071A054[t->set].v);
        return;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    case 3:
        t->act[2]++;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        return;
    case 4:
        switch (Switch_GetStatus(D_0071A054[t->set].v)) {
        case 1:
        case 6:
            t->act[2] = 11;
            break;
        case 4:
            t->act[2] = 5;
            break;
        case 5:
            break;
        }
        break;
    case 5:
        t->act[2]++;
        t->timer1 = 30;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        Actor_StartDoorModelProgram(t, t->doorModel);
        return;
    case 6:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 7:
        t->act[2]++;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t);
        t->contactFlags &= ~1;
        return;
    case 8:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        t->doorPending = 0;
        t->doorAction = 0;
        place = door = D_0071A054[t->set].v;
        Char_StartDoorOrPose(1, place, (DrawObjFull *)t);
        STAND_BEFORE_DOOR();
        status = Switch_GetStatus((u8)door);
        if (status == 1 || status == 6) {
            t->act[2]++;
            t->contactFlags |= 1;
            return;
        }
        if (t->doorPending != 0) {
            switch (t->doorAction) {
            case 7:
                t->act[2]++;
                t->contactFlags |= 1;
                return;
            }
        }
        break;
    case 9:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            t->timer1 = 30;
            AlphaHunter_ChangeMotionF2(t, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t);
        }
        return;
    case 10:
        if (--t->timer1 <= 0) {
            t->act[2] = 11;
            return;
        }
        break;
    case 11:
        t->act[2]++;
        AlphaHunter_ChangeMotionNoBlendF2((DrawObjFull *)t, 0x13);
        t->contactFlags &= ~1;
        return;
    case 12:
        if (*(f32 *)t->motionTracks <= 56.0f) {
            step = gHunterDoorStep;
            flvecRotY(&step, 6.2831855f * (s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] += step.x;
            t->pos[2] += step.z;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            AlphaHunter_StartIdleOrRoam(t);
        }
        return;
    }
}

/* The action in which it comes into the room: runs the step, without a glide.
   File 2 only. */
void AlphaHunter_RunEntryAction(Thing *t) {
    ((ActorF2 *)t)->unkC4A = 0;
    D_0071CFC0[t->act[1]](t);
}

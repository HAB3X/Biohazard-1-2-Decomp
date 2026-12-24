// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_leechman.c */
/* A character held by a Leechman (action 5, step 11), from the front or from behind. The other side is in
   leechman_grabs_f1.c. */

#include "grabbed.h"
#include "held_by_leechman.h"
#include "enums/actor_type.h"

#define TWO_PI 6.2831855f
#define PLACE_FRAMES (gOptions.halfRate ? 8 : 16)   /* it is pulled into place over these */

/* Action 5, step 11: a Leechman has hold of the character: it is pulled into place, squeezed, and lets itself go or
   falls dead.
   Both games. */
void Char_HeldByLeechman(DrawObjFull *o) {
    s16 heading;
    Vec3 at;
    Vec3 fallAt;
    Enemy *by = NULL;
    u8 step = o->act[2];

    o->moveFlags |= VER(0xF, 0xB);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        if (by == NULL) {
            o->act[2] = 0xFF;
        }
        if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
            switch (o->act[2]) {
            case 1:
                if (is_session_offline() == 1) {
                    o->act[2] = 0xFF;
                }
                break;
            case 10:
            case 11:
            case 30:
            case 31:
            case 50:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind) {
            switch (o->act[2]) {
            case 0:
            case 1:
            case 10:
            case 11:
            case 30:
            case 31:
            case 50:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
    }
    if (o->act[2] != step) {
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->motionKind = 0xB0; /* what others see it doing: 0xB0, "held by an enemy" */
        o->startingMotion = 1; /* 1 while a special animation is being started */
        Char_SaveStart(o); /* remember where it stands as this begins */
        o->grabTimer = 0;
        o->grabSignal = 0;
        o->unkB9D[2] = 0;
        by = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (by == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = (DrawObjFull *)by;
        o->grabPartner = by->set;
        by->grabHeld = 1;
        by->grabAnswer = GRAB_CAUGHT;
        by->foundIndex = o->kind;
        by->found = o;
        by->carryMove[0] = 0.0f;
        by->carryMove[1] = 0.0f;
        by->carryMove[2] = 0.0f;
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        by->hitWhere = o->act[3];
        by->grabKind = 13;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 1:
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++; /* on to the next piece */
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4]);
                }
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
                at = gLeechmanCatchOffset;
                flvecRotY(&at.x, TWO_PI * (s32)(u16)by->rot[1] / 65536.0f);
                o->moveStart[0] = by->pos[0] + at.x;
                o->moveStart[1] = by->pos[1] + at.y;
                o->moveStart[2] = by->pos[2] + at.z;
                *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
                o->timer2 = PLACE_FRAMES;
            } else {
                Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
                /* The animation must not move it this frame. */
                o->rootMove[0] = 0.0f;
                o->rootMove[1] = 0.0f;
                o->rootMove[2] = 0.0f;
            }
        }
        break;
    case 2:
        if (o->timer2 != 0) {
            o->timer2--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, PLACE_FRAMES - o->timer2, PLACE_FRAMES);
        }
        heading = o->act[3] ? by->rot[1] : by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4 + 1]);
            } else {
                Char_StartMotionRef(o, 0.0f, 0.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4 + 1]);
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            Char_TakeHitByKind(o, 10);
        }
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 3:
        heading = o->act[3] ? by->rot[1] : by->rot[1] + 0x8000;
        Angle_Ease(&o->rot[1], &o->rot[1], &heading, 1.0f, 2.0f);
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 11);
        }
        if (o->hp <= 1) {
            o->act[2] = 30;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 30;
        }
        break;
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 36.0f, 10.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4 + 2]);
        } else {
            Char_StartMotionRef(o, 36.0f, 10.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4 + 2]);
        }
        o->moveFlags &= ~1;
        break;
    case 11:
        o->moveFlags &= ~1;
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 30:
        o->act[2]++; /* on to the next piece */
        o->status |= VER(0x40000, 0x100000);
        by->grabAnswer = GRAB_DOWN;
        fallAt = gLeechmanFallOffset;
        flvecRotY(&fallAt.x, TWO_PI * (s32)(u16)by->rot[1] / 65536.0f);
        o->moveStart[0] = by->pos[0] + fallAt.x;
        o->moveStart[1] = by->pos[1] + fallAt.y;
        o->moveStart[2] = by->pos[2] + fallAt.z;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        if (o->act[3] == 0) {
            o->rot[1] = by->rot[1] + 0x8000;
        } else {
            o->rot[1] = by->rot[1];
        }
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gLeechmanFrontMotions[(u8)o->motionGroup * 4 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gLeechmanBehindMotions[(u8)o->motionGroup * 4 + 3]);
        }
        break;
    case 31:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0 || o->grabSignal == GRAB_DEAD) {
            o->grabSignal = 0;
            o->hp = 0; /* no health left */
            o->act[2] = 50;
        }
        break;
    case 50:
        o->status |= VER(0x120, 0x140);
        Char_DropHeldItems(o, 0); /* drop what it holds */
        o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
        start_step(o, 4, 6);
        o->status |= VER(0x1000, 0x400000);
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        break;
    }
}

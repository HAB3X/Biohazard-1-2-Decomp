// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | game > player > bitten_by_pattern_f1.c */
/* A character held from the front or the back and hurt in a set order of two motions (action 5, step 16). */

#include "grabbed.h"
#include "bitten_by_pattern_f1.h"
#include "enums/actor_type.h"

/* Turns the character towards the enemy, or away from it when it was caught from behind.
   File 1 only. */
#define FACE_HOLDER(o, by) \
    (o)->rot[1] = ((o)->act[3] ? 0x8000 : 0) + Geom_HeadingTo((o)->pos, (by)->pos)

/* Action 5, step 16: the enemy catches the character from the front or the back; once it is ready the character is
   hurt with one of two motions after another, as gBitePattern says, until it is let go. The enemy follows the
   character's motion.
   File 1 only. */
void Char_BittenByPattern(DrawObjFull *o) {
    Enemy *by = NULL;
    u8 step = o->act[2];

    o->moveFlags |= 0xC; /* for this frame: nothing can hit it, it moves as far as its animation does */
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
            case 11:
                break;
            default:
                o->act[2] = 0xFF;
                break;
            }
        }
        if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind && o->act[2] > 1) {
            o->act[2] = 0xFF;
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
        by = (Enemy *)Char_Get(o->hitterType, o->hitterIndex);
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
        FACE_HOLDER(o, by);
        by->hitWhere = o->act[3];
        by->grabKind = 20;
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
        FACE_HOLDER(o, by);
        if (o->timer0 == 0) {
            o->act[2] = 0xFF;
        } else {
            o->timer0--;
            if (o->grabSignal == GRAB_READY) {
                o->act[2]++; /* on to the next piece */
                o->grabSignal = 0;
                if (o->act[3] == 0) {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromFrontMotions[(u8)o->motionGroup * 5]);
                } else {
                    Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromBehindMotions[(u8)o->motionGroup * 5]);
                }
                Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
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
        FACE_HOLDER(o, by);
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
            o->timer1 = gBitePattern[0];
            o->timer2 = 1;
        }
        break;
    case 3:
    case 5:
        o->act[2]++; /* on to the next piece */
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gBittenFromFrontMotions[(gBitePattern[o->timer2] ? 2 : 1) +
                                                                        (u8)o->motionGroup * 5]);
        } else {
            Char_StartMotionRef(o, 0.0f, 0.0f, &gBittenFromBehindMotions[(gBitePattern[o->timer2] ? 2 : 1) +
                                                                        (u8)o->motionGroup * 5]);
        }
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 4:
        o->act[2] = 6;
        Char_TakeHitByKind(o, o->act[3] ? (u8)0x26 : (u8)0x24);
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->timer2++;
            o->act[2] = 5;
            Char_TakeHitByKind(o, o->act[3] ? (u8)0x27 : (u8)0x25);
        }
        if (o->hp < 2) {
            o->act[2] = 10;
        }
        if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2] = 10;
        }
        if (is_session_submode_1_or_2() == 1) {
            switch (o->act[2]) {
            case 10:
                if (o->type == ACTOR_TYPE_NPC) {
                    o->status |= 0x10000000;
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    o->status &= ~0x10000000;
                } else {
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                }
                break;
            }
        }
        break;
    case 10:
        o->act[2]++; /* on to the next piece */
        by->grabAnswer = GRAB_ESCAPED;
        if (o->act[3] == 0) {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromFrontMotions[(u8)o->motionGroup * 5 + 3]);
        } else {
            Char_StartMotionRef(o, 0.0f, 10.0f, &gBittenFromBehindMotions[(u8)o->motionGroup * 5 + 3]);
        }
        break;
    case 11:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 15.0f);
        return;
    }
    if (by != NULL) {
        *(Vec3 *)by->carryMove = *(Vec3 *)o->lastMove;
    }
}

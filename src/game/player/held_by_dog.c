// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > player > held_by_dog.c */
/* A character with a dog at it (action 5, step 8): knocked down from the front or the back, bitten until it kicks the
   dog off or dies. */

#include "grabbed.h"
#include "held_by_dog.h"
#include "enums/actor_type.h"

/* Action 5, step 8: a dog has jumped at the character: it falls on its back or its face, is bitten while it struggles
   with the dog, and gets up, kicks the dog off or dies.
   Both games. */
void Char_HeldByDog(DrawObjFull *o) {
    Enemy *by = NULL;
    DrawObjFull *who;
    u8 step = o->act[2];
    s32 freed;

    o->moveFlags |= VER(0xC, 8);
    o->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Char_TakeMotionChange(o)) {
        stand_again(o, 10.0f);
        return;
    }
    if (o->act[2] != 0) {
        by = &gEnemyPool[gEnemySets[o->grabPartner].obj];
        freed = 0;
        if (by == NULL) {
            freed = 1;
        } else {
            if (!by->active) {
                freed = 1;
            }
            if (!Enemy_HasActionTwoFlag(by) || o->grabSignal == GRAB_ENEMY_HURT) {
                freed = 1;
            }
            if (o->type == ACTOR_TYPE_PLAYER && by->targetIndex != o->kind && o->act[2] > 1) {
                freed = 1;
            }
        }
        if (freed) {
            switch (o->act[2]) {
            case 2:
                o->act[2] = 0xFF;
                break;
            case 4:
                if (((u8)o->motionGroup == 0 && o->motionTracks[0].motion == 1) ||
                    ((u8)o->motionGroup == 1 && o->motionTracks[0].motion == 51)) {
                    start_step(o, 3, 0x10);
                    Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
                    return;
                }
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
        who = Char_Get(o->hitterType, o->hitterIndex); /* who did it, from its hit record */
        if (who == NULL) {
            stand_again(o, 10.0f);
            return;
        }
        o->unkB24 = who;
        o->grabPartner = who->character;
        who->grabHeld = 1;
        who->grabSignal = GRAB_CAUGHT;
        who->grabPartner = o->kind;
        who->unkB24 = o;
        who->grabKind = 10;
        /* The animation must not move it this frame. */
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 1:
        o->act[2]++; /* on to the next piece */
    case 2:
        o->act[2]++; /* on to the next piece */
        o->timer1 = 0;
        o->timer2 = 0;
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        o->act[3] = Char_IsInFrontOf(o, (DrawObjFull *)by, 0) != 0;
        o->rot[1] = by->rot[1] + (o->act[3] ? 0 : 0x8000);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)(o->act[3] ? 5 : 0) + (u8)o->motionGroup * 6]);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        break;
    case 3:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 1) {
            if (o->act[3] == 0) {
                Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 1]);
            } else {
                o->rot[1] += 0x8000;
                Char_StartMotionRef(o, 0.0f, 0.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 1]);
            }
            Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
            o->act[2]++; /* on to the next piece */
            Char_TakeHitByKind(o, 0x1A);
        }
        return;
    case 4:
        if (Actor_AdvanceMotionTracks(o, 1.0f) == 2) {
            Char_TakeHitByKind(o, 0x1B);
        }
        if (o->hp == 1) {
            o->grabSignal = 0;
            o->act[2] = 9;
            Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 3]);
        } else if (o->grabSignal == GRAB_KILL) {
            o->grabSignal = 0;
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 5:
        if (by != NULL) {
            by->grabAnswer = GRAB_ESCAPED;
        }
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 2]);
        o->act[2]++; /* on to the next piece */
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 7:
        o->act[2]++; /* on to the next piece */
        if (by != NULL) {
            by->grabAnswer = GRAB_KICKED_OFF;
        }
        Char_StartMotionRef(o, 0.0f, 10.0f, &gHeldByDogMotions[(u8)o->motionGroup * 6 + 4]);
        break;
    case 8:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            o->act[2]++; /* on to the next piece */
        }
        break;
    case 10:
        o->status &= VER(~0x40000, ~0x100000);
        o->hp = 0; /* no health left */
        if (o->type == ACTOR_TYPE_NPC) {
            Char_DropHeldItems(o, 0); /* drop what it holds */
            o->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o); /* remember where it stands as this begins */
            Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        } else {
            Char_PickEndAction(o, 10);
        }
        break;
    case 0xFF:
        /* One second in which it cannot be hit: 30 frames at 30 a second, 60 at 60 a second. */
        o->noHitTimer = gOptions.halfRate ? 30 : 60;
        stand_again(o, 10.0f);
        break;
    }
}
